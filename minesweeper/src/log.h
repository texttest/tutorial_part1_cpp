#pragma once

#include <string>

namespace minesweeper {

// Logs what the program is doing to a file, once openLog has been called.
// Each line is the milliseconds part of the time, then the message.

// Appends to the file, creating it if it doesn't exist.
void openLog(const std::string& path);

void logInfo(const std::string& message);

}  // namespace minesweeper
