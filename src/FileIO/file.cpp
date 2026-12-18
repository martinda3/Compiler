#include <iostream>

#include "file.h"

void testfunction(void) {
    std::cout << "FileIO!" << std::endl;
}
int openFile(std::string fileName) {
    std::cout << fileName << std::endl;
    size_t pos = fileName.find(".tc");
    if (pos == std::string::npos) {
        std::cout << "Substring was NOT found.\n";
    } else {
        std::cout << "pos is " << pos << std::endl;
    }
}