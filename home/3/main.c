#include <stdio.h>
#include <stdlib.h>

#include "../common.h"

static int is_space(char c)
{
    return c == ' ' || c == '\t';
}

static int longest_word_len(const char *s)
{
    int i = 0, best = 0, cur = 0;

    while (s[i] != '\0') {
        if (is_space(s[i])) {
            if (cur > best) best = cur;
            cur = 0;
        } else {
            cur++;
        }
        i++;
    }
    return cur > best ? cur : best;
}

static int text_cmp(const char *a, const char *b)
{
    int i = 0;
    while (a[i] != '\0' && a[i] == b[i]) i++;
    return (unsigned char)a[i] - (unsigned char)b[i];
}

static void sort_strings(char **rows, int n)
{
    int i, j;

    for (i = 1; i < n; i++) {
        char *tmp = rows[i];
        j = i - 1;
        while (j >= 0 && (longest_word_len(rows[j]) < longest_word_len(tmp) ||
               (longest_word_len(rows[j]) == longest_word_len(tmp) &&
                text_cmp(rows[j], tmp) > 0))) {
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = tmp;
    }
}

int main(void)
{
    int n, i;
    char **rows;

    read_int("Количество строк n (1..20): ", 1, 20, &n);
    rows = xmalloc((size_t)n * sizeof(char *));
    for (i = 0; i < n; i++) {
        char prompt[32];
        snprintf(prompt, sizeof prompt, "Строка %d: ", i + 1);
        rows[i] = read_text(prompt);
    }

    sort_strings(rows, n);
    puts("Результат:");
    for (i = 0; i < n; i++) {
        printf("%s\n", rows[i]);
        free(rows[i]);
    }
    free(rows);
    return 0;
}
