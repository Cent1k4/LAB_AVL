cmake_minimum_required(VERSION 3.14)
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

project(LAB)

include(cmake/function.cmake)

add_subdirectory(structure)
add_subdirectory(simple_algorithm)
add_subdirectory(algorithm_AVL)
add_subdirectory(generator)
add_subdirectory(main)


option(BTEST "build test?" ON)

if(BTEST)
    set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
    add_subdirectory("third_party/gtest" EXCLUDE_FROM_ALL)
    enable_testing()
    add_subdirectory(tests)
endif()


