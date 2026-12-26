/* filc_libpthread.c - pthread calls for -filc -nostdlib.
 * Compiled with -filc. The clone, the futex, and the once word live
 * in filc_thr.c, which is not instrumented. pthread_create does not
 * read its attribute. A mutex is 16 writable bytes. Kind 1 is
 * recursive. A mutex attribute is 4 bytes and stores the kind only.
 * The collector does not suspend these threads or scan their stacks.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#include <pthread.h>

extern void *filc_thr_create(void *fn, void *arg);
extern void *filc_thr_join(unsigned long id);
extern unsigned long filc_thr_self(void);
extern int filc_thr_mu_init(void *m, int kind);
extern int filc_thr_mu_lock(void *m);
extern int filc_thr_mu_unlock(void *m);
extern int filc_thr_mu_trylock(void *m);
extern int filc_thr_mu_destroy(void *m);
extern int filc_thr_once_claim(volatile int *once);
extern void filc_thr_once_finish(volatile int *once);
extern int filc_thr_kill(unsigned long id, int sig);
extern int filc_thr_attr_fill(unsigned long id, unsigned char *attr);
extern void filc_check(void *lower, void *ptr, unsigned long size, int write);
extern void filc_check_func(void *lower, void *ptr);

typedef char filc_pt_sizes[(sizeof(pthread_once_t) == 4
    && sizeof(pthread_mutexattr_t) == 4
    && sizeof(pthread_attr_t) == 56
    && sizeof(size_t) == 8) ? 1 : -1];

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

/* Touch 16 bytes through the caller's capability. A mutex can sit
 * inside a larger object, so the pointer is not always the lower. */
static void filc_mu_touch(pthread_mutex_t *m)
{
    unsigned char *b = (unsigned char *)m;
    unsigned char sink;
    int i;

    for (i = 0; i < 16; i++) {
        sink = b[i];
        b[i] = sink;
    }
}

int pthread_mutex_init(pthread_mutex_t *m, const pthread_mutexattr_t *a)
{
    int kind = 0;

    filc_mu_touch(m);
    if (a) {
        const unsigned char *b = (const unsigned char *)a;
        unsigned char sink;
        int i;

        for (i = 0; i < 4; i++)
            sink = b[i];
        (void)sink;
        kind = (int)b[0];
    }
    return filc_thr_mu_init(m, kind);
}

int pthread_mutex_lock(pthread_mutex_t *m)
{
    filc_mu_touch(m);
    return filc_thr_mu_lock(m);
}

int pthread_mutex_unlock(pthread_mutex_t *m)
{
    filc_mu_touch(m);
    return filc_thr_mu_unlock(m);
}

int pthread_mutex_trylock(pthread_mutex_t *m)
{
    filc_mu_touch(m);
    return filc_thr_mu_trylock(m);
}

int pthread_mutex_destroy(pthread_mutex_t *m)
{
    filc_mu_touch(m);
    return filc_thr_mu_destroy(m);
}

int pthread_once(pthread_once_t *once, void (*fn)(void))
{
    filc_check(once, once, sizeof(pthread_once_t), 1);
    if (!fn)
        return 22;
    filc_check_func(fn, fn);
    if (!filc_thr_once_claim((volatile int *)once))
        return 0;
    fn();
    filc_thr_once_finish((volatile int *)once);
    return 0;
}

int pthread_mutexattr_init(pthread_mutexattr_t *a)
{
    unsigned char *b = (unsigned char *)a;
    int i;

    filc_check(a, a, sizeof(*a), 1);
    for (i = 0; i < (int)sizeof(*a); i++)
        b[i] = 0;
    return 0;
}

int pthread_mutexattr_destroy(pthread_mutexattr_t *a)
{
    filc_check(a, a, sizeof(*a), 1);
    return 0;
}

int pthread_mutexattr_settype(pthread_mutexattr_t *a, int type)
{
    unsigned char *b = (unsigned char *)a;

    filc_check(a, a, sizeof(*a), 1);
    if (type != 0 && type != 1 && type != 2)
        return 22;
    b[0] = (unsigned char)type;
    b[1] = 0;
    b[2] = 0;
    b[3] = 0;
    return 0;
}

int pthread_mutexattr_gettype(const pthread_mutexattr_t *a, int *type)
{
    const unsigned char *b = (const unsigned char *)a;

    filc_check((void *)a, (void *)a, sizeof(*a), 0);
    filc_check(type, type, sizeof(*type), 1);
    *type = (int)b[0];
    return 0;
}

int pthread_attr_destroy(pthread_attr_t *a)
{
    filc_check(a, a, sizeof(*a), 1);
    return 0;
}

int pthread_getattr_np(pthread_t thread, pthread_attr_t *a)
{
    filc_check(a, a, sizeof(*a), 1);
    return filc_thr_attr_fill((unsigned long)thread, (unsigned char *)a);
}

int pthread_attr_getstack(const pthread_attr_t *a, void **addr, size_t *size)
{
    const unsigned char *s = (const unsigned char *)a;
    unsigned char *d;
    int i;

    filc_check((void *)a, (void *)a, sizeof(*a), 0);
    filc_check(addr, addr, sizeof(*addr), 1);
    filc_check(size, size, sizeof(*size), 1);
    d = (unsigned char *)addr;
    for (i = 0; i < 8; i++)
        d[i] = s[i];
    d = (unsigned char *)size;
    for (i = 0; i < 8; i++)
        d[i] = s[8 + i];
    return 0;
}

int pthread_kill(pthread_t thread, int sig)
{
    return filc_thr_kill((unsigned long)thread, sig);
}
