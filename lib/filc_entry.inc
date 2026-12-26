/* Included by filc_rt.c. Standard-ABI entries for indirect calls, and
 * the checked strto functions those entries use. */

/* Same-signature entries for indirect calls. The compiler already
 * pushed a capability frame; index 0 is the first pointer argument. */
static void *ent_malloc(size_t n)
{
    void *p = filc_malloc(n);
    filc_set_ret(p);
    return p;
}

static void *ent_aligned_alloc(size_t align, size_t size)
{
    void *p = filc_aligned_alloc(align, size);
    filc_set_ret(p);
    return p;
}

static void *ent_calloc(size_t a, size_t b)
{
    void *p = filc_calloc(a, b);
    filc_set_ret(p);
    return p;
}

static void *ent_realloc(void *p, size_t n)
{
    void *np = filc_realloc(filc_call_get(0), p, n);
    filc_set_ret(np);
    return np;
}

static void ent_free(void *p)
{
    filc_free(filc_call_get(0), p);
}

static void *ent_memcpy(void *d, const void *s, size_t n)
{
    return filc_memcpy(filc_call_get(0), d, filc_call_get(1), (void *)s, n);
}

static void *ent_mempcpy(void *d, const void *s, size_t n)
{
    return filc_mempcpy(filc_call_get(0), d, filc_call_get(1), (void *)s, n);
}

static void *ent_memmove(void *d, const void *s, size_t n)
{
    return filc_memmove(filc_call_get(0), d, filc_call_get(1), (void *)s, n);
}

/* Pointer 0 is the source. Pointer 1 is the destination. */
static void ent_bcopy(const void *s, void *d, size_t n)
{
    filc_bcopy(filc_call_get(0), (void *)s, filc_call_get(1), d, n);
}

static void *ent_memset(void *d, int c, size_t n)
{
    return filc_memset(filc_call_get(0), d, c, n);
}

static size_t ent_strlen(const char *s)
{
    return filc_strlen(filc_call_get(0), s);
}

static int ent_strcmp(const char *a, const char *b)
{
    return filc_strcmp(filc_call_get(0), a, filc_call_get(1), b);
}

static int ent_strncmp(const char *a, const char *b, size_t n)
{
    return filc_strncmp(filc_call_get(0), a, filc_call_get(1), b, n);
}

static char *ent_strchr(const char *s, int c)
{
    return filc_strchr(filc_call_get(0), s, c);
}

static char *ent_strrchr(const char *s, int c)
{
    return filc_strrchr(filc_call_get(0), s, c);
}

static char *ent_strchrnul(const char *s, int c)
{
    return filc_strchrnul(filc_call_get(0), s, c);
}

static char *ent_index(const char *s, int c)
{
    return filc_index(filc_call_get(0), s, c);
}

static char *ent_rindex(const char *s, int c)
{
    return filc_rindex(filc_call_get(0), s, c);
}

static char *ent_strstr(const char *h, const char *n)
{
    return filc_strstr(filc_call_get(0), h, filc_call_get(1), n);
}

static wchar_t *ent_wcschr(const wchar_t *s, wchar_t c)
{
    return filc_wcschr(filc_call_get(0), s, c);
}

static wchar_t *ent_wcsrchr(const wchar_t *s, wchar_t c)
{
    return filc_wcsrchr(filc_call_get(0), s, c);
}

static wchar_t *ent_wcsstr(const wchar_t *h, const wchar_t *n)
{
    return filc_wcsstr(filc_call_get(0), h, filc_call_get(1), n);
}

static wchar_t *ent_wcsdup(const wchar_t *s)
{
    wchar_t *d = filc_wcsdup(filc_call_get(0), s);
    filc_set_ret(d);
    return d;
}

static void *ent_memchr(const void *s, int c, size_t n)
{
    return filc_memchr(filc_call_get(0), s, c, n);
}

static char *ent_strdup(const char *s)
{
    char *d = filc_strdup(filc_call_get(0), s);
    filc_set_ret(d);
    return d;
}

static char *ent_strcpy(char *d, const char *s)
{
    return filc_strcpy(filc_call_get(0), d, filc_call_get(1), s);
}

static char *ent_strncpy(char *d, const char *s, size_t n)
{
    return filc_strncpy(filc_call_get(0), d, filc_call_get(1), s, n);
}

static char *ent_strcat(char *d, const char *s)
{
    return filc_strcat(filc_call_get(0), d, filc_call_get(1), s);
}

static char *ent_strncat(char *d, const char *s, size_t n)
{
    return filc_strncat(filc_call_get(0), d, filc_call_get(1), s, n);
}

static size_t ent_strlcpy(char *d, const char *s, size_t n)
{
    return filc_strlcpy(filc_call_get(0), d, filc_call_get(1), s, n);
}

static size_t ent_strlcat(char *d, const char *s, size_t n)
{
    return filc_strlcat(filc_call_get(0), d, filc_call_get(1), s, n);
}

static size_t ent_strnlen(const char *s, size_t n)
{
    return filc_strnlen(filc_call_get(0), s, n);
}

static size_t ent_wcslen(const wchar_t *s)
{
    return filc_wcslen(filc_call_get(0), s);
}

static size_t ent_wcsnlen(const wchar_t *s, size_t n)
{
    return filc_wcsnlen(filc_call_get(0), s, n);
}

static wchar_t *ent_wcscpy(wchar_t *d, const wchar_t *s)
{
    return filc_wcscpy(filc_call_get(0), d, filc_call_get(1), s);
}

static wchar_t *ent_wcsncpy(wchar_t *d, const wchar_t *s, size_t n)
{
    return filc_wcsncpy(filc_call_get(0), d, filc_call_get(1), s, n);
}

static wchar_t *ent_wcpcpy(wchar_t *d, const wchar_t *s)
{
    return filc_wcpcpy(filc_call_get(0), d, filc_call_get(1), s);
}

static wchar_t *ent_wcpncpy(wchar_t *d, const wchar_t *s, size_t n)
{
    return filc_wcpncpy(filc_call_get(0), d, filc_call_get(1), s, n);
}

static size_t ent_wcslcpy(wchar_t *d, const wchar_t *s, size_t n)
{
    return filc_wcslcpy(filc_call_get(0), d, filc_call_get(1), s, n);
}

static size_t ent_wcslcat(wchar_t *d, const wchar_t *s, size_t n)
{
    return filc_wcslcat(filc_call_get(0), d, filc_call_get(1), s, n);
}

static wchar_t *ent_wcscat(wchar_t *d, const wchar_t *s)
{
    return filc_wcscat(filc_call_get(0), d, filc_call_get(1), s);
}

static wchar_t *ent_wcsncat(wchar_t *d, const wchar_t *s, size_t n)
{
    return filc_wcsncat(filc_call_get(0), d, filc_call_get(1), s, n);
}

static int ent_wcscmp(const wchar_t *a, const wchar_t *b)
{
    return filc_wcscmp(filc_call_get(0), a, filc_call_get(1), b);
}

static int ent_wcsncmp(const wchar_t *a, const wchar_t *b, size_t n)
{
    return filc_wcsncmp(filc_call_get(0), a, filc_call_get(1), b, n);
}

static size_t ent_mbstowcs(wchar_t *d, const char *s, size_t n)
{
    return filc_mbstowcs(filc_call_get(0), d, filc_call_get(1), s, n);
}

static size_t ent_wcstombs(char *d, const wchar_t *s, size_t n)
{
    return filc_wcstombs(filc_call_get(0), d, filc_call_get(1), s, n);
}

static wchar_t *ent_wmemcpy(wchar_t *d, const wchar_t *s, size_t n)
{
    return filc_wmemcpy(filc_call_get(0), d, filc_call_get(1), s, n);
}

static wchar_t *ent_wmemmove(wchar_t *d, const wchar_t *s, size_t n)
{
    return filc_wmemmove(filc_call_get(0), d, filc_call_get(1), s, n);
}

static wchar_t *ent_wmemset(wchar_t *d, wchar_t c, size_t n)
{
    return filc_wmemset(filc_call_get(0), d, c, n);
}

static int ent_wmemcmp(const wchar_t *a, const wchar_t *b, size_t n)
{
    return filc_wmemcmp(filc_call_get(0), a, filc_call_get(1), b, n);
}

static size_t ent_mbsrtowcs(wchar_t *dst, const char **src, size_t len,
    mbstate_t *ps)
{
    return filc_mbsrtowcs(filc_call_get(0), dst, filc_call_get(1), src, len,
        filc_call_get(2), ps);
}

static size_t ent_wcsrtombs(char *dst, const wchar_t **src, size_t len,
    mbstate_t *ps)
{
    return filc_wcsrtombs(filc_call_get(0), dst, filc_call_get(1), src, len,
        filc_call_get(2), ps);
}

static size_t ent_mbsnrtowcs(wchar_t *dst, const char **src, size_t nms,
    size_t len, mbstate_t *ps)
{
    return filc_mbsnrtowcs(filc_call_get(0), dst, filc_call_get(1), src, nms,
        len, filc_call_get(2), ps);
}

static size_t ent_wcsnrtombs(char *dst, const wchar_t **src, size_t nwc,
    size_t len, mbstate_t *ps)
{
    return filc_wcsnrtombs(filc_call_get(0), dst, filc_call_get(1), src, nwc,
        len, filc_call_get(2), ps);
}

static int ent_memcmp(const void *a, const void *b, size_t n)
{
    return filc_memcmp(filc_call_get(0), a, filc_call_get(1), b, n);
}

static int ent_bcmp(const void *a, const void *b, size_t n)
{
    return filc_bcmp(filc_call_get(0), a, filc_call_get(1), b, n);
}

static int ent_ffs(int i)
{
    return filc_ffs(i);
}

static int ent_ffsl(long i)
{
    return filc_ffsl(i);
}

static int ent_ffsll(long long i)
{
    return filc_ffsll(i);
}

static char *ent_strndup(const char *s, size_t n)
{
    char *d = filc_strndup(filc_call_get(0), s, n);
    filc_set_ret(d);
    return d;
}

static char *ent_stpcpy(char *d, const char *s)
{
    return filc_stpcpy(filc_call_get(0), d, filc_call_get(1), s);
}

static char *ent_stpncpy(char *d, const char *s, size_t n)
{
    return filc_stpncpy(filc_call_get(0), d, filc_call_get(1), s, n);
}

