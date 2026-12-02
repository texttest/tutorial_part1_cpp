# Minesweeper

Have you ever played Minesweeper? It's a cute little game which comes within a certain Operating System whose name we can't really remember. Well, the goal of the game is to find all the mines within an MxN field. To help you, the game shows a number in a square which tells you how many mines there are adjacent to that square. For instance, take the following 4x4 field with 2 mines (which are represented by an * character):

```
*...
....
.*..
....
```

The same field including the hint numbers described above would look like this:

```
*100
2210
1*10
1110
```

The program in this folder works out those hint numbers. It takes input as follows:

The input will consist of an arbitrary number of fields. The first line of each field contains two integers n and m (0 < n,m <= 100) which stands for the number of lines and columns of the field respectively. The next n lines contains exactly m characters and represent the field. Each safe square is represented by an "." character (without the quotes) and each mine square is represented by an "*" character (also without the quotes). The first field line where n = m = 0 represents the end of input and should not be processed.

It produces output as follows:

For each field, it prints the following message in a line alone:

```
Field #x:
```

Where x stands for the number of the field (starting from 1). The next n lines contain the field with the "." characters replaced by the number of adjacent mines to that square. There is an empty line between field outputs.

Credit: This problem originated here: http://acm.uva.es/p/v101/10189.html (unfortunately that link no longer works)

## Trying the program

The program reads the minefields from standard input. Run it with the `--help` option for information on how to use it:

```
../build/bin/minesweeper --help
```

There is a sample input file here, `sample_input.txt`, which has the right format to be sent to standard input:

```
../build/bin/minesweeper < sample_input.txt
```

## Your task

Write TextTest tests that would convince you the program gets the hints right. One sample field is a start, but where might a program like this go wrong? Think about mines in corners and along the edges, fields only one square wide, and a square with mines all around it.

See the [top-level README](../README.md) for how to build the program and start TextTest.
