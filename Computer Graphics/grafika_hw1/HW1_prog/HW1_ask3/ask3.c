#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 600

int xstart, ystart, xend, yend;
int clickCount = 0;
int permit_to_draw = 0;
float startColor[3] = {1.0f, 0.0f, 0.0f};
float endColor[3] = {1.0f, 0.0f, 0.0f};

void set_pixel(int x, int y, float color[]) {
    glBegin(GL_POINTS);
    glColor3f(color[0], color[1], color[2]);
    glVertex2i(x, y);
    glEnd();
    glFlush();
}

//for anti-aliasing
void anti_aliasing_set_pixel(int x, int y, float color[], float intensity) {
    float blended_color[3] = {
        color[0] * intensity,
        color[1] * intensity,
        color[2] * intensity
    };
    set_pixel(x, y, blended_color);
}

void midpoint_line(int x0, int y0, int x1, int y1) {
    int dx = x1 - x0;
    int dy = y1 - y0;
    float m = (float)dy / dx;
    float RGB_delta[3];
    float cur_RGB[3];

    //for color interpolation, follow linear approach
    for (int i = 0; i < 3; i++) {
        RGB_delta[i] = (endColor[i] - startColor[i]) / (fabs(dx) > fabs(dy) ? abs(dx) : abs(dy));
        cur_RGB[i] = startColor[i];
    }

    //|slope| <= 1
    if (fabs(m) <= 1) {
        //swap so we go from right to left
        if (x0 > x1) {
            int temp_x = x0, temp_y = y0;
            x0 = x1; y0 = y1;
            x1 = temp_x; y1 = temp_y;
        }

        int x = x0, y = y0;
        float y_float = y0;
        int d = x1 - x0;
        int c = y0 - y1;
        int sum;

        //positive case
        if (y0 < y1) {
            sum = 2 * c + d;
            while (x < x1) {
                float intensity_upper = 1.0f - (y_float - floor(y_float));
                float intensity_lower = 1.0f - intensity_upper;

                anti_aliasing_set_pixel(x, floor(y_float), cur_RGB, intensity_upper);
                anti_aliasing_set_pixel(x, floor(y_float) + 1, cur_RGB, intensity_lower);

                if (sum < 0) {
                    sum += 2 * d;
                    y++;
                } else {
                    sum += 2 * c;
                }
                x++;
                y_float += m;

                for (int i = 0; i < 3; i++) {
                    cur_RGB[i] += RGB_delta[i];
                }
            }
        }
        //negative case
        else {
            sum = 2 * c - d;
            while (x < x1) {
                float intensity_upper = 1.0f - (ceil(y_float) - y_float);
                float intensity_lower = 1.0f - intensity_upper;

                anti_aliasing_set_pixel(x, ceil(y_float), cur_RGB, intensity_upper);
                anti_aliasing_set_pixel(x, ceil(y_float) - 1, cur_RGB, intensity_lower);

                if (sum >= 0) {
                    sum += 2 * c - 2 * d;
                    y--;
                } else {
                    sum += 2 * c;
                }
                x++;
                y_float += m;

                for (int i = 0; i < 3; i++) {
                    cur_RGB[i] += RGB_delta[i];
                }
            }
        }
    }
    //|slope| > 1
    else if (fabs(m) > 1) {
        //swap so we go from right to left (from down to up here since axis of movement changes)
        if (y0 > y1) {
            int temp_x = x0, temp_y = y0;
            x0 = x1; y0 = y1;
            x1 = temp_x; y1 = temp_y;
        }

        int x = x0, y = y0;
        float x_float = x0;
        int d = x1 - x0;
        int c = y0 - y1;
        int sum;

        //positive case
        if (x0 < x1) {
            sum = c + 2 * d;
            while (y < y1) {
                float intensityLeft = 1.0f - (x_float - floor(x_float));
                float intensityRight = 1.0f - intensityLeft;

                anti_aliasing_set_pixel(floor(x_float), y, cur_RGB, intensityLeft);
                anti_aliasing_set_pixel(floor(x_float) + 1, y, cur_RGB, intensityRight);

                if (sum >= 0) {
                    sum += 2 * c + 2 * d;
                    x++;
                } else {
                    sum += 2 * d;
                }
                y++;
                x_float += 1 / m;

                for (int i = 0; i < 3; i++) {
                    cur_RGB[i] += RGB_delta[i];
                }
            }
        }
        //negative case
        else {
            sum = 2 * d - c;
            while (y < y1) {
                float intensityRight = 1.0f - (ceil(x_float) - x_float);
                float intensityLeft = 1.0f - intensityRight;

                anti_aliasing_set_pixel(ceil(x_float), y, cur_RGB, intensityRight);
                anti_aliasing_set_pixel(ceil(x_float) - 1, y, cur_RGB, intensityLeft);

                if (sum >= 0) {
                    sum += 2 * d - 2 * c;
                    x--;
                } else {
                    sum += 2 * d;
                }
                y++;
                x_float += 1 / m;

                for (int i = 0; i < 3; i++) {
                    cur_RGB[i] += RGB_delta[i];
                }
            }
        }
    }
}


void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (!clickCount) {
            xstart = (x - WINDOW_WIDTH / 2) * 600 / WINDOW_WIDTH;
            ystart = (WINDOW_HEIGHT / 2 - y) * 600 / WINDOW_HEIGHT;
            clickCount = 1;
        } else {
            xend = (x - WINDOW_WIDTH / 2) * 600 / WINDOW_WIDTH;
            yend = (WINDOW_HEIGHT / 2 - y) * 600 / WINDOW_HEIGHT;
            clickCount = 0;
            glutPostRedisplay();
        }
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'R': case 'r':
            if (!clickCount) {
                startColor[0] = 1.0f; startColor[1] = 0.0f; startColor[2] = 0.0f;
            } else {
                endColor[0] = 1.0f; endColor[1] = 0.0f; endColor[2] = 0.0f;
            }
            break;
        case 'G': case 'g':
            if (!clickCount) {
                startColor[0] = 0.0f; startColor[1] = 1.0f; startColor[2] = 0.0f;
            } else {
                endColor[0] = 0.0f; endColor[1] = 1.0f; endColor[2] = 0.0f;
            }
            break;
        case 'B': case 'b':
            if (!clickCount) {
                startColor[0] = 0.0f; startColor[1] = 0.0f; startColor[2] = 1.0f;
            } else {
                endColor[0] = 0.0f; endColor[1] = 0.0f; endColor[2] = 1.0f;
            }
            break;
        case 'Q': case 'q':
            exit(0);
            break;
    }
}

void display () {
    glClear(GL_COLOR_BUFFER_BIT);
    midpoint_line(xstart, ystart, xend, yend);
    glFlush();
}

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-300, 300, -300, 300);

    glEnable(GL_LINE_SMOOTH);
    glHint(GL_LINE_SMOOTH_HINT, GL_NICEST);

    glFlush();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(700, 700);
    glutCreateWindow("Omada 7 - Ergasia 1 - Askhsh 3");

    init();
    glutMouseFunc(mouse);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}