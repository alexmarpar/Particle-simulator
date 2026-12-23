cmake_minimum_required(VERSION 3.10)
project(particle-simulator)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(particle-simulator src/main.cpp external/src/gl.c include/sphere.cpp src/physics/proton.cpp)

find_package(OpenGL REQUIRED COMPONENTS)
find_package(glfw3 REQUIRED)
find_package(glm REQUIRED)

target_include_directories(particle-simulator PRIVATE external/include)
target_link_libraries(particle-simulator PRIVATE OpenGL::GL glfw glm::glm)
