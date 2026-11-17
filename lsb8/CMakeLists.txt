cmake_minimum_required(VERSION 3.16)
project(MediaLibrary LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_executable(media_library
    main.cpp
)

target_compile_features(media_library PRIVATE cxx_std_17)