#pragma once

#include <map>
#include <string>
#include <utility>
#include <vector>

namespace supermarket {

// One row of a csv file: its values, by column name.
class CsvRow {
public:
    CsvRow(std::string fileName, std::map<std::string, std::string> values)
        : fileName(std::move(fileName)), values(std::move(values)) {}

    const std::string& operator[](const std::string& column) const;

    // A number, written with '.' before any decimals, e.g. 2.5
    double number(const std::string& column) const;

private:
    std::string fileName;
    std::map<std::string, std::string> values;
};

// Reads a simple csv file: a first line of column names, then one row per line, with the values
// separated by commas. Values can't contain commas or quotes.
// Returns the file's rows, without blank lines. None if the file doesn't exist.
std::vector<CsvRow> readCsvRows(const std::string& fileName);

}  // namespace supermarket