static size_t ent_strspn(const char *s, const char *acc)
{
    return filc_strspn(filc_call_get(0), s, filc_call_get(1), acc);
}

static size_t ent_strcspn(const char *s, const char *rej)
{
    return filc_strcspn(filc_call_get(0), s, filc_call_get(1), rej);
}

static char *ent_strpbrk(const char *s, const char *acc)
{
    return filc_strpbrk(filc_call_get(0), s, filc_call_get(1), acc);
}

static size_t ent_wcsspn(const wchar_t *s, const wchar_t *acc)
{
    return filc_wcsspn(filc_call_get(0), s, filc_call_get(1), acc);
}

static size_t ent_wcscspn(const wchar_t *s, const wchar_t *rej)
{
    return filc_wcscspn(filc_call_get(0), s, filc_call_get(1), rej);
}

static wchar_t *ent_wcspbrk(const wchar_t *s, const wchar_t *acc)
{
    return filc_wcspbrk(filc_call_get(0), s, filc_call_get(1), acc);
}

static wchar_t *ent_wmemchr(const wchar_t *s, wchar_t c, size_t n)
{
    return filc_wmemchr(filc_call_get(0), s, c, n);
}

static wchar_t *ent_wcstok(wchar_t *s, const wchar_t *delim, wchar_t **saveptr)
{
    return filc_wcstok(filc_call_get(0), s, filc_call_get(1), delim,
        filc_call_get(2), saveptr);
}

static void *ent_memccpy(void *d, const void *s, int c, size_t n)
{
    return filc_memccpy(filc_call_get(0), d, filc_call_get(1), s, c, n);
}

static void ent_explicit_bzero(void *d, size_t n)
{
    filc_explicit_bzero(filc_call_get(0), d, n);
}

static void ent_bzero(void *d, size_t n)
{
    filc_explicit_bzero(filc_call_get(0), d, n);
}

static char *ent_strtok(char *s, const char *delim)
{
    return filc_strtok(filc_call_get(0), s, filc_call_get(1), delim);
}

static char *ent_strtok_r(char *s, const char *delim, char **saveptr)
{
    return filc_strtok_r(filc_call_get(0), s, filc_call_get(1), delim,
        filc_call_get(2), saveptr);
}

static char *ent_strsep(char **stringp, const char *delim)
{
    return filc_strsep(filc_call_get(0), stringp, filc_call_get(1), delim);
}

static ssize_t ent_read(int fd, void *buf, size_t n)
{
    return filc_read(filc_call_get(0), fd, buf, n);
}

static ssize_t ent_readlink(const char *path, char *buf, size_t bufsiz)
{
    return filc_readlink(filc_call_get(0), path, filc_call_get(1), buf, bufsiz);
}

static ssize_t ent_readlinkat(int dirfd, const char *path, char *buf,
    size_t bufsiz)
{
    return filc_readlinkat(dirfd, filc_call_get(0), path, filc_call_get(1),
        buf, bufsiz);
}

static int ent_gethostname(char *name, size_t len)
{
    return filc_gethostname(filc_call_get(0), name, len);
}

static int ent_getdomainname(char *name, size_t len)
{
    return filc_getdomainname(filc_call_get(0), name, len);
}

static size_t ent_confstr(int name, char *buf, size_t len)
{
    return filc_confstr(name, filc_call_get(0), buf, len);
}

static int ent_uname(struct utsname *buf)
{
    return filc_uname(filc_call_get(0), buf);
}

static int ent_sysinfo(struct sysinfo *info)
{
    return filc_sysinfo(filc_call_get(0), info);
}

static int ent_getrusage(int who, struct rusage *usage)
{
    return filc_getrusage(who, filc_call_get(0), usage);
}

static int ent_getrlimit(int resource, struct rlimit *rlim)
{
    return filc_getrlimit(resource, filc_call_get(0), rlim);
}

static clock_t ent_times(struct tms *buf)
{
    return filc_times(filc_call_get(0), buf);
}

static int ent_gettimeofday(struct timeval *tv, struct timezone *tz)
{
    return filc_gettimeofday(filc_call_get(0), tv, filc_call_get(1), tz);
}

static int ent_clock_gettime(clockid_t clk, struct timespec *tp)
{
    return filc_clock_gettime(clk, filc_call_get(0), tp);
}

static int ent_clock_getres(clockid_t clk, struct timespec *tp)
{
    return filc_clock_getres(clk, filc_call_get(0), tp);
}

static int ent_nanosleep(const struct timespec *req, struct timespec *rem)
{
    return filc_nanosleep(filc_call_get(0), req, filc_call_get(1), rem);
}

static int ent_setrlimit(int resource, const struct rlimit *rlim)
{
    return filc_setrlimit(resource, filc_call_get(0), rlim);
}

static int ent_getitimer(int which, struct itimerval *cur)
{
    return filc_getitimer(which, filc_call_get(0), cur);
}

static int ent_setitimer(int which, const struct itimerval *neu,
    struct itimerval *old)
{
    return filc_setitimer(which, filc_call_get(0), neu, filc_call_get(1), old);
}

static int ent_sched_getaffinity(pid_t pid, size_t cpusetsize, cpu_set_t *mask)
{
    return filc_sched_getaffinity(pid, cpusetsize, filc_call_get(0), mask);
}

static int ent_sched_setaffinity(pid_t pid, size_t cpusetsize,
    const cpu_set_t *mask)
{
    return filc_sched_setaffinity(pid, cpusetsize, filc_call_get(0), mask);
}

static int ent_sigpending(sigset_t *set)
{
    return filc_sigpending(filc_call_get(0), set);
}

static int ent_sigprocmask(int how, const sigset_t *set, sigset_t *old)
{
    return filc_sigprocmask(how, filc_call_get(0), set, filc_call_get(1), old);
}

static int ent_sigemptyset(sigset_t *set)
{
    return filc_sigemptyset(filc_call_get(0), set);
}

static int ent_sigfillset(sigset_t *set)
{
    return filc_sigfillset(filc_call_get(0), set);
}

static int ent_sigaddset(sigset_t *set, int sig)
{
    return filc_sigaddset(filc_call_get(0), set, sig);
}

static int ent_sigdelset(sigset_t *set, int sig)
{
    return filc_sigdelset(filc_call_get(0), set, sig);
}

static int ent_sigismember(const sigset_t *set, int sig)
{
    return filc_sigismember(filc_call_get(0), set, sig);
}

static int ent_sigaltstack(const stack_t *ss, stack_t *old)
{
    return filc_sigaltstack(filc_call_get(0), ss, filc_call_get(1), old);
}

static int ent_sched_getparam(pid_t pid, struct sched_param *param)
{
    return filc_sched_getparam(pid, filc_call_get(0), param);
}

static int ent_sched_setparam(pid_t pid, const struct sched_param *param)
{
    return filc_sched_setparam(pid, filc_call_get(0), param);
}

static int ent_sched_rr_get_interval(pid_t pid, struct timespec *tp)
{
    return filc_sched_rr_get_interval(pid, filc_call_get(0), tp);
}

static int ent_clock_nanosleep(clockid_t clk, int flags,
    const struct timespec *req, struct timespec *rem)
{
    return filc_clock_nanosleep(clk, flags, filc_call_get(0), req,
        filc_call_get(1), rem);
}

static int ent_pipe(int *fds)
{
    return filc_pipe(filc_call_get(0), fds);
}

static int ent_poll(struct pollfd *fds, nfds_t nfds, int timeout)
{
    return filc_poll(filc_call_get(0), fds, nfds, timeout);
}

static int ent_statvfs(const char *path, struct statvfs *buf)
{
    return filc_statvfs(filc_call_get(0), path, filc_call_get(1), buf);
}

static int ent_fstatvfs(int fd, struct statvfs *buf)
{
    return filc_fstatvfs(fd, filc_call_get(0), buf);
}

static int ent_getgroups(int size, gid_t *list)
{
    return filc_getgroups(size, filc_call_get(0), list);
}

static int ent_select(int nfds, fd_set *readfds, fd_set *writefds,
    fd_set *exceptfds, struct timeval *timeout)
{
    return filc_select(nfds, filc_call_get(0), readfds, filc_call_get(1),
        writefds, filc_call_get(2), exceptfds, filc_call_get(3), timeout);
}

static int ent_unlink(const char *path)
{
    return filc_unlink(filc_call_get(0), path);
}

static int ent_rmdir(const char *path)
{
    return filc_rmdir(filc_call_get(0), path);
}

static int ent_mkdir(const char *path, mode_t mode)
{
    return filc_mkdir(filc_call_get(0), path, mode);
}

static int ent_chdir(const char *path)
{
    return filc_chdir(filc_call_get(0), path);
}

static int ent_chmod(const char *path, mode_t mode)
{
    return filc_chmod(filc_call_get(0), path, mode);
}

static int ent_access(const char *path, int mode)
{
    return filc_access(filc_call_get(0), path, mode);
}

static int ent_chown(const char *path, uid_t uid, gid_t gid)
{
    return filc_chown(filc_call_get(0), path, uid, gid);
}

static int ent_symlink(const char *target, const char *linkpath)
{
    return filc_symlink(filc_call_get(0), target, filc_call_get(1), linkpath);
}

static int ent_link(const char *old, const char *newname)
{
    return filc_link(filc_call_get(0), old, filc_call_get(1), newname);
}

static int ent_truncate(const char *path, off_t length)
{
    return filc_truncate(filc_call_get(0), path, length);
}

static int ent_mkstemp(char *template)
{
    return filc_mkstemp(filc_call_get(0), template);
}

static ssize_t ent_readv(int fd, const struct iovec *iov, int iovcnt)
{
    return filc_readv(fd, filc_call_get(0), iov, iovcnt);
}

static ssize_t ent_writev(int fd, const struct iovec *iov, int iovcnt)
{
    return filc_writev(fd, filc_call_get(0), iov, iovcnt);
}

static pid_t ent_waitpid(pid_t pid, int *status, int options)
{
    return filc_waitpid(pid, filc_call_get(0), status, options);
}

static ssize_t ent_getrandom(void *buf, size_t buflen, unsigned int flags)
{
    return filc_getrandom(filc_call_get(0), buf, buflen, flags);
}

static int ent_openat(int dirfd, const char *path, int flags, unsigned mode)
{
    return filc_openat(dirfd, filc_call_get(0), path, flags, mode, 1);
}

static int ent_unlinkat(int dirfd, const char *path, int flags)
{
    return filc_unlinkat(dirfd, filc_call_get(0), path, flags);
}

