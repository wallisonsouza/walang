cmake_minimum_required(VERSION 3.20)
project(Walang VERSION 0.1.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(walang src/main.cpp)
target_compile_features(walang PRIVATE cxx_std_23)

if(MSVC)
  target_compile_options(walang PRIVATE /W4 /permissive-)
else()
  target_compile_options(walang PRIVATE -Wall -Wextra -Wpedantic)
endif()

enable_testing()
add_test(NAME player_syntax COMMAND walang ${CMAKE_CURRENT_SOURCE_DIR}/examples/player.wal)
