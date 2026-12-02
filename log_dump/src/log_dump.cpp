// Gathers the error logs of all the applications into one archive, 'logs.zip', in the current folder.
// The logs are in the folder 'logs' in your home directory, unless the environment variable
// LOG_LOCATION gives another folder.

#include <cstdlib>
#include <filesystem>
#include <iostream>
#include <regex>
#include <stdexcept>
#include <string>
#include <vector>

#include <miniz.h>

namespace fs = std::filesystem;

namespace {

const std::vector<std::string> APPLICATIONS = {"app1", "app2", "app3"};
const char* const DUMP = "logs.zip";

fs::path homeDirectory() {
    for (const char* variable : {"HOME", "USERPROFILE"}) {
        if (const char* home = std::getenv(variable)) {
            return home;
        }
    }
    throw std::runtime_error("Can't find your home directory");
}

fs::path findLogLocation() {
    if (const char* logLocation = std::getenv("LOG_LOCATION")) {
        return logLocation;
    }
    return homeDirectory() / "logs";
}

// The path inside the archive: the file's path with '/' between folders, and without any
// drive letter or leading '/'.
std::string entryName(const fs::path& path) {
    std::string name = path.generic_string();
    return std::regex_replace(name, std::regex("^([A-Za-z]:)?/+"), "");
}

}  // namespace

int main() {
    std::cerr << "about to gather logs" << std::endl;
    fs::path logLocation = findLogLocation();
    std::vector<fs::path> pathsToCollect;
    for (const std::string& application : APPLICATIONS) {
        pathsToCollect.push_back(logLocation / application / "errors.log");
    }

    std::cerr << "about to make zip file of all logs" << std::endl;
    mz_zip_archive dump{};
    if (!mz_zip_writer_init_file(&dump, DUMP, 0)) {
        throw std::runtime_error(std::string("Can't write ") + DUMP);
    }
    for (const fs::path& path : pathsToCollect) {
        if (fs::exists(path)) {
            std::string name = entryName(path);
            std::cerr << "adding file " << name << std::endl;
            if (!mz_zip_writer_add_file(&dump, name.c_str(), path.string().c_str(), nullptr, 0, MZ_DEFAULT_COMPRESSION)) {
                throw std::runtime_error("Can't add " + path.string() + " to " + DUMP);
            }
        }
    }
    mz_zip_writer_finalize_archive(&dump);
    mz_zip_writer_end(&dump);
}
