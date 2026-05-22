#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include<stdbool.h>

#define WINDOW_WIDTH 600
#define WINDOW_HEIGHT 600

int xstart, xend;
int clickCount = 0;
float startColor[3] = {1.0f, 0.0f, 0.0f};
float endColor[3] = {1.0f, 0.0f, 0.0f};
float a = -0.0001;
float d = 100;
int num_elements = 0;

void setPixel(int x, int y, float color[]) {
    glBegin(GL_POINTS);
    glColor3f(color[0], color[1], color[2]);
    glVertex2i(x, y);
    glEnd();
    glFlush();
}

void midpoint_parabola() {
    float slope_value;
    printf("%d %d\n", xstart, xend);
    float pk;
    int ksteps = 0;
    int nsteps = 0;
    int tmp;
    //swap so we draw from left to right
    if (xstart > xend) {
        tmp = xstart;
        xstart = xend;
        xend = tmp;
    }

    int x_range = abs(xend - xstart);
    int check_pos = 0;
    int check_neg = 0;
    int negative_x_symmetry = 0;

    tmp = xstart;
    //for symmetry purposes
    for (int i = 0; i < x_range; i++) {
        if (tmp > 0) {
            check_pos = 1;
        }
        else if (tmp < 0) {
            check_neg = 1;
        }
        tmp++;
    }
    if (check_pos && check_neg) {
        negative_x_symmetry = abs(xstart);
        xstart = 0;
        x_range = abs(xend);
    }
    else if (check_pos == 0) {
        negative_x_symmetry = x_range;
        xstart = -xstart;
    }
    else if (check_neg == 0) {
        negative_x_symmetry = 0;
    }

    //calculate slope, split into groups
    tmp = xstart;
    for (int i = 0; i < x_range; i++) {
        slope_value = 2*a*tmp;
        if (slope_value <= 1) {
            ksteps++;
        }
        else {
            nsteps++;
        }
        tmp++;
    }

    float ystart = round(a*xstart*xstart);
    float x = xstart, y = ystart;

    int counter_k = 0;
    int counter_n = 0;
    int counter_symmetry = 0;
    
    //k-group
    pk = a*(x + 1)*(x + 1)  - (y + 0.5);
    setPixel(x,y,startColor);
    while (counter_k < ksteps) {
        counter_k++;
        if (pk >= 0) {
            pk += a*(2*x + 3);
        }
        else {
            pk += a*(2*x + 3) - 1;
            y++;
        }
        x++;
        if (a > 0) {
            if (check_pos == 1) {setPixel(x, y + d, startColor);}
            if (counter_symmetry <= negative_x_symmetry) {
                setPixel(-x,y+d, startColor);
                counter_symmetry++;
            }
        }
        else {
            if(check_pos == 1) {setPixel(x, -y + d, startColor);}
            if (counter_symmetry <= negative_x_symmetry) {
                setPixel(-x,-y+d, startColor);
                counter_symmetry++;
            }
        }
    }

    //n-group
    pk = (y + 1) - a*(x + 0.5)*(x + 0.5);
    setPixel(x,y,startColor);
    while (counter_n < nsteps) {
        counter_n++;
        if (pk >= 0) {
            pk += -2*a*(x + 1) + 1;
            x++;
        }
        else {
            pk += 1;
        }
        y++;
        if (a > 0) {
            if (check_pos == 1) {setPixel(x, y + d, startColor);}
            if (counter_symmetry <= negative_x_symmetry || check_pos == 0) {
                setPixel(-x,y+d, startColor);
                counter_symmetry++;
            }
        }
        else {
            if (check_pos == 1) {setPixel(x, -y + d, startColor);}
            if (counter_symmetry <= negative_x_symmetry) {
                setPixel(-x,-y+d, startColor);
                counter_symmetry++;
            }
        }
    }
}

void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
        if (!clickCount) {
            xstart = (x - WINDOW_WIDTH / 2) * 600 / WINDOW_WIDTH;
            clickCount = 1;
        } else {
            xend = (x - WINDOW_WIDTH / 2) * 600 / WINDOW_WIDTH;
            clickCount = 0;
            glutPostRedisplay();
        }
    }
}

void keyboard(unsigned char key, int x, int y) {
    switch (key) {
        case 'A': case 'a':
            printf("Give value of parameter 'a':\n");
            scanf(" %f", &a);
            break;
        case 'D': case 'd':
            printf("Give value of parameter 'd':\n");
            scanf(" %f", &d);
            break;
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

void init() {
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-300, 300, -300, 300);

    glFlush();
}

void display () {
    glClear(GL_COLOR_BUFFER_BIT);
    midpoint_parabola();
    glFlush();
}

int main(int argc, char** argv) {

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WINDOW_WIDTH, WINDOW_HEIGHT);
    glutInitWindowPosition(700, 700);
    glutCreateWindow("Omada 7 - Ergasia 1 - Askhsh 4");

    init();
    glutMouseFunc(mouse);
    glutDisplayFunc(display);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}