# TextTest Tutorial part 1 - C++ version

A set of exercises for learning [TextTest](https://texttest.org), an approval testing tool. TextTest runs a program, and compares what it prints, and any files it writes, with output you approved earlier. Whenever they differ, the test fails, and you either fix the program or approve the new output.

This is the C++ version: the programs to be tested are written in C++17 and built with CMake.

## Setup

You need:

- A C++ compiler that supports C++17: for example GCC, Clang, Xcode's command line tools on macOS, or Visual Studio on Windows.
- [CMake](https://cmake.org), version 3.21 or later.
- TextTest. See [texttest.org](https://texttest.org) for how to install it, e.g. `uv tool install texttest` or `pipx install texttest`.

Before you build anything for the first time, configure the build, in this folder:

```
cmake --preset default
```

This makes a `build` folder here. It needs an internet connection the first time, to download [miniz](https://github.com/richgel999/miniz), a zip library that the Log Dump exercise uses.

## Doing an exercise

Do the exercises in the order below. Each one is in its own folder, with a README that describes the program and your task.

Each exercise has the program in `src`, and the TextTest tests go in `test/texttest`, where there is already a config file to get you started. Your tests should cover all the main functionality of the program and pass reliably.

TextTest runs the programs that CMake has built, in `build/bin` in this folder, so build them before you start TextTest. From the exercise folder:

```
cmake --build ../build
texttest -d test/texttest
```

TextTest doesn't build anything itself, so build again whenever you change the code.

To try the program out yourself, before you write any tests, run it from `build/bin`. For example, in the `hello_world` folder:

```
../build/bin/hello_world
```

To build and run all the tests of an exercise in the console, without the TextTest GUI, use CTest. Each exercise's tests are one CTest test, named after the exercise's folder:

```
cmake --build ../build
ctest --test-dir ../build -R hello_world --output-on-failure
```

You can also open this folder in an IDE that understands CMake, such as CLion, Visual Studio or VS Code, to see all the exercises' code. Whichever way you build, the programs end up in `build/bin` in this folder, which is where TextTest runs them from.

On Windows, use `\` instead of `/` in the commands, e.g. `..\build\bin\hello_world`.

On Windows, the programs' names end in `.exe`, and TextTest needs the whole name. Before you start an exercise, edit its config file in `test/texttest`, and add `.exe` to the end of the `executable` line, e.g. `executable:${TEXTTEST_ROOT}/../../../build/bin/hello_world.exe`.

## Sample solutions

The branch `with_tests` has sample solutions: the same exercises, with tests. To see what a solution adds to an exercise, compare the branches, e.g.:

```
git diff main with_tests -- minesweeper
```

To run every exercise's tests at once, run these in this folder:

```
cmake --build --preset default
ctest --preset default
```

## Exercises

| Exercise | What it practises |
|---|---|
| [Hello World](hello_world) | Running a program, and approving its output |
| [Credit Card Validator](credit_card_validator) | Command line arguments |
| [ACME startup](acme_startup) | Output that's different every time the program runs |
| [Minesweeper](minesweeper) | Standard input, and choosing test cases |
| [Log Dump](log_dump) | Test data, environment variables, and checking the files a program writes |
| [Search and Replace](search_replace) | Answering the program's questions, and checking a file it changed |
| [Supermarket Receipt](supermarket_receipt) | Testing code that isn't a program, with a test rig; and understanding test results |
