#include <pthread.h>
extern void *malloc(unsigned long);

int main(void)
{
    pthread_t t;
    void *p = malloc(8);
    if (!p)
        return 2;
    pthread_create(&t, 0, p, 0);
    return 0;
}