static int ent_mkdirat(int dirfd, const char *path, mode_t mode)
{
    return filc_mkdirat(dirfd, filc_call_get(0), path, mode);
}

static int ent_symlinkat(const char *target, int dirfd, const char *linkpath)
{
    return filc_symlinkat(filc_call_get(0), target, dirfd, filc_call_get(1),
        linkpath);
}

static int ent_linkat(int olddfd, const char *old, int newdfd,
    const char *newname, int flags)
{
    return filc_linkat(olddfd, filc_call_get(0), old, newdfd, filc_call_get(1),
        newname, flags);
}

static int ent_renameat(int olddfd, const char *old, int newdfd,
    const char *newname)
{
    return filc_renameat(olddfd, filc_call_get(0), old, newdfd, filc_call_get(1),
        newname);
}

static int ent_fchmodat(int dirfd, const char *path, mode_t mode, int flags)
{
    return filc_fchmodat(dirfd, filc_call_get(0), path, mode, flags);
}

static int ent_lchown(const char *path, uid_t uid, gid_t gid)
{
    return filc_lchown(filc_call_get(0), path, uid, gid);
}

static char *ent_mkdtemp(char *template)
{
    return filc_mkdtemp(filc_call_get(0), template);
}

static int ent_futimens(int fd, const struct timespec *times)
{
    return filc_futimens(fd, filc_call_get(0), times);
}

static int ent_utimensat(int dirfd, const char *path,
    const struct timespec *times, int flags)
{
    return filc_utimensat(dirfd, filc_call_get(0), path, filc_call_get(1),
        times, flags);
}

static int ent_fstatat(int dirfd, const char *path, struct stat *buf, int flags)
{
    return filc_fstatat(dirfd, filc_call_get(0), path, filc_call_get(1), buf,
        flags);
}

static int ent_faccessat(int dirfd, const char *path, int mode, int flags)
{
    return filc_faccessat(dirfd, filc_call_get(0), path, mode, flags);
}

static int ent_fchownat(int dirfd, const char *path, uid_t uid, gid_t gid,
    int flags)
{
    return filc_fchownat(dirfd, filc_call_get(0), path, uid, gid, flags);
}

static ssize_t ent_preadv(int fd, const struct iovec *iov, int iovcnt,
    off_t offset)
{
    return filc_preadv(fd, filc_call_get(0), iov, iovcnt, offset);
}

static ssize_t ent_pwritev(int fd, const struct iovec *iov, int iovcnt,
    off_t offset)
{
    return filc_pwritev(fd, filc_call_get(0), iov, iovcnt, offset);
}

static int ent_posix_memalign(void **memptr, size_t alignment, size_t size)
{
    return filc_posix_memalign(filc_call_get(0), memptr, alignment, size);
}

static int ent_getentropy(void *buf, size_t length)
{
    return filc_getentropy(filc_call_get(0), buf, length);
}

static int ent_sigaction(int sig, const struct sigaction *act,
    struct sigaction *old)
{
    return filc_sigaction(sig, filc_call_get(0), act, filc_call_get(1), old);
}

static int ent_pselect(int nfds, fd_set *readfds, fd_set *writefds,
    fd_set *exceptfds, const struct timespec *timeout, const sigset_t *mask)
{
    return filc_pselect(nfds, filc_call_get(0), readfds, filc_call_get(1),
        writefds, filc_call_get(2), exceptfds, filc_call_get(3), timeout,
        filc_call_get(4), mask);
}

static int ent_ppoll(struct pollfd *fds, nfds_t nfds,
    const struct timespec *timeout, const sigset_t *mask)
{
    return filc_ppoll(filc_call_get(0), fds, nfds, filc_call_get(1), timeout,
        filc_call_get(2), mask);
}

static ssize_t ent_write(int fd, const void *buf, size_t n)
{
    return filc_write(filc_call_get(0), fd, buf, n);
}

static ssize_t ent_pread(int fd, void *buf, size_t n, off_t off)
{
    return filc_pread(filc_call_get(0), fd, buf, n, off);
}

static ssize_t ent_pwrite(int fd, const void *buf, size_t n, off_t off)
{
    return filc_pwrite(filc_call_get(0), fd, buf, n, off);
}

static size_t ent_fread(void *ptr, size_t size, size_t nmemb, FILE *stream)
{
    return filc_fread(filc_call_get(0), ptr, size, nmemb, stream);
}

static size_t ent_fwrite(const void *ptr, size_t size, size_t nmemb, FILE *stream)
{
    return filc_fwrite(filc_call_get(0), ptr, size, nmemb, stream);
}

static char *ent_fgets(char *s, int size, FILE *stream)
{
    return filc_fgets(filc_call_get(0), s, size, stream);
}

static wchar_t *ent_fgetws(wchar_t *s, int n, FILE *stream)
{
    return filc_fgetws(filc_call_get(0), s, n, stream);
}

static ssize_t ent_getline(char **lineptr, size_t *n, FILE *stream)
{
    return filc_getline(filc_call_get(0), lineptr, filc_call_get(1), n, stream);
}

static ssize_t ent_getdelim(char **lineptr, size_t *n, int delim, FILE *stream)
{
    return filc_getdelim(filc_call_get(0), lineptr, filc_call_get(1), n,
        delim, stream);
}

static int ent_fgetc(FILE *stream)
{
    return filc_fgetc(stream);
}

static int ent_getc(FILE *stream)
{
    return filc_fgetc(stream);
}

static int ent_getchar(void)
{
    return filc_getchar();
}

static wint_t ent_fgetwc(FILE *stream)
{
    return filc_fgetwc(stream);
}

static wint_t ent_getwc(FILE *stream)
{
    return filc_fgetwc(stream);
}

static wint_t ent_getwchar(void)
{
    return filc_getwchar();
}

static char *ent_getenv(const char *name)
{
    char *r = filc_getenv(filc_call_get(0), name);
    filc_set_ret(r);
    return r;
}

static char *ent_secure_getenv(const char *name)
{
    char *r = filc_secure_getenv(filc_call_get(0), name);
    filc_set_ret(r);
    return r;
}

static int ent_setenv(const char *name, const char *value, int overwrite)
{
    return filc_setenv(filc_call_get(0), name, filc_call_get(1), value, overwrite);
}

static int ent_unsetenv(const char *name)
{
    return filc_unsetenv(filc_call_get(0), name);
}

static int ent_putenv(char *string)
{
    return filc_putenv(filc_call_get(0), string);
}

static int ent_open(const char *path, int flags, unsigned mode)
{
    return filc_open(filc_call_get(0), path, flags, mode, 1);
}

static FILE *ent_fopen(const char *path, const char *mode)
{
    FILE *fp = filc_fopen(filc_call_get(0), path, filc_call_get(1), mode);
    filc_set_ret(NULL);
    return fp;
}

static FILE *ent_freopen(const char *path, const char *mode, FILE *stream)
{
    FILE *fp = filc_freopen(filc_call_get(0), path, filc_call_get(1), mode, stream);
    filc_set_ret(NULL);
    return fp;
}

static FILE *ent_fdopen(int fd, const char *mode)
{
    FILE *fp = filc_fdopen(fd, filc_call_get(0), mode);
    filc_set_ret(NULL);
    return fp;
}

static int ent_puts(const char *s)
{
    return filc_puts(filc_call_get(0), s);
}

static int ent_fputs(const char *s, FILE *stream)
{
    return filc_fputs(filc_call_get(0), s, stream);
}

static int ent_fputws(const wchar_t *s, FILE *stream)
{
    return filc_fputws(filc_call_get(0), s, stream);
}

static int ent_fclose(FILE *stream)
{
    return filc_fclose(stream);
}

static int ent_fflush(FILE *stream)
{
    return filc_fflush(stream);
}

static int ent_close(int fd)
{
    return filc_close(fd);
}

static off_t ent_lseek(int fd, off_t offset, int whence)
{
    return filc_lseek(fd, offset, whence);
}

static void *ent_mmap(void *addr, size_t length, int prot, int flags, int fd,
    off_t offset)
{
    void *p = filc_mmap(addr, length, prot, flags, fd, offset);
    if (p == MAP_FAILED || !p)
        filc_set_ret(NULL);
    else
        filc_set_ret(p);
    return p;
}

static int ent_munmap(void *addr, size_t length)
{
    return filc_munmap(filc_call_get(0), addr, length);
}

static int ent_mprotect(void *addr, size_t length, int prot)
{
    return filc_mprotect(filc_call_get(0), addr, length, prot);
}

/* Variadic caps start after the named pointers. dprintf's fd and
 * snprintf's size are integers, so they are not capabilities.
 * Destination bounds still apply to *sprintf. */
static int ent_printf(const char *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    filc_fmt_indirect(0, fmt, ap, 1);
    r = vprintf(fmt, ap);
    va_end(ap);
    return r;
}

static int ent_fprintf(FILE *stream, const char *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    filc_fmt_indirect(1, fmt, ap, 2);
    r = vfprintf(stream, fmt, ap);
    va_end(ap);
    return r;
}

static int ent_sprintf(char *dst, const char *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    filc_fmt_indirect(1, fmt, ap, 2);
    r = filc_vsprintf(filc_call_get(0), dst, fmt, ap);
    va_end(ap);
    return r;
}

static int ent_snprintf(char *dst, size_t n, const char *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    filc_fmt_indirect(1, fmt, ap, 2);
    r = filc_vsnprintf(filc_call_get(0), dst, n, fmt, ap);
    va_end(ap);
    return r;
}

static int ent_dprintf(int fd, const char *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    filc_fmt_indirect(0, fmt, ap, 1);
    r = vdprintf(fd, fmt, ap);
    va_end(ap);
    return r;
}

static int ent_vprintf(const char *fmt, va_list ap)
{
    filc_fmt_begin(filc_call_get(0), fmt);
    filc_vprint(filc_call_get(1), ap);
    return vprintf(fmt, ap);
}

static int ent_vdprintf(int fd, const char *fmt, va_list ap)
{
    /* fd is not a capability. The format is cap 0 and the va_list is cap 1. */
    filc_fmt_begin(filc_call_get(0), fmt);
    filc_vprint(filc_call_get(1), ap);
    return vdprintf(fd, fmt, ap);
}

static int ent_vfprintf(FILE *stream, const char *fmt, va_list ap)
{
    filc_fmt_begin(filc_call_get(1), fmt);
    filc_vprint(filc_call_get(2), ap);
    return vfprintf(stream, fmt, ap);
}

