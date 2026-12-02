// Replaces some text with other text in a file. Shows the changes with 'diff', and asks before
// changing the file.

#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <string>
#include <vector>

namespace fs = std::filesystem;

namespace {

const std::vector<std::string> YES_ANSWERS = {"y", "yes", "Y", "Yes", "YES"};

// Replaces every occurrence of 'toFind' in 'text'. As in Java, an empty 'toFind' matches
// before each character and at the end.
std::string replaceAll(const std::string& text, const std::string& toFind, const std::string& toReplace) {
    std::string result;
    if (toFind.empty()) {
        for (char character : text) {
            result += toReplace;
            result += character;
        }
        return result + toReplace;
    }
    std::size_t start = 0;
    std::size_t found;
    while ((found = text.find(toFind, start)) != std::string::npos) {
        result.append(text, start, found - start);
        result += toReplace;
        start = found + toFind.size();
    }
    result.append(text, start, std::string::npos);
    return result;
}

std::string currentTime() {
    std::time_t now = std::time(nullptr);
    std::tm localTime{};
#ifdef _WIN32
    localtime_s(&localTime, &now);
#else
    localtime_r(&now, &localTime);
#endif
    char text[32];
    std::strftime(text, sizeof text, "%d%b%H:%M:%S", &localTime);
    return text;
}

std::string readFile(const fs::path& path) {
    std::ifstream file(path, std::ios::binary);
    return std::string(std::istreambuf_iterator<char>(file), std::istreambuf_iterator<char>());
}

void writeFile(const fs::path& path, const std::string& text) {
    std::ofstream file(path, std::ios::binary);
    file << text;
}

std::string strip(const std::string& text) {
    const char* whitespace = " \t\r\n";
    auto start = text.find_first_not_of(whitespace);
    if (start == std::string::npos) {
        return "";
    }
    auto end = text.find_last_not_of(whitespace);
    return text.substr(start, end - start + 1);
}

void showDifferences(const fs::path& oldFile, const fs::path& newFile) {
    std::cout.flush();
    std::string command = "diff \"" + oldFile.string() + "\" \"" + newFile.string() + "\"";
    std::system(command.c_str());
}

std::string readAnswer() {
    std::string answer;
    std::getline(std::cin, answer);
    return strip(answer);
}

void searchAndReplace(const std::string& toFind, const std::string& toReplace, const std::string& fileName) {
    fs::path filePath = fs::absolute(fileName).lexically_normal();
    std::cout << "SearchReplace running at " << currentTime() << '\n';
    std::cout << "Replacing '" << toFind << "' with '" << toReplace << "'\n";
    if (!fs::is_regular_file(filePath)) {
        std::cout << "ERROR: there were no files present matching '" << filePath.string() << "'\n";
        return;
    }
    std::cout << "Replacing in " << filePath.string() << '\n';
    std::string oldText = readFile(filePath);
    std::string newText = replaceAll(oldText, toFind, toReplace);
    if (newText == oldText) {
        return;
    }
    fs::path newFilePath = filePath;
    newFilePath += ".new";
    writeFile(newFilePath, newText);
    showDifferences(filePath, newFilePath);
    std::cout << "OK to commit?" << std::endl;
    std::string answer = readAnswer();
    if (std::find(YES_ANSWERS.begin(), YES_ANSWERS.end(), answer) != YES_ANSWERS.end()) {
        fs::rename(newFilePath, filePath);
    } else {
        fs::remove(newFilePath);
        std::cout << "Not editing the file.\n";
    }
}

}  // namespace

int main(int argc, char* argv[]) {
    std::vector<std::string> args(argv + 1, argv + argc);
    if (args.size() < 3 || std::find(args.begin(), args.end(), "____") != args.end()) {
        std::cout << "Usage : SearchReplace <toFind> <toReplace> <file>\n";
        return 0;
    }
    std::string toFind = args[0];
    std::string toReplace = replaceAll(args[1], "\\n", "\n");
    searchAndReplace(toFind, toReplace, args[2]);
}
