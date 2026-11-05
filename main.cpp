
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <GL/glu.h>
#include <iostream>
#include "./FIGURES/square.h" 

void auxiliar() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    draw_square(); // Tu función para dibujar el cuadrado

    glfwSwapBuffers(); // ◄ CRUCIAL: Intercambia el búfer oculto con el visible
}


int main() {
    if (!glfwInit()) {
        std::cerr << "Error al iniciar GLFW\n";
        return -1;
    }

    // OpenGL clásico para utilizar glBegin, glRotatef, etc.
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
    
	void auxiliar() {
    	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    	draw_square(); // Tu función para dibujar el cuadrado

    	glfwSwapBuffers(); // ◄ CRUCIAL: Intercambia el búfer oculto con el visible
	}

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    glEnable(GL_DEPTH_TEST);

    // Configurar la perspectiva de la cámara.
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, 800.0 / 600.0, 0.1, 100.0);

    float rotationx = 0.0f;
    float rotationy = 0.0f;
    
    while (!glfwWindowShouldClose(window)) {
        if (glfwGetKey(window, GLFW_KEY_ESCAPE) == GLFW_PRESS)
            glfwSetWindowShouldClose(window, true);

        // Actualizar la rotación.
	rotationx += 1.0f;
	rotationy += 3.0f;

        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();

        // Alejar la cámara del cubo.
        glTranslatef(0.0f, 0.0f, -5.0f);

        // Rotar el objeto en ambos ejes.
	glRotatef(rotationx, 0.0f, 0.0f, 1.0f);
	// ROtar eje y también.
	glRotatef(rotationy, 0.0f, 0.0f, 1.0f);
        
	// Dibujar las seis caras del cubo.
	glBegin(GL_QUADS);
	auxiliar();
	glutDisplayFunc(auxiliar)
	glEnd;
        glfwPollEvents();
    }

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}
