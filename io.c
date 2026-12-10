#include "io.h"
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <assert.h>

double* read_points(FILE *f, int* n_out, int *d_out) {
  int32_t n;
  int32_t d;
  
  if (fread(&n, sizeof(int32_t), 1, f) != 1) {
    return NULL;
  }
  
  if (fread(&d, sizeof(int32_t), 1, f) != 1) {
    return NULL;
  }

  if (n <= 0 || d <= 0) {
    return NULL;
  }

  double *data = malloc(n * d * sizeof(double));

  if (data == NULL) {
    return NULL;
  }

  if (fread(data, sizeof(double), n*d, f) != n*d) {
    free(data);
    return NULL;
  }

  *n_out = n;
  *d_out = d;
  
  return data;
}


int* read_indexes(FILE *f, int *n_out, int *k_out) {
  int32_t n;
  int32_t k;

  if (fread(&n, sizeof(int32_t), 1, f) != 1) {
    return NULL;
  }

  if (fread(&k, sizeof(int32_t), 1, f) != 1) {
    return NULL;
  }

  if (n <= 0 || k <= 0) {
    return NULL;
  }

  int *data = malloc(n * k * sizeof(int));

  if (data == NULL) {
    return NULL;
  }

  if (fread(data, sizeof(int), n*k, f) != n*k) {
    free(data);
    return NULL;
  }

  *n_out = n;
  *k_out = k;

  return data;
}


int write_points(FILE *f, int32_t n, int32_t d, double *data) {
  if (fwrite(&n, sizeof(int32_t), 1, f) != 1) {
    return 1;
  }

  if (fwrite(&d, sizeof(int32_t), 1, f) != 1) {
    return 1;
  }

  if (fwrite(data, sizeof(double), n*d, f) != n*d) {
    return 1;
  }

  return 0;
}


int write_indexes(FILE *f, int32_t n, int32_t k, int *data) {
  if (fwrite(&n, sizeof(int32_t), 1, f) != 1) {
    return 1;
  }

  if (fwrite(&k, sizeof(int32_t), 1, f) != 1) {
    return 1;
  }

  if (fwrite(data, sizeof(int), n*k, f) != n*k) {
    return 1;
  }

  return 0;
}
