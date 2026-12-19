cmake_minimum_required(VERSION 3.20)
project(Walang VERSION 0.2.0 LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(walang
 src/main.cpp
 src/lexer/token.cpp
 src/lexer/lexer.cpp
 src/parser/parser.cpp
)
target_include_directories(walang PRIVATE include)
if(MSVC)
 target_compile_options(walang PRIVATE /W4 /permissive-)
else()
 target_compile_options(walang PRIVATE -Wall -Wextra -Wpedantic)
endif()

add_executable(walang_parser_tests tests/parser_tests.cpp src/lexer/token.cpp src/lexer/lexer.cpp src/parser/parser.cpp)
target_include_directories(walang_parser_tests PRIVATE include)
enable_testing()
add_test(NAME parser_tests COMMAND walang_parser_tests)
add_test(NAME parse_player_example COMMAND walang ${CMAKE_CURRENT_SOURCE_DIR}/examples/player.wal)
