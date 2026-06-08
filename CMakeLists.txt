cmake_minimum_required(VERSION 3.12)
project(ApsPendulo CXX)

set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)

add_executable(pendulum main.cpp)

target_link_libraries(pendulum PRIVATE ${OpenCV_LIBS})