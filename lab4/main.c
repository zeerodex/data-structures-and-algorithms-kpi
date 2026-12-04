#include <stdio.h>

#define N 8
#define M 9

void print_matrix(int n, int m, double a[n][m]) {
  for (int i = 0; i < n; i++) {
    for (int j = 0; j < m; j++) {
      printf("%6.2f ", a[i][j]);
    }
    printf("\n");
  }
}

int search_row(int n, int m, double a[n][m], double x) {
  int l = 0;
  int r = m - 1;
  int i;
  while (l < r) {
    i = (l + r) / 2;
    if (a[0][i] <= x) {
      r = i;
    } else {
      l = i + 1;
    }
  }
  if (a[0][l] == x) {
    return l;
  }
  return -1;
}

int search_col(int n, int m, double a[n][m], double x) {
  int l = 0;
  int r = n - 1;
  int i;
  while (l < r) {
    i = (l + r) / 2;
    if (a[i][m - 1] <= x) {
      r = i;
    } else {
      l = i + 1;
    }
  }
  if (a[l][m - 1] == x) {
    return l;
  }
  return -1;
}

int main() {
  // First row and last column sorted in non-increasing order
  double A[N][M] = {{90.5, 80.0, 70.2, 70.2, 70.2, 55.5, 40.0, 40.0, 10.3},
                    {15.4, -3.2, 61.7, 28.9, 5.5, 44.1, 12.6, 33.3, 9.0},
                    {47.8, 22.0, -6.1, 36.5, 19.4, 70.2, 8.2, 51.0, 7.5},
                    {5.9, 63.3, 14.8, -1.5, 27.7, 38.4, 92.1, 10.0, 7.5},
                    {31.2, 9.9, 55.0, 24.6, 70.2, 3.3, 18.8, 40.0, 7.5},
                    {66.6, 12.1, 2.8, 49.9, 33.0, 21.5, 85.4, -4.7, 3.1},
                    {20.7, 58.2, 16.0, 7.7, 43.9, 0.5, 26.3, 11.1, -2.4},
                    {37.1, 4.4, 72.8, 29.5, 13.2, 60.0, 1.9, 24.8, -8.8}};

  // different cases to test: repeated, middle, left edge, right edge, відстунє
  double row_x[] = {70.2, 40.0, 55.5, 90.5, 10.3, 100.0, 5.0, 60.0};
  double col_x[] = {7.5, 3.1, 10.3, -8.8, 20.0, -10.0, 8.0};

  print_matrix(N, M, A);

  printf("\nSearching in first row:\n");
  for (int k = 0; k < 8; k++) {
    int j = search_row(N, M, A, row_x[k]);
    if (j == -1) {
      printf("x = %.2f: not found\n", row_x[k]);
    } else {
      printf("x = %.2f: found at (0, %d)\n", row_x[k], j);
    }
  }

  printf("\nSearching in last column:\n");
  for (int k = 0; k < 7; k++) {
    int i = search_col(N, M, A, col_x[k]);
    if (i == -1) {
      printf("x = %.2f: not found\n", col_x[k]);
    } else {
      printf("x = %.2f: found at (%d, %d)\n", col_x[k], i, M - 1);
    }
  }

  return 0;
}
