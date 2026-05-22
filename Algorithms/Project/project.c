#include<stdio.h>
#include<stdbool.h>
#include<limits.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>

//1 N = 34, size = 154
//2 N = 4941, size = 6594
//3 N = 6927, size = 11850
#define N 6927
#define INF 99999

void init(int* shortest, int* matrix, int* num_paths, float* avg_dist,int* rank_paths, int* rank_dist);
void all_pairs_shortest_path(int* shortest, int size);
void count_paths(int* shortest, int* num_paths, int size);
void count_avg (int* shortest, float* avg_dist, int size);
int disconcordant_pairs (int* rank_paths, int* rank_dist, int size);
void sort(float* arr, int* rank_dist, int size);
void reverse_sort(int* arr, int* rank_paths, int size);


int main (int argc, char* argv[]) {

    int nodes = N;
    FILE* input;

    int* matrix = malloc (nodes*nodes*sizeof(int));
    int* shortest = malloc (nodes*nodes*sizeof(int));
    int* num_paths = malloc(nodes*sizeof(int));
    float* avg_dist = malloc(nodes*sizeof(float));
    int* rank_paths = malloc(nodes*sizeof(int));
    int* rank_dist = malloc(nodes*sizeof(int));
    int num_disconcordant;
    float tau;
    clock_t start,end;

    int graph_txt[2];
    char* file_name;
    char filler;
    int size;
    int i,j;

    //Initialize matrices, simulate directed-weighted graph for floyd-warshall
    init(shortest, matrix, num_paths,avg_dist,rank_paths,rank_dist);

    //Read from file, change for each example
    //fscanf may need changes depending on input file
    //size = number of lines in the input file
    scanf("%ms %d", &file_name, &size);
    input = fopen(file_name,"r");
    for (i = 0; i < size; i++) {
        fscanf(input, "%d %d", &graph_txt[0], &graph_txt[1]);
        matrix[(graph_txt[0] - 1)*nodes + (graph_txt[1] - 1)] = true;
        matrix[(graph_txt[1] - 1)*nodes + (graph_txt[0] - 1)] = true;

        shortest[(graph_txt[0] -1)*nodes + (graph_txt[1] - 1)] = true;
        shortest[(graph_txt[1] -1)*nodes + (graph_txt[0] - 1)] = true;
    }

    //A-B
    start = clock();
    all_pairs_shortest_path(shortest, N);
    end = clock();
    printf("Alg 1: %lf\n", (double)(end-start) / CLOCKS_PER_SEC);
    
    start = clock();
    count_paths(shortest, num_paths,N);
    end = clock();
    printf("Alg 2: %lf\n", (double)(end-start) / CLOCKS_PER_SEC);
    reverse_sort(num_paths,rank_paths,N);

    //C-D
    start = clock();
    count_avg(shortest, avg_dist, N);
    end = clock();
    printf("Alg 3: %lf\n", (double)(end-start) / CLOCKS_PER_SEC);
    sort(avg_dist,rank_dist, N);

    //E
    start = clock();
    num_disconcordant = disconcordant_pairs(rank_paths,rank_dist,N);
    end = clock();
    printf("Alg 4: %lf\n", (double)(end-start) / CLOCKS_PER_SEC);

    printf("Pairs: %d\n", num_disconcordant);
    tau = (float) 1 - (((float)2*num_disconcordant) / ((N*(N-1)) / 2));
    printf("Kendall tau: %.4f\n", tau);


    //Cleanup
    free(file_name);
    free(shortest);
    free(matrix);
    free(num_paths);
    free(avg_dist);
    free(rank_dist);
    free(rank_paths);
    return(0);
}

void all_pairs_shortest_path(int* shortest, int size) {
    int i,j,k;

    for (k = 0; k < size; k++)  {
        for (i = 0; i < size; i++) {
            for (j = 0; j < size; j++) {
                if (shortest[i*size + k] + shortest[k*size + j] < shortest[i*size + j]) {
                    shortest[i*size + j] = shortest[i*size + k] + shortest[k*size + j];
                }
            }
        }
    }

    return;
}

void count_paths(int* shortest, int* num_paths, int size) {
    int i,j;

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (shortest[i*size + j] != INF && i != j) {
                num_paths[i]++;
            }
        }
    }

    return;
}

void count_avg (int* shortest, float* avg_dist, int size) {
    int i,j;

    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            if (shortest[i*size + j] != INF) {
                avg_dist[i] += shortest[i*size + j];
            }
        }
        avg_dist[i] = avg_dist[i] / size;
    }
}

int disconcordant_pairs (int rank_paths[], int rank_dist[], int size) {
    int i,j,k;
    int num_pairs = 0;
    int first,second = 0;

    for (i = 0; i < size; i++) {
        for (j = i + 1; j < size; j++) {
            for (k = 0; k < size; k++) {
                if (rank_dist[k] == rank_paths[i]) {
                    first = k + 1;
                }
                if (rank_dist[k] == rank_paths[j]) {
                    second = k + 1;
                }
                if (first && second && (second < first)) {
                    num_pairs++;
                    break;
                }
            }
            first = 0;
            second = 0;
        }
    }

    return num_pairs;
}

void sort(float* arr, int* rank_dist, int size) {
    int i, j, temp1, temp2;

    for (i = 0; i < size; i++) {
        for (j = i+1; j < size; j++) {
            if (arr[i] > arr[j]) {
                temp1 = arr[i];
                arr[i] = arr[j];
                arr[j] = temp1;

                temp2 = rank_dist[i];
                rank_dist[i] = rank_dist[j];
                rank_dist[j] = temp2;
            }
        }
    }
}

void reverse_sort(int* arr, int* rank_paths, int size) {
    int i,j,temp1,temp2;

    for (i = 0; i < size; i++) {
        for (j = i+1; j < size; j++) {
            if (arr[i] < arr[j]) {
                temp1 = arr[i];
                arr[i] = arr[j];
                arr[j] = temp1;

                temp2 = rank_paths[i];
                rank_paths[i] = rank_paths[j];
                rank_paths[j] = temp2;

            }
        }
    }

    return;
}

void init(int* shortest, int* matrix, int* num_paths, float* avg_dist, int* rank_paths, int* rank_dist) {
    int i,j;

    for (i = 0; i < N; i++) {
        num_paths[i] = 0;
        avg_dist[i] = 0;
        rank_dist[i] = i + 1;
        rank_paths[i] = i + 1;

        for (j = 0; j < N; j++) {
            matrix[i*N + j] = 0;
            if (i == j) {shortest[i*N + j] = 0;} else {shortest[i*N + j] = INF;}
        }
    }

    return;
}