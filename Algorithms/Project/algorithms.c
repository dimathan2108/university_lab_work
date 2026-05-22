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