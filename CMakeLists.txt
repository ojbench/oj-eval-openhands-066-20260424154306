

cmake_minimum_required(VERSION 3.10)
project(any_ptr)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Add executable for example1
add_executable(example1 example1.cpp src.hpp)

# Add executable for example2
add_executable(example2 example2.cpp src.hpp)

# Add executable for custom test
add_executable(test_custom test_custom.cpp src.hpp)

# Main executable (this will be the one used by OJ)
add_executable(code example1.cpp src.hpp)

