#include "app.h"

#define EPS_ROOT 1e-6      /* точність для коренів */
#define MAX_ITER 100000

/* ======================================================================
 * 2.  Рівняння варіанта 11:  sqrt(x + 1) = x^2 - 1
 *     f(x) = sqrt(x + 1) - x^2 + 1 = 0
 *     Область визначення x >= -1.
 * ====================================================================== */
double f(double x)
{
    return sqrt(x + 1.0) - x * x + 1.0;
}

double f_deriv(double x)           /* f'(x) = 1/(2*sqrt(x+1)) - 2x */
{
    return 0.5 / sqrt(x + 1.0) - 2.0 * x;
}

double f_deriv2(double x)          /* f''(x) = -1/(4*(x+1)^1.5) - 2 */
{
    return -0.25 / pow(x + 1.0, 1.5) - 2.0;
}

/* Допоміжна функція ітерації: x = phi(x) = sqrt(sqrt(x + 1) + 1)  (з x^2 = sqrt(x+1) + 1) */
double phi(double x)
{
    return sqrt(sqrt(x + 1.0) + 1.0);
}

typedef double (*func_t)(double);

/* Метод бісекції (імперативно) */
double bisection(func_t fn, double a, double b, double eps, int *iters)
{
    int k = 0;
    while (b - a > eps && k < MAX_ITER)
    {
        double c = (a + b) / 2.0;
        if (fn(a) * fn(c) <= 0.0)
        {
            b = c;
        }
        else
        {
            a = c;
        }
        ++k;
    }
    *iters = k;
    return (a + b) / 2.0;
}

/* Метод бісекції (хвостова рекурсія) */
double bisection_rec(func_t fn, double a, double b, double eps, int k, int *iters)
{
    if (b - a <= eps || k >= MAX_ITER)
    {
        *iters = k;
        return (a + b) / 2.0;
    }
    double c = (a + b) / 2.0;
    if (fn(a) * fn(c) <= 0.0)
    {
        return bisection_rec(fn, a, c, eps, k + 1, iters);
    }
    return bisection_rec(fn, c, b, eps, k + 1, iters);
}

/* Метод простої ітерації x(k+1) = phi(x(k)) */
double simple_iteration(func_t g, double x0, double eps, int *iters)
{
    double x = x0, next = g(x);
    int k = 1;
    while (fabs(next - x) > eps && k < MAX_ITER)
    {
        x = next;
        next = g(x);
        ++k;
    }
    *iters = k;
    return next;
}

/* Метод хорд (один кінець нерухомий - той, де f(x)*f''(x) > 0) */
double chord_method(func_t fn, double a, double b, double eps, int *iters)
{
    int k = 0;
    double x_prev, x = a;
    int fixed_is_a = fn(a) * f_deriv2(a) > 0.0;
    double fixed = fixed_is_a ? a : b;
    x = fixed_is_a ? b : a;

    do
    {
        x_prev = x;
        x = x_prev - fn(x_prev) * (fixed - x_prev) / (fn(fixed) - fn(x_prev));
        ++k;
    } while (fabs(x - x_prev) > eps && k < MAX_ITER);

    *iters = k;
    return x;
}

/* Метод дотичних (Ньютона) */
double newton_method(func_t fn, func_t dfn, double a, double b, double eps, int *iters)
{
    int k = 0;
    double x = (fn(a) * f_deriv2(a) > 0.0) ? a : b;
    double x_prev;

    do
    {
        x_prev = x;
        x = x_prev - fn(x_prev) / dfn(x_prev);
        ++k;
    } while (fabs(x - x_prev) > eps && k < MAX_ITER);

    *iters = k;
    return x;
}

/* Метод січних (імперативно) */
double secant_method(func_t fn, double x0, double x1, double eps, int *iters)
{
    int k = 0;
    while (fabs(x1 - x0) > eps && k < MAX_ITER)
    {
        double x2 = x1 - fn(x1) * (x1 - x0) / (fn(x1) - fn(x0));
        x0 = x1;
        x1 = x2;
        ++k;
    }
    *iters = k;
    return x1;
}

/* Метод січних (хвостова рекурсія) */
double secant_rec(func_t fn, double x0, double x1, double eps, int k, int *iters)
{
    if (fabs(x1 - x0) <= eps || k >= MAX_ITER)
    {
        *iters = k;
        return x1;
    }
    double x2 = x1 - fn(x1) * (x1 - x0) / (fn(x1) - fn(x0));
    return secant_rec(fn, x1, x2, eps, k + 1, iters);
}

/* Табулювання функції для відокремлення коренів (пошук зміни знака) */
int localize_roots(func_t fn, double from, double to, double step, double roots[][2], int max)
{
    int count = 0;
    for (double x = from; x < to - 1e-12 && count < max; x += step)
    {
        if (fn(x) * fn(x + step) < 0.0)
        {
            roots[count][0] = x;
            roots[count][1] = x + step;
            ++count;
        }
    }
    return count;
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
    /* ---------------- 2. Розв'язання рівняння ---------------- */
    printf("\n=== 2. Рівняння sqrt(x+1) = x^2 - 1,  eps = %g ===\n", EPS_ROOT);

    double intervals[10][2];
    int cnt = localize_roots(f, -1.0, 3.0, 0.25, intervals, 10);
    printf("Знайдено проміжків локалізації коренів: %d\n", cnt);

    /* x = -1 - корінь на межі області визначення (f(-1) = 0), знакозміни там немає */
    printf("Корінь на межі області визначення: x = -1.00000000, |f(x)| = %.2e\n", fabs(f(-1.0)));

    for (int r = 0; r < cnt; ++r)
    {
        double a = intervals[r][0], b = intervals[r][1];
        printf("\nКорінь №%d, проміжок [%.2f; %.2f]\n", r + 1, a, b);
        print_cell("Метод", 26); printf("%-14s%-10s%s\n", "x", "Iter", "|f(x)|");

        int it;
        double x;

        x = bisection(f, a, b, EPS_ROOT, &it);
        print_cell("Бісекції (цикл)", 26); printf("%-14.8f%-10d%.2e\n", x, it, fabs(f(x)));

        x = bisection_rec(f, a, b, EPS_ROOT, 0, &it);
        print_cell("Бісекції (рекурсія)", 26); printf("%-14.8f%-10d%.2e\n", x, it, fabs(f(x)));

        x = chord_method(f, a, b, EPS_ROOT, &it);
        print_cell("Хорд", 26); printf("%-14.8f%-10d%.2e\n", x, it, fabs(f(x)));

        x = newton_method(f, f_deriv, a, b, EPS_ROOT, &it);
        print_cell("Дотичних (Ньютона)", 26); printf("%-14.8f%-10d%.2e\n", x, it, fabs(f(x)));

        x = secant_method(f, a, b, EPS_ROOT, &it);
        print_cell("Січних (цикл)", 26); printf("%-14.8f%-10d%.2e\n", x, it, fabs(f(x)));

        x = secant_rec(f, a, b, EPS_ROOT, 0, &it);
        print_cell("Січних (рекурсія)", 26); printf("%-14.8f%-10d%.2e\n", x, it, fabs(f(x)));

        /* phi збігається до додатного кореня x ~ 1.618, де |phi'(x)| < 1 */
        if (a > 1.0)
        {
            x = simple_iteration(phi, (a + b) / 2.0, EPS_ROOT, &it);
            print_cell("Простої ітерації", 26); printf("%-14.8f%-10d%.2e\n", x, it, fabs(f(x)));
        }
    }

    return 0;
}
