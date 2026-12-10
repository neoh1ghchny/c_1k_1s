#include "app.h"

/* Варіант 11: f(x) = e^(x^2) * (1 + 2x^2), x in [0; 1], h = 0.1
 * Первісна: F(x) = x * e^(x^2), тому точне значення інтеграла F(1) - F(0) = e. */
#define A 0.0
#define B 1.0
#define H 0.1
#define COL 10                    /* ширина стовпчика у файлі */
#define OUT_FILE "tabulation.txt"

typedef double (*func_t)(double);

double f(double x)
{
    return exp(x * x) * (1.0 + 2.0 * x * x);
}

/* Інтеграл за табличними даними (n - кількість проміжків) */
double integral_rect_left(const double *y, int n, double h)
{
    double s = 0.0;
    for (int i = 0; i < n; ++i)
    {
        s += y[i];
    }
    return s * h;
}

double integral_trapezoid(const double *y, int n, double h)
{
    double s = (y[0] + y[n]) / 2.0;
    for (int i = 1; i < n; ++i)
    {
        s += y[i];
    }
    return s * h;
}

double integral_simpson(const double *y, int n, double h)   /* n - парне */
{
    double s = y[0] + y[n];
    for (int i = 1; i < n; ++i)
    {
        s += y[i] * (i % 2 ? 4.0 : 2.0);
    }
    return s * h / 3.0;
}

/* Точка екстремальна, якщо не менша (не більша) за обох сусідів */
int is_max(const double *y, int i, int n)
{
    return (i == 0 || y[i] >= y[i - 1]) && (i == n || y[i] >= y[i + 1]);
}

int is_min(const double *y, int i, int n)
{
    return (i == 0 || y[i] <= y[i - 1]) && (i == n || y[i] <= y[i + 1]);
}

int write_table(const char *file_name, func_t fn, double a, double b, double h)
{
    int n = (int)floor((b - a) / h + 0.5);      /* кількість проміжків */
    double *x = (double *)malloc((n + 1) * sizeof(double));
    double *y = (double *)malloc((n + 1) * sizeof(double));
    if (x == NULL || y == NULL)
    {
        free(x);
        free(y);
        return -1;
    }

    for (int i = 0; i <= n; ++i)
    {
        x[i] = a + i * h;
        y[i] = fn(x[i]);
    }

    FILE *fp = fopen(file_name, "w");
    if (fp == NULL)
    {
        perror("Error in opening file");
        free(x);
        free(y);
        return -1;
    }

    fprintf(fp, "%-16s", "x");
    for (int i = 0; i <= n; ++i)
    {
        fprintf(fp, "%*.1f", COL, x[i]);
    }

    fprintf(fp, "\n%-16s", "y");
    for (int i = 0; i <= n; ++i)
    {
        fprintf(fp, "%*.5f", COL, y[i]);
    }

    /* рядок з мітками екстремумів */
    fprintf(fp, "\n%-16s", "");
    for (int i = 0; i <= n; ++i)
    {
        const char *mark = "";
        if (is_max(y, i, n) && !is_min(y, i, n))
        {
            mark = "Max";
        }
        else if (is_min(y, i, n) && !is_max(y, i, n))
        {
            mark = "Min";
        }
        fprintf(fp, "%*s", COL, mark);
    }

    fprintf(fp, "\n\nIntegral [%g, %g]\n", a, b);
    fprintf(fp, "  rectangles (left)  %.5f\n", integral_rect_left(y, n, h));
    fprintf(fp, "  trapezoid          %.5f\n", integral_trapezoid(y, n, h));
    fprintf(fp, "  Simpson            %.5f\n", integral_simpson(y, n, h));
    fprintf(fp, "  exact (e)          %.5f\n", exp(1.0));

    fclose(fp);
    free(x);
    free(y);
    return 0;
}

int main()
{
    if (write_table(OUT_FILE, f, A, B, H) != 0)
    {
        return -1;
    }
    printf("Результат записано у файл %s:\n\n", OUT_FILE);

    /* виводимо вміст файлу на екран */
    FILE *fp = fopen(OUT_FILE, "r");
    if (fp == NULL)
    {
        perror("Error in opening file");
        return -1;
    }
    char buffer[512];
    while (fgets(buffer, sizeof(buffer), fp) != NULL)
    {
        fputs(buffer, stdout);
    }
    fclose(fp);

    return 0;
}
