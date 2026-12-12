#include <errno.h>
#include <limits.h>
#include <locale.h>
#include <string.h>
#include <unistd.h>

static int same(const char *a, const char *b)
{
    return a && b && strcmp(a, b) == 0;
}

int main(void)
{
    struct lconv *p;

    errno = 7;
    p = localeconv();
    if (!same(p->decimal_point, ".") || !same(p->thousands_sep, "")
        || !same(p->grouping, ""))
        return 2;
    if (!same(p->int_curr_symbol, "") || !same(p->currency_symbol, "")
        || !same(p->mon_decimal_point, "") || !same(p->mon_thousands_sep, "")
        || !same(p->mon_grouping, "") || !same(p->positive_sign, "")
        || !same(p->negative_sign, ""))
        return 3;
    if ((unsigned char)p->int_frac_digits != CHAR_MAX
        || (unsigned char)p->frac_digits != CHAR_MAX
        || (unsigned char)p->p_cs_precedes != CHAR_MAX
        || (unsigned char)p->p_sep_by_space != CHAR_MAX
        || (unsigned char)p->n_cs_precedes != CHAR_MAX
        || (unsigned char)p->n_sep_by_space != CHAR_MAX
        || (unsigned char)p->p_sign_posn != CHAR_MAX
        || (unsigned char)p->n_sign_posn != CHAR_MAX)
        return 4;
    if ((unsigned char)p->int_p_cs_precedes != CHAR_MAX
        || (unsigned char)p->int_p_sep_by_space != CHAR_MAX
        || (unsigned char)p->int_n_cs_precedes != CHAR_MAX
        || (unsigned char)p->int_n_sep_by_space != CHAR_MAX
        || (unsigned char)p->int_p_sign_posn != CHAR_MAX
        || (unsigned char)p->int_n_sign_posn != CHAR_MAX)
        return 5;
    if (setlocale(LC_ALL, "POSIX") == 0)
        return 6;
    p = localeconv();
    if (!same(p->decimal_point, ".")
        || (unsigned char)p->frac_digits != CHAR_MAX)
        return 7;
    if (errno != 7)
        return 8;
    if (sizeof(struct lconv) != 96)
        return 9;
    if (write(1, "ok\n", 3) != 3)
        return 10;
    return 0;
}
