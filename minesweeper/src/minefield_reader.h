#pragma once

#include <istream>
#include <optional>
#include <string>

#include "minefield.h"

namespace minesweeper {

// Reads minefields one at a time. Each starts with a line giving its height and width, followed by
// one line per row, where '*' is a mine. A line "0 0" ends the input.
class MinefieldReader {
public:
    explicit MinefieldReader(std::istream& input) : input(input) {}

    // The next minefield, or nothing when the input has ended.
    std::optional<Minefield> readNext();

private:
    static void placeMines(Minefield& field, int row, const std::string& line);

    std::istream& input;
};

}  // namespace minesweeper
