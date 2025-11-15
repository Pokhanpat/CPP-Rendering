cmake_minimum_required(VERSION 3.10.0)
project(TestProj VERSION 0.1.0 LANGUAGES C CXX)

file(GLOB SOURCES *.cpp *.h)
find_package(SDL3 REQUIRED)

add_executable(TestProj ${SOURCES})

target_sources(TestProj
PRIVATE
    main.cpp
)

link_directories(${CMAKE_CURRENT_SOURCE_DIR})
target_link_libraries(TestProj SDL3::SDL3)