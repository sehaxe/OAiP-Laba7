#ifndef OAIP_COMMON_H
#define OAIP_COMMON_H

#include <stdio.h>
#include <stdlib.h>

static inline void *xmalloc(size_t size)
{
    void *p = malloc(size);
    if (p == NULL && size != 0) {
        fputs("Не хватило памяти.\n", stderr);
        exit(EXIT_FAILURE);
    }
    return p;
}

static inline int text_len(const char *s)
{
    int n = 0;
    while (s[n] != '\0') n++;
    return n;
}

static inline void text_copy(char *dst, const char *src)
{
    int i = 0;
    while (src[i] != '\0') {
        dst[i] = src[i];
        i++;
    }
    dst[i] = '\0';
}

static inline void read_int(const char *prompt, int lo, int hi, int *value)
{
    char line[128];
    long v;
    char *end;

    while (1) {
        fputs(prompt, stdout);
        if (fgets(line, sizeof line, stdin) == NULL) exit(EXIT_FAILURE);
        v = strtol(line, &end, 10);
        if (end != line && (*end == '\n' || *end == '\0' || *end == ' ' || *end == '\t')
                && lo <= v && v <= hi) {
            *value = (int)v;
            return;
        }
        printf("Ошибка: нужно целое число от %d до %d.\n", lo, hi);
    }
}

static inline void read_line(const char *prompt, char *buf, size_t size)
{
    int len;

    fputs(prompt, stdout);
    if (fgets(buf, (int)size, stdin) == NULL) exit(EXIT_FAILURE);
    len = text_len(buf);
    while (len > 0 && (buf[len - 1] == '\n' || buf[len - 1] == '\r'))
        buf[--len] = '\0';
}

static inline char *read_text(const char *prompt)
{
    char buf[1024];
    char *s;
    int len;

    read_line(prompt, buf, sizeof buf);
    len = text_len(buf);
    s = xmalloc((size_t)len + 1);
    text_copy(s, buf);
    return s;
}

#endif
