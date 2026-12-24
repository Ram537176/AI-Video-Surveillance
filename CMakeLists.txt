cmake_minimum_required(VERSION 3.16)
project(AI_Video_Surveillance_CPP)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(AI-Video-Surveillance main.cpp)
target_include_directories(AI-Video-Surveillance PRIVATE ${OpenCV_INCLUDE_DIRS})
target_link_libraries(AI-Video-Surveillance PRIVATE ${OpenCV_LIBS})
