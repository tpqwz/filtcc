/* Loaded with LD_PRELOAD for host -filc tests. After exec, mark the
 * process undumpable so a panic or SIGABRT does not enter a piped
 * core_pattern handler (apport or systemd-coredump). Those handlers
 * hold the dying process until the dump is drained, which stalls a
 * suite of abort tests. The signal is still delivered.
 */
#define _GNU_SOURCE
#include <sys/prctl.h>

__attribute__((constructor)) static void filc_test_nodump(void)
{
    prctl(PR_SET_DUMPABLE, 0);
}
