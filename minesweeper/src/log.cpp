#include "log.h"

#include <chrono>
#include <fstream>

namespace minesweeper {

namespace {
std::ofstream logFile;
}

void openLog(const std::string& path) {
    logFile.open(path, std::ios::app);
}

void logInfo(const std::string& message) {
    if (!logFile.is_open()) {
        return;
    }
    auto now = std::chrono::system_clock::now().time_since_epoch();
    auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(now).count() % 1000;
    logFile << milliseconds << ' ' << message << std::endl;
}

}  // namespace minesweeper
