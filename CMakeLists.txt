# CMake version
cmake_minimum_required(VERSION 3.5)

# Project name
project(paoo)

# Define the search path for header files
include_directories(inc)

# Specify the required C++ standard
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

if(CMAKE_COMPILER_IS_GNUCXX)
    set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} -Wall -Wextra")
endif()

# Threads (Lab 8)
find_package(Threads REQUIRED)

# Define the executable
add_executable(${PROJECT_NAME}
               inc/l1/tracker.hpp
               inc/l1/buffer.hpp
               inc/l1/bad_examples.hpp
               inc/l1/demos.hpp
               inc/l1/sync.hpp
               inc/l1/tasks.hpp
               src/main.cpp
               src/tracker.cpp
               src/buffer.cpp
               src/demos.cpp
               src/tasks.cpp
               src/demos_resources.cpp
               src/demos_oop.cpp
               src/demos_threads.cpp)

target_link_libraries(${PROJECT_NAME} Threads::Threads)