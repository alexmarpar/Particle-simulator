#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "FIGURES/figures.h"

int main() {
    if (!glfwInit()) {
        std::cerr << "Error al iniciar GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(
        800, 600, "Cube 3D", nullptr, nullptr
    );

    if (!window) {
        std::cerr << "Error making the screen\n";
        glfwTerminate();
        return -1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);
    if (!gladLoadGL(glfwGetProcAddress)) {
        std::cerr << "Error initializing glad";
        return -1;
    }

    glEnable(GL_DEPTH_TEST);

    // 1. Matrix with projection
    glMatrixMode(GL_PROJECTION);
    glm::mat4 projection = glm::perspective(glm::radians(45.0f), 800.0f / 600.0f, 0.1f, 100.0f);
    glLoadMatrixf(glm::value_ptr(projection));

    float rotationx = 0.0f;
    float rotationy = 0.0f;
   
   printf("Starting rendering...");
    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        // Update rotation
        rotationx += 1.0f;
        rotationy += 3.0f;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        // 2. Matrix Model-View with GLM
        glMatrixMode(GL_MODELVIEW);
        glm::mat4 modelView = glm::mat4(1.0f);

        // zoom out the camera of the cube
        modelView = glm::translate(modelView, glm::vec3(0.0f, 0.0f, -5.0f));

        // Rotate over x and y 
        modelView = glm::rotate(modelView, glm::radians(rotationx), glm::vec3(1.0f, 0.0f, 0.0f));
        modelView = glm::rotate(modelView, glm::radians(rotationy), glm::vec3(0.0f, 1.0f, 0.0f));

        // Send calculated matrix to OpenGL
        glLoadMatrixf(glm::value_ptr(modelView));
        
        glBegin(GL_QUADS);
        //draw_square();
	glEnd();
        draw_circle(3,100);
	//glEnd();
	draw_sphere(2,100,100);
	glEnd();
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