static int ent_vsprintf(char *dst, const char *fmt, va_list ap)
{
    filc_fmt_begin(filc_call_get(1), fmt);
    filc_vprint(filc_call_get(2), ap);
    return filc_vsprintf(filc_call_get(0), dst, fmt, ap);
}

static int ent_vsnprintf(char *dst, size_t n, const char *fmt, va_list ap)
{
    filc_fmt_begin(filc_call_get(1), fmt);
    filc_vprint(filc_call_get(2), ap);
    return filc_vsnprintf(filc_call_get(0), dst, n, fmt, ap);
}

static int ent_wprintf(const wchar_t *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    filc_wfmt_indirect(0, fmt, ap, 1);
    r = vwprintf(fmt, ap);
    va_end(ap);
    return r;
}

static int ent_fwprintf(FILE *stream, const wchar_t *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    filc_wfmt_indirect(1, fmt, ap, 2);
    r = vfwprintf(stream, fmt, ap);
    va_end(ap);
    return r;
}

static int ent_swprintf(wchar_t *dst, size_t n, const wchar_t *fmt, ...)
{
    va_list ap;
    int r;
    va_start(ap, fmt);
    filc_wfmt_indirect(1, fmt, ap, 2);
    r = filc_vswprintf(filc_call_get(0), dst, n, fmt, ap);
    va_end(ap);
    return r;
}

static int ent_vwprintf(const wchar_t *fmt, va_list ap)
{
    filc_wfmt_begin(filc_call_get(0), fmt);
    filc_vprint(filc_call_get(1), ap);
    return vwprintf(fmt, ap);
}

static int ent_vfwprintf(FILE *stream, const wchar_t *fmt, va_list ap)
{
    filc_wfmt_begin(filc_call_get(1), fmt);
    filc_vprint(filc_call_get(2), ap);
    return vfwprintf(stream, fmt, ap);
}

static int ent_vswprintf(wchar_t *dst, size_t n, const wchar_t *fmt, va_list ap)
{
    filc_wfmt_begin(filc_call_get(1), fmt);
    filc_vprint(filc_call_get(2), ap);
    return filc_vswprintf(filc_call_get(0), dst, n, fmt, ap);
}

static int ent_fputc(int c, FILE *stream)
{
    return filc_fputc(c, stream);
}

static int ent_putchar(int c)
{
    return filc_putchar(c);
}

static int ent_putc(int c, FILE *stream)
{
    return filc_fputc(c, stream);
}

static wint_t ent_fputwc(wchar_t wc, FILE *stream)
{
    return filc_fputwc(wc, stream);
}

static wint_t ent_putwc(wchar_t wc, FILE *stream)
{
    return filc_fputwc(wc, stream);
}

static wint_t ent_putwchar(wchar_t wc)
{
    return filc_putwchar(wc);
}

static size_t ent_mbrtowc(wchar_t *pwc, const char *s, size_t n, mbstate_t *ps)
{
    return filc_mbrtowc(filc_call_get(0), pwc, filc_call_get(1), s, n,
        filc_call_get(2), ps);
}

static size_t ent_wcrtomb(char *s, wchar_t wc, mbstate_t *ps)
{
    return filc_wcrtomb(filc_call_get(0), s, wc, filc_call_get(1), ps);
}

static size_t ent_mbrlen(const char *s, size_t n, mbstate_t *ps)
{
    return filc_mbrlen(filc_call_get(0), s, n, filc_call_get(1), ps);
}

static int ent_mbsinit(const mbstate_t *ps)
{
    return filc_mbsinit(filc_call_get(0), ps);
}

static wint_t ent_ungetwc(wint_t wc, FILE *stream)
{
    return filc_ungetwc(wc, stream);
}

static int ent_ungetc(int c, FILE *stream)
{
    return filc_ungetc(c, stream);
}

static void ent_clearerr(FILE *stream)
{
    filc_clearerr(stream);
}

static int ent_feof(FILE *stream)
{
    return filc_feof(stream);
}

static int ent_ferror(FILE *stream)
{
    return filc_ferror(stream);
}

static int ent_fileno(FILE *stream)
{
    return filc_fileno(stream);
}

static int ent_fseek(FILE *stream, long offset, int whence)
{
    return filc_fseek(stream, offset, whence);
}

static long ent_ftell(FILE *stream)
{
    return filc_ftell(stream);
}

static void ent_rewind(FILE *stream)
{
    filc_rewind(stream);
}

/* Pointer 0 is the FILE*. The fpos_t is pointer 1. */
static int ent_fgetpos(FILE *stream, fpos_t *pos)
{
    return filc_fgetpos(stream, filc_call_get(1), pos);
}

static int ent_fsetpos(FILE *stream, const fpos_t *pos)
{
    return filc_fsetpos(stream, filc_call_get(1), pos);
}

static int ent_fseeko(FILE *stream, off_t offset, int whence)
{
    return filc_fseeko(stream, offset, whence);
}

static off_t ent_ftello(FILE *stream)
{
    return filc_ftello(stream);
}

/* Pointer 0 is the FILE*. The buffer is pointer 1. */
static int ent_setvbuf(FILE *stream, char *buf, int mode, size_t size)
{
    return filc_setvbuf(stream, filc_call_get(1), buf, mode, size);
}

static void ent_setbuf(FILE *stream, char *buf)
{
    filc_setbuf(stream, filc_call_get(1), buf);
}

static int ent_remove(const char *path)
{
    return filc_remove(filc_call_get(0), path);
}

static int ent_rename(const char *old, const char *newname)
{
    return filc_rename(filc_call_get(0), old, filc_call_get(1), newname);
}

static int ent_fflush_unlocked(FILE *stream)
{
    return filc_fflush_unlocked(stream);
}

static int ent_fgetc_unlocked(FILE *stream)
{
    return filc_fgetc_unlocked(stream);
}

static int ent_getc_unlocked(FILE *stream)
{
    return filc_fgetc_unlocked(stream);
}

static int ent_getchar_unlocked(void)
{
    return filc_getchar_unlocked();
}

static int ent_fputc_unlocked(int c, FILE *stream)
{
    return filc_fputc_unlocked(c, stream);
}

static int ent_putc_unlocked(int c, FILE *stream)
{
    return filc_fputc_unlocked(c, stream);
}

static int ent_putchar_unlocked(int c)
{
    return filc_putchar_unlocked(c);
}

static void ent_clearerr_unlocked(FILE *stream)
{
    filc_clearerr_unlocked(stream);
}

static int ent_feof_unlocked(FILE *stream)
{
    return filc_feof_unlocked(stream);
}

static int ent_ferror_unlocked(FILE *stream)
{
    return filc_ferror_unlocked(stream);
}

static int ent_fileno_unlocked(FILE *stream)
{
    return filc_fileno_unlocked(stream);
}

static size_t ent_fread_unlocked(void *ptr, size_t size, size_t nmemb,
    FILE *stream)
{
    return filc_fread_unlocked(filc_call_get(0), ptr, size, nmemb, stream);
}

static size_t ent_fwrite_unlocked(const void *ptr, size_t size, size_t nmemb,
    FILE *stream)
{
    return filc_fwrite_unlocked(filc_call_get(0), ptr, size, nmemb, stream);
}

static void ent_flockfile(FILE *stream)
{
    filc_flockfile(stream);
}

static int ent_ftrylockfile(FILE *stream)
{
    return filc_ftrylockfile(stream);
}

static void ent_funlockfile(FILE *stream)
{
    filc_funlockfile(stream);
}

static wint_t ent_btowc(int c)
{
    return filc_btowc(c);
}

static int ent_wctob(wint_t wc)
{
    return filc_wctob(wc);
}

static wint_t ent_towlower(wint_t wc)
{
    return filc_towlower(wc);
}

static wint_t ent_towupper(wint_t wc)
{
    return filc_towupper(wc);
}

static wint_t ent_towlower_l(wint_t wc, locale_t loc)
{
    return filc_towlower_l(wc, loc);
}

static wint_t ent_towupper_l(wint_t wc, locale_t loc)
{
    return filc_towupper_l(wc, loc);
}

static int ent_iswalnum(wint_t wc) { return filc_iswalnum(wc); }
static int ent_iswalpha(wint_t wc) { return filc_iswalpha(wc); }
static int ent_iswcntrl(wint_t wc) { return filc_iswcntrl(wc); }
static int ent_iswdigit(wint_t wc) { return filc_iswdigit(wc); }
static int ent_iswgraph(wint_t wc) { return filc_iswgraph(wc); }
static int ent_iswlower(wint_t wc) { return filc_iswlower(wc); }
static int ent_iswprint(wint_t wc) { return filc_iswprint(wc); }
static int ent_iswpunct(wint_t wc) { return filc_iswpunct(wc); }
static int ent_iswspace(wint_t wc) { return filc_iswspace(wc); }
static int ent_iswupper(wint_t wc) { return filc_iswupper(wc); }
static int ent_iswxdigit(wint_t wc) { return filc_iswxdigit(wc); }
static int ent_iswblank(wint_t wc) { return filc_iswblank(wc); }
static int ent_iswalnum_l(wint_t wc, locale_t loc)
{
    return filc_iswalnum_l(wc, loc);
}
static int ent_iswalpha_l(wint_t wc, locale_t loc)
{
    return filc_iswalpha_l(wc, loc);
}
static int ent_iswcntrl_l(wint_t wc, locale_t loc)
{
    return filc_iswcntrl_l(wc, loc);
}
static int ent_iswdigit_l(wint_t wc, locale_t loc)
{
    return filc_iswdigit_l(wc, loc);
}
static int ent_iswgraph_l(wint_t wc, locale_t loc)
{
    return filc_iswgraph_l(wc, loc);
}
static int ent_iswlower_l(wint_t wc, locale_t loc)
{
    return filc_iswlower_l(wc, loc);
}
static int ent_iswprint_l(wint_t wc, locale_t loc)
{
    return filc_iswprint_l(wc, loc);
}
static int ent_iswpunct_l(wint_t wc, locale_t loc)
{
    return filc_iswpunct_l(wc, loc);
}
static int ent_iswspace_l(wint_t wc, locale_t loc)
{
    return filc_iswspace_l(wc, loc);
}
static int ent_iswupper_l(wint_t wc, locale_t loc)
{
    return filc_iswupper_l(wc, loc);
}
static int ent_iswxdigit_l(wint_t wc, locale_t loc)
{
    return filc_iswxdigit_l(wc, loc);
}
static int ent_iswblank_l(wint_t wc, locale_t loc)
{
    return filc_iswblank_l(wc, loc);
}

