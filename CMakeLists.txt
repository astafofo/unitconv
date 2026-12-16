cmake_minimum_required(VERSION 3.16)
project(unitconv LANGUAGES CXX)

add_executable(unitconv main.cpp)
target_compile_features(unitconv PRIVATE cxx_std_17)
