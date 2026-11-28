cmake_minimum_required(VERSION 3.21)

project(ArchiveLibrary_Lab7 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

add_library(ArchiveLib STATIC
    src/Archive.cpp
)

target_compile_definitions(ArchiveLib PUBLIC ARCHIVE_STATIC)

target_include_directories(ArchiveLib PUBLIC
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

add_executable(ArchiveDemo demo/main.cpp)

target_link_libraries(ArchiveDemo PRIVATE ArchiveLib)

add_executable(AntipatternDemo antipattern/main.cpp)

find_package(GTest CONFIG REQUIRED)

enable_testing()

add_executable(ArchiveTests tests/IntervalTests.cpp)

target_link_libraries(ArchiveTests PRIVATE
    ArchiveLib
    GTest::gtest_main
)

include(GoogleTest)

gtest_discover_tests(ArchiveTests)