static wctype_t ent_wctype(const char *property)
{
    return filc_wctype(filc_call_get(0), property);
}

static int ent_iswctype(wint_t wc, wctype_t desc)
{
    return filc_iswctype(wc, desc);
}

static wctrans_t ent_wctrans(const char *property)
{
    return filc_wctrans(filc_call_get(0), property);
}

static wint_t ent_towctrans(wint_t wc, wctrans_t desc)
{
    return filc_towctrans(wc, desc);
}

static wctype_t ent_wctype_l(const char *property, locale_t loc)
{
    return filc_wctype_l(filc_call_get(0), property, loc);
}

static int ent_iswctype_l(wint_t wc, wctype_t desc, locale_t loc)
{
    return filc_iswctype_l(wc, desc, loc);
}

static wctrans_t ent_wctrans_l(const char *property, locale_t loc)
{
    return filc_wctrans_l(filc_call_get(0), property, loc);
}

static wint_t ent_towctrans_l(wint_t wc, wctrans_t desc, locale_t loc)
{
    return filc_towctrans_l(wc, desc, loc);
}

static int ent_mblen(const char *s, size_t n)
{
    return filc_mblen(filc_call_get(0), s, n);
}

static int ent_mbtowc(wchar_t *pwc, const char *s, size_t n)
{
    return filc_mbtowc(filc_call_get(0), pwc, filc_call_get(1), s, n);
}

static int ent_wctomb(char *s, wchar_t wc)
{
    return filc_wctomb(filc_call_get(0), s, wc);
}

static int ent_wcwidth(wchar_t wc)
{
    return filc_wcwidth(wc);
}

static int ent_wcswidth(const wchar_t *s, size_t n)
{
    return filc_wcswidth(filc_call_get(0), s, n);
}

static int ent_wcscoll(const wchar_t *a, const wchar_t *b)
{
    return filc_wcscoll(filc_call_get(0), a, filc_call_get(1), b);
}

static int ent_wcscasecmp(const wchar_t *a, const wchar_t *b)
{
    return filc_wcscasecmp(filc_call_get(0), a, filc_call_get(1), b);
}

static int ent_wcsncasecmp(const wchar_t *a, const wchar_t *b, size_t n)
{
    return filc_wcsncasecmp(filc_call_get(0), a, filc_call_get(1), b, n);
}

static size_t ent_wcsxfrm(wchar_t *dest, const wchar_t *src, size_t n)
{
    return filc_wcsxfrm(filc_call_get(0), dest, filc_call_get(1), src, n);
}

static int ent_wcscoll_l(const wchar_t *a, const wchar_t *b, locale_t loc)
{
    return filc_wcscoll_l(filc_call_get(0), a, filc_call_get(1), b, loc);
}

static int ent_wcscasecmp_l(const wchar_t *a, const wchar_t *b, locale_t loc)
{
    return filc_wcscasecmp_l(filc_call_get(0), a, filc_call_get(1), b, loc);
}

static int ent_wcsncasecmp_l(const wchar_t *a, const wchar_t *b, size_t n,
    locale_t loc)
{
    return filc_wcsncasecmp_l(filc_call_get(0), a, filc_call_get(1), b, n, loc);
}

static size_t ent_wcsxfrm_l(wchar_t *dest, const wchar_t *src, size_t n,
    locale_t loc)
{
    return filc_wcsxfrm_l(filc_call_get(0), dest, filc_call_get(1), src, n, loc);
}

static size_t ent_wcsftime(wchar_t *s, size_t maxsize, const wchar_t *format,
    const struct tm *tp)
{
    return filc_wcsftime(filc_call_get(0), s, maxsize, filc_call_get(1),
        format, filc_call_get(2), tp);
}

static size_t ent_wcsftime_l(wchar_t *s, size_t maxsize, const wchar_t *format,
    const struct tm *tp, locale_t loc)
{
    return filc_wcsftime_l(filc_call_get(0), s, maxsize, filc_call_get(1),
        format, filc_call_get(2), tp, loc);
}

static size_t ent_strftime(char *s, size_t maxsize, const char *format,
    const struct tm *tp)
{
    return filc_strftime(filc_call_get(0), s, maxsize, filc_call_get(1),
        format, filc_call_get(2), tp);
}

static size_t ent_strftime_l(char *s, size_t maxsize, const char *format,
    const struct tm *tp, locale_t loc)
{
    return filc_strftime_l(filc_call_get(0), s, maxsize, filc_call_get(1),
        format, filc_call_get(2), tp, loc);
}

static char *ent_strptime(const char *s, const char *format, struct tm *tp)
{
    return filc_strptime(filc_call_get(0), s, filc_call_get(1), format,
        filc_call_get(2), tp);
}

static char *ent_strptime_l(const char *s, const char *format, struct tm *tp,
    locale_t loc)
{
    return filc_strptime_l(filc_call_get(0), s, filc_call_get(1), format,
        filc_call_get(2), tp, loc);
}

static struct tm *ent_gmtime_r(const time_t *timer, struct tm *tp)
{
    return filc_gmtime_r(filc_call_get(0), timer, filc_call_get(1), tp);
}

static struct tm *ent_localtime_r(const time_t *timer, struct tm *tp)
{
    return filc_localtime_r(filc_call_get(0), timer, filc_call_get(1), tp);
}

static char *ent_asctime_r(const struct tm *tp, char *buf)
{
    return filc_asctime_r(filc_call_get(0), tp, filc_call_get(1), buf);
}

static char *ent_ctime_r(const time_t *timer, char *buf)
{
    return filc_ctime_r(filc_call_get(0), timer, filc_call_get(1), buf);
}

static struct tm *ent_gmtime(const time_t *timer)
{
    return filc_gmtime(filc_call_get(0), timer);
}

static struct tm *ent_localtime(const time_t *timer)
{
    return filc_localtime(filc_call_get(0), timer);
}

static char *ent_asctime(const struct tm *tp)
{
    return filc_asctime(filc_call_get(0), tp);
}

static char *ent_ctime(const time_t *timer)
{
    return filc_ctime(filc_call_get(0), timer);
}

static time_t ent_mktime(struct tm *tp)
{
    return filc_mktime(filc_call_get(0), tp);
}

static time_t ent_time(time_t *timer)
{
    return filc_time(filc_call_get(0), timer);
}

static time_t ent_timegm(struct tm *tp)
{
    return filc_timegm(filc_call_get(0), tp);
}

static int ent_strcoll(const char *a, const char *b)
{
    return filc_strcoll(filc_call_get(0), a, filc_call_get(1), b);
}

static size_t ent_strxfrm(char *dest, const char *src, size_t n)
{
    return filc_strxfrm(filc_call_get(0), dest, filc_call_get(1), src, n);
}

static int ent_strcoll_l(const char *a, const char *b, locale_t loc)
{
    return filc_strcoll_l(filc_call_get(0), a, filc_call_get(1), b, loc);
}

static size_t ent_strxfrm_l(char *dest, const char *src, size_t n,
    locale_t loc)
{
    return filc_strxfrm_l(filc_call_get(0), dest, filc_call_get(1), src, n,
        loc);
}

static void ent_perror(const char *s)
{
    if (s)
        filc_strlen(filc_call_get(0), s);
    perror(s);
}

static void ent_qsort(void *base, size_t nmemb, size_t size, filc_cmp_fn compar)
{
    filc_qsort(filc_call_get(0), base, nmemb, size, filc_call_get(1), compar);
}

static void *ent_bsearch(const void *key, const void *base, size_t nmemb,
    size_t size, filc_cmp_fn compar)
{
    void *r;
    r = filc_bsearch(filc_call_get(0), key, filc_call_get(1), base,
        nmemb, size, filc_call_get(2), compar);
    filc_set_ret(r ? filc_call_get(1) : NULL);
    return r;
}

static int ent_strcasecmp(const char *a, const char *b)
{
    return filc_strcasecmp(filc_call_get(0), a, filc_call_get(1), b);
}

static int ent_strncasecmp(const char *a, const char *b, size_t n)
{
    return filc_strncasecmp(filc_call_get(0), a, filc_call_get(1), b, n);
}

static int ent_strcasecmp_l(const char *a, const char *b, locale_t loc)
{
    return filc_strcasecmp_l(filc_call_get(0), a, filc_call_get(1), b, loc);
}

static int ent_strncasecmp_l(const char *a, const char *b, size_t n,
    locale_t loc)
{
    return filc_strncasecmp_l(filc_call_get(0), a, filc_call_get(1), b, n, loc);
}

static char *ent_strcasestr(const char *h, const char *n)
{
    return filc_strcasestr(filc_call_get(0), h, filc_call_get(1), n);
}

static void *ent_memmem(const void *hay, size_t hs, const void *needle, size_t ns)
{
    return filc_memmem(filc_call_get(0), hay, hs, filc_call_get(1), needle, ns);
}

static int ent_stat(const char *path, struct stat *buf)
{
    return filc_stat(filc_call_get(0), path, filc_call_get(1), buf);
}

static int ent_lstat(const char *path, struct stat *buf)
{
    return filc_lstat(filc_call_get(0), path, filc_call_get(1), buf);
}

static int ent_fstat(int fd, struct stat *buf)
{
    return filc_fstat(filc_call_get(0), fd, buf);
}

/* libc walks until it sees a terminator. Require that terminator to
 * sit inside the source object, then publish the end pointer as an
 * interior pointer of that same object. */
static void filc_set_end(void *sl, char *e, void *el, char **end)
{
    if (!end)
        return;
    if (!e)
        filc_panic("bad capability");
    filc_check(sl, e, 1, 0);
    filc_store_ptr(el, end, sl, (uintptr_t)e);
}

long filc_strtol(void *sl, const char *s, void *el, char **end, int base)
{
    char *e = NULL;
    long v;
    filc_strlen(sl, s);
    v = strtol(s, end ? &e : NULL, base);
    filc_set_end(sl, e, el, end);
    return v;
}

long long filc_strtoll(void *sl, const char *s, void *el, char **end, int base)
{
    char *e = NULL;
    long long v;
    filc_strlen(sl, s);
    v = strtoll(s, end ? &e : NULL, base);
    filc_set_end(sl, e, el, end);
    return v;
}

