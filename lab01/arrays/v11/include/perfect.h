#pragma once

/* Сума власних дільників числа n (усі дільники, окрім самого n). Для n <= 1 повертає 0. */
long divisors_sum(int n);

/* 1, якщо n - досконале число (n == сума власних дільників), інакше 0. */
int is_perfect(int n);

/* Виводить масив в один рядок. */
void print_array(const long *array, int size);

/* Заповнює масив випадковими числами з діапазону [min, max]. */
void randomize_array(long *array, int size, int min, int max);

/* Виводить індекси та значення досконалих чисел, повертає їх кількість. */
int find_perfect(const long *array, int size);

/* Замінює кожен елемент, що не є досконалим числом, сумою його дільників. */
void replace_not_perfect(long *array, int size);
