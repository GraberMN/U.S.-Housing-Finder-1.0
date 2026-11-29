cmake_minimum_required(VERSION 4.4)
project(U_S__Housing_Finder_1_0)

set(CMAKE_CXX_STANDARD 14)

include_directories(src)

add_executable(U_S__Housing_Finder_1_0
        src/main.cpp
        src/Listing.cpp
        src/Listing.h
        src/HashMap.cpp
        src/HashMap.h
        src/Set.cpp
        src/Set.h
)
