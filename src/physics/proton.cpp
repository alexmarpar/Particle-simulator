#include <glad/gl.h>
#include "../../include/rendering.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <GL/gl.h>
#include <vector>
#include <iostream>
#include <print>
#include <algorithm>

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

struct GluonPair {
    glm::vec3 pos1;
    glm::vec3 pos2;

    glm::vec3 destino1;
    glm::vec3 destino2;
};

    GLfloat coords[] = {0.0f, 0.0f, 0.0f};

bool eject_gluon_pair(GluonPair& g, float speed) {	
	glm::vec3 dir1 = g.destino1 - g.pos1;
	glm::vec3 dir2 = g.destino2 - g.pos2;


	float dist1 = glm::length(dir1);
	float dist2 = glm::length(dir2);

	if (dist1 > 0.01f) {
        float step = std::min(speed, dist1);
        g.pos1 += glm::normalize(dir1) * step;
    	    }

	if (dist2 > 0.01f) {
		float step = std::min(speed, dist2);
        g.pos2 += glm::normalize(dir2) * step;
	}

	bool active1 = glm::length(g.destino1 - g.pos1) > 0.01f;
	bool active2 = glm::length(g.destino2 - g.pos2) > 0.01f;
	
	if (!active1 && !active2) {
		return false;
	}

	if (active1) {
	glPushMatrix();
	glTranslatef(g.pos1.x, g.pos1.y, g.pos1.z);
	draw_sphere(0.2f, 30, 20, 0.502f, 0.0f, 0.502f);
	glPopMatrix();
	}

	if (active2) {
	glPushMatrix();
	glTranslatef(g.pos2.x, g.pos2.y, g.pos2.z);
	draw_sphere(0.2f, 30, 20, 0.0f, 0.0f, 1.0f);
	glPopMatrix();
	}

	return true;
}
      
std::vector<Quark> Quarks = {
    { 0.0f, 0.0f, 0.0f, 0.4f, 30, 20, 0.0f, 0.0f, 1.0f}, // blue
    { 1.0f, 1.5f, 0.0f, 0.4f, 20, 20, 1.0f, 0.0f, 0.0f}, // red
    { -1.0f, 2.5f, 0.0f, 0.4f, 20, 20, 0.0f, 1.0f, 0.0f} // green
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

glm::vec3 offset1(0.3f, 0.2f, 0.0f);
glm::vec3 offset2(-0.3f, -0.2f, 0.0f);

GluonPair createGluonPair(int quarkIndex) {

    int nextQuark = (quarkIndex + 1) % Quarks.size();

    glm::vec3 origin(
        Quarks[quarkIndex].x,
        Quarks[quarkIndex].y,
        Quarks[quarkIndex].z
    );

    glm::vec3 destination(
        Quarks[nextQuark].x,
        Quarks[nextQuark].y,
        Quarks[nextQuark].z
    );

    return {
        origin + offset1,
        origin + offset2,

        destination + offset1,
        destination + offset2
    };
}
float speed = 0.1f; 

std::vector<GluonPair> gluonPairs;

void initialize_gluons() {
    gluonPairs.clear();

    gluonPairs.push_back(createGluonPair(0));
}

int targetQuark = 1;

void change_gluon_destination(GluonPair& gp) {
    
    glm::vec3 oldDestination1 = gp.destino1;
    glm::vec3 oldDestination2 = gp.destino2;

    targetQuark = (targetQuark + 1) % Quarks.size();

    glm::vec3 destination(
        Quarks[targetQuark].x,
        Quarks[targetQuark].y,
        Quarks[targetQuark].z
    );

    gp.pos1 = oldDestination1;
    gp.pos2 = oldDestination2;

    gp.destino1 = destination + offset1;
    gp.destino2 = destination + offset2;
}

void draw_proton() {
	static int t = 0;
    static bool initialized = false;

    if (!initialized) {
        initialize_gluons();
        initialized = true;
    }
    
    // Change colors (flavours)
	for (size_t x = 0; x < Quarks.size(); ++x) {
		const auto& c = palette[(t / 30 + x) % 3];
		Quarks[x].change_color(c[0], c[1], c[2]);
		Quarks[x].draw();
	}
    for (auto& gp : gluonPairs) {

    bool active = eject_gluon_pair(gp, speed);
    if (!active) {
        change_gluon_destination(gp);
    }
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
