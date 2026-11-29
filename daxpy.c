#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>

#define N 10000
double *x;
double *y;
double a = 2.5;

// clang-format off
struct Work
{
  int start;
  int end;
};
// clang-format on

void *daxpy_worker(void *arg) {
  struct Work *work = arg;

  for (int i = work->start; i < work->end; i++) {
    y[i] = a * x[i] + y[i];
  }
  return NULL;
}

int main(int argc, char **argv) {
  int threads = argc > 1 ? atoi(argv[1]) : 1;
  if (threads < 1 || threads > N) {
    fprintf(stderr, "Thread count must be between 1 and %d\n", N);
    return 1;
  }

  x = malloc(N * sizeof(*x));
  y = malloc(N * sizeof(*y));
  pthread_t *ids = malloc(threads * sizeof(*ids));
  struct Work *work = malloc(threads * sizeof(*work));
  if (!x || !y || !ids || !work) {
    fprintf(stderr, "Allocation failed\n");
    free(x);
    free(y);
    free(ids);
    free(work);
    return 1;
  }

  for (int i = 0; i < N; i++) {
    x[i] = i * 0.5;
    y[i] = i * 0.25;
  }

  int created = 0;
  work[0].start = 0;
  work[0].end = N / threads;
  for (int t = 1; t < threads; t++) {
    work[t].start = t * N / threads;
    work[t].end = (t + 1) * N / threads;
    if (pthread_create(&ids[t], NULL, daxpy_worker, &work[t]) != 0) {
      fprintf(stderr, "Thread creation failed\n");
      break;
    }
    created++;
  }

  if (created == threads - 1)
    daxpy_worker(&work[0]);

  for (int t = 1; t <= created; t++) {
    pthread_join(ids[t], NULL);
  }

  if (created == threads - 1)
    printf("Threads = %d, Result = %f\n", created + 1, y[N - 1]);

  free(work);
  free(ids);
  free(y);
  free(x);
  return created == threads - 1 ? 0 : 1;
}
