cmake_minimum_required(VERSION 3.10)
project(particulate-simulator)

set(CMAKE_CXX_STANDARD 17)

add_executable(particulate-simulator main.cpp FIGURES/square.cpp)

find_package(OpenGL REQUIRED COMPONENTS)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

target_link_libraries(particulate-simulator PRIVATE OpenGL::GL glfw glm::glm)

