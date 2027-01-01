cmake_minimum_required(VERSION 4.4)
project(open_zip)

set(CMAKE_CXX_STANDARD 20)

add_executable(open_zip src/main.cpp
        src/io/file_utils.cpp
        src/io/file_utils.hpp
        src/compression/lzss.cpp
        src/compression/lzss.hpp
        src/data/byte_helpers.hpp
        src/io/archive_utils.cpp
        src/io/archive_utils.hpp
        src/compression/rle.cpp
        src/compression/rle.hpp)

target_include_directories(open_zip PRIVATE src)