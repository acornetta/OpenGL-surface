//functions of MESH
#include "Mesh.h"
#include <GL/glut.h>
#include <fstream>
#include <iostream>
#include <cmath>
#include <algorithm>

bool Mesh::LoadFromFile(const char* fileName) {
    std::ifstream in(fileName);
    if (!in.is_open()) {
        std::cerr << "Cannot open file: " << fileName << std::endl;
        return false;
    }

    z.clear();
    float v;
    while (in >> v) z.push_back(v);

    n = static_cast<int>(std::lround(std::sqrt(static_cast<double>(z.size()))));
    if (n < 2 || static_cast<size_t>(n) * n != z.size()) {
        std::cerr << "Bad file: " << z.size()
                  << " numbers, expected a square matrix" << std::endl;
        return false;
    }

    zMin = *std::min_element(z.begin(), z.end());
    zMax = *std::max_element(z.begin(), z.end());
    return true;
}

// Один узел сетки: цвет по высоте (синий -> белый) и координаты.
// Фигура приводится к виду: x, y в [-1; 1], z в [-0.5; 0.5],
// поэтому она всегда по центру начала координат.
void Mesh::Vertex(int row, int col) const {
    float v = z[row * n + col];
    float range = zMax - zMin;
    float t = (range > 0.0f) ? (v - zMin) / range : 0.0f;   // 0..1

    glColor3f(t, t, 0.5f + 0.5f * t);   // t=0: синий (0,0,1), t=1: белый (1,1,1)

    float x = 2.0f * col / (n - 1) - 1.0f;
    float y = 1.0f - 2.0f * row / (n - 1);
    float h = t - 0.5f;
    glVertex3f(x, y, h);
}

void Mesh::Draw() {
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);

    if (!wireframe) {
        //FULL FILL
        for (int i = 0; i < n - 1; ++i) {
            glBegin(GL_TRIANGLE_STRIP);
            for (int j = 0; j < n; ++j) {
                Vertex(i, j);
                Vertex(i + 1, j);
            }
            glEnd();
        }
    } else {
        // NET
        for (int i = 0; i < n; ++i) {
            glBegin(GL_LINE_STRIP);
            for (int j = 0; j < n; ++j)
                Vertex(i, j);
            glEnd();
        }

        for (int j = 0; j < n; ++j) {
            glBegin(GL_LINE_STRIP);
            for (int i = 0; i < n; ++i)
                Vertex(i, j);
            glEnd();
        }
    }
}