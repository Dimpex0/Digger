cmake_minimum_required(VERSION 4.4)
project(Digger)

set(CMAKE_CXX_STANDARD 20)

add_executable(Digger main.cpp
        Game.cpp
        Game.h)

find_package(SDL2 REQUIRED)
target_link_libraries(Digger PRIVATE SDL2::SDL2)
