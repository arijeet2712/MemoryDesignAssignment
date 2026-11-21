#include <stdio.h>

#define N 1000

float A[N], B[N], C[N];

int main() {

  for (int i = 0; i < N; i++) {
    A[i] = i;
    B[i] = i + 1;
  }

  for (int i = 0; i < N; i++) {
    C[i] = A[i] + B[i];
  }

  printf("C[999] = %f\n", C[N - 1]);

  return 0;
}
