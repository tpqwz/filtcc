#include <stdlib.h>
#include <string.h>

void filc_collect(void);

struct node {
    struct node *next;
    int val;
};

#define N 20000

static struct node *nodes[N];

static const unsigned long sizes[] = {
    1, 7, 8, 15, 16, 17, 100, 4000, 4096, 4097, 5000, 8000, 16000, 16384,
    16385, 20000, 70000
};

/* Many live objects grow the object table. Recycled blocks come back
 * zeroed and keep their capabilities. */
int main(void)
{
    int i, round;
    unsigned k;
    unsigned long j;

    for (i = 0; i < N; i++) {
        nodes[i] = malloc(sizeof(struct node));
        if (!nodes[i])
            return 2;
        nodes[i]->val = i;
        nodes[i]->next = i ? nodes[i - 1] : 0;
    }
    for (i = N - 1; i > 0; i--) {
        if (nodes[i]->next != nodes[i - 1] || nodes[i]->next->val != i - 1)
            return 3;
    }
    for (i = 0; i < N; i += 2) {
        free(nodes[i]);
        nodes[i] = 0;
    }
    filc_collect();
    for (i = 1; i < N; i += 2) {
        if (nodes[i]->val != i)
            return 4;
        free(nodes[i]);
        nodes[i] = 0;
    }
    filc_collect();

    for (round = 0; round < 4; round++) {
        for (k = 0; k < sizeof sizes / sizeof sizes[0]; k++) {
            unsigned long n = sizes[k];
            unsigned char *p = malloc(n);
            if (!p || ((unsigned long)p & 15))
                return 5;
            memset(p, 0xa5, n);
            if (p[n - 1] != 0xa5)
                return 6;
            free(p);
            p = calloc(1, n);
            if (!p)
                return 7;
            for (j = 0; j < n; j++)
                if (p[j])
                    return 8;
            memset(p, 0x5a, n);
            p = realloc(p, n * 2 + 3);
            if (!p || p[0] != 0x5a || p[n - 1] != 0x5a)
                return 9;
            p[n * 2 + 2] = 1;
            free(p);
        }
        filc_collect();
    }

    for (i = 0; i < 2000; i++) {
        struct node *a = calloc(1, sizeof *a);
        struct node *b = calloc(1, sizeof *b);
        if (!a || !b || a->next || b->next)
            return 10;
        a->next = b;
        b->val = i;
        if (a->next->val != i)
            return 11;
        free(a);
        free(b);
    }
    return 0;
}
