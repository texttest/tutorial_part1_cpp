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

## How TextTest runs the programs (to verify in a scratch project, step 1)

Plan: a single build tree at the repo root, `build/`, with every executable placed in `build/bin/`:

```
# CMakeLists.txt at the root
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/bin)
# and the same for each CMAKE_RUNTIME_OUTPUT_DIRECTORY_<CONFIG>, so that Visual Studio/Xcode don't add Debug/

# config.hello
executable:${TEXTTEST_ROOT}/../../../build/bin/hello_world
```

- This is the equivalent of C#'s `artifacts` folder: one known path, wherever the student builds from.
- No `interpreter:` is needed: the programs are native executables.
- **To check: Windows.** The file is `hello_world.exe` there. Does TextTest find `…/hello_world` without the `.exe`? If not, we need a per-OS config entry, or to tell Windows students to edit the path.
- If the executable isn't built yet, TextTest reports that it doesn't exist (as in C#). That's acceptable.
- **Rejected alternative: a build folder per exercise.** It's simpler to explain, but the IDEs open the root `CMakeLists.txt`, and their build would land somewhere else.

## Repo layout

```
README.md  LICENSE  .gitignore  .gitattributes
CMakeLists.txt            # C++17, output to build/bin, add_subdirectory for each exercise,
                          # enable_testing(), and the texttest helper (below)
CMakePresets.json         # "default": no generator set, Debug, binaryDir build/, warnings on
cmake/TextTest.cmake      # add_texttest(<app> <suite dir> DEPENDS <targets>)
hello_world/
  README.md
  CMakeLists.txt          # add_executable(hello_world src/hello.cpp) + add_texttest(hello …)
  src/hello.cpp
  test/texttest/{config.hello, testsuite.hello}
log_dump/
  src/log_dump.cpp   test/read_dump.cpp   test/texttest/
supermarket_receipt/
  src/*.h *.cpp                    # the model, as a static library
  src/exercise0..6/*.h|*.cpp       # buggy variants
  test/{test_rig.cpp, FakeCatalog.*, ReceiptPrinter.*}
  test/texttest/{config.sr, *.csv}
```

- Executable names are snake_case, the folder names: `hello_world`, `credit_card_validator`, `acme_service`, `minesweeper`, `log_dump`, `read_dump`, `search_replace`, `supermarket_test_rig`.
- Code is in a namespace, e.g. `texttest::tutorial::minesweeper`.

## Student commands

| Java | C++ |
|---|---|
| (once) | `cmake --preset default` in the repo root, to configure |
| `../gradlew classes` / `testClasses` / `testRig` | `cmake --build ../build --target hello_world` from the exercise folder, or `cmake --build --preset default` at the root to build everything |
| `../gradlew -q run --args=…` | `../build/bin/credit_card_validator 79927398713` |
| `../gradlew testRig -Pexercise=3` | `cmake --preset default -DEXERCISE=3`, then build. Back to normal with `-DEXERCISE=` (a cache variable: it stays set until you clear it) |
| `../gradlew texttest` | `ctest --test-dir ../build -R hello_world --output-on-failure`, or `ctest --preset default` for everything |

- **TextTest as CTest tests.** `add_texttest` does `add_test(NAME <exercise> COMMAND texttestc -d <suite> -a <app> -con)`. This is the idiomatic C++ equivalent of Gradle's `texttest` task.
- `texttestc` exits 1 when tests fail. **To check:** that CTest gives it no terminal stdin, so it doesn't hang at the "Approve?" prompt. If it does hang, run it through a small wrapper with stdin from the null device.
- CTest doesn't build first. So the README says "build, then ctest", or we add a `texttest` custom target that depends on the programs.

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
   - **Search and Replace:** read and write with `std::filesystem` and fstreams. Run `diff` with `std::system` after `std::cout.flush()`, so the output stays in order, with the paths quoted. Replace the file with `std::filesystem::rename`, but on Windows rename fails if the target exists: remove it first. Java also needs `diff` on the PATH, so Windows is no worse than Java.
   - **Log Dump:** for the home directory, `HOME`, else `USERPROFILE`. Zip with miniz (`mz_zip_writer_*` / `mz_zip_reader_*`).
   - **Supermarket:**
     - objects by value or `std::shared_ptr`, no raw `new`;
     - `std::map` for the catalog, not `unordered_map`, so the order of discounts is predictable;
     - `enum class` + a parse function for `ProductUnit`/`SpecialOfferType` in the rig (Java's `valueOf`).
   - **Supermarket exercise0:** `Math.floorDiv(100, 0)` → integer division by zero is undefined behaviour in C++. It traps (SIGFPE) on x86, but returns 0 on arm64! So it needs an explicit `throw std::domain_error`, or some other bug with the same effect on the receipt. Check what the Java bug is meant to show before choosing.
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

## Progress

- [ ] 1. Scaffolding
- [ ] 2. Hello World
- [ ] 3a. Credit Card Validator
- [ ] 3b. ACME startup
- [ ] 3c. Minesweeper
- [ ] 3d. Log Dump
- [ ] 3e. Search and Replace
- [ ] 4. Supermarket Receipt
- [ ] 5. `with_tests` branch
- [ ] 6. Warnings pass
