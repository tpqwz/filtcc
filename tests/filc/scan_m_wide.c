#include <stdio.h>
#include <wchar.h>
int main(void)
{
    wchar_t *p;
    (void)sscanf("hi", "%mls", &p);
    return 0;
}
