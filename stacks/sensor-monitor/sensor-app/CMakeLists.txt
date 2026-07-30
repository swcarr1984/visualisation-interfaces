cmake_minimum_required(VERSION 3.14)
project(sensor_app)

set(CMAKE_CXX_STANDARD 17)

find_package(prometheus-cpp REQUIRED)

add_executable(sensor_app src/main.cpp)
target_link_libraries(sensor_app prometheus-cpp::pull)