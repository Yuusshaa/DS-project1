#!/usr/bin/env python3
"""Build a Markdown test report from TestKit pipe-delimited log files."""

import argparse
from pathlib import Path
import sys


def markdown_cell(value):
    return value.replace("|", "\\|").replace("\r", " ").replace("\n", " ")


def collect_logs(inputs):
    logs = []
    for path in inputs:
        if not path.exists():
            raise FileNotFoundError("test log does not exist: {}".format(path))
        if path.is_dir():
            logs.extend(sorted(path.glob("*.log")))
        else:
            logs.append(path)
    if not logs:
        raise ValueError("no test log files were provided")
    return logs


def read_records(log_paths):
    records = []
    for path in log_paths:
        with path.open("r", encoding="utf-8") as handle:
            for line_number, raw in enumerate(handle, 1):
                line = raw.rstrip("\r\n")
                if not line:
                    continue
                fields = line.split("|", 4)
                if len(fields) != 5:
                    raise ValueError(
                        "{}:{}: expected five pipe-delimited fields".format(
                            path, line_number
                        )
                    )
                suite, status, name, expected, actual = fields
                if status not in ("PASS", "FAIL"):
                    raise ValueError(
                        "{}:{}: unexpected status {!r}".format(
                            path, line_number, status
                        )
                    )
                records.append((suite, status, name, expected, actual))
    if not records:
        raise ValueError("test logs contain no records")
    return records


def build_report(records, log_paths, notes):
    counts = {}
    for suite, status, _, _, _ in records:
        if suite not in counts:
            counts[suite] = [0, 0]
        counts[suite][0 if status == "PASS" else 1] += 1

    passed = sum(value[0] for value in counts.values())
    failed = sum(value[1] for value in counts.values())
    lines = [
        "# Test Report",
        "",
        "Generated from {} TestKit log file(s).".format(len(log_paths)),
        "",
        "## Summary",
        "",
        "| Suite | Passed | Failed |",
        "| --- | ---: | ---: |",
    ]
    for suite in sorted(counts):
        lines.append(
            "| {} | {} | {} |".format(
                markdown_cell(suite), counts[suite][0], counts[suite][1]
            )
        )
    lines.extend(
        [
            "",
            "**Total:** {} passed, {} failed.".format(passed, failed),
            "",
        ]
    )
    for suite in sorted(counts):
        lines.extend(
            [
                "",
                "## {}".format(markdown_cell(suite)),
                "",
                "| Test | Expected | Actual | Result |",
                "| --- | --- | --- | --- |",
            ]
        )
        for record_suite, status, name, expected, actual in records:
            if record_suite == suite:
                lines.append(
                    "| {} | {} | {} | {} |".format(
                        markdown_cell(name),
                        markdown_cell(expected),
                        markdown_cell(actual),
                        status,
                    )
                )
    if notes:
        lines.extend(["", "## Notes", ""])
        for note in notes:
            lines.append("- {}".format(markdown_cell(note)))
    lines.append("")
    return "\n".join(lines)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument(
        "--output",
        type=Path,
        default=Path("docs/TEST_REPORT.md"),
        help="Markdown report path (default: docs/TEST_REPORT.md)",
    )
    parser.add_argument(
        "logs",
        nargs="+",
        type=Path,
        help="TestKit log files or directories containing .log files",
    )
    parser.add_argument(
        "--note",
        action="append",
        default=[],
        help="Add a note to the report; may be supplied more than once",
    )
    args = parser.parse_args()

    try:
        log_paths = collect_logs(args.logs)
        records = read_records(log_paths)
        report = build_report(records, log_paths, args.note)
        args.output.parent.mkdir(parents=True, exist_ok=True)
        args.output.write_text(report, encoding="utf-8")
    except (OSError, ValueError) as error:
        print("make_test_report: {}".format(error), file=sys.stderr)
        return 2

    passed = sum(1 for record in records if record[1] == "PASS")
    failed = len(records) - passed
    print(
        "Wrote {} ({} passed, {} failed)".format(args.output, passed, failed)
    )
    return 1 if failed else 0


if __name__ == "__main__":
    sys.exit(main())
