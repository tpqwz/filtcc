/* filc_crt1.c - process entry for -filc -nostdlib.
 *
 * Compiled without -filc. filc_crt.a is searched only when the
 * program left _start undefined, so a program that brings its own
 * entry keeps it and does not run these arrays. The kernel stack
 * is raw. filc_run_init covers argv and envp, then runs
 * .preinit_array and .init_array. main covers them again.
 * .fini_array runs from exit, not from this file: a program that
 * defines _start and calls exit must not pull a second _start.
 *
 * Copyright (c) 2026 TPQWZ
 * LGPL-2.1-or-later, same as the rest of Fil-TCC.
 *
 * The kernel enters with rsp 16-byte aligned:
 *   argc, argv[0..argc-1], NULL, envp[0..], NULL, auxv
 * A C function expects the alignment a call would have left.
 */
asm(
    ".text\n"
    ".globl _start\n"
    "_start:\n"
    "xor %rbp, %rbp\n"
    "mov (%rsp), %rdi\n"
    "lea 8(%rsp), %rsi\n"
    "lea 8(%rsi,%rdi,8), %rdx\n"
    "and $-16, %rsp\n"
    "mov %rdi, %rbx\n"
    "mov %rsi, %r12\n"
    "mov %rdx, %r13\n"
    "call filc_run_init\n"
    "mov %rbx, %rdi\n"
    "mov %r12, %rsi\n"
    "mov %r13, %rdx\n"
    "call main\n"
    "mov %eax, %edi\n"
    "call exit\n"
);
