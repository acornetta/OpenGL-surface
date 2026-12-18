#include <GL/glut.h>
#include <iostream>
#include <cstdlib>
#include "Mesh.h"

Mesh mesh;


float rotX = -60.0f, rotY = 0.0f, rotZ = -35.0f;
float zoom = 1.0f;


int lastX = 0, lastY = 0;

void RenderScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    glTranslatef(0.0f, 0.0f, -5.0f);   // отодвигаем от камеры
    glScalef(zoom, zoom, zoom);        // приближение/удаление
    glRotatef(rotX, 1.0f, 0.0f, 0.0f); // вращения вокруг центра фигуры
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);
    glRotatef(rotZ, 0.0f, 0.0f, 1.0f);


    mesh.Draw();


    glutSwapBuffers();
}

void Reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w / h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void Keyboard(unsigned char key, int, int) {
    switch (key) {
        case 27: exit(0);                          // Esc
        case '+': case '=': zoom *= 1.1f; break;   // '=' - та же клавиша без Shift
        case '-': case '_': zoom /= 1.1f; break;
    }
    glutPostRedisplay();
}

void SpecialKeys(int key, int, int) {
    switch (key) {
        case GLUT_KEY_UP:    rotX += 5.0f; break;
        case GLUT_KEY_DOWN:  rotX -= 5.0f; break;
        case GLUT_KEY_LEFT:  rotZ -= 5.0f; break;
        case GLUT_KEY_RIGHT: rotZ += 5.0f; break;
        case GLUT_KEY_HOME:  rotY += 5.0f; break;
        case GLUT_KEY_END:   rotY -= 5.0f; break;
        case GLUT_KEY_F5:    mesh.ToggleWireframe(); break;
    }
    glutPostRedisplay();
}

void Mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        lastX = x;
        lastY = y;
    }
}

void Motion(int x, int y) {
    rotZ += (x - lastX) * 0.5f;
    rotX += (y - lastY) * 0.5f;
    lastX = x;
    lastY = y;
    glutPostRedisplay();
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: lab06 <file.txt>" << std::endl;
        return 1;
    }
    if (!mesh.LoadFromFile(argv[1])) return 1; // get the pass

    std::cout << "Z min = " << mesh.GetZMin() << std::endl;
    std::cout << "Z max = " << mesh.GetZMax() << std::endl;

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DEPTH | GLUT_DOUBLE | GLUT_RGBA);
    glutInitWindowPosition(100, 100);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Lab 6");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.83f, 0.83f, 0.83f, 1.0f);   // светло-серый фон

    glutDisplayFunc(RenderScene);
    glutReshapeFunc(Reshape);
    glutKeyboardFunc(Keyboard);
    glutSpecialFunc(SpecialKeys);
    glutMouseFunc(Mouse);
    glutMotionFunc(Motion);

    glutMainLoop();
    return 0;
}