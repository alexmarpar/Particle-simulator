#ifndef FIGURES
#define FUNCIONES
#include <GL/gl.h>
#include <GL/glu.h>
#include "square.h"
void draw_square() {

	// Dibujar las seis caras del cubo.

        // Cara frontal: rojo
        glColor3f(1, 0, 0);
        glVertex3f(-1, -1,  1);
        glVertex3f( 1, -1,  1);
        glVertex3f( 1,  1,  1);
        glVertex3f(-1,  1,  1);

        // Cara trasera: verde
        glColor3f(0, 1, 0);
        glVertex3f(-1, -1, -1);
        glVertex3f(-1,  1, -1);
        glVertex3f( 1,  1, -1);
        glVertex3f( 1, -1, -1);

        // Cara izquierda: azul
        glColor3f(0, 0, 1);
        glVertex3f(-1, -1, -1);
        glVertex3f(-1, -1,  1);
        glVertex3f(-1,  1,  1);
        glVertex3f(-1,  1, -1);

        // Cara derecha: amarillo
        glColor3f(1, 1, 0);
        glVertex3f(1, -1, -1);
        glVertex3f(1,  1, -1);
        glVertex3f(1,  1,  1);
        glVertex3f(1, -1,  1);

        // Cara superior: cian
        glColor3f(0, 1, 1);
        glVertex3f(-1, 1, -1);
        glVertex3f(-1, 1,  1);
        glVertex3f( 1, 1,  1);
        glVertex3f( 1, 1, -1);

        // Cara inferior: magenta
        glColor3f(1, 0, 1);
        glVertex3f(-1, -1, -1);
        glVertex3f( 1, -1, -1);
        glVertex3f( 1, -1,  1);
        glVertex3f(-1, -1,  1);

}

#endif
