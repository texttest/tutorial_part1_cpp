# Log Dump

When something goes wrong on a server, the first thing anyone asks for is the logs. This program makes that easy: it gathers the error logs of several applications and puts them all together in one archive file, `logs.zip`, ready to send to whoever is investigating.

It expects to find the log files under your home directory. That makes it awkward to test: a test that depends on the files in your own home directory would give different results for everyone who runs it, and might even pick up real logs.

## Your task

Write TextTest tests that check the program makes an archive with the right files in it.

You will need to provide some log files for the program to collect. Their contents isn't important (they can be empty). Your tests should use an environment variable to give the program a path under the control of TextTest, instead of using files in your home directory. Look in the code to see which one.

The program doesn't print anything about what's in the archive it made, so you'll also need a way to look inside it. In `test/read_dump.cpp` there is a small program, `read_dump`, that prints the names and sizes of the files in an archive. The idea is that your tests can use it to check that the archive has the right contents.

Building the exercise builds `read_dump` as well as the program, in `build/bin` at the top of the tutorial. See the [top-level README](../README.md) for how to build the programs and start TextTest.

## Trying the program

```
../build/bin/log_dump
```

This collects any logs in the folder `logs` in your home directory, and writes `logs.zip` in this folder. To see what's in it:

```
../build/bin/read_dump logs.zip
```
