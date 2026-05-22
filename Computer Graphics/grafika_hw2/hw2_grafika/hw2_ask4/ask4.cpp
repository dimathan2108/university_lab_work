#include <GL/glut.h>
#include <vector>
#include <utility>
#include <algorithm>

using namespace std;

vector<pair<float, float>> polygonVertices;
vector<pair<float, float>> clippedPolygon;
pair<float, float> rectStart, rectEnd;
bool isDrawingPolygon = true;
bool isDefiningClipRect = false;
bool showClipRect = true;
bool isClipping = false;
bool isDraggingRect = false;
bool isNewClippingRect = false;
int windowWidth = 800, windowHeight = 600;

void drawPolygon(const vector<pair<float, float>>& vertices, float r, float g, float b);
void drawRectangle(float x1, float y1, float x2, float y2, float r, float g, float b, float alpha);
vector<pair<float, float>> sutherlandHodgmanClip(const vector<pair<float, float>>& poly, float xMin, float xMax, float yMin, float yMax);

void initOpenGL() {
    glClearColor(0.25f, 0.25f, 0.25f, 1.0f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-4.0, 4.0, -3.0, 3.0);
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);

    //draw the original polygon
    if (!polygonVertices.empty() && !isClipping) {
        drawPolygon(polygonVertices, 1.0f, 0.0f, 0.0f);
    }

    //draw the clipping window
    if (showClipRect) {
        drawRectangle(rectStart.first, rectStart.second, rectEnd.first, rectEnd.second, 1.0f, 1.0f, 1.0f, 0.2f);
    }

    //draw the clipped polygon
    if (isClipping) {
        drawPolygon(clippedPolygon, 0.0f, 1.0f, 0.0f);
    }

    glutSwapBuffers();
}

void mouse(int button, int state, int x, int y) {
    float worldX = -4.0f + 8.0f * x / windowWidth;
    float worldY = 3.0f - 6.0f * y / windowHeight;

    if (isDrawingPolygon && button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        polygonVertices.push_back({worldX, worldY});
    } else if (isDrawingPolygon && button == GLUT_RIGHT_BUTTON && state == GLUT_DOWN) {
        polygonVertices.push_back({worldX, worldY});
        glutPostRedisplay();
    } else if (isDefiningClipRect && button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            rectStart = {worldX, worldY};
            rectEnd = rectStart;
            isDraggingRect = true;

            showClipRect = true;

            if (isClipping || isNewClippingRect) {
                isClipping = false;
                clippedPolygon.clear();
            }
        } else if (state == GLUT_UP) {
            rectEnd = {worldX, worldY};
            isDraggingRect = false;
            isDefiningClipRect = false;
            isNewClippingRect = true;
        }
        glutPostRedisplay();
    }
}


void motion(int x, int y) {
    if (isDraggingRect) {
        rectEnd.first = -4.0f + 8.0f * x / windowWidth;
        rectEnd.second = 3.0f - 6.0f * y / windowHeight;

        if (isClipping) {
            clippedPolygon.clear();
            isClipping = false;
        }

        glutPostRedisplay();
    }
}


void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'f':
        case 'F':
            if (isDrawingPolygon) {
                isDrawingPolygon = false;
                isDefiningClipRect = true;
            } else {
                isDrawingPolygon = true;
                isDefiningClipRect = false;
            }
            break;

        case 'r':
        case 'R':
            if (!polygonVertices.empty() && rectStart != rectEnd) {
                float xMin = min(rectStart.first, rectEnd.first);
                float xMax = max(rectStart.first, rectEnd.first);
                float yMin = min(rectStart.second, rectEnd.second);
                float yMax = max(rectStart.second, rectEnd.second);

                clippedPolygon = sutherlandHodgmanClip(polygonVertices, xMin, xMax, yMin, yMax);
                isClipping = true;
                isNewClippingRect = false;

                //allow resizing after clipping
                isDefiningClipRect = true;
            }
            break;

        case 'c':
        case 'C':
            polygonVertices.clear();
            clippedPolygon.clear();
            isDrawingPolygon = true;
            isDefiningClipRect = false;
            isClipping = false;
            break;

        case ' ':
            showClipRect = !showClipRect;
            break;

        case 'q':
        case 'Q':
            exit(0);
    }

    glutPostRedisplay();
}

void drawPolygon(const vector<pair<float, float>>& vertices, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_LINE_LOOP);
    for (const auto& vertex : vertices) {
        glVertex2f(vertex.first, vertex.second);
    }
    glEnd();
}

void drawRectangle(float x1, float y1, float x2, float y2, float r, float g, float b, float alpha) {
    glColor4f(r, g, b, alpha);
    glBegin(GL_QUADS);
    glVertex2f(x1, y1);
    glVertex2f(x1, y2);
    glVertex2f(x2, y2);
    glVertex2f(x2, y1);
    glEnd();
}

vector<pair<float, float>> sutherlandHodgmanClip(const vector<pair<float, float>>& poly, float xMin, float xMax, float yMin, float yMax) {
    vector<pair<float, float>> output = poly;
    vector<pair<float, float>> input;

    auto clipEdge = [&](float edge, bool isVertical, bool isMin) {
        input = output;
        output.clear();

        for (size_t i = 0; i < input.size(); ++i) {
            size_t k = (i + 1) % input.size();
            float x1 = input[i].first, y1 = input[i].second;
            float x2 = input[k].first, y2 = input[k].second;

            bool inside1 = isVertical ? (isMin ? x1 >= edge : x1 <= edge) : (isMin ? y1 >= edge : y1 <= edge);
            bool inside2 = isVertical ? (isMin ? x2 >= edge : x2 <= edge) : (isMin ? y2 >= edge : y2 <= edge);

            if (inside1 && inside2) {
                output.push_back({x2, y2});
            } else if (inside1 && !inside2) {
                float t = isVertical ? (edge - x1) / (x2 - x1) : (edge - y1) / (y2 - y1);
                output.push_back({x1 + t * (x2 - x1), y1 + t * (y2 - y1)});
            } else if (!inside1 && inside2) {
                float t = isVertical ? (edge - x1) / (x2 - x1) : (edge - y1) / (y2 - y1);
                output.push_back({x1 + t * (x2 - x1), y1 + t * (y2 - y1)});
                output.push_back({x2, y2});
            }
        }
    };

    clipEdge(xMin, true, true);
    clipEdge(xMax, true, false);
    clipEdge(yMin, false, true);
    clipEdge(yMax, false, false);

    return output;
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(windowWidth, windowHeight);
    glutInitWindowPosition(70, 70);
    glutCreateWindow("Omada 7 - Ergasia 2 - Askhsh 4");

    initOpenGL();

    glutDisplayFunc(display);
    glutMouseFunc(mouse);
    glutMotionFunc(motion);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
