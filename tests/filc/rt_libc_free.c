#include <stdlib.h>
#include <string.h>
#include <unistd.h>

char *canonicalize_file_name(const char *path);
void filc_collect(void);

/* Buffers libc allocates and the runtime copies out must not disturb
 * the runtime's own allocator. */
int main(void)
{
    char *keep[64];
    int i, j;
    for (i = 0; i < 64; i++) {
        char *a = getcwd(0, 0);
        char *b = realpath("/", 0);
        char *c = canonicalize_file_name("/");
        if (!a || !b || !c || a[0] != '/' || strcmp(b, "/") || strcmp(c, "/"))
            return 2;
        free(a);
        free(b);
        free(c);
        keep[i] = malloc(16 + i);
        if (!keep[i])
            return 3;
        memset(keep[i], i, 16 + i);
        if (i % 16 == 15)
            filc_collect();
    }
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 16 + i; j++)
            if (keep[i][j] != i)
                return 4;
        free(keep[i]);
    }
    return 0;
}
