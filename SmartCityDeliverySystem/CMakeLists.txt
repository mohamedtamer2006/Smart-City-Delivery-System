cmake_minimum_required(VERSION 3.10)
project(SmartCityDeliverySystem LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(SmartCityDeliverySystem
    main.cpp
    shortest_path.hpp
    shortest_path.cpp
    mst.hpp
    mst.cpp
    task_scheduling.hpp
    task_scheduling.cpp
    knapsack.hpp
    knapsack.cpp
)