unsigned long filc_strtoul(void *sl, const char *s, void *el, char **end,
    int base)
{
    char *e = NULL;
    unsigned long v;
    filc_strlen(sl, s);
    v = strtoul(s, end ? &e : NULL, base);
    filc_set_end(sl, e, el, end);
    return v;
}

unsigned long long filc_strtoull(void *sl, const char *s, void *el, char **end,
    int base)
{
    char *e = NULL;
    unsigned long long v;
    filc_strlen(sl, s);
    v = strtoull(s, end ? &e : NULL, base);
    filc_set_end(sl, e, el, end);
    return v;
}

float filc_strtof(void *sl, const char *s, void *el, char **end)
{
    char *e = NULL;
    float v;
    filc_strlen(sl, s);
    v = strtof(s, end ? &e : NULL);
    filc_set_end(sl, e, el, end);
    return v;
}

double filc_strtod(void *sl, const char *s, void *el, char **end)
{
    char *e = NULL;
    double v;
    filc_strlen(sl, s);
    v = strtod(s, end ? &e : NULL);
    filc_set_end(sl, e, el, end);
    return v;
}

long double filc_strtold(void *sl, const char *s, void *el, char **end)
{
    char *e = NULL;
    long double v;
    filc_strlen(sl, s);
    v = strtold(s, end ? &e : NULL);
    filc_set_end(sl, e, el, end);
    return v;
}

int filc_atoi(void *sl, const char *s)
{
    filc_strlen(sl, s);
    return atoi(s);
}

long filc_atol(void *sl, const char *s)
{
    filc_strlen(sl, s);
    return atol(s);
}

long long filc_atoll(void *sl, const char *s)
{
    filc_strlen(sl, s);
    return atoll(s);
}

double filc_atof(void *sl, const char *s)
{
    filc_strlen(sl, s);
    return atof(s);
}

/* The end pointer is a wchar inside the source, including the
 * terminator when the scan consumes the whole string. */
static void filc_set_wend(void *sl, wchar_t *e, void *el, wchar_t **end)
{
    if (!end)
        return;
    if (!e)
        filc_panic("bad capability");
    filc_check(sl, (void *)e, sizeof(wchar_t), 0);
    filc_store_ptr(el, end, sl, (uintptr_t)e);
}

long filc_wcstol(void *sl, const wchar_t *s, void *el, wchar_t **end, int base)
{
    wchar_t *e = NULL;
    long v;
    filc_wcslen(sl, s);
    v = wcstol(s, end ? &e : NULL, base);
    filc_set_wend(sl, e, el, end);
    return v;
}

long long filc_wcstoll(void *sl, const wchar_t *s, void *el, wchar_t **end,
    int base)
{
    wchar_t *e = NULL;
    long long v;
    filc_wcslen(sl, s);
    v = wcstoll(s, end ? &e : NULL, base);
    filc_set_wend(sl, e, el, end);
    return v;
}

unsigned long filc_wcstoul(void *sl, const wchar_t *s, void *el, wchar_t **end,
    int base)
{
    wchar_t *e = NULL;
    unsigned long v;
    filc_wcslen(sl, s);
    v = wcstoul(s, end ? &e : NULL, base);
    filc_set_wend(sl, e, el, end);
    return v;
}

unsigned long long filc_wcstoull(void *sl, const wchar_t *s, void *el,
    wchar_t **end, int base)
{
    wchar_t *e = NULL;
    unsigned long long v;
    filc_wcslen(sl, s);
    v = wcstoull(s, end ? &e : NULL, base);
    filc_set_wend(sl, e, el, end);
    return v;
}

float filc_wcstof(void *sl, const wchar_t *s, void *el, wchar_t **end)
{
    wchar_t *e = NULL;
    float v;
    filc_wcslen(sl, s);
    v = wcstof(s, end ? &e : NULL);
    filc_set_wend(sl, e, el, end);
    return v;
}

double filc_wcstod(void *sl, const wchar_t *s, void *el, wchar_t **end)
{
    wchar_t *e = NULL;
    double v;
    filc_wcslen(sl, s);
    v = wcstod(s, end ? &e : NULL);
    filc_set_wend(sl, e, el, end);
    return v;
}

long double filc_wcstold(void *sl, const wchar_t *s, void *el, wchar_t **end)
{
    wchar_t *e = NULL;
    long double v;
    filc_wcslen(sl, s);
    v = wcstold(s, end ? &e : NULL);
    filc_set_wend(sl, e, el, end);
    return v;
}

/* Locale stays opaque bits. glibc's wide *_l scans dereference it,
 * so LC_GLOBAL_LOCALE is the plain global-locale call instead. */
long filc_wcstol_l(void *sl, const wchar_t *s, void *el, wchar_t **end,
    int base, locale_t loc)
{
    wchar_t *e = NULL;
    long v;
    filc_wcslen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = wcstol(s, end ? &e : NULL, base);
    else
        v = wcstol_l(s, end ? &e : NULL, base, loc);
    filc_set_wend(sl, e, el, end);
    return v;
}

long long filc_wcstoll_l(void *sl, const wchar_t *s, void *el, wchar_t **end,
    int base, locale_t loc)
{
    wchar_t *e = NULL;
    long long v;
    filc_wcslen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = wcstoll(s, end ? &e : NULL, base);
    else
        v = wcstoll_l(s, end ? &e : NULL, base, loc);
    filc_set_wend(sl, e, el, end);
    return v;
}

unsigned long filc_wcstoul_l(void *sl, const wchar_t *s, void *el, wchar_t **end,
    int base, locale_t loc)
{
    wchar_t *e = NULL;
    unsigned long v;
    filc_wcslen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = wcstoul(s, end ? &e : NULL, base);
    else
        v = wcstoul_l(s, end ? &e : NULL, base, loc);
    filc_set_wend(sl, e, el, end);
    return v;
}

unsigned long long filc_wcstoull_l(void *sl, const wchar_t *s, void *el,
    wchar_t **end, int base, locale_t loc)
{
    wchar_t *e = NULL;
    unsigned long long v;
    filc_wcslen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = wcstoull(s, end ? &e : NULL, base);
    else
        v = wcstoull_l(s, end ? &e : NULL, base, loc);
    filc_set_wend(sl, e, el, end);
    return v;
}

float filc_wcstof_l(void *sl, const wchar_t *s, void *el, wchar_t **end,
    locale_t loc)
{
    wchar_t *e = NULL;
    float v;
    filc_wcslen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = wcstof(s, end ? &e : NULL);
    else
        v = wcstof_l(s, end ? &e : NULL, loc);
    filc_set_wend(sl, e, el, end);
    return v;
}

double filc_wcstod_l(void *sl, const wchar_t *s, void *el, wchar_t **end,
    locale_t loc)
{
    wchar_t *e = NULL;
    double v;
    filc_wcslen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = wcstod(s, end ? &e : NULL);
    else
        v = wcstod_l(s, end ? &e : NULL, loc);
    filc_set_wend(sl, e, el, end);
    return v;
}

long double filc_wcstold_l(void *sl, const wchar_t *s, void *el, wchar_t **end,
    locale_t loc)
{
    wchar_t *e = NULL;
    long double v;
    filc_wcslen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = wcstold(s, end ? &e : NULL);
    else
        v = wcstold_l(s, end ? &e : NULL, loc);
    filc_set_wend(sl, e, el, end);
    return v;
}

/* Locale stays opaque bits. glibc's byte *_l scans dereference it,
 * so LC_GLOBAL_LOCALE is the plain global-locale call instead. */
long filc_strtol_l(void *sl, const char *s, void *el, char **end, int base,
    locale_t loc)
{
    char *e = NULL;
    long v;
    filc_strlen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = strtol(s, end ? &e : NULL, base);
    else
        v = strtol_l(s, end ? &e : NULL, base, loc);
    filc_set_end(sl, e, el, end);
    return v;
}

long long filc_strtoll_l(void *sl, const char *s, void *el, char **end,
    int base, locale_t loc)
{
    char *e = NULL;
    long long v;
    filc_strlen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = strtoll(s, end ? &e : NULL, base);
    else
        v = strtoll_l(s, end ? &e : NULL, base, loc);
    filc_set_end(sl, e, el, end);
    return v;
}

unsigned long filc_strtoul_l(void *sl, const char *s, void *el, char **end,
    int base, locale_t loc)
{
    char *e = NULL;
    unsigned long v;
    filc_strlen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = strtoul(s, end ? &e : NULL, base);
    else
        v = strtoul_l(s, end ? &e : NULL, base, loc);
    filc_set_end(sl, e, el, end);
    return v;
}

unsigned long long filc_strtoull_l(void *sl, const char *s, void *el, char **end,
    int base, locale_t loc)
{
    char *e = NULL;
    unsigned long long v;
    filc_strlen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = strtoull(s, end ? &e : NULL, base);
    else
        v = strtoull_l(s, end ? &e : NULL, base, loc);
    filc_set_end(sl, e, el, end);
    return v;
}

float filc_strtof_l(void *sl, const char *s, void *el, char **end, locale_t loc)
{
    char *e = NULL;
    float v;
    filc_strlen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = strtof(s, end ? &e : NULL);
    else
        v = strtof_l(s, end ? &e : NULL, loc);
    filc_set_end(sl, e, el, end);
    return v;
}

double filc_strtod_l(void *sl, const char *s, void *el, char **end, locale_t loc)
{
    char *e = NULL;
    double v;
    filc_strlen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = strtod(s, end ? &e : NULL);
    else
        v = strtod_l(s, end ? &e : NULL, loc);
    filc_set_end(sl, e, el, end);
    return v;
}

long double filc_strtold_l(void *sl, const char *s, void *el, char **end,
    locale_t loc)
{
    char *e = NULL;
    long double v;
    filc_strlen(sl, s);
    if (loc == LC_GLOBAL_LOCALE)
        v = strtold(s, end ? &e : NULL);
    else
        v = strtold_l(s, end ? &e : NULL, loc);
    filc_set_end(sl, e, el, end);
    return v;
}

intmax_t filc_strtoimax(void *sl, const char *s, void *el, char **end, int base)
{
    char *e = NULL;
    intmax_t v;
    filc_strlen(sl, s);
    v = strtoimax(s, end ? &e : NULL, base);
    filc_set_end(sl, e, el, end);
    return v;
}

