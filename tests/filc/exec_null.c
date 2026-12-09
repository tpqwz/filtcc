#include <unistd.h>
int main(void)
{
    (void)execv("/bin/true", 0);
    return 0;
}
