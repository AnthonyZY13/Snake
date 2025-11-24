 cmake_minimum_required(VERSION 3.26)

 project(snake LANGUAGES CXX)

 set(CMAKE_CXX_STANDARD 20)
 set(CMAKE_CXX_STANDARD_REQUIRED ON)

 file(GLOB SOURCES src/*.cpp)
 add_executable(snake ${SOURCES})

 target_include_directories(snake PUBLIC include)

 find_package(raylib REQUIRED)

 target_link_libraries(snake raylib GL glfw)



