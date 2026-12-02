// Prints the name and size of each file in a zip archive, such as the one log_dump makes.

#include <iostream>
#include <stdexcept>
#include <string>

#include <miniz.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "usage: read_dump <zip file>\n";
        return 1;
    }
    std::string dumpName = argv[1];
    std::cout << "found dump: " << dumpName << '\n';
    mz_zip_archive dump{};
    if (!mz_zip_reader_init_file(&dump, dumpName.c_str(), 0)) {
        throw std::runtime_error("Can't read " + dumpName);
    }
    std::cout << "name size\n";
    for (mz_uint index = 0; index < mz_zip_reader_get_num_files(&dump); index++) {
        mz_zip_archive_file_stat entry;
        mz_zip_reader_file_stat(&dump, index, &entry);
        std::cout << entry.m_filename << ' ' << entry.m_uncomp_size << '\n';
    }
    mz_zip_reader_end(&dump);
}
