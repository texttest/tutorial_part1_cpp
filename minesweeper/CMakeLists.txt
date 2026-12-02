add_executable(minesweeper
    src/minesweeper.cpp
    src/minefield.cpp src/minefield.h
    src/minefield_reader.cpp src/minefield_reader.h
    src/log.cpp src/log.h)
add_texttest(minesweeper ms)
