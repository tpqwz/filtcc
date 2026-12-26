#include <pthread.h>
long write(int, const void *, unsigned long);

int main(void)
{
    pthread_mutex_t mu;
    if (pthread_mutex_init(&mu, 0) != 0)
        return 2;
    if (pthread_mutex_trylock(&mu) != 0)
        return 3;
    if (pthread_mutex_trylock(&mu) == 0)
        return 4;
    if (pthread_mutex_unlock(&mu) != 0)
        return 5;
    if (pthread_mutex_destroy(&mu) != 0)
        return 6;
    if (write(1, "ok", 2) != 2)
        return 7;
    return 0;
}
