cmake_minimum_required(VERSION 4.2)
project(GameEngine)

set(CMAKE_CXX_STANDARD 14)

add_executable(GameEngine
        phase0_DataStructureLibrary/include/vector.hpp
        phase0_DataStructureLibrary/tests/vector_tests.cpp)
