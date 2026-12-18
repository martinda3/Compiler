# CMake 3.22+ provides full C++20 compile feature support
cmake_minimum_required(VERSION 3.22)

project(ToyCompiler LANGUAGES CXX)

# Enforce the C++26 standard
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Optional: Disable compiler-specific extensions (e.g., use -std=c++20 instead of -std=gnu++20)
set(CMAKE_CXX_EXTENSIONS OFF)

# Define the executable target and its source files
add_executable(ToyC
    ./src/main.cpp
    ./src/FileIO/file.cpp
    ./src/Tokenizer/token.cpp
)
