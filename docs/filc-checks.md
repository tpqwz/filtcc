# What `-filc` checks

The landing page is [`README.md`](../README.md).

Direct and indirect calls to a large subset of libc are checked:
strings, memory, stdio, wide and multibyte conversion, `malloc`,
`dlopen` and the related functions, `aligned_alloc`, and the numeric conversions that
the tests cover. Direct `printf`, `vprintf`, and a call through a
function pointer check a positional `%N$` argument and treat a `.*`
precision as that many bytes. A negative precision checks the whole
string. `sscanf`, `vsscanf`, and a call through a function pointer
check a positional `%N$` destination the same way. `%N$*` stores
nothing. `%p` stores one pointer. A scanset with a width stores
that many bytes plus a NUL. `%ms` and `%m[...]` copy a
NUL-terminated filc string. `%mc` copies an exact byte count.
A `%s` without a width, a scanset with no width, and a wide
`%m` store into the destination, or into a filc object for `%m`,
and panic if the field does not fit. `asprintf` and `vasprintf`
check the format the same way as `printf`, require a writable
`char **`, and copy the glibc buffer into a filc string. `canonicalize_file_name` does the same
for a path. `mkostemp`, `mkstemps`, and `mkostemps` check a writable
template. `getlogin_r`, `ttyname_r`, and `ptsname_r` check `buflen`
writable bytes. `execv`, `execvp`, `execve`, `execvpe`, `fexecve`,
and `execveat` check a terminated path and a NULL-terminated list
of terminated strings. `execl`, `execlp`, and `execle` check the
path and each string argument. A null `envp` is inherited. A null
`argv` panics. `system` checks a command string. A null command
asks whether a shell exists. `popen` checks the command and the
mode. `posix_spawn` and `posix_spawnp` check the path, `argv`, and
`envp`, and any pid, file-actions, or attributes pointer that is set. The tests are `tests/filc/`. They are not part of `make test`.

`fork`, `vfork`, the socket calls, and the directory calls are ordinary
checked calls. Under `-filc -nostdlib` they use the freestanding
bodies. `vfork` does not push a call frame: the parent stays inside
the syscall until the child exits. Hosted `-filc` still calls the host
libc for those names. Threads stay ordinary libc: the collector stops them, and
`tests/filc/gc_pause.c` and `gc_mt.c` use them. A thread that returns,
calls `pthread_exit`, or is cancelled leaves the collector's list, and
the collector drops any thread the kernel reports as gone
(`tests/filc/rt_mt_exit.c`). Any other library you
did not compile with `-filc` stays unchecked. An unchecked callee does
not publish a capability for a pointer it returns.

The compiler omits `filc_check` when the access is a direct reference
to a local or a registered global and the range lies inside that
object. A write to a read-only object is still checked.
`filc_store_ptr` checks a pointer store itself. A pointer load that
was not proven uses `filc_load_ptr`, which checks the slot and returns
its capability. Integer and floating locals are registered when their
address is taken. `filc_untrack_below` runs at labels only when the
function can move the stack pointer.
