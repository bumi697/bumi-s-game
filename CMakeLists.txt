cmake_minimum_required(VERSION 3.10)
project(SnakeGame)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 关键：让 gcc 从项目根目录开始找头文件
include_directories(${CMAKE_SOURCE_DIR})

# 包含所有源文件
file(GLOB_RECURSE SOURCES
    "core/*.cpp"
    "systems/*.cpp"
    "gameplay/*.cpp"
    "persistence/*.cpp"
    "main.cpp"
)

add_executable(SnakeGame ${SOURCES})