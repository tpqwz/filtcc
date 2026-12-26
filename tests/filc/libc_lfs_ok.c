#define _GNU_SOURCE
#include <stdio.h>
#include <dirent.h>
#include <fcntl.h>
#include <pthread.h>
#include <pwd.h>
#include <sys/ioctl.h>
#include <sys/mman.h>
#include <sys/stat.h>
#include <sys/time.h>
#include <unistd.h>

int main(void)
{
    char path[] = "/tmp/filc_lfs_ok";
    char buf[4];
    struct stat64 st;
    struct timeval tv[2];
    pthread_mutex_t mu;
    int fd, n;
    void *map;
    FILE *fp;
    DIR *dir;
    struct dirent64 *ent;
    struct passwd *pw;
    struct winsize ws;

    unlink(path);
    fd = open64(path, O_RDWR | O_CREAT | O_TRUNC, 0644);
    if (fd < 0)
        return 2;
    if (pwrite64(fd, "abcd", 4, 0) != 4)
        return 3;
    if (pread64(fd, buf, 4, 0) != 4 || buf[0] != 'a' || buf[3] != 'd')
        return 4;
    if (fstat64(fd, &st) != 0 || st.st_size != 4)
        return 5;
    if (ftruncate64(fd, 2) != 0)
        return 6;
    if (fstat64(fd, &st) != 0 || st.st_size != 2)
        return 7;
    if (fcntl64(fd, F_GETFD, 0) < 0)
        return 8;
    if (fchmod(fd, 0644) != 0)
        return 9;
    tv[0].tv_sec = 100;
    tv[0].tv_usec = 0;
    tv[1].tv_sec = 200;
    tv[1].tv_usec = 0;
    if (utimes(path, tv) != 0)
        return 10;
    if (stat64(path, &st) != 0 || st.st_size != 2)
        return 11;
    if (lstat64(path, &st) != 0)
        return 12;
    close(fd);

    fp = fopen64(path, "r");
    if (!fp)
        return 13;
    n = (int)fread(buf, 1, 2, fp);
    fclose(fp);
    if (n != 2 || buf[0] != 'a')
        return 14;

    map = mmap64(0, 4096, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);
    if (map == MAP_FAILED)
        return 15;
    ((char *)map)[0] = 'z';
    if (((char *)map)[0] != 'z')
        return 16;
    if (munmap(map, 4096) != 0)
        return 17;

    dir = opendir("/tmp");
    if (!dir)
        return 18;
    ent = readdir64(dir);
    if (!ent)
        return 19;
    closedir(dir);

    pw = getpwuid(getuid());
    if (!pw || !pw->pw_name || !pw->pw_dir)
        return 20;

    if (pthread_mutex_init(&mu, 0) != 0)
        return 21;
    if (pthread_mutex_trylock(&mu) != 0)
        return 22;
    if (pthread_mutex_trylock(&mu) == 0)
        return 23;
    if (pthread_mutex_unlock(&mu) != 0)
        return 24;
    if (pthread_mutex_destroy(&mu) != 0)
        return 25;

    (void)ioctl(1, TIOCGWINSZ, &ws);

    unlink(path);
    if (write(1, "ok", 2) != 2)
        return 26;
    return 0;
}
