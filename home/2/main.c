#include <stdio.h>
#include <stdlib.h>

#include "../common.h"

static void insert_after_char(const char *s, char c, const char *s0)
{
    int i, count = 0, p = 0;
    int len = text_len(s), len0 = text_len(s0);
    char *res;

    for (i = 0; i < len; i++)
        if (s[i] == c) count++;

    res = xmalloc((size_t)len + (size_t)count * (size_t)len0 + 1);
    for (i = 0; i < len; i++) {
        res[p++] = s[i];
        if (s[i] == c) {
            text_copy(res + p, s0);
            p += len0;
        }
    }
    res[p] = '\0';
    printf("Результат: %s\n", res);
    free(res);
}

int main(void)
{
    char *s = read_text("Строка S: ");
    char *s0 = read_text("Строка S0: ");
    char *cs = read_text("Символ C: ");

    insert_after_char(s, cs[0], s0);
    free(s);
    free(s0);
    free(cs);
    return 0;
}
