#include <errno.h>
#include <stdlib.h>
#include <unistd.h>

/* The C locale stores one byte per character. */
int main(void)
{
    size_t (*fn)(void);

    errno = 7;
    if (__ctype_get_mb_cur_max() != 1 || errno != 7)
        return 2;
    fn = __ctype_get_mb_cur_max;
    errno = 7;
    if (fn() != 1 || errno != 7 || MB_CUR_MAX != 1)
        return 3;
    if (write(1, "ok\n", 3) != 3)
        return 4;
    return 0;
}
