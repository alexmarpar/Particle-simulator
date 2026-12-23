#include <iostream>
#include <glad/gl.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/type_ptr.hpp>
#include "../include/rendering.h"
#include "physics/figures.h"

int main() {
    if (!glfwInit()) {
        std::cerr << "Error al iniciar GLFW\n";
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 2);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 1);

    GLFWwindow* window = glfwCreateWindow(
        800, 600, "Particle simulator", nullptr, nullptr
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

     while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	int WIDTH, HEIGHT;

	glfwGetFramebufferSize(window, &WIDTH, &HEIGHT);

	if (HEIGHT == 0) continue;

	glViewport(0, 0, WIDTH, HEIGHT);

	// PROJECTION
	
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();

	glm::mat4 projection = glm::perspective(
	    glm::radians(45.0f),
	    (float)WIDTH / (float)HEIGHT,
	    0.1f,
	    100.0f
	);

	glLoadMatrixf(glm::value_ptr(projection));

	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	glm::vec3 cameraPos(4.0f, 3.0f, 6.0f);
	glm::vec3 cameraTarget(0.0f, 0.0f, 0.0f);
	glm::vec3 cameraUp(0.0f, 1.0f, 0.0f);

	glm::mat4 view = glm::lookAt(
	    cameraPos,
	    cameraTarget,
	    cameraUp
	);

	glLoadMatrixf(glm::value_ptr(view));

	// RENDER

	draw_proton();

	glfwSwapBuffers(window);
	glfwPollEvents();}

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}

