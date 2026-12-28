#include <stdlib.h>
#include <string.h>

/* Word-sized runtime copies across unaligned offsets and overlaps. */
int main(void)
{
    unsigned char a[80], b[80];
    int off, len, i;
    for (off = 0; off < 9; off++) {
        for (len = 0; len < 40; len++) {
            for (i = 0; i < 80; i++) {
                a[i] = (unsigned char)(i * 3 + 1);
                b[i] = 0;
            }
            memcpy(b + off, a + (8 - off), len);
            for (i = 0; i < 80; i++) {
                unsigned char want = 0;
                if (i >= off && i < off + len)
                    want = a[8 - off + i - off];
                if (b[i] != want)
                    return 2;
            }
            memset(b + off, 0x1c3, len);
            for (i = 0; i < 80; i++) {
                unsigned char want = (i >= off && i < off + len) ? 0xc3 : 0;
                if (b[i] != want)
                    return 3;
            }
            memmove(a + off + 3, a + off, len);
            for (i = 0; i < 80; i++) {
                int src = i;
                if (i >= off + 3 && i < off + 3 + len)
                    src = i - 3;
                if (a[i] != (unsigned char)(src * 3 + 1))
                    return 4;
            }
            for (i = 0; i < 80; i++)
                a[i] = (unsigned char)(i * 3 + 1);
            memmove(a + off, a + off + 3, len);
            for (i = 0; i < 80; i++) {
                int src = i;
                if (i >= off && i < off + len)
                    src = i + 3;
                if (a[i] != (unsigned char)(src * 3 + 1))
                    return 5;
            }
        }
    }
    return 0;
}
