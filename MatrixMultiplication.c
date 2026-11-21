#include <stdio.h>
#include <stdlib.h>

#define N 512

static float A[N][N];
static float B[N][N];
static float C[N][N];

void initialize_matrices() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      A[i][j] = (float)((i + j) % 100);
      B[i][j] = (float)((i * j) % 100);
      C[i][j] = 0.0f;
    }
  }
}

void matrix_multiply() {
  for (int i = 0; i < N; i++) {
    for (int j = 0; j < N; j++) {
      float sum = 0.0f;

      for (int k = 0; k < N; k++) {
        sum += A[i][k] * B[k][j];
      }

      C[i][j] = sum;
    }
  }
}

int main() {
  initialize_matrices();

  matrix_multiply();

  printf("Result = %f\n", C[N - 1][N - 1]);

  return 0;
}
