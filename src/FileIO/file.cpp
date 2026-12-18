#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "file.h"

std::string openFile(std::string fileName) {
    std::filesystem::path code;


    if (fileName.find(".tc") == std::string::npos) {
        std::cout << "Substring was NOT found.\n";
        return NULL;
    }

    code = fileName;
    if (!std::filesystem::exists(code)) {
        std::cout << "File Not Found: " << code << std::endl;
        return NULL;
    }

    std::ifstream file(code);

    if (!file.is_open()) {
        std::cerr << "Failed to open file: \n" << code;
        return NULL;
    }

    std::string line;

     /* file stats */
    std::stringstream buffer;
    buffer << file.rdbuf();            // Read the entire file buffer into the stream

    std::string content = buffer.str(); // Store it into your variable

    std::cout << code << std::endl;
    std::cout << "--------------------" << std::endl;

    std::cout << content;
    std::cout << "--------------------" << std::endl;
    /* std::cout << "content.length() " << content.length() << std::endl;
    std::cout << "content.size() " << content.size() << std::endl;
    std::cout << "content.at(0) " << content.at(0) << std::endl;
    std::cout << "content.find(';') " << content.find(';') << std::endl;
    std::cout << "content.find('q') " << content.find('q') << std::endl;
    std::cout << "content.find('\\n') " << content.find('\n') << std::endl;
    std::cout << "content.find('\\r') " << content.find('\r') << std::endl;
    std::cout << "content.find('\\t') " << content.find('\t') << std::endl; */

    return content;
}