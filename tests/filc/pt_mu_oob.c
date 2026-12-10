#include <pthread.h>

int main(void)
{
    char b[4];
    pthread_mutex_lock((pthread_mutex_t *)b);
    return 0;
}
