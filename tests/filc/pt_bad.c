#include <pthread.h>

int main(void)
{
    void *ret = 0;
    pthread_join((pthread_t)8, &ret);
    return 0;
}
