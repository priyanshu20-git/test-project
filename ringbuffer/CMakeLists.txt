# Project name
cmake_minimum_required(VERSION 3.10)
project( benchmark VERSION 1.0 LANGUAGES CXX)

# Force compiler to use C++ 17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add source for executable files

add_executable(benchmark main.cpp ringbuffer.hpp Safequeue.hpp)