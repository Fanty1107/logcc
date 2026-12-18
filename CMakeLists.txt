cmake_minimum_required(VERSION 3.10)
project(Logcc)

set(CMAKE_CXX_STANDARD 23)

# Change STATIC or SHARED
add_library(Logcc SHARED log.cpp)
target_include_directories(Logcc PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})
