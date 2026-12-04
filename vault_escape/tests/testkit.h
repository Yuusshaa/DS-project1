#pragma once

#include <cstdio>
#include <string>

class TestKit {
public:
    TestKit(const char* suite, int argc, char** argv)
        : suite_(suite == 0 ? "" : suite), passed_(0), failed_(0), verbose_(false), log_(0) {
        for (int i = 1; i < argc; ++i) {
            if (argv[i] != 0 && std::string(argv[i]) == "-v") {
                verbose_ = true;
            } else if (argv[i] != 0 && std::string(argv[i]).compare(0, 6, "--log=") == 0) {
                const char* path = argv[i] + 6;
                if (*path == '\0') {
                    std::fprintf(stderr, "TestKit: --log requires a file path\n");
                    ++failed_;
                } else {
                    log_ = std::fopen(path, "w");
                    if (log_ == 0) {
                        std::fprintf(stderr, "TestKit: cannot open log file: %s\n", path);
                        ++failed_;
                    }
                }
            }
        }
    }

    TestKit(const TestKit&) = delete;
    TestKit& operator=(const TestKit&) = delete;

    ~TestKit() {
        if (log_ != 0) {
            std::fclose(log_);
        }
    }

    void check(const std::string& name, bool condition) {
        record(name, condition, "true", condition ? "true" : "false");
    }

    void checkEqInt(const std::string& name, int expected, int actual) {
        record(name, expected == actual, std::to_string(expected), std::to_string(actual));
    }

    void checkEqStr(const std::string& name, const std::string& expected, const std::string& actual) {
        record(name, expected == actual, expected, actual);
    }

    int finish() {
        std::printf("SUITE %s: passed %d failed %d\n", suite_.c_str(), passed_, failed_);
        return failed_ == 0 ? 0 : 1;
    }

private:
    std::string suite_;
    int passed_;
    int failed_;
    bool verbose_;
    FILE* log_;

    void record(const std::string& name, bool passed, const std::string& expected, const std::string& actual) {
        if (passed) {
            ++passed_;
        } else {
            ++failed_;
        }
        const char* status = passed ? "PASS" : "FAIL";
        if (log_ != 0) {
            std::fprintf(log_, "%s|%s|%s|%s|%s\n", suite_.c_str(), status,
                         name.c_str(), expected.c_str(), actual.c_str());
            if (std::ferror(log_)) {
                std::fprintf(stderr, "TestKit: failed while writing test log\n");
                ++failed_;
                std::fclose(log_);
                log_ = 0;
            }
        }
        if (verbose_ || !passed) {
            std::printf("%s %s: expected %s, actual %s\n", status, name.c_str(),
                        expected.c_str(), actual.c_str());
        }
    }
};
