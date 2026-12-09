#include <sys/select.h>
#include <time.h>
int main(void)
{
    char b[8];
    struct timespec ts;
    ts.tv_sec = 0;
    ts.tv_nsec = 0;
    (void)pselect(1, (fd_set *)b, 0, 0, &ts, 0);
    return 0;
}
