# Search and Replace

Every editor can search for some text and replace it with something else. This program does the same from the command line, but carefully: before it changes your file, it shows you exactly what would change (using the `diff` command), and asks whether that's OK. Only if you answer "yes" does it change the file.

That care is what makes it interesting to test. The program doesn't just print some output: it reads your answer from the keyboard, and it changes a file on disk. A good test needs to give it an answer, and check what happened to the file afterwards, as well as what it printed. And you won't want your tests to change the same file every time they run.

## Trying the program

The program gives some help text when you run it with no arguments:

```
../build/bin/search_replace
```

The file `fish.txt` is sample test data: try searching for 'dog' and replacing it with 'cat':

```
../build/bin/search_replace dog cat fish.txt
```

The program uses the `diff` command to show the changes. It comes with macOS and Linux; on Windows, you'll need one on your PATH, for example the one that comes with Git for Windows.

## Your task

Write TextTest tests that cover what the program does: searching, replacing, answering "yes" and "no", and getting its command line wrong. What should be the same in every test run, and what isn't?

See the [top-level README](../README.md) for how to build the program and start TextTest.