uintmax_t filc_strtoumax(void *sl, const char *s, void *el, char **end, int base)
{
    char *e = NULL;
    uintmax_t v;
    filc_strlen(sl, s);
    v = strtoumax(s, end ? &e : NULL, base);
    filc_set_end(sl, e, el, end);
    return v;
}

intmax_t filc_wcstoimax(void *sl, const wchar_t *s, void *el, wchar_t **end,
    int base)
{
    wchar_t *e = NULL;
    intmax_t v;
    filc_wcslen(sl, s);
    v = wcstoimax(s, end ? &e : NULL, base);
    filc_set_wend(sl, e, el, end);
    return v;
}

uintmax_t filc_wcstoumax(void *sl, const wchar_t *s, void *el, wchar_t **end,
    int base)
{
    wchar_t *e = NULL;
    uintmax_t v;
    filc_wcslen(sl, s);
    v = wcstoumax(s, end ? &e : NULL, base);
    filc_set_wend(sl, e, el, end);
    return v;
}

static long ent_strtol(const char *s, char **end, int base)
{
    return filc_strtol(filc_call_get(0), s, filc_call_get(1), end, base);
}

static long long ent_strtoll(const char *s, char **end, int base)
{
    return filc_strtoll(filc_call_get(0), s, filc_call_get(1), end, base);
}

static unsigned long ent_strtoul(const char *s, char **end, int base)
{
    return filc_strtoul(filc_call_get(0), s, filc_call_get(1), end, base);
}

static unsigned long long ent_strtoull(const char *s, char **end, int base)
{
    return filc_strtoull(filc_call_get(0), s, filc_call_get(1), end, base);
}

static float ent_strtof(const char *s, char **end)
{
    return filc_strtof(filc_call_get(0), s, filc_call_get(1), end);
}

static double ent_strtod(const char *s, char **end)
{
    return filc_strtod(filc_call_get(0), s, filc_call_get(1), end);
}

static long double ent_strtold(const char *s, char **end)
{
    return filc_strtold(filc_call_get(0), s, filc_call_get(1), end);
}

static int ent_atoi(const char *s)
{
    return filc_atoi(filc_call_get(0), s);
}

static long ent_atol(const char *s)
{
    return filc_atol(filc_call_get(0), s);
}

static long long ent_atoll(const char *s)
{
    return filc_atoll(filc_call_get(0), s);
}

static double ent_atof(const char *s)
{
    return filc_atof(filc_call_get(0), s);
}

static long ent_wcstol(const wchar_t *s, wchar_t **end, int base)
{
    return filc_wcstol(filc_call_get(0), s, filc_call_get(1), end, base);
}

static long long ent_wcstoll(const wchar_t *s, wchar_t **end, int base)
{
    return filc_wcstoll(filc_call_get(0), s, filc_call_get(1), end, base);
}

static unsigned long ent_wcstoul(const wchar_t *s, wchar_t **end, int base)
{
    return filc_wcstoul(filc_call_get(0), s, filc_call_get(1), end, base);
}

static unsigned long long ent_wcstoull(const wchar_t *s, wchar_t **end, int base)
{
    return filc_wcstoull(filc_call_get(0), s, filc_call_get(1), end, base);
}

static float ent_wcstof(const wchar_t *s, wchar_t **end)
{
    return filc_wcstof(filc_call_get(0), s, filc_call_get(1), end);
}

static double ent_wcstod(const wchar_t *s, wchar_t **end)
{
    return filc_wcstod(filc_call_get(0), s, filc_call_get(1), end);
}

static long double ent_wcstold(const wchar_t *s, wchar_t **end)
{
    return filc_wcstold(filc_call_get(0), s, filc_call_get(1), end);
}

static long ent_wcstol_l(const wchar_t *s, wchar_t **end, int base, locale_t loc)
{
    return filc_wcstol_l(filc_call_get(0), s, filc_call_get(1), end, base, loc);
}

static long long ent_wcstoll_l(const wchar_t *s, wchar_t **end, int base,
    locale_t loc)
{
    return filc_wcstoll_l(filc_call_get(0), s, filc_call_get(1), end, base, loc);
}

static unsigned long ent_wcstoul_l(const wchar_t *s, wchar_t **end, int base,
    locale_t loc)
{
    return filc_wcstoul_l(filc_call_get(0), s, filc_call_get(1), end, base, loc);
}

static unsigned long long ent_wcstoull_l(const wchar_t *s, wchar_t **end,
    int base, locale_t loc)
{
    return filc_wcstoull_l(filc_call_get(0), s, filc_call_get(1), end, base, loc);
}

static float ent_wcstof_l(const wchar_t *s, wchar_t **end, locale_t loc)
{
    return filc_wcstof_l(filc_call_get(0), s, filc_call_get(1), end, loc);
}

static double ent_wcstod_l(const wchar_t *s, wchar_t **end, locale_t loc)
{
    return filc_wcstod_l(filc_call_get(0), s, filc_call_get(1), end, loc);
}

static long double ent_wcstold_l(const wchar_t *s, wchar_t **end, locale_t loc)
{
    return filc_wcstold_l(filc_call_get(0), s, filc_call_get(1), end, loc);
}

static long ent_strtol_l(const char *s, char **end, int base, locale_t loc)
{
    return filc_strtol_l(filc_call_get(0), s, filc_call_get(1), end, base, loc);
}

static long long ent_strtoll_l(const char *s, char **end, int base, locale_t loc)
{
    return filc_strtoll_l(filc_call_get(0), s, filc_call_get(1), end, base, loc);
}

static unsigned long ent_strtoul_l(const char *s, char **end, int base,
    locale_t loc)
{
    return filc_strtoul_l(filc_call_get(0), s, filc_call_get(1), end, base, loc);
}

static unsigned long long ent_strtoull_l(const char *s, char **end, int base,
    locale_t loc)
{
    return filc_strtoull_l(filc_call_get(0), s, filc_call_get(1), end, base, loc);
}

static float ent_strtof_l(const char *s, char **end, locale_t loc)
{
    return filc_strtof_l(filc_call_get(0), s, filc_call_get(1), end, loc);
}

static double ent_strtod_l(const char *s, char **end, locale_t loc)
{
    return filc_strtod_l(filc_call_get(0), s, filc_call_get(1), end, loc);
}

static long double ent_strtold_l(const char *s, char **end, locale_t loc)
{
    return filc_strtold_l(filc_call_get(0), s, filc_call_get(1), end, loc);
}

static intmax_t ent_strtoimax(const char *s, char **end, int base)
{
    return filc_strtoimax(filc_call_get(0), s, filc_call_get(1), end, base);
}

static uintmax_t ent_strtoumax(const char *s, char **end, int base)
{
    return filc_strtoumax(filc_call_get(0), s, filc_call_get(1), end, base);
}

static intmax_t ent_wcstoimax(const wchar_t *s, wchar_t **end, int base)
{
    return filc_wcstoimax(filc_call_get(0), s, filc_call_get(1), end, base);
}

static uintmax_t ent_wcstoumax(const wchar_t *s, wchar_t **end, int base)
{
    return filc_wcstoumax(filc_call_get(0), s, filc_call_get(1), end, base);
}

static char *ent_getcwd(char *buf, size_t size)
{
    return filc_getcwd(filc_call_get(0), buf, size);
}

static char *ent_realpath(const char *path, char *buf)
{
    return filc_realpath(filc_call_get(0), path, filc_call_get(1), buf);
}

static void *ent_dlopen(const char *file, int flags)
{
    return filc_dlopen(filc_call_get(0), file, flags);
}

static void *ent_dlsym(void *handle, const char *name)
{
    return filc_dlsym(filc_call_get(0), handle, filc_call_get(1), name);
}

static int ent_dlclose(void *handle)
{
    return filc_dlclose(filc_call_get(0), handle);
}

static char *ent_dlerror(void)
{
    return filc_dlerror();
}

static char *ent_strerror(int err)
{
    return filc_strerror(err);
}

static char *ent_strsignal(int sig)
{
    return filc_strsignal(sig);
}

static int ent_strerror_r(int err, char *buf, size_t n)
{
    return filc_strerror_r(err, filc_call_get(0), buf, n);
}

static char *ent_strerror_l(int err, locale_t loc)
{
    return filc_strerror_l(err, loc);
}

static void *ent_dlmopen(Lmid_t lmid, const char *file, int flags)
{
    return filc_dlmopen(lmid, filc_call_get(0), file, flags);
}

static void *ent_dlvsym(void *handle, const char *name, const char *version)
{
    return filc_dlvsym(filc_call_get(0), handle, filc_call_get(1), name,
        filc_call_get(2), version);
}

static int ent_dladdr(const void *addr, Dl_info *info)
{
    return filc_dladdr(addr, filc_call_get(1), info);
}

static int ent_dladdr1(const void *addr, Dl_info *info, void **extra, int flags)
{
    return filc_dladdr1(addr, filc_call_get(1), info, filc_call_get(2),
        extra, flags);
}

static int ent_sscanf(const char *s, const char *fmt, ...)
{
    va_list ap, aq;
    int r;
    filc_strlen(filc_call_get(0), s);
    filc_fmt_begin(filc_call_get(1), fmt);
    filc_scan_from_str(filc_call_get(0), s);
    va_start(ap, fmt);
    va_copy(aq, ap);
    filc_scan_va(1, &aq, 2, NULL);
    va_end(aq);
    va_copy(aq, ap);
    r = filc_scan_iexec(aq, 2);
    va_end(aq);
    va_end(ap);
    return r;
}

static int ent_fscanf(FILE *fp, const char *fmt, ...)
{
    va_list ap, aq;
    int r;
    filc_fmt_begin(filc_call_get(1), fmt);
    filc_scan_from_file(fp, 0);
    va_start(ap, fmt);
    va_copy(aq, ap);
    filc_scan_va(1, &aq, 2, NULL);
    va_end(aq);
    va_copy(aq, ap);
    r = filc_scan_iexec(aq, 2);
    va_end(aq);
    va_end(ap);
    return r;
}

static int ent_scanf(const char *fmt, ...)
{
    va_list ap, aq;
    int r;
    filc_fmt_begin(filc_call_get(0), fmt);
    filc_scan_from_file(NULL, 0);
    va_start(ap, fmt);
    va_copy(aq, ap);
    filc_scan_va(1, &aq, 1, NULL);
    va_end(aq);
    va_copy(aq, ap);
    r = filc_scan_iexec(aq, 1);
    va_end(aq);
    va_end(ap);
    return r;
}

