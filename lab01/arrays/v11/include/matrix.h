#pragma once

/* ---------- Статичний двовимірний масив ---------- */
#define STATIC_ROWS 5
#define STATIC_COLS 6

void fill_static(int m[][STATIC_COLS], int rows, int min, int max);
void print_static(int m[][STATIC_COLS], int rows);
void sort_rows_static(int m[][STATIC_COLS], int rows);

/* ---------- Динамічний двовимірний масив (масив вказівників на рядки) ---------- */
int **create_matrix(int rows, int cols);
void free_matrix(int **m, int rows);
void fill_matrix(int **m, int rows, int cols, int min, int max);
void print_matrix(int **m, int rows, int cols);
void sort_rows_dynamic(int **m, int rows, int cols);

/* Середнє арифметичне елементів рядка. */
double row_average(const int *row, int cols);
