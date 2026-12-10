#include "app.h"

#define EPS_INT  1e-4      /* точність для інтеграла */

typedef double (*func_t)(double);

/* ======================================================================
 * 3.  Інтеграл :  I = int_1^2 (2 + 3x - x^2) dx,  eps = 1e-4
 *     Точне значення: [2x + 1.5x^2 - x^3/3] від 1 до 2 = 25/6
 * ====================================================================== */
double g(double x)
{
    return 2.0 + 3.0 * x - x * x;
}

double g_exact(double a, double b)
{
    double F_b = 2.0 * b + 1.5 * b * b - b * b * b / 3.0;
    double F_a = 2.0 * a + 1.5 * a * a - a * a * a / 3.0;
    return F_b - F_a;
}

double rect_left(func_t fn, double a, double b, int n)
{
    double h = (b - a) / n, s = 0.0;
    for (int i = 0; i < n; ++i)
    {
        s += fn(a + i * h);
    }
    return s * h;
}

double rect_right(func_t fn, double a, double b, int n)
{
    double h = (b - a) / n, s = 0.0;
    for (int i = 1; i <= n; ++i)
    {
        s += fn(a + i * h);
    }
    return s * h;
}

double rect_mid(func_t fn, double a, double b, int n)
{
    double h = (b - a) / n, s = 0.0;
    for (int i = 0; i < n; ++i)
    {
        s += fn(a + (i + 0.5) * h);
    }
    return s * h;
}

double trapezoid(func_t fn, double a, double b, int n)
{
    double h = (b - a) / n;
    double s = (fn(a) + fn(b)) / 2.0;
    for (int i = 1; i < n; ++i)
    {
        s += fn(a + i * h);
    }
    return s * h;
}

double simpson(func_t fn, double a, double b, int n)   /* n - парне */
{
    if (n % 2 != 0)
    {
        ++n;
    }
    double h = (b - a) / n;
    double s = fn(a) + fn(b);
    for (int i = 1; i < n; ++i)
    {
        s += fn(a + i * h) * (i % 2 ? 4.0 : 2.0);
    }
    return s * h / 3.0;
}

typedef double (*integral_t)(func_t, double, double, int);

/* Подвоєння n, доки |I(2n) - I(n)| не стане меншим за eps (правило Рунге) */
double integrate(integral_t method, func_t fn, double a, double b, double eps, int *n_used)
{
    int n = 2;
    double prev = method(fn, a, b, n), cur;
    do
    {
        n *= 2;
        cur = method(fn, a, b, n);
        if (fabs(cur - prev) <= eps)
        {
            break;
        }
        prev = cur;
    } while (n < (1 << 24));
    *n_used = n;
    return cur;
}

/* Вивід рядка у стовпчик заданої ширини (враховує багатобайтові символи UTF-8) */
void print_cell(const char *s, int width)
{
    int chars = 0;
    for (const char *p = s; *p; ++p)
    {
        if (((unsigned char)*p & 0xC0) != 0x80)
        {
            ++chars;
        }
    }
    printf("%s", s);
    for (int i = chars; i < width; ++i)
    {
        putchar(' ');
    }
}

int main()
{
    /* ---------------- 3. Інтеграл ---------------- */
    printf("\n=== 3. Інтеграл від 1 до 2 (2 + 3x - x^2) dx,  eps = %g ===\n", EPS_INT);
    double A = 1.0, B = 2.0;
    double exact = g_exact(A, B);
    printf("Точне значення: %.8f\n\n", exact);

    struct
    {
        const char *name;
        integral_t method;
    } methods[] = {
        {"Прямокутників (лівих)",      rect_left},
        {"Прямокутників (правих)",     rect_right},
        {"Прямокутників (центр.)",     rect_mid},
        {"Трапецій",                   trapezoid},
        {"Парабол (Сімпсона)",         simpson}
    };

    print_cell("Метод", 26); print_cell("n", 10); print_cell("Значення", 14); printf("Похибка\n");
    for (int i = 0; i < 5; ++i)
    {
        int n;
        double val = integrate(methods[i].method, g, A, B, EPS_INT, &n);
        print_cell(methods[i].name, 26); printf("%-10d%-14.8f%.2e\n", n, val, fabs(val - exact));
    }

    return 0;
}
