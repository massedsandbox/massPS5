cmake_minimum_required(VERSION 3.22.1)
project(massPS5 LANGUAGES CXX)
add_library(massps5 SHARED shell.cpp)
target_compile_features(massps5 PRIVATE cxx_std_17)
