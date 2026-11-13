#include <glad/gl.h>
#include "figures.h"
#include <numbers>
#include <cmath>
#include <cstdio>

static double PI = std::numbers::pi;

void draw_sphere(double r, int slices, int stacks) {
	for (int i=0; i<=5; i++) {
		float theta_up = 2 * PI * int(i) * slices;
		float x = cos(theta_up) * r;
		float y = sin(theta_up) * r;
		glVertex2f(x, y);
	}
}
