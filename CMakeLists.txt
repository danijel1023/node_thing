cmake_minimum_required(VERSION 4.2)
project(node_thing)

set(CMAKE_CXX_STANDARD 23)

file(GLOB_RECURSE SRC_FILES "src/*.cpp")
file(GLOB_RECURSE H_FILES "include/*.cpp")
add_executable(projName ${SRC_FILES} ${H_FILES})

target_include_directories(projName PRIVATE "include")
