#include "app.h"

#define ARRAY_MIN 1
#define ARRAY_MAX 600
#define STATIC_SIZE 20
#define STATIC_ROWS 5
#define STATIC_COLS 6
long divisors_sum(int n)
{
    if (n <= 1)
    {
        return 0;
    }
    long sum = 1;
    for (int d = 2; (long)d * d <= n; ++d)
    {
        if (n % d == 0)
        {
            sum += d;
            if (d != n / d)
            {
                sum += n / d;
            }
        }
    }
    return sum;
}

int is_perfect(int n)
{
    return n > 1 && divisors_sum(n) == n;
}

void print_array(const long *a, int size)
{
    for (int i = 0; i < size; ++i)
    {
        printf("%ld ", a[i]);
    }
    printf("\n");
}
void task1(long *a, int size)
{
    printf("Початковий масив:\n");
    print_array(a, size);

    printf("Досконалі числа:\n");
    int count = 0;
    for (int i = 0; i < size; ++i)
    {
        if (is_perfect((int)a[i]))
        {
            printf("  a[%d] = %ld\n", i, a[i]);
            ++count;
        }
    }
    if (count == 0)
    {
        printf("  (немає)\n");
    }

    for (int i = 0; i < size; ++i)
    {
        if (!is_perfect((int)a[i]))
        {
            a[i] = divisors_sum((int)a[i]);
        }
    }

    printf("Перетворений масив:\n");
    print_array(a, size);
}

double row_average(const int *row, int cols)
{
    long sum = 0;
    for (int j = 0; j < cols; ++j)
    {
        sum += row[j];
    }
    return (double)sum / cols;
}

void print_matrix(int **m, int rows, int cols)
{
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            printf("%5d", m[i][j]);
        }
        printf("   | avg = %.2f\n", row_average(m[i], cols));
    }
}
void sort_rows(int **m, int rows, int cols)
{
    for (int i = 1; i < rows; ++i)
    {
        int *key = m[i];
        double key_avg = row_average(key, cols);
        int k = i - 1;
        while (k >= 0 && row_average(m[k], cols) > key_avg)
        {
            m[k + 1] = m[k];
            --k;
        }
        m[k + 1] = key;
    }
}

void task2(int **m, int rows, int cols)
{
    printf("Початкова матриця:\n");
    print_matrix(m, rows, cols);

    sort_rows(m, rows, cols);

    printf("Після перестановки рядків:\n");
    print_matrix(m, rows, cols);
}

int main()
{
    srand((unsigned)time(NULL));

    printf("=== Завдання 1 ===\n");
    long sa[STATIC_SIZE];
    for (int i = 0; i < STATIC_SIZE; ++i)
    {
        sa[i] = rand() % (ARRAY_MAX - ARRAY_MIN + 1) + ARRAY_MIN;
    }
    sa[3] = 6;
    sa[11] = 28;
    sa[17] = 496;
    task1(sa, STATIC_SIZE);

    printf("\n=== Завдання 2 ===\n");
    int sm[STATIC_ROWS][STATIC_COLS];
    int *rows_ptr[STATIC_ROWS];
    for (int i = 0; i < STATIC_ROWS; ++i)
    {
        rows_ptr[i] = sm[i];
        for (int j = 0; j < STATIC_COLS; ++j)
        {
            sm[i][j] = rand() % 151 - 50; /* [-50; 100] */
        }
    }
    task2(rows_ptr, STATIC_ROWS, STATIC_COLS);

    return 0;
}
