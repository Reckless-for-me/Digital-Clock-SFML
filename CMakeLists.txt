cmake_minimum_required(VERSION 3.28)

project(DigitalClock LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(SFML 3 REQUIRED COMPONENTS Graphics Window System)

add_executable(DigitalClock main.cpp)

target_link_libraries(DigitalClock PRIVATE
    SFML::Graphics
    SFML::Window
    SFML::System
)
