#include "minefield.h"

namespace minesweeper {

namespace {
const int MINE = -1;
}

Minefield::Minefield(int height, int width)
    : height(height), width(width), squares(height, std::vector<int>(width, 0)) {}

void Minefield::placeMine(int row, int column) {
    squares[row][column] = MINE;
    for (int r = row - 1; r <= row + 1; r++) {
        for (int c = column - 1; c <= column + 1; c++) {
            if (isInside(r, c) && squares[r][c] != MINE) {
                squares[r][c]++;
            }
        }
    }
}

std::vector<std::string> Minefield::getClues() const {
    std::vector<std::string> rows;
    for (const auto& row : squares) {
        std::string line;
        for (int square : row) {
            line += square == MINE ? "*" : std::to_string(square);
        }
        rows.push_back(line);
    }
    return rows;
}

bool Minefield::isInside(int row, int column) const {
    return row >= 0 && row < height && column >= 0 && column < width;
}

}  // namespace minesweeper
