#include <iostream>

#include "FileIO/file.h"

void usage(void);

int main(int argc, char* argv[]) {

    switch (argc) {
        case 2:
            std::cout << "User Passed " << argv[1] << std::endl;
            testfunction();
            openFile(argv[1]);
            break;
        default:
            usage();
            break;
    }

    return 0;
}

void usage(void) {
    std::cout << "ToyC - Toy Compiler to generate C into Java Byte Code" << std::endl << std::endl << "Usage:"<< std::endl;
    std::cout << "./ToyC FilePath.tc" << std::endl;
}
