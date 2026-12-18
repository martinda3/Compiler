#include <iostream>

#include "FileIO/file.h"
#include "Tokenizer/token.h"

#define VERSION "0.0.0"
#define BAD_USAGE 0
#define WELCOME 1
#define BYE 2
#define PARSE 3
#define TOKENIZE 4
#define ABSTRACT 5
#define GENERATE 6
#define BAD_INPUT 7

#define SUB_STR_NA std::string::npos

void usage(int msg);

int main(int argc, char* argv[]) {

    usage(WELCOME);
    std::string content;

    switch (argc) {
        case 2:
            usage(PARSE);
            content = openFile(argv[1]);
            if (content.empty()) {
                usage(BAD_INPUT);
                return -1;
            }
            /* std::cout << content << std::endl; */
            break;
        default:
            usage(BAD_USAGE);
            break;
    }

    usage(TOKENIZE);
    tokenGenerator(content);
    usage(ABSTRACT);
    usage(GENERATE);

    usage(BYE);
    return 0;
}

void usage(int msg) {
    switch (msg) {
        case 0: /* Bad Usage */
            std::cout << "ToyC - Toy Compiler to generate C into Java Byte Code" << std::endl << std::endl << "Usage:"<< std::endl;
            std::cout << "./ToyC FilePath.tc" << std::endl;
            break;
        case 1: /* Welcome */
            std::cout << std::endl << "*****************************************" << std::endl;
            std::cout << "* Welcome to ToyC Cross Compiler v" << VERSION << " *" << std::endl;
            std::cout<< "*****************************************" << std::endl << std::endl ;
            break;
        case 2: /* Bye */
            std::cout << std::endl << "Goodbye"<< std::endl;
            break;
        case 3: /* Stage Parse Input */
            std::cout << std::endl << " -> Parsing Input <-"<< std::endl;
            break;
        case 4: /* Stage Parse Input */
            std::cout << std::endl << " -> Generate Tokens <-"<< std::endl;
            break;
        case 5: /* Stage Parse Input */
            std::cout << std::endl << " -> Generate Abstract Syntax <-"<< std::endl;
            break;
        case 6: /* Stage Parse Input */
            std::cout << std::endl << " -> Generate JVM Byte Code <-"<< std::endl;
            break;
        case 7: /* Stage Parse Input */
            std::cout << std::endl << " File is invalid"<< std::endl;
            break;
        default:
            std::cout << "Unknown Message" << std::endl;
            break;
    }
}
