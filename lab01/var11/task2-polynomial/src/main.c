#include "app.h"

/* 2.11  У файлі містяться коефіцієнти полінома
 *       P(x) = a0*x^n + a1*x^(n-1) + ... + a(n-1)*x + an.
 *       Програма запитує x з клавіатури та обчислює P(x) за схемою Горнера. */
#define DEFAULT_FILE "poly.txt"

/* Читає усі числа з файлу у динамічний масив. Повертає NULL у разі помилки. */
double *read_coefficients(const char *file_name, int *count)
{
    FILE *fp = fopen(file_name, "r");
    if (fp == NULL)
    {
        perror("Error in opening file");
        return NULL;
    }

    /* перший прохід - підрахунок чисел */
    int n = 0;
    double tmp;
    while (fscanf(fp, "%lf", &tmp) == 1)
    {
        ++n;
    }
    if (n == 0)
    {
        printf("Файл не містить коефіцієнтів\n");
        fclose(fp);
        return NULL;
    }

    double *a = (double *)malloc(n * sizeof(double));
    if (a == NULL)
    {
        fclose(fp);
        return NULL;
    }

    /* другий прохід - читання */
    rewind(fp);
    for (int i = 0; i < n; ++i)
    {
        if (fscanf(fp, "%lf", &a[i]) != 1)
        {
            break;
        }
    }
    fclose(fp);

    *count = n;
    return a;
}

/* Схема Горнера: P = (...((a0*x + a1)*x + a2)*x + ...) + an */
double horner(const double *a, int count, double x)
{
    double p = a[0];
    for (int i = 1; i < count; ++i)
    {
        p = p * x + a[i];
    }
    return p;
}

void print_polynomial(const double *a, int count)
{
    int first = 1;
    printf("P(x) = ");
    for (int i = 0; i < count; ++i)
    {
        int power = count - 1 - i;
        double c = a[i];
        if (c == 0.0)
        {
            continue;
        }

        if (first)
        {
            printf("%s", c < 0 ? "-" : "");
        }
        else
        {
            printf(" %s ", c < 0 ? "-" : "+");
        }
        double ac = fabs(c);

        if (power == 0)
        {
            printf("%g", ac);
        }
        else
        {
            if (ac != 1.0)
            {
                printf("%g", ac);
            }
            printf("x");
            if (power > 1)
            {
                printf("^%d", power);
            }
        }
        first = 0;
    }
    if (first)
    {
        printf("0");
    }
    printf("\n");
}

/* Якщо файлу немає - створюємо приклад: 2x^4 - 3x^3 + 5x + 1 */
void create_sample(const char *file_name)
{
    FILE *fp = fopen(file_name, "r");
    if (fp != NULL)
    {
        fclose(fp);
        return;
    }
    fp = fopen(file_name, "w");
    if (fp != NULL)
    {
        fputs("2 -3 0 5 1\n", fp);
        fclose(fp);
        printf("Файл %s не знайдено - створено приклад\n", file_name);
    }
}

int main(int argc, char *argv[])
{
    const char *file_name = argc > 1 ? argv[1] : DEFAULT_FILE;

    create_sample(file_name);

    int count = 0;
    double *a = read_coefficients(file_name, &count);
    if (a == NULL)
    {
        return -1;
    }

    printf("Степінь полінома: %d\n", count - 1);
    print_polynomial(a, count);

    double x;
    printf("Введіть x (нечислове значення - вихід): ");
    while (scanf("%lf", &x) == 1)
    {
        printf("P(%g) = %.6f\n", x, horner(a, count, x));
        printf("Введіть x (нечислове значення - вихід): ");
    }
    printf("\n");

    free(a);
    return 0;
}
