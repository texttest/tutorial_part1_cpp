#include "minefield_reader.h"

#include <algorithm>
#include <sstream>
#include <vector>

#include "log.h"

namespace minesweeper {

namespace {

std::string strip(const std::string& text) {
    const char* whitespace = " \t\r\n";
    auto start = text.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";
    }
    auto end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

std::vector<std::string> splitOnWhitespace(const std::string& text) {
    std::istringstream stream(text);
    std::vector<std::string> words;
    std::string word;
    while (stream >> word) {
        words.push_back(word);
    }
    return words;
}

}  // namespace

std::optional<Minefield> MinefieldReader::readNext() {
    std::string shape;
    if (!std::getline(input, shape) || strip(shape) == "0 0") {
        return std::nullopt;
    }
    std::vector<std::string> dimensions = splitOnWhitespace(shape);
    int height = std::stoi(dimensions.at(0));
    int width = std::stoi(dimensions.at(1));
    logInfo("found minefield with shape (" + std::to_string(height) + ", " + std::to_string(width) + ")");

    Minefield field(height, width);
    for (int row = 0; row < height; row++) {
        std::string line;
        if (!std::getline(input, line)) {
            return std::nullopt;
        }
        placeMines(field, row, line);
    }
    return field;
}

void MinefieldReader::placeMines(Minefield& field, int row, const std::string& line) {
    int columns = std::min(static_cast<int>(line.size()), field.getWidth());
    for (int column = 0; column < columns; column++) {
        if (line[column] == '*') {
            logInfo("found mine at (" + std::to_string(row) + ", " + std::to_string(column) + ")");
            field.placeMine(row, column);
        }
    }
}

}  // namespace minesweeper
