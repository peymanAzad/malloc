#include "malloc.h"
#include <stdio.h>

struct test {
    int i;
    double d;
    char c;
};

int main() {
    int *s = (int *)_malloc(10 * sizeof(int));
    for (int i = 0; i < 10; ++i)
        s[i] = i + 1;
    for (int *t = s; t < s + 10; ++t)
        printf("%d", *t);

    _free(s);
    printf("\n--------------------\n");
    struct test *t = (struct test *)_malloc(100 * sizeof(struct test));
    for (int i = 0; i < 100; ++i) {
        t[i].i = i * 2;
        t[i].d = (double)i / 2;
        t[i].c = i + '0';
    }
    for (int i = 0; i < 100; ++i) {
        printf("struct[%03d]: i:%3d  d:%2.2f  c:%c\n", i + 1, t[i].i, t[i].d,
               t[i].c);
    }
    char *u = (char *)_malloc(1024 * 1024 * 5);
    FILE *fp = fopen("./test.txt", "w");
    if (fp == NULL)
        return 1;
    for (char *c = u; c < u + 1024 * 1024 * 5; ++c) {
        *c = 'a';
    }
    for (char *c = u; c < u + (1024 * 1024 * 5); ++c) {
        putc(*c, fp);
    }

    fclose(fp);
    _free(t);
    _free(u);
    return 0;
}
