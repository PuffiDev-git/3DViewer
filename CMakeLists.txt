cmake_minimum_required(VERSION 4.3)
project(3DViewer)
find_package(SDL3 REQUIRED CONFIG REQUIRED COMPONENTS SDL3)
add_executable(Viewer)
target_sources(Viewer
PRIVATE
main.cpp)
target_link_libraries(Viewer PRIVATE SDL3::SDL3)