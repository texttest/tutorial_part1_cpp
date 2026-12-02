// Starts the Acme Service, logging its progress to standard output.

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
#include <thread>

#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif

namespace {

// Logs the message to standard output, after the time it was logged,
// e.g. "2022-08-04 14:32:56,920 Running self checks".
void log(const std::string& message) {
    auto now = std::chrono::system_clock::now();
    std::time_t seconds = std::chrono::system_clock::to_time_t(now);
    auto milliseconds = std::chrono::duration_cast<std::chrono::milliseconds>(now.time_since_epoch()).count() % 1000;
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &seconds);
#else
    localtime_r(&seconds, &localTime);
#endif
    std::cout << std::put_time(&localTime, "%Y-%m-%d %H:%M:%S") << ','
              << std::setfill('0') << std::setw(3) << milliseconds << ' '
              << message << std::endl;
}

void waitFor(int milliseconds) {
    std::this_thread::sleep_for(std::chrono::milliseconds(milliseconds));
}

int processId() {
#ifdef _WIN32
    return _getpid();
#else
    return getpid();
#endif
}

}  // namespace

int main() {
    log("Initializing Acme Service ...");
    waitFor(250);
    log("Setting up x y and z");
    waitFor(250);
    log("Running self checks");
    waitFor(100);
    log("Acme Service Started! process_id=" + std::to_string(processId()));
    log("Ready to accept connections");
}
