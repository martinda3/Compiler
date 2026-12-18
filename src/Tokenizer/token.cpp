#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>

#include "token.h"

void stage1(std::string input) {
    /* Remove the comments first */

    /* Single line comments */
    int len = input.length();
    /* std::cout << "len " << len << std::endl;

    std::cout << "input.find('/') " << input.find('/') << std::endl; */
    /*
    std::cout << "input.at(0) " << input.at(0) << std::endl;
    std::cout << "input.at(1) " << input.at(1) << std::endl;
    std::cout << "input.at(2) " << input.at(2) << std::endl;
    std::cout << "input.at(3) " << input.at(3) << std::endl;
    std::cout << "input.at(4) " << input.at(4) << std::endl; */
    int loc = input.find('/');
    if (loc != std::string::npos) {
        if (input.at(loc) == '/') {
            /* std::cout << "input.at(loc + 1) " << input.at(loc + 1) << std::endl; */
            if (input.at(loc + 1) == '/') {
                /* double slashes found */
                /* std::cout << "inline " << std::endl; */
                std::string p1;
                std::string p2;
                std::string p3;
                std::string p4;
                std::string p5;
                p1 = input.substr(0, loc);
                p2 = input.substr(loc, len - 1);
                std::cout << len - p1.length() - p2.length() << std::endl;
                int end = p2.find('\n');
                /* std::cout << "end " << end << std::endl; */
                p3 = p2.substr(end + 1, p2.length() -1);
                p4 = p1 + p3;
                p5 = input.substr(loc, end + 1);
                std::cout << len - p4.length() - p5.length() << std::endl;
                std::cout << "--------------------" << std::endl;
                std::cout << p5 << std::endl;
                std::cout << "--------------------" << std::endl;
                std::cout << p4 << std::endl;
                std::cout << "--------------------" << std::endl;
            } else if (input.at(loc + 1) == '*') {
                std::cout << "block " << std::endl;
            } else {
                /* somthing else */
            }
        }

    }

}