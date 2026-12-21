#include <glad/gl.h>
#include "figures.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/gl.h>
#include <vector>
#include <iostream>
#include <print>

using Matrix = std::vector<std::vector<double>>;

struct Quark {

    GLfloat x, y, z;

    GLfloat radius;
    int slices, stacks;
    GLfloat r, g, b;

    void change_color(GLfloat r1, GLfloat g1, GLfloat b1) {
	r = r1;
	g = g1;
	b = b1;
    };
    void draw() const {
	glPushMatrix();
    	glTranslatef(x, y, z);
    	glColor3f(r, g, b);
    	draw_sphere(radius, slices, stacks, r, g, b);
    	glPopMatrix();
    }
};
    GLfloat coords[] = {0.0f, 0.0f, 0.0f};
    
    // Kronecker product (tensor Product).
    Matrix tensorProduct(const Matrix& A, const Matrix& B) { 

    int rowsA = A.size();
    int colsA = A[0].size();

    int rowsB = B.size();
    int colsB = B[0].size();

    Matrix result(
        rowsA * rowsB,
        std::vector<double>(colsA * colsB, 0)
    );

    for (int i = 0; i < rowsA; i++) {
        for (int j = 0; j < colsA; j++) {

            for (int k = 0; k < rowsB; k++) {
                for (int l = 0; l < colsB; l++) {

                    result[i * rowsB + k][j * colsB + l] =
                        A[i][j] * B[k][l];

                }
            }
        }
    }

    return result;
}
      
std::vector<Quark> Quarks = {
    { 0.0f, 0.0f, 0.0f, 0.4f, 30, 20, 0.0f, 0.0f, 1.0f}, // blue
    { 1.0f, 1.5f, 0.0f, 0.4f, 20, 20, 1.0f, 0.0f, 0.0f}, // red
    { 1.8f, 1.5f, 1.0f, 0.4f, 20, 20, 0.0f, 1.0f, 0.0f} // green
    };

constexpr GLfloat palette[3][3] = {
    {1.0f, 0.0f, 0.0f},
    {0.0f, 1.0f, 0.0f},
    {0.0f, 0.0f, 1.0f}
};

    void update() {
        Quarks[0].x = 0.01f;
        Quarks[0].y = 0.005f;
    };

void draw_proton() {
	static int t = 0;

   /*
    auto result = tensorProduct(y1, yn);
    static int t = 0;

    std::cout << "Kronecker Product:\n";
    for (const auto& row : result) {
         for (double valor : row) {
         std::cout << valor << '\t'; 
        }
         std::cout << '\n';
    }
    */

    // Change colors (flavours)
	for (size_t x = 0; x < Quarks.size(); ++x) {
		const auto& c = palette[(t / 30 + x) % 3];
		Quarks[x].change_color(c[0], c[1], c[2]);
		Quarks[x].draw();
		/*
		std::cout << "Quark " << x << ": "
			  << Quarks[x].r << ", "
			  << Quarks[x].g << ", "
			  << Quarks[x].b << '\n';
		*/
	}

	std::array<float, 9> vertices = {
		 Quarks[0].x, Quarks[0].y, Quarks[0].z,
		 Quarks[1].x, Quarks[1].y, Quarks[1].z,
		 Quarks[2].x, Quarks[2].y, Quarks[2].z
	};


	 t = (t + 1) % (3 * 30);

	glEnableClientState(GL_VERTEX_ARRAY);
	glLineWidth(2.0f);


	glVertexPointer(3, GL_FLOAT, 0, vertices.data());

	glColor3f(1.0f, 0.0f, 0.0f); // Red
	glDrawArrays(GL_LINE_LOOP, 0, 3);

	glDisableClientState(GL_VERTEX_ARRAY);


    for (const auto& e: Quarks) {
        glPushMatrix();

        glTranslatef(e.x, e.y, e.z);

        draw_sphere(e.radius, e.slices, e.stacks, e.r, e.g, e.b);
        glPopMatrix();
    }

   //draw_sphere(0.4f,30,20, 0.0f, 0.0f, 1.0f);
}
