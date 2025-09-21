cmake_minimum_required(VERSION 3.10)
project(Cardgame)

set(CMAKE_CXX_STANDARD 20)

find_package(SFML 2.5 COMPONENTS graphics window system REQUIRED)

add_executable(Cardgame main.cpp)
target_link_libraries(Cardgame sfml-graphics sfml-window sfml-system)