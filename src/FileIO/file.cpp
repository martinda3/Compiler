#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "file.h"

int openFile(std::string fileName) {
    std::filesystem::path code;


    if (fileName.find(".tc") == SUB_STR_NA) {
        std::cout << "Substring was NOT found.\n";
        return -1;
    }

    code = fileName;
    if (!std::filesystem::exists(code)) {
        std::cout << "File Not Found: " << code << std::endl;
        return -1;
    }

    std::ifstream file(code);

    if (!file.is_open()) {
        std::cerr << "Failed to open file: \n" << code;
        return 1;
    }

    std::string line;

    std::cout << "Content of: " << code << std::endl;
    std::cout << "--------------------" << std::endl;
    while (std::getline(file, line)) {
        std::cout << line << '\n';
    }
    std::cout << "--------------------" << std::endl;

    return 0;
}