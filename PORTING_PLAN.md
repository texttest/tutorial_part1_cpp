# Plan: porting TextTest Tutorial part 1 to C++

Working notes for the port. Not part of the tutorial itself: delete before publishing.

## Sources

- **Follow `../tutorial_part1_java`.** It is the reference version: one exercise per commit, build-tool-based instructions, supermarket `exercise0`–`6` variants, and a `with_tests` branch of sample solutions. Mirror its READMEs and its `with_tests` branch.
- **Reuse what `../tutorial_part1_csharp` worked out** (see its `PORTING_PLAN.md`):
  - the `src/` + `test/` layout per exercise;
  - the top-level README wording;
  - the list of acceptable output differences;
  - the supermarket rig and printer as test code.
  - Its approved files are a second reference for `with_tests`: in a few places (`10% off`, rounding 0.995 down to `0.99`) C++ is likely to match C#, not Java.
- **SupermarketReceipt kata, C++ version** (`~/workspace/training_materials/SupermarketReceipt-Refactoring-Kata/cpp`): borrow its C++ style and CMake setup (one `.h`/`.cpp` pair per class, a library target). But port the tutorial's *logic* from Java, as C# did. The kata's version differs:
  - the kata uses `new`/raw pointers;
  - `Product` has no `QuantityType`;
  - its offer descriptions use `std::to_string` (`10.000000% off`);
  - it has no exercise variants.

## Toolchain

- **CMake ≥ 3.21, with `CMakePresets.json`.** CMake is what CLion, VS Code and Visual Studio all open directly, and the kata already uses it.
- **C++17.** It is enough for `std::filesystem` and `std::optional`. No `std::format` (C++20), whose chrono support is still patchy in Apple clang and older GCC.
- **No external dependencies**, except miniz for zip in Log Dump (fetched by CMake, see the decisions).
- Available on this machine: Apple clang 16, CMake 4.5, Ninja, `texttest`/`texttestc` in `~/.local/bin`.

## How TextTest runs the programs (tested on macOS, 2026-12-02)

A single CMake project at the repo root. Every executable goes in `build/bin/` **in the source tree**, whatever the build folder:

```
# CMakeLists.txt at the root
set(TUTORIAL_BIN_DIR ${CMAKE_CURRENT_SOURCE_DIR}/build/bin)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${TUTORIAL_BIN_DIR})
# ...and CMAKE_RUNTIME_OUTPUT_DIRECTORY_<CONFIG> for Debug, Release, RelWithDebInfo, MinSizeRel

# config.hello
executable:${TEXTTEST_ROOT}/../../../build/bin/hello_world
```

