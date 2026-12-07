cmake_minimum_required(VERSION 4.1.0)
project(estymacja VERSION 1.0.0)

add_executable(estymacja
estymacja_main.cpp geometry.cpp)

set_property(TARGET estymacja PROPERTY CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
target_include_directories(estymacja PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/eigen-3.4.0")