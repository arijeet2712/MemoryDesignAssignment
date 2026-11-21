#include <stdio.h>

#define N 1000

float A[N], B[N], C[N];

int main() {

  for (int i = 0; i < N; i++) {
    A[i] = i;
    B[i] = i + 1;
  }

  for (int i = 0; i < N; i += 4) {
    C[i] = A[i] + B[i];
    C[i + 1] = A[i + 1] + B[i + 1];
    C[i + 2] = A[i + 2] + B[i + 2];
    C[i + 3] = A[i + 3] + B[i + 3];
  }
  // Handle remaining elements if N is not a multiple of 4
  for (int i = (N / 4) * 4; i < N; i++) {
    C[i] = A[i] + B[i];
  }

  printf("C[999] = %f\n", C[N - 1]);

  return 0;
}
