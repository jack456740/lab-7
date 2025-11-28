#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX 20
#define THREAD_COUNT 10

int matA[MAX][MAX];
int matB[MAX][MAX];
int matSumResult[MAX][MAX];
int matDiffResult[MAX][MAX];
int matProductResult[MAX][MAX];

typedef struct {
    int start_row;
    int end_row;
} ThreadData;

void fillMatrix(int matrix[MAX][MAX]) {
    for (int i = 0; i < MAX; i++)
        for (int j = 0; j < MAX; j++)
            matrix[i][j] = rand() % 10 + 1;
}

void printMatrix(const char *name, int matrix[MAX][MAX]) {
    printf("\n%s:\n", name);
    for (int i = 0; i < MAX; i++) {
        for (int j = 0; j < MAX; j++)
            printf("%5d", matrix[i][j]);
        printf("\n");
    }
}

void *matrixOps(void *arg) {
    ThreadData *data = (ThreadData *)arg;
    for (int i = data->start_row; i < data->end_row; i++) {
        for (int j = 0; j < MAX; j++) {
            // Addition and subtraction
            matSumResult[i][j] = matA[i][j] + matB[i][j];
            matDiffResult[i][j] = matA[i][j] - matB[i][j];

            // Multiplication
            int sum = 0;
            for (int k = 0; k < MAX; k++)
                sum += matA[i][k] * matB[k][j];
            matProductResult[i][j] = sum;
        }
    }
    pthread_exit(NULL);
}

int main() {
    srand(time(0));

    // Fill matrices with random values
    fillMatrix(matA);
    fillMatrix(matB);

    // Print original matrices
    printMatrix("Matrix A", matA);
    printMatrix("Matrix B", matB);

    pthread_t threads[THREAD_COUNT];
    ThreadData thread_data[THREAD_COUNT];
    int rows_per_thread = MAX / THREAD_COUNT;

    // Create 10 threads, each handling 2 rows
    for (int t = 0; t < THREAD_COUNT; t++) {
        thread_data[t].start_row = t * rows_per_thread;
        thread_data[t].end_row = (t + 1) * rows_per_thread;
        pthread_create(&threads[t], NULL, matrixOps, &thread_data[t]);
    }

    // Wait for threads to complete
    for (int t = 0; t < THREAD_COUNT; t++)
        pthread_join(threads[t], NULL);

    // Print results
    printMatrix("Sum (A + B)", matSumResult);
    printMatrix("Difference (A - B)", matDiffResult);
    printMatrix("Product (A * B)", matProductResult);

    return 0;
}

