#include "app.h"

#define MAX_LEN 10 
#define BUF_SIZE 256

int utf8_decode(const char *s, unsigned *out, int max)
{
    int n = 0;
    const unsigned char *p = (const unsigned char *)s;

    while (*p && *p != '\n' && n < max)
    {
        unsigned c = *p;
        int extra = 0;

        if (c >= 0xF0)      { c &= 0x07; extra = 3; }
        else if (c >= 0xE0) { c &= 0x0F; extra = 2; }
        else if (c >= 0xC0) { c &= 0x1F; extra = 1; }
        ++p;

        while (extra-- > 0 && *p)
        {
            c = (c << 6) | (*p++ & 0x3F);
        }
        out[n++] = c;
    }
    return n;
}

int utf8_encode(unsigned c, char *out)
{
    if (c < 0x80)
    {
        out[0] = (char)c;
        return 1;
    }
    if (c < 0x800)
    {
        out[0] = (char)(0xC0 | (c >> 6));
        out[1] = (char)(0x80 | (c & 0x3F));
        return 2;
    }
    if (c < 0x10000)
    {
        out[0] = (char)(0xE0 | (c >> 12));
        out[1] = (char)(0x80 | ((c >> 6) & 0x3F));
        out[2] = (char)(0x80 | (c & 0x3F));
        return 3;
    }
    out[0] = (char)(0xF0 | (c >> 18));
    out[1] = (char)(0x80 | ((c >> 12) & 0x3F));
    out[2] = (char)(0x80 | ((c >> 6) & 0x3F));
    out[3] = (char)(0x80 | (c & 0x3F));
    return 4;
}

int cmp_unsigned(const void *a, const void *b)
{
    unsigned x = *(const unsigned *)a;
    unsigned y = *(const unsigned *)b;
    return (x > y) - (x < y);
}

int next_permutation(unsigned *a, int n)
{
    int i = n - 2;
    while (i >= 0 && a[i] >= a[i + 1])
    {
        --i;
    }
    if (i < 0)
    {
        return 0;
    }

    int j = n - 1;
    while (a[j] <= a[i])
    {
        --j;
    }

    unsigned t = a[i]; a[i] = a[j]; a[j] = t;

    for (int l = i + 1, r = n - 1; l < r; ++l, --r)
    {
        t = a[l]; a[l] = a[r]; a[r] = t;
    }
    return 1;
}

void print_word(const unsigned *a, int n)
{
    char buf[BUF_SIZE];
    int len = 0;
    for (int i = 0; i < n; ++i)
    {
        len += utf8_encode(a[i], buf + len);
    }
    buf[len] = '\0';
    printf("%s\n", buf);
}

int main()
{
    char word[BUF_SIZE];
    unsigned letters[MAX_LEN + 1];

    printf("Введіть слово (до %d символів): ", MAX_LEN);
    if (fgets(word, sizeof(word), stdin) == NULL)
    {
        printf("Помилка введення\n");
        return -1;
    }

    int n = utf8_decode(word, letters, MAX_LEN);
    if (n == 0)
    {
        printf("Порожнє слово\n");
        return -1;
    }

    qsort(letters, n, sizeof(unsigned), cmp_unsigned);

    printf("Анаграми:\n");
    int count = 0;
    do
    {
        print_word(letters, n);
        ++count;
    } while (next_permutation(letters, n));

    printf("Всього унікальних анаграм: %d\n", count);
    return 0;
}
