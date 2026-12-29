/* filc_ptglue.c - hosted -filc calls glibc libpthread through these.
 * -filc -nostdlib keeps the weak bodies in filc_rt.c instead.
 * The nostdlib pthread_create is a different symbol, in filc_libpthread.c.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 */
#define _GNU_SOURCE
#include <pthread.h>
#include <signal.h>

pthread_t filc_host_pthread_self(void)
{
    return pthread_self();
}

int filc_host_pthread_getattr_np(pthread_t thread, pthread_attr_t *attr)
{
    return pthread_getattr_np(thread, attr);
}

int filc_host_pthread_attr_getstack(const pthread_attr_t *attr,
    void **stackaddr, size_t *stacksize)
{
    return pthread_attr_getstack(attr, stackaddr, stacksize);
}

int filc_host_pthread_attr_destroy(pthread_attr_t *attr)
{
    return pthread_attr_destroy(attr);
}

int filc_host_pthread_mutex_lock(pthread_mutex_t *m)
{
    return pthread_mutex_lock(m);
}

int filc_host_pthread_mutex_unlock(pthread_mutex_t *m)
{
    return pthread_mutex_unlock(m);
}

int filc_host_pthread_mutex_init(pthread_mutex_t *m, const pthread_mutexattr_t *a)
{
    return pthread_mutex_init(m, a);
}

int filc_host_pthread_mutexattr_init(pthread_mutexattr_t *a)
{
    return pthread_mutexattr_init(a);
}

int filc_host_pthread_mutexattr_settype(pthread_mutexattr_t *a, int type)
{
    return pthread_mutexattr_settype(a, type);
}

int filc_host_pthread_mutexattr_destroy(pthread_mutexattr_t *a)
{
    return pthread_mutexattr_destroy(a);
}

int filc_host_pthread_once(pthread_once_t *once, void (*fn)(void))
{
    return pthread_once(once, fn);
}

int filc_host_pthread_sigmask(int how, const sigset_t *set, sigset_t *old)
{
    return pthread_sigmask(how, set, old);
}

int filc_host_pthread_kill(pthread_t thread, int sig)
{
    return pthread_kill(thread, sig);
}

static pthread_key_t filc_exit_key;
static int filc_exit_key_ok;

/* The destructor runs when a thread returns, calls pthread_exit, or is
 * cancelled, including threads the host created on its own. */
int filc_host_pthread_exit_init(void (*fn)(void *))
{
    if (pthread_key_create(&filc_exit_key, fn) != 0)
        return -1;
    filc_exit_key_ok = 1;
    return 0;
}

int filc_host_pthread_exit_arm(void *arg)
{
    if (!filc_exit_key_ok)
        return -1;
    return pthread_setspecific(filc_exit_key, arg);
}
