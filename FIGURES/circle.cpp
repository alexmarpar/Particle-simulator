
#include <glad/gl.h>
#include "figures.h"
#include <numbers>
#include <cmath>

static double PI = std::numbers::pi;

void draw_circle(double r, int segments) { 
    glBegin(GL_TRIANGLE_FAN);
    glVertex2f(0.0f, 0.0f); // Center
    for (int i = 0; i<=segments; i++) {
            float theta = 2.0f * PI * float(i) / double(segments);
                double x = cosf(theta) * r;
                double y = sin(theta) * r;
                glVertex2f(x, y);
    }
    glEnd();
}
