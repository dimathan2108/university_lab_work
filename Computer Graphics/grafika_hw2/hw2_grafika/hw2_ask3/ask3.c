#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define WINDOW_SIZE 500


typedef struct {
    float xofymin, slopeInverse;
    float color[3];
    float colorSlope[3];
    int ymax;
} EdgeBucket;

typedef struct {
    EdgeBucket buckets[WINDOW_SIZE];
    int count;
} EdgeTableTuple;

EdgeTableTuple edgeTable[WINDOW_SIZE], activeEdgeTable;


typedef struct {
    int x, y;
} Point;

Point vertices[100];
float vertexColors[100][3];
int vertexCount = 0;
bool polygonComplete = false;
float currentColor[3] = {1.0f, 0.0f, 0.0f};

void initEdgeTable() {
    for (int i = 0; i < WINDOW_SIZE; i++) {
        edgeTable[i].count = 0;
    }
    activeEdgeTable.count = 0;
}

void storeEdgeInTable(Point p1, Point p2, float color1[3], float color2[3]) {
    if (p1.y == p2.y) return;

    if (p1.y > p2.y) {
        Point temp = p1;
        p1 = p2;
        p2 = temp;

        float tempColor[3] = {color1[0], color1[1], color1[2]};
        color1[0] = color2[0];
        color1[1] = color2[1];
        color1[2] = color2[2];
        color2[0] = tempColor[0];
        color2[1] = tempColor[1];
        color2[2] = tempColor[2];
    }

    float slopeInverse = (float)(p2.x - p1.x) / (p2.y - p1.y);
    float colorSlope[3];
    for (int i = 0; i < 3; i++) {
        colorSlope[i] = (color2[i] - color1[i]) / (p2.y - p1.y);
    }

    EdgeBucket bucket = {p1.x, slopeInverse, {color1[0], color1[1], color1[2]}, {colorSlope[0], colorSlope[1], colorSlope[2]}, p2.y};
    EdgeTableTuple *et = &edgeTable[p1.y];
    et->buckets[et->count++] = bucket;

    
    for (int i = 1; i < et->count; i++) {
        EdgeBucket temp = et->buckets[i];
        int j = i - 1;
        while (j >= 0 && et->buckets[j].xofymin > temp.xofymin) {
            et->buckets[j + 1] = et->buckets[j];
            j--;
        }
        et->buckets[j + 1] = temp;
    }
}

void buildEdgeTable() {
    initEdgeTable();
    for (int i = 0; i < vertexCount; i++) {
        Point p1 = vertices[i];
        Point p2 = vertices[(i + 1) % vertexCount];
        float *color1 = vertexColors[i];
        float *color2 = vertexColors[(i + 1) % vertexCount];
        storeEdgeInTable(p1, p2, color1, color2);
    }
}

void removeCompletedEdges(int y) {
    int i = 0;
    while (i < activeEdgeTable.count) {
        if (activeEdgeTable.buckets[i].ymax <= y) {
            for (int j = i; j < activeEdgeTable.count - 1; j++) {
                activeEdgeTable.buckets[j] = activeEdgeTable.buckets[j + 1];
            }
            activeEdgeTable.count--;
        } else {
            i++;
        }
    }
}

void interpolateColor(float startColor[3], float colorSlope[3], float distance, float interpolatedColor[3]) {
    for (int i = 0; i < 3; i++) {
        interpolatedColor[i] = startColor[i] + distance * colorSlope[i];
    }
}

void fillScanLine(int y) {
    glBegin(GL_POINTS);

    for (int i = 0; i < activeEdgeTable.count - 1; i += 2) {
        
        float x1 = activeEdgeTable.buckets[i].xofymin;
        float x2 = activeEdgeTable.buckets[i + 1].xofymin;

        
        float color1[3], color2[3];
        for (int j = 0; j < 3; j++) {
            color1[j] = activeEdgeTable.buckets[i].color[j];
            color2[j] = activeEdgeTable.buckets[i + 1].color[j];
        }


        for (float x = x1; x <= x2; x += 1.0f) {
            float ratio = (x - x1) / (x2 - x1);
            float interpolatedColor[3] = {
                color1[0] * (1 - ratio) + color2[0] * ratio,
                color1[1] * (1 - ratio) + color2[1] * ratio,
                color1[2] * (1 - ratio) + color2[2] * ratio
            };

            glColor3f(interpolatedColor[0], interpolatedColor[1], interpolatedColor[2]);
            glVertex2f(x, y);
        }
    }

    glEnd();
}

