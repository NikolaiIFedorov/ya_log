cmake_minimum_required(VERSION 3.23)

project(Log VERSION 1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
find_program(CLANG_TIDY_EXE clang-tidy HINTS /opt/homebrew/opt/llvm/bin REQUIRED)
set(CMAKE_CXX_CLANG_TIDY "${CLANG_TIDY_EXE};-checks=-*,bugprone-use-after-move;-warnings-as-errors=*")
add_executable(log main.cpp) 