# Final Delivery Checklist

## Spec Section 8

- [x] C++17 source tree and project README are present.
- [x] Ten playable mission controllers are registered across five campaign acts.
- [x] Algorithm state is exposed through scenes and visible in the graph/state UI.
- [x] Test report is present at `docs/TEST_REPORT.md` (1,040 passed, 0 failed; 14 suites).
- [x] Six-page project report is generated at `docs/Project_Report.pdf`.

## Additional source/build requirements

- [x] Search confirms no forbidden STL containers (`std::vector`, `map`, `queue`, `set`, `stack`) in source/tests/tools.
- [x] Search confirms no `<algorithm>` include.
- [x] Search confirms no enum declarations.
- [x] `raylib.h` is confined to the GUI; core, tests, and tools are Raylib-free.
- [x] Warning-enabled syntax checks of all 48 C++ translation units emitted zero warnings (`-Wall -Wextra`, w64devkit GCC 16.2).
- [ ] A full linked build against the required Raylib 5.5 was not verified; the installed headers are Raylib 6.2.

## Packaging command

Run from the project root to create the requested archive while excluding
generated build output, local campaign progress, and Git metadata:

```powershell
Compress-Archive -Path (Get-ChildItem -Force | Where-Object { $_.Name -notin @('build', '.git', 'vault_escape.exe', 'campaign_progress.dat', 'PROJECT2_i252620_I252067_SEB.zip') } | ForEach-Object { $_.FullName }) -DestinationPath PROJECT2_i252620_I252067_SEB.zip -Force
```

Linux alternative:

```sh
zip -r PROJECT2_i252620_I252067_SEB.zip . -x 'build/*' '.git/*' 'vault_escape.exe' 'campaign_progress.dat' 'PROJECT2_i252620_I252067_SEB.zip'
```
