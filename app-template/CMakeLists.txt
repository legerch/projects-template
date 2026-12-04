# CMakeLists file based on project template repository: https://github.com/legerch/projects-template
## Template file version: 2026-12-04

cmake_minimum_required(VERSION 3.28)

# Set project configuration (shared by application and all its dependencies)
set(PROJECT_VERSION_MIN_MACOS "12.0")   # Minimum supported MacOS version, format "major.minor"
set(CMAKE_OSX_DEPLOYMENT_TARGET "${PROJECT_VERSION_MIN_MACOS}" CACHE STRING "Minimum MacOS version to target")

## Generic properties
project(AppNameRoot LANGUAGES CXX)

## C++ standard: same for application and its dependencies
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Group all binaries into same folders of build directory
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/bin")     # Executables and DLLs (Windows)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")     # Shared libraries (Linux/MacOS)
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY "${CMAKE_BINARY_DIR}/lib")     # Static libraries (all OSes) and import libraries (Windows)

# Manage dependencies
## Set dependencies options
### Example: set(LIBRARYNAME_BUILD_TESTS OFF)

## Add subdirectories
### Example: add_subdirectory(deps/mylibraryid)
add_subdirectory(appname)
