#include <glad/gl.h>
#include "figures.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/gl.h>
#include <vector>
#include <iostream>

using Matrix = std::vector<std::vector<double>>;

struct Quark {

    GLfloat x, y, z;

    GLfloat radius;
    int slices, stacks;
    GLfloat r, g, b;
    int color;

};
    // colors
    Matrix e1 = { {1}, {0}, {0} };
    Matrix e2 = { {0}, {1}, {0} };
    Matrix e3 = { {0}, {0}, {1} };
  
    GLfloat coords[] = {0.0f, 0.0f, 0.0f};
   

    // Kronecker product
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
    { 0.7f, 1.5f, 0.0f, 0.4f, 20, 20, 1.0f, 0.0f, 0.0f}, // red
    { 1.0f, 1.5f, 1.0f, 0.4f, 20, 20, 0.0f, 1.0f, 0.0f} // green
    };

    void update() {
        Quarks[0].x = 0.01f;
        Quarks[0].y = 0.005f;
    };

void draw_proton() {

    auto result = tensorProduct(e1, e2);

    std::cout << "Kronecker Product:\n";
    for (const auto& row : result) {
         for (double valor : row) {
         std::cout << valor << '\t'; 
        }
         std::cout << '\n';
    }
    for (const auto& e: Quarks) {
        glPushMatrix();

        glTranslatef(e.x, e.y, e.z);

        draw_sphere(e.radius, e.slices, e.stacks, e.r, e.g, e.b);
        glPopMatrix();
    }

   //draw_sphere(0.4f,30,20, 0.0f, 0.0f, 1.0f);
}
