cmake_minimum_required(VERSION 3.13)
project(MindstormsEV3 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(robot_test src/main.cpp)

# GCC 8 benötigt eine separate Bibliothek für std::filesystem
target_link_libraries(robot_test PRIVATE stdc++fs)