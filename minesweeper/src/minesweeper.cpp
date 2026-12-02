// Reads minefields from standard input and writes the clues for each one to standard output.

#include <iostream>
#include <string>

#include "log.h"
#include "minefield_reader.h"

using minesweeper::Minefield;
using minesweeper::MinefieldReader;

namespace {

const char* const HELP_TEXT = R"(Input minefields to standard input, this program will write the corresponding 'clues' to standard output.

Several minefields may be input in this format:

4 4
*...
....
.*..
....
3 5
**...
.....
.*...
0 0
)";

void writeClues(MinefieldReader& reader, std::ostream& output) {
    int fieldNumber = 0;
    while (std::optional<Minefield> field = reader.readNext()) {
        fieldNumber++;
        if (fieldNumber > 1) {
            output << '\n';
        }
        output << "Field #" << fieldNumber << ":\n";
        for (const std::string& clues : field->getClues()) {
            output << clues << '\n';
        }
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    for (int i = 1; i < argc; i++) {
        if (std::string(argv[i]) == "--help") {
            std::cout << HELP_TEXT << '\n';
            return 0;
        }
    }
    minesweeper::openLog("minesweeper.log");
    MinefieldReader reader(std::cin);
    writeClues(reader, std::cout);
}
