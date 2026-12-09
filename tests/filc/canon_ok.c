#include <stdlib.h>
#include <string.h>
char *canonicalize_file_name(const char *path);
int main(void)
{
    char *p;
    char *(*fn)(const char *);
    p = canonicalize_file_name("/");
    if (!p || strcmp(p, "/") != 0)
        return 2;
    p[0] = 'H';
    if (p[0] != 'H')
        return 3;
    free(p);
    p = canonicalize_file_name("/no/such/filc_canon");
    if (p)
        return 4;
    fn = canonicalize_file_name;
    p = fn("/");
    if (!p || strcmp(p, "/") != 0)
        return 5;
    free(p);
    return 0;
}
