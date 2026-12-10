/* filc_libpthread.c - pthread_create, join, self, and mutexes for
 * -filc -nostdlib. Compiled with -filc. The clone and the futex live
 * in filc_thr.c, which is not instrumented. attr is not read.
 * A mutex is 16 writable bytes and is not recursive. The collector
 * does not suspend these threads or scan their stacks.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#include <pthread.h>

extern void *filc_thr_create(void *fn, void *arg);
extern void *filc_thr_join(unsigned long id);
extern unsigned long filc_thr_self(void);
extern int filc_thr_mu_init(void *m);
extern int filc_thr_mu_lock(void *m);
extern int filc_thr_mu_unlock(void *m);
extern void filc_check(void *lower, void *ptr, unsigned long size, int write);
extern void filc_check_func(void *lower, void *ptr);

int pthread_create(pthread_t *thread, const pthread_attr_t *attr,
    void *(*fn)(void *), void *arg)
{
    void *h;
    (void)attr;
    filc_check(thread, thread, sizeof(pthread_t), 1);
    filc_check_func(fn, fn);
    h = filc_thr_create(fn, arg);
    if (!h)
        return 11;
    *thread = (pthread_t)(unsigned long)h;
    return 0;
}

int pthread_join(pthread_t thread, void **retval)
{
    void *ret = filc_thr_join((unsigned long)thread);
    if (retval)
        *retval = ret;
    return 0;
}

pthread_t pthread_self(void)
{
    return (pthread_t)filc_thr_self();
}

int pthread_mutex_init(pthread_mutex_t *m, const pthread_mutexattr_t *a)
{
    (void)a;
    filc_check(m, m, 16, 1);
    return filc_thr_mu_init(m);
}

int pthread_mutex_lock(pthread_mutex_t *m)
{
    filc_check(m, m, 16, 1);
    return filc_thr_mu_lock(m);
}

int pthread_mutex_unlock(pthread_mutex_t *m)
{
    filc_check(m, m, 16, 1);
    return filc_thr_mu_unlock(m);
}
