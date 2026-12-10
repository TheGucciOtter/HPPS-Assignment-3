#include "util.h"
#include <math.h>
#include <stdio.h>
#include <assert.h>

double distance(int d, const double *x, const double *y) {
  double sum = 0;
  for (int i = 0; i < d; i++) {
    sum += pow((x[i]-y[i]), 2);
  }
  sum = sqrt(sum);
  return sum;
}


int insert_if_closer(int k, int d,
                     const double *points, int *closest, const double *query,
                     int candidate) {
  double query_distance = distance(d, query, &points[candidate*d]);

  for (int i = 0; i < k; i++) {
    if (closest[i] == -1) {
      closest[i] = candidate;
      return 1;
    }
    else if (query_distance < distance(d, query, &points[d*closest[i]])) {
      for (int j = k-1; i < j; j--) {
        closest[j] = closest[j-1];
      }
      closest[i] = candidate;
      return 1;
    }
  }
  return 0;
}
