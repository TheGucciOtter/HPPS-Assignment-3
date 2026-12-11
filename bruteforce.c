#include "bruteforce.h"
#include "util.h"
#include <stdlib.h>
#include <assert.h>

int* knn(int k, int d, int n, const double *points, const double* query) {
  assert(k > 0);
  assert(d > 0);
  assert(points != NULL);
  assert(query != NULL);

  int *closest = malloc(k * sizeof(int));
  assert(closest != NULL);

  for (int i = 0; i < k; i++) {
    closest[i] = -1;
  }

  for (int i = 0; i < n; i++) {
    insert_if_closer(k, d, points, closest, query, i);
  }

  return closest;
}