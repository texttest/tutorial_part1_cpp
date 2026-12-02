#pragma once

#include <string>
#include <vector>

namespace minesweeper {

// A rectangular minefield. Each square is either a mine, or the number of mines next to it: its clue.
class Minefield {
public:
    Minefield(int height, int width);

    int getHeight() const { return height; }
    int getWidth() const { return width; }

    void placeMine(int row, int column);

    // One line of text per row: '*' for a mine, otherwise the number of mines next to the square.
    std::vector<std::string> getClues() const;

private:
    bool isInside(int row, int column) const;

    int height;
    int width;
    std::vector<std::vector<int>> squares;
};

}  // namespace minesweeper
