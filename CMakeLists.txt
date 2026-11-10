cmake_minimum_required(VERSION 3.10)
project(particulate-simulator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(particulate-simulator main.cpp external/src/gl.c FIGURES/square.cpp FIGURES/circle.cpp FIGURES/sphere.cpp)

find_package(OpenGL REQUIRED COMPONENTS)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

target_include_directories(particulate-simulator PRIVATE external/include)
target_link_libraries(particulate-simulator PRIVATE OpenGL::GL glfw glm::glm)
