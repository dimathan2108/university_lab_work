#include <stdio.h>
#include <stdlib.h>
#include<math.h>

#define MAX_LINES 25000
#define TOLERANCE 0.01

int main() {
    FILE *file;
    double x[MAX_LINES];
    double y[MAX_LINES];
    double dy_dx[MAX_LINES - 1];
    int count = 0;

    file = fopen("slope_data.dat", "r");
    if (file == NULL) {
        fprintf(stderr, "Error: Could not open file.\n");
        return 1;
    }

    while (fscanf(file, "%lf %lf %*lf %*lf", &x[count], &y[count]) == 2 && count < MAX_LINES) {
        count++;
    }

    fclose(file);

    for (int i = 0; i < count - 1; i++) {
        dy_dx[i] = (y[i + 1] - y[i]) / (x[i + 1] - x[i]);
    }
    
    printf("Vin\t\tVout\t\tDerivative (dVout/dVin)\n");
    for (int i = 0; i < count - 1; i++) {
        if (fabs(dy_dx[i] + 1) < TOLERANCE) {
            printf("%lf\t%lf\t%lf\n", x[i], y[i], dy_dx[i]);
        }
    }

    return 0;
}