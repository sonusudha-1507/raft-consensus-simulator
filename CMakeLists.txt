cmake_minimum_required(VERSION 3.10)

project(RaftSimulation)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

include_directories(include)

add_executable(
    RaftSimulation

    src/main.cpp
    src/RaftNode.cpp
    src/NetworkSimulator.cpp
)