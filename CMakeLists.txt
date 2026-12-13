cmake_minimum_required(VERSION 3.12)
project(FreightCarrier LANGUAGES CXX)
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
add_executable(lab1 main.cpp keeper.cpp myexception.cpp input.cpp
    transport/transport.cpp transport/airplane.cpp transport/train.cpp transport/truck.cpp)