static int ent_vsscanf(const char *s, const char *fmt, va_list ap)
{
    filc_strlen(filc_call_get(0), s);
    filc_fmt_begin(filc_call_get(1), fmt);
    filc_scan_from_str(filc_call_get(0), s);
    filc_vscan(filc_call_get(2), ap);
    return filc_scan_vexec(filc_call_get(2), ap);
}

static int ent_vfscanf(FILE *fp, const char *fmt, va_list ap)
{
    filc_fmt_begin(filc_call_get(1), fmt);
    filc_scan_from_file(fp, 0);
    filc_vscan(filc_call_get(2), ap);
    return filc_scan_vexec(filc_call_get(2), ap);
}

static int ent_vscanf(const char *fmt, va_list ap)
{
    filc_fmt_begin(filc_call_get(0), fmt);
    filc_scan_from_file(NULL, 0);
    filc_vscan(filc_call_get(1), ap);
    return filc_scan_vexec(filc_call_get(1), ap);
}

static int ent_wscanf(const wchar_t *fmt, ...)
{
    va_list ap, aq;
    int r;
    filc_wfmt_begin(filc_call_get(0), fmt);
    filc_scan_from_file(NULL, 1);
    va_start(ap, fmt);
    va_copy(aq, ap);
    filc_scan_va(1, &aq, 1, NULL);
    va_end(aq);
    va_copy(aq, ap);
    r = filc_scan_iexec(aq, 1);
    va_end(aq);
    va_end(ap);
    return r;
}

static int ent_fwscanf(FILE *fp, const wchar_t *fmt, ...)
{
    va_list ap, aq;
    int r;
    filc_wfmt_begin(filc_call_get(1), fmt);
    filc_scan_from_file(fp, 1);
    va_start(ap, fmt);
    va_copy(aq, ap);
    filc_scan_va(1, &aq, 2, NULL);
    va_end(aq);
    va_copy(aq, ap);
    r = filc_scan_iexec(aq, 2);
    va_end(aq);
    va_end(ap);
    return r;
}

static int ent_swscanf(const wchar_t *s, const wchar_t *fmt, ...)
{
    va_list ap, aq;
    int r;
    filc_wcslen(filc_call_get(0), s);
    filc_wfmt_begin(filc_call_get(1), fmt);
    filc_scan_from_wstr(filc_call_get(0), s);
    va_start(ap, fmt);
    va_copy(aq, ap);
    filc_scan_va(1, &aq, 2, NULL);
    va_end(aq);
    va_copy(aq, ap);
    r = filc_scan_iexec(aq, 2);
    va_end(aq);
    va_end(ap);
    return r;
}

static int ent_vwscanf(const wchar_t *fmt, va_list ap)
{
    filc_wfmt_begin(filc_call_get(0), fmt);
    filc_scan_from_file(NULL, 1);
    filc_vscan(filc_call_get(1), ap);
    return filc_scan_vexec(filc_call_get(1), ap);
}

static int ent_vfwscanf(FILE *fp, const wchar_t *fmt, va_list ap)
{
    filc_wfmt_begin(filc_call_get(1), fmt);
    filc_scan_from_file(fp, 1);
    filc_vscan(filc_call_get(2), ap);
    return filc_scan_vexec(filc_call_get(2), ap);
}

static int ent_vswscanf(const wchar_t *s, const wchar_t *fmt, va_list ap)
{
    filc_wcslen(filc_call_get(0), s);
    filc_wfmt_begin(filc_call_get(1), fmt);
    filc_scan_from_wstr(filc_call_get(0), s);
    filc_vscan(filc_call_get(2), ap);
    return filc_scan_vexec(filc_call_get(2), ap);
}

static int ent_asprintf(char **strp, const char *fmt, ...)
{
    va_list ap;
    int n;
    va_start(ap, fmt);
    filc_fmt_indirect(1, fmt, ap, 2);
    filc_asprintf_arm(filc_call_get(0), strp);
    n = vasprintf(strp, fmt, ap);
    va_end(ap);
    return filc_asprintf_adopt(n);
}

static int ent_vasprintf(char **strp, const char *fmt, va_list ap)
{
    int n;
    filc_fmt_begin(filc_call_get(1), fmt);
    filc_vprint(filc_call_get(2), ap);
    filc_asprintf_arm(filc_call_get(0), strp);
    n = vasprintf(strp, fmt, ap);
    return filc_asprintf_adopt(n);
}

static char *ent_canonicalize_file_name(const char *path)
{
    return filc_canonicalize_file_name(filc_call_get(0), path);
}

static int ent_mkostemp(char *template, int flags)
{
    return filc_mkostemp(filc_call_get(0), template, flags);
}

static int ent_mkstemps(char *template, int suffixlen)
{
    return filc_mkstemps(filc_call_get(0), template, suffixlen);
}

static int ent_mkostemps(char *template, int suffixlen, int flags)
{
    return filc_mkostemps(filc_call_get(0), template, suffixlen, flags);
}

static int ent_getlogin_r(char *buf, size_t len)
{
    return filc_getlogin_r(filc_call_get(0), buf, len);
}

static int ent_ttyname_r(int fd, char *buf, size_t len)
{
    return filc_ttyname_r(fd, filc_call_get(0), buf, len);
}

static int ent_ptsname_r(int fd, char *buf, size_t len)
{
    return filc_ptsname_r(fd, filc_call_get(0), buf, len);
}

static int ent_execv(const char *path, char *const *argv)
{
    return filc_execv(filc_call_get(0), path, filc_call_get(1), argv);
}

static int ent_execvp(const char *file, char *const *argv)
{
    return filc_execvp(filc_call_get(0), file, filc_call_get(1), argv);
}

static int ent_execve(const char *path, char *const *argv, char *const *envp)
{
    return filc_execve(filc_call_get(0), path, filc_call_get(1), argv,
        filc_call_get(2), envp);
}

static int ent_execvpe(const char *file, char *const *argv, char *const *envp)
{
    return filc_execvpe(filc_call_get(0), file, filc_call_get(1), argv,
        filc_call_get(2), envp);
}

static int ent_fexecve(int fd, char *const *argv, char *const *envp)
{
    return filc_fexecve(fd, filc_call_get(0), argv, filc_call_get(1), envp);
}

static int ent_execveat(int dirfd, const char *path, char *const *argv,
    char *const *envp, int flags)
{
    return filc_execveat(dirfd, filc_call_get(0), path, filc_call_get(1),
        argv, filc_call_get(2), envp, flags);
}

/* __va_arg is instrumented and reads call cap 0 as the va_list.
 * Push a one-entry frame so the caller's argument caps stay put. */
static void *filc_execl_va(va_list *ap, void *base)
{
    void *p;
    filc_call_push();
    filc_call_set(0, base);
    p = va_arg(*ap, void *);
    filc_call_pop();
    return p;
}

/* first is argument 1. The returned cap index is the pointer after
 * the terminating null, which is envp for execle. */
static int filc_execl_argv(char ***out, const char *first, va_list *ap,
    void *base)
{
    int n, cap, max;
    char **argv, **grown;
    const char *s;
    n = 0;
    cap = 1;
    max = 16;
    argv = malloc((size_t)max * sizeof(char *));
    if (!argv)
        filc_panic("out of memory");
    s = first;
    for (;;) {
        if (!s) {
            argv[n] = NULL;
            *out = argv;
            return cap + 1;
        }
        if (n + 1 >= max) {
            if (max > 1000000)
                filc_panic("out of bounds");
            max *= 2;
            grown = realloc(argv, (size_t)max * sizeof(char *));
            if (!grown) {
                free(argv);
                filc_panic("out of memory");
            }
            argv = grown;
        }
        filc_strlen(filc_call_get(cap), s);
        argv[n++] = (char *)s;
        cap++;
        s = filc_execl_va(ap, base);
    }
}

static void *filc_execl_base(va_list *ap)
{
    void *base;
    base = (void *)*ap;
    filc_cover(base, sizeof(va_list), 0);
    return base;
}

static int ent_execl(const char *path, const char *arg, ...)
{
    va_list ap;
    char **argv;
    void *base;
    int r;
    filc_strlen(filc_call_get(0), path);
    va_start(ap, arg);
    base = filc_execl_base(&ap);
    filc_execl_argv(&argv, arg, &ap, base);
    filc_uncover(base);
    va_end(ap);
    r = execv(path, argv);
    free(argv);
    return r;
}

static int ent_execlp(const char *file, const char *arg, ...)
{
    va_list ap;
    char **argv;
    void *base;
    int r;
    filc_strlen(filc_call_get(0), file);
    va_start(ap, arg);
    base = filc_execl_base(&ap);
    filc_execl_argv(&argv, arg, &ap, base);
    filc_uncover(base);
    va_end(ap);
    r = execvp(file, argv);
    free(argv);
    return r;
}

static int ent_execle(const char *path, const char *arg, ...)
{
    va_list ap;
    char **argv;
    char **envp;
    void *base;
    int env_cap, r;
    filc_strlen(filc_call_get(0), path);
    va_start(ap, arg);
    base = filc_execl_base(&ap);
    env_cap = filc_execl_argv(&argv, arg, &ap, base);
    envp = filc_execl_va(&ap, base);
    filc_uncover(base);
    va_end(ap);
    filc_cstr_array(filc_call_get(env_cap), envp, 1);
    r = execve(path, argv, envp);
    free(argv);
    return r;
}

static int ent_system(const char *cmd)
{
    return filc_system(filc_call_get(0), cmd);
}

static FILE *ent_popen(const char *cmd, const char *mode)
{
    return filc_popen(filc_call_get(0), cmd, filc_call_get(1), mode);
}

static int ent_posix_spawn(pid_t *pid, const char *path,
    const posix_spawn_file_actions_t *fa, const posix_spawnattr_t *attr,
    char *const *argv, char *const *envp)
{
    return filc_posix_spawn(filc_call_get(0), pid, filc_call_get(1), path,
        filc_call_get(2), fa, filc_call_get(3), attr, filc_call_get(4), argv,
        filc_call_get(5), envp);
}

static int ent_posix_spawnp(pid_t *pid, const char *file,
    const posix_spawn_file_actions_t *fa, const posix_spawnattr_t *attr,
    char *const *argv, char *const *envp)
{
    return filc_posix_spawnp(filc_call_get(0), pid, filc_call_get(1), file,
        filc_call_get(2), fa, filc_call_get(3), attr, filc_call_get(4), argv,
        filc_call_get(5), envp);
}