void updateActiveEdgeTable() {
    for (int i = 0; i < activeEdgeTable.count; i++) {
        activeEdgeTable.buckets[i].xofymin += activeEdgeTable.buckets[i].slopeInverse;
        for (int j = 0; j < 3; j++) {
            activeEdgeTable.buckets[i].color[j] += activeEdgeTable.buckets[i].colorSlope[j];
        }
    }

    for (int i = 1; i < activeEdgeTable.count; i++) {
        EdgeBucket temp = activeEdgeTable.buckets[i];
        int j = i - 1;
        while (j >= 0 && activeEdgeTable.buckets[j].xofymin > temp.xofymin) {
            activeEdgeTable.buckets[j + 1] = activeEdgeTable.buckets[j];
            j--;
        }
        activeEdgeTable.buckets[j + 1] = temp;
    }
}

void processScanlineFill() {
    for (int y = 0; y < WINDOW_SIZE; y++) {
        
        EdgeTableTuple *et = &edgeTable[y];
        for (int i = 0; i < et->count; i++) {
            activeEdgeTable.buckets[activeEdgeTable.count++] = et->buckets[i];
        }

        removeCompletedEdges(y);
        
        fillScanLine(y);

        updateActiveEdgeTable();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    glPointSize(4.0);
    glBegin(GL_POINTS);
    for (int i = 0; i < vertexCount; i++) {
        glColor3f(vertexColors[i][0], vertexColors[i][1], vertexColors[i][2]);
        glVertex2i(vertices[i].x, vertices[i].y);
    }
    glEnd();

    if (polygonComplete) {
        buildEdgeTable();
        processScanlineFill();
    }

    glFlush();
}

void mouse(int button, int state, int x, int y) {
    if (state == GLUT_DOWN) {
        if (polygonComplete) return;
        y = WINDOW_SIZE - y;

        if (button == GLUT_LEFT_BUTTON) {
            vertices[vertexCount] = (Point){x, y};
            vertexColors[vertexCount][0] = currentColor[0];
            vertexColors[vertexCount][1] = currentColor[1];
            vertexColors[vertexCount][2] = currentColor[2];
            vertexCount++;
        } else if (button == GLUT_RIGHT_BUTTON) {
            polygonComplete = true;
        }

        glutPostRedisplay();
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'R': case 'r':
            currentColor[0] = 1.0; currentColor[1] = 0.0; currentColor[2] = 0.0;
            break;
        case 'G': case 'g':
            currentColor[0] = 0.0; currentColor[1] = 1.0; currentColor[2] = 0.0;
            break;
        case 'B': case 'b':
            currentColor[0] = 0.0; currentColor[1] = 0.0; currentColor[2] = 1.0;
            break;
        case 'C': case 'c':
            currentColor[0] = 0.0; currentColor[1] = 1.0; currentColor[2] = 1.0;
            break;
        case 'M': case 'm':
            currentColor[0] = 1.0; currentColor[1] = 0.0; currentColor[2] = 1.0;
            break;
        case 'Y': case 'y':
            currentColor[0] = 1.0; currentColor[1] = 1.0; currentColor[2] = 0.0;
            break;
        case 'Q': case 'q':
            exit(0);
            break;
        case 'K': case 'k':
            vertexCount = 0;
            polygonComplete = false;
            initEdgeTable();
            glClear(GL_COLOR_BUFFER_BIT);
            glutPostRedisplay();
            break;
    }
}

void init() {
    glClearColor(0.85, 0.85, 0.85, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WINDOW_SIZE, 0, WINDOW_SIZE);
}

int main(int argc, char **argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_SIZE, WINDOW_SIZE);
    glutInitWindowPosition(70, 70);
    glutCreateWindow("Omada 7 - Ergasia 2 - Askhsh 3");

    init();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}