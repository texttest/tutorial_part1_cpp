#include "csv_file.h"

#include <fstream>
#include <sstream>
#include <stdexcept>

namespace supermarket {

namespace {

std::string trim(const std::string& text) {
    const char* whitespace = " \t\r\n";
    auto start = text.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";
    }
    auto end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

std::vector<std::string> splitOnCommas(const std::string& line) {
    std::vector<std::string> values;
    std::istringstream stream(line);
    std::string value;
    while (std::getline(stream, value, ',')) {
        values.push_back(trim(value));
    }
    return values;
}

}  // namespace

const std::string& CsvRow::operator[](const std::string& column) const {
    auto value = values.find(column);
    if (value == values.end()) {
        throw std::invalid_argument("No value for '" + column + "' in a row of " + fileName);
    }
    return value->second;
}

double CsvRow::number(const std::string& column) const {
    return std::stod((*this)[column]);
}

std::vector<CsvRow> readCsvRows(const std::string& fileName) {
    std::vector<CsvRow> rows;
    std::ifstream file(fileName);
    if (!file) {
        return rows;
    }
    std::string line;
    std::getline(file, line);
    std::vector<std::string> columns = splitOnCommas(line);
    while (std::getline(file, line)) {
        if (trim(line).empty()) {
            continue;
        }
        std::vector<std::string> values = splitOnCommas(line);
        std::map<std::string, std::string> row;
        for (std::size_t i = 0; i < columns.size() && i < values.size(); i++) {
            row[columns[i]] = values[i];
        }
        rows.emplace_back(fileName, row);
    }
    return rows;
}

}  // namespace supermarket
