#include "app.h"

/* ======================================================================
 * 1.11  Шифр Цезаря (латиниця, зсув циклічний, регістр зберігається)
 * ====================================================================== */
void caesar_encode(char *str, int key)
{
    key %= 26;
    if (key < 0)
    {
        key += 26;
    }
    for (; *str; ++str)
    {
        if (*str >= 'a' && *str <= 'z')
        {
            *str = (char)('a' + (*str - 'a' + key) % 26);
        }
        else if (*str >= 'A' && *str <= 'Z')
        {
            *str = (char)('A' + (*str - 'A' + key) % 26);
        }
    }
}

int main()
{
    /* ---------------- 1.11 Шифр Цезаря ---------------- */
    printf("=== 1.11 Шифр Цезаря ===\n");
    char text[256];
    int key;

    printf("Введіть рядок (латиниця): ");
    if (fgets(text, sizeof(text), stdin) == NULL)
    {
        return -1;
    }
    text[strcspn(text, "\n")] = '\0';

    printf("Введіть ключ (зсув): ");
    if (scanf("%d", &key) != 1)
    {
        printf("Некоректний ключ\n");
        return -1;
    }

    caesar_encode(text, key);
    printf("Зашифровано: %s\n", text);
    caesar_encode(text, -key);
    printf("Розшифровано: %s\n", text);

    return 0;
}
