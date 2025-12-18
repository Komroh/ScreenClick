cmake_minimum_required(VERSION 3.0)
project(ScreenClick)

find_package(OpenCV REQUIRED)

include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(ScreenClick main.cpp)

target_link_libraries(ScreenClick ${OpenCV_LIBS})