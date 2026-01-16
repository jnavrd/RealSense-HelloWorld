cmake_minimum_required(VERSION 3.26)
project(proyecto0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV CONFIG REQUIRED)

add_library(realsense2::realsense2 SHARED IMPORTED)

set_target_properties(realsense2::realsense2 PROPERTIES
        IMPORTED_LOCATION "D:/instalaciones/Intel RealSense SDK 2.0/bin/realsense2.dll"
        IMPORTED_IMPLIB  "D:/instalaciones/Intel RealSense SDK 2.0/lib/x64/realsense2.lib"
        INTERFACE_INCLUDE_DIRECTORIES "D:/instalaciones/Intel RealSense SDK 2.0/include"
)

add_executable(proyecto0
        src/main.cpp
        include/config.h
        include/realsense_pipeline.h
        src/realsense_pipeline.cpp
        src/depth_processing.cpp
        include/depth_processing.h
)

target_link_libraries(proyecto0 PRIVATE
        realsense2::realsense2
)
target_include_directories(proyecto0
        PRIVATE
        ${OpenCV_INCLUDE_DIRS}
        ${CMAKE_SOURCE_DIR}/include
)
target_link_libraries(proyecto0 PRIVATE ${OpenCV_LIBS})