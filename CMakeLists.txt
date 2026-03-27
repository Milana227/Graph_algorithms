cmake_minimum_required(VERSION 4.1)
project(Graph_algorithms)

set(CMAKE_CXX_STANDARD 20)

add_executable(Graph_algorithms main.cpp
        GraphWeighted.cpp
        GraphWeighted.h
        GraphUnweighted.cpp
        GraphUnweighted.h
)
