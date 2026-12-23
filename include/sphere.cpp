#include <glad/gl.h>
#include "rendering.h"
#include <numbers>
#include <cmath>

static double PI = std::numbers::pi;

void draw_sphere(float radius, int slices, int stacks, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_TRIANGLES);
	for (int i=0; i< stacks; i++) {
        for (int j = 0; j<slices; j++) {
	    	float theta1 = i * (PI / stacks);
            float theta2 = (i + 1) * (PI / stacks);
            float phi1 = j * (2 * PI / slices);
            float phi2 = (j + 1) * (2 * PI / slices);

            // Vertices and normals for the four vertices of a quad
            // Define vertices in spherical coordinates and then convert to Cartesian
            float x1 = radius * sin(theta1) * cos(phi1);
            float y1 = radius * sin(theta1) * sin(phi1);
            float z1 = radius * cos(theta1);

            float x2 = radius * sin(theta1) * cos(phi2);
            float y2 = radius * sin(theta1) * sin(phi2);
            float z2 = radius * cos(theta1);

            float x3 = radius * sin(theta2) * cos(phi2);
            float y3 = radius * sin(theta2) * sin(phi2);
            float z3 = radius * cos(theta2);

            float x4 = radius * sin(theta2) * cos(phi1);
            float y4 = radius * sin(theta2) * sin(phi1);
            float z4 = radius * cos(theta2);

            glVertex3f(x1, y1, z1);
            glVertex3f(x2, y2, z2);
            glVertex3f(x3, y3, z3);

            glVertex3f(x3, y3, z3);
            glVertex3f(x4, y4, z4);
            glVertex3f(x1, y1, z1); 
            }
	}
    glEnd();
}
