#include <stdio.h>
#include <stdlib.h>

#include "../common.h"

static int is_space(char c)
{
    return c == ' ' || c == '\t';
}

static void delete_kth_word(char *s, int k)
{
    int len = text_len(s);
    int i = 0, word = 0, out = 0;
    char *res = xmalloc((size_t)len + 1);

    while (s[i] != '\0') {
        int start, end;

        while (is_space(s[i])) i++;
        if (s[i] == '\0') break;
        start = i;
        while (s[i] != '\0' && !is_space(s[i])) i++;
        end = i;
        word++;
        if (word == k) continue;

        if (out > 0) res[out++] = ' ';
        while (start < end) res[out++] = s[start++];
    }
    res[out] = '\0';
    printf("Результат: %s\n", res);
    free(res);
}

int main(void)
{
    char *s;
    int k;

    s = read_text("Строка: ");
    read_int("k (1..100): ", 1, 100, &k);
    delete_kth_word(s, k);
    free(s);
    return 0;
}