- It's the source dir, not `CMAKE_BINARY_DIR`, because CLion builds in `cmake-build-debug` by default: the programs still land where TextTest looks.
- Checked with Ninja Multi-Config that the per-config setting stops `bin/Release/`. The Xcode generator doesn't work on this machine, so it wasn't tried.
- No `interpreter:` is needed: the programs are native executables.
- If the executable isn't built yet, TextTest reports that it doesn't exist (as in C#).
- **Windows:** TextTest checks an absolute `executable` with `os.path.isfile` (`texttestlib/default/__init__.py`, `checkExecutableExists`), so `…/hello_world` without `.exe` will be reported missing on Windows. Decision (below): the top-level README tells Windows students to add `.exe` in each config file, and each config has a comment saying so next to the `executable` line. Not tested on Windows.

## Repo layout

```
README.md  LICENSE  .gitignore  .gitattributes  PORTING_PLAN.md
CMakeLists.txt            # C and C++17, output to build/bin, warnings, add_subdirectory for each exercise
CMakePresets.json         # "default": no generator set, Debug, binaryDir build/; build and test presets
cmake/TextTest.cmake      # add_texttest(<exercise> <app>): a CTest test that runs the suite
cmake/RunTextTest.cmake   # runs texttestc with stdin from the null device (see below)
hello_world/
  README.md  CMakeLists.txt
  src/hello.cpp
  test/texttest/{config.hello, testsuite.hello}
minesweeper/src/{minesweeper.cpp, minefield.*, minefield_reader.*, log.*}
log_dump/
  CMakeLists.txt          # FetchContent of miniz 3.1.2 (URL + SHA256), built without our warning flags
  src/log_dump.cpp   test/read_dump.cpp   test/texttest/
supermarket_receipt/
  src/*.h *.cpp                    # the model, as a static library
  src/exercise0..6/*.cpp           # buggy variants: only .cpp files, so headers never need swapping
  test/{test_rig.cpp, csv_file.*, fake_catalog.*, receipt_printer.*}
  test/texttest/{config.sr, *.csv}
```

- Executable names are snake_case: `hello_world`, `credit_card_validator`, `acme_service`, `minesweeper`, `log_dump`, `read_dump`, `search_replace`, `supermarket_test_rig`.
- File names are snake_case in every exercise, including the supermarket's, rather than the kata's `Product.h`. Classes are PascalCase and methods camelCase, as in Java and the kata.
- Single-file programs keep their helpers in an anonymous namespace. Minesweeper's code is in `namespace minesweeper`, and the supermarket's in `namespace supermarket`.

## Student commands

| Java | C++ |
|---|---|
| (once) | `cmake --preset default` in the repo root, to configure |
| `../gradlew classes` / `testClasses` / `testRig` | `cmake --build ../build` from the exercise folder (it builds everything, which is quick) |
| `../gradlew -q run --args=…` | `../build/bin/credit_card_validator 79927398713` |
| `../gradlew testRig -Pexercise=3` | `cmake ../build -DEXERCISE=3`, then `cmake --build ../build`. Back to normal with `cmake ../build -DEXERCISE=` |
| `../gradlew texttest` | `ctest --test-dir ../build -R hello_world --output-on-failure`, or `ctest --preset default` at the root for everything |

- **TextTest as CTest tests.** `add_texttest` adds a test named after the exercise folder.
- **CTest hangs on a failing test if it runs `texttestc` directly.** It passes its own stdin through, so `texttestc` waits at "Approve?". So the test runs `cmake -P cmake/RunTextTest.cmake`, which runs `texttestc` with `INPUT_FILE` set to `/dev/null` (`NUL` on Windows) and fails if it exits non-zero.
- CTest doesn't build first, so the README says to build, then run `ctest`.
- `cmake -B ../build` can't be used from an exercise folder to reconfigure: without `-S`, it takes the current folder as the source. `cmake ../build` (an existing build tree) works from anywhere.

## Things C++ changes, and how to handle them

1. **Number formatting.** Use `std::fixed << std::setprecision(2)` on a stream in the "C" locale (the default, unless the program calls `setlocale`/`std::locale::global`). The result is the same on every machine.
2. **Crashes.** An uncaught exception goes to `std::terminate`:
   - the message is compiler-specific (`libc++abi: terminating due to uncaught exception of type std::invalid_argument: …`, or nothing at all with MSVC);
   - the exit is by SIGABRT (code -6 on macOS/Linux, 3 on Windows).

   It's even less portable than C#'s stack trace. Options are in the decisions below.
3. **Output differences from Java are acceptable**, because each language has its own approved files. Expected:
   - `10% off`, if the argument is printed with default stream formatting;
   - `loose_weight_product` → `0.99`, as in C# and Python;
   - `true`/`false` from the credit card validator (`std::boolalpha`).
4. **Logging.** No logging library:
   - ACME: a timestamped line on `std::cout`, flushed after each message, formatted like `2022-08-04 14:32:56,920` (`std::chrono` + `std::put_time` + milliseconds by hand);
   - Minesweeper: append to `minesweeper.log` with `std::ofstream`.
5. **Translation details:**
   - **ACME:** `std::this_thread::sleep_for`. For the process id, `getpid()` (`_getpid()` from `<process.h>` on Windows, behind `#ifdef _WIN32`).
   - **Credit Card Validator:** `main` returns 1 where Java calls `System.exit(1)`.
   - **Search and Replace:**
     - read and write the file in binary mode, so its line endings are kept, as Java does;
     - run `diff` with `std::system` after `std::cout.flush()`, with the paths in double quotes;
     - replace the file with `std::filesystem::rename`, which the standard says replaces an existing file, on Windows too;
     - an empty search string matches before each character and at the end, as in Java, instead of looping forever.

     Java also needs `diff` on the PATH, so Windows is no worse than Java.
   - **Log Dump:** for the home directory, `HOME`, else `USERPROFILE`. Zip with miniz (`mz_zip_writer_*` / `mz_zip_reader_*`).
   - **Supermarket:**
     - objects by value, with no pointers or `new`. The `Teller` holds a reference to the catalog;
     - `std::map` keyed by `Product` (ordered by name, then unit), not `unordered_map`, so the order of discounts is predictable;
     - offer arguments in descriptions are printed with default stream formatting (`10`, `0.99`), not `std::to_string`;
     - `enum class` + a parse function for `ProductUnit`/`SpecialOfferType` in the rig (Java's `valueOf`).
   - **Supermarket exercise0/1:** Java's `Math.floorDiv(100, 0)` can't be translated directly: integer division by zero is undefined behaviour in C++. It traps (SIGFPE) on x86, but returns 0 on arm64. So the variant adds a small `divide(int, int)` that throws `std::domain_error("/ by zero")` (Java's message), and calls `divide(100, 0)`.
6. **Line endings.** Open files in text mode, and write `\n`. On Windows stdout turns that into CRLF; TextTest copes, as with Java/C#.

## Order of work (one commit per exercise)

1. **Scaffolding:**
   - the root `CMakeLists.txt`, `CMakePresets.json`, `cmake/TextTest.cmake`;
   - `.gitignore`: `build/`, `cmake-build-*/`, `.idea`, `.vs`, `.vscode`, `*.received.*`, `minesweeper.log`, `logs.zip`, `.DS_Store`;
   - `.gitattributes`;
   - the top-level README, adapted from C#'s;
   - check the open "to check" points above (TextTest path, CTest stdin) in a scratch project.
2. **Hello World**, end to end: configure, build, run `texttest` and `ctest`.
3. **Credit Card Validator → ACME → Minesweeper → Log Dump → Search and Replace:** port the code, copy the READMEs and change only the commands, and write the config files.
4. **Supermarket Receipt:**
   - the model library, printer, test rig, csv files;
   - the `EXERCISE` cache variable and exercises 0–6;
   - check that switching `-DEXERCISE` back and forth rebuilds the right files.
5. **`with_tests` branch:**
   - copy Java's test folders (as C# did, including deleting the suite-level `cart.csv`/`offers.csv`), adjusting the config paths and the Log Dump `collate_script` (`${TEXTTEST_ROOT}/../../../build/bin/read_dump`);
   - run them and compare against Java's and C#'s approved output. Only the differences listed under point 3 should show up; anything else is a bug in the port;
   - approve, and check that `ctest --preset default` passes for all seven, and that the sample tests catch every supermarket variant.
6. **Compiler warnings pass:** check there are no warnings with clang, and with GCC on Linux if possible.
7. **Cross-platform check** (Linux, Windows/MSVC): by hand, if at all, as for C#.

## Decisions

Answered by Emily on 2026-12-02:

- **Zip in Log Dump:** CMake `FetchContent` downloads miniz at configure time (pinned to a release tag, by URL + hash). LogDump and ReadDump both link it. Configuring needs the network the first time: say so in the top-level README's setup section.
- **Crashes:** leave them raw, as in Java and C#. Mention the compiler-specific message and the platform-specific exit code in the Credit Card Validator README. Don't approve a crash in `with_tests`.
- **Build layout:** one CMake project at the root, with every executable in `build/bin/` (as above).
- **Generator:** not set in the preset, so CMake uses the platform default (Make / Visual Studio). `CMAKE_RUNTIME_OUTPUT_DIRECTORY_<CONFIG>` is set for every config, so the path is `build/bin/` with any generator.
- **Warnings:** on in the student build (`-Wall -Wextra`, `/W4` for MSVC), without `-Werror`. The ported code must build without warnings.
- **`with_tests` branch:** port it now, as part of this work (step 5).
- **CI:** none, to match Java and C#. Windows and Linux will be checked by hand, if at all.

Answered by Emily later on 2026-12-02, after the port:

- **Windows `.exe`:** a README instruction to add `.exe` to the `executable` line of each config file, rather than an extensionless copy of each program made by CMake.
- **The one-off `ReplaceInOneFile` failure:** leave it noted below, and watch for it.
- **Publishing:** keep everything local for now, for Emily to review. There's no git remote.

## Progress

- [x] 1. Scaffolding
- [x] 2. Hello World
- [x] 3a. Credit Card Validator
- [x] 3b. ACME startup
- [x] 3c. Minesweeper
- [x] 3d. Log Dump
- [x] 3e. Search and Replace
- [x] 4. Supermarket Receipt
- [x] 5. `with_tests` branch
- [x] 6. Warnings pass (clang only)
- [ ] 7. Cross-platform check

Steps 1–6 done on 2026-12-02, as local commits only (nothing pushed): 10 on `main` (this file is in the first and the last two), 7 more on `with_tests`.

## What was found along the way

- Before writing the tests, every program was compared with the Java one on the same inputs:
  - Credit Card Validator, Minesweeper (output, help and log, ignoring the milliseconds), Log Dump (stderr and the archive's contents) and 9 Search and Replace scenarios gave identical output;
  - the two zip files can be read by each other's `read_dump`/`ReadDump`.
- All 27 of Java's sample tests pass in C++ with Java's approved output, except the same two receipts as C#. Their C++ output is identical to C#'s approved files, and is approved as C++'s own:
  - `percent_discount`: `10% off`, where Java prints `10.0% off`;
  - `loose_weight_product`: `0.99`, where Java's `%.2f` rounds 0.995 up to `1.00`.
- `ctest --preset default` runs all seven suites in about 9 s, and passes.
- The sample tests catch every supermarket variant: `exercise1` crashes (`percent_discount`: exit code, stderr, stdout), and the others give different receipts. The build has 0 warnings for every variant.
- Once, on the first run, `ReplaceInOneFile` failed with "missing results for edited_fish". It then passed 21 times in a row, alone and with the rest of the suite. Cause unknown; worth watching.
- miniz is compiled with the target's `COMPILE_OPTIONS` cleared, so it doesn't add warnings of its own to the build.
- Not checked: Windows (including the `.exe` instruction), Linux/GCC, MSVC, the Xcode generator.
