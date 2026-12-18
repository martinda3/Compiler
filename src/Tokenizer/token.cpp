#include <cstdint>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <iostream>
#include <iterator>
#include <regex>
#include <string>

#include "token.h"

std::tuple<bool, std::string> stage1(std::string input) {
    /* Remove the comments first */

    /* Single line comments */
    int len = input.length();

    std::string p3;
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
                std::string p4;
                std::string p5;
                p1 = input.substr(0, loc);
                p2 = input.substr(loc, len - 1);
                while (p2.at(0) != '\n') {
                    p2.erase(p2.begin());
                    if (p2.length() == 1) {
                        p2 = "";
                        break;
                    }
                }
                p3 = p1 + p2;
                /* std::cout << p3 << std::endl; */
            } else if (input.at(loc + 1) == '*') {
                std::cout << "block " << std::endl;
            } else {
                /* somthing else */
            }
        }

    }
    loc = p3.find('/');
    if (loc != std::string::npos) {
        if (p3.at(loc) == '/') {
            /* std::cout << "input.at(loc + 1) " << p3.at(loc + 1) << std::endl; */
            if (p3.at(loc + 1) == '/') {
                return {true, p3};
            }
        }
    }
    return {false, p3};

}

void tokenGenerator(std::string input) {
    bool comments = true;
    std::regex icomment("//(.*?)\\n");
    std::string a = std::regex_replace(input, icomment, "\n");

    std::regex dcomment("//.*");
    std::string b = std::regex_replace(a, dcomment,  "");

    std::regex bcomment(R"(/\*[\s\S]*?\*/)");
    std::string c = std::regex_replace(b, bcomment,  "");
    /* while (comments) {
        std::tie(comments, input) = stage1(input);
    } */
    std::cout << c << std::endl;
}