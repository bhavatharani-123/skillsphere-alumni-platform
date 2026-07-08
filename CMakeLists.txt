cmake_minimum_required(VERSION 3.14)
project(SkillSphereRoot VERSION 1.0.0 LANGUAGES CXX C)

# Ensure executable outputs directly into the top-level build/ directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}")

add_subdirectory(backend)
