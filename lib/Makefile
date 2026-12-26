#
# Tiny C Compiler Makefile for libtcc1.a
#

TOP = ..
include $(TOP)/Makefile
VPATH = $(TOPSRC)/lib $(TOPSRC)/win32/lib
T = $(or $(CROSS_TARGET),$(NATIVE_TARGET),unknown)
X = $(if $(CROSS_TARGET),$(CROSS_TARGET)-)
XCFG = $(or $(findstring -win,$T),-unx)
S = $(if $(findstring yes,$(SILENT)),@$(info * $@))

TCC = $(TOP)/$(X)tcc$(EXESUF)
XTCC ?= $(TOP)/$(X)tcc$(EXESUF)
XCC = $(XTCC)
XAR = $(XTCC) -ar
XFLAGS-unx = -B$(TOPSRC)
XFLAGS-win = -B$(TOPSRC)/win32 -I$(TOPSRC)/include
XFLAGS = $(XFLAGS$(XCFG))
BFLAGS = -bt

# in order to use gcc, type: make <target>-libtcc1-usegcc=yes
arm-libtcc1-usegcc ?= no

# This makes bounds checking 40%..60% faster.
#x86_64-libtcc1-usegcc=yes
#i386-libtcc1-usegcc=yes

ifeq "$($(T)-libtcc1-usegcc)" "yes"
 XCC = $(CC)
 XAR = $(AR)
 XFLAGS = $(CFLAGS) -fPIC -fno-omit-frame-pointer -Wno-unused-function -Wno-unused-variable
 BFLAGS = $(if $(CONFIG_dwarf),-gdwarf,-gstabs)
endif

XFLAGS += -I$(TOP)

I386_O = libtcc1.o $(COMMON_O)
X86_64_O = libtcc1.o $(COMMON_O)
ARM_O = libtcc1.o armeabi.o armflush.o $(COMMON_O)
ARM64_O = lib-arm64.o $(COMMON_O)
RISCV64_O = lib-arm64.o $(COMMON_O)
COMMON_O = stdatomic.o atomic.o builtin.o alloca.o alloca-bt.o
WIN_O = crt1.o crt1w.o wincrt1.o wincrt1w.o dllcrt1.o dllmain.o winex.o
LIN_O = dsohandle.o
OSX_O =

# backtrace/bcheck/run only for native compiler
Nat = $(if $X,no,)
Cbt = $(Nat)$(subst yes,,$(CONFIG_backtrace))
Cbc = $(Cbt)$(subst yes,,$(CONFIG_bcheck))

$(Nat)COMMON_O += runmain.o tcov.o
# -filc runtime is x86_64 System V Linux. T is x86_64 there. macOS is
# x86_64-osx and Windows is x86_64-win32, so those builds stay plain.
ifeq ($(X)$(T),x86_64)
COMMON_O += filc_rt.o filc_host.o filc_crt1.o filc_dlglue.o filc_ptglue.o filc_ioglue.o filc_so.o
endif
$(Cbt)COMMON_O += bt-exe.o bt-log.o
$(Cbt)WIN_O += bt-dll.o
$(Cbc)COMMON_O += bcheck.o bcheck_run.o

# not in libtcc1.a
EXTRA_O = runmain.o bt-exe.o bt-dll.o bt-log.o bcheck.o bcheck_run.o filc_rt.o filc_host.o filc_crt1.o filc_dlglue.o filc_ptglue.o filc_ioglue.o filc_so.o

OBJ-i386 = $(I386_O) pic86.o $(LIN_O)
OBJ-x86_64 = $(X86_64_O) va_list.o $(LIN_O)
OBJ-x86_64-osx = $(X86_64_O) va_list.o $(OSX_O)
OBJ-i386-win32 = $(I386_O) chkstk.o $(WIN_O)
OBJ-x86_64-win32 = $(X86_64_O) chkstk.o $(WIN_O)
OBJ-arm64 = $(ARM64_O) armflush.o $(LIN_O)
OBJ-arm64-osx = $(ARM64_O) $(OSX_O)
OBJ-arm64-win32 = $(ARM64_O) chkstk.o $(WIN_O)
OBJ-arm = $(ARM_O) $(LIN_O)
OBJ-arm-fpa = $(OBJ-arm)
OBJ-arm-fpa-ld = $(OBJ-arm)
OBJ-arm-vfp = $(OBJ-arm)
OBJ-arm-eabi = $(OBJ-arm)
OBJ-arm-eabihf = $(OBJ-arm)
OBJ-arm-wince = $(ARM_O) $(WIN_O)
OBJ-riscv64 = $(RISCV64_O) armflush.o $(LIN_O)

OBJ-extra = $(filter $(EXTRA_O),$(OBJ-$T))
OBJ-libtcc1 = $(addprefix $(X),$(filter-out $(OBJ-extra),$(OBJ-$T)))

ALL = $(addprefix $(TOP)/,$(X)libtcc1.a $(OBJ-extra))
# Checked helpers for -filc links. Assembly stays in the plain objects.
ifeq ($(X)$(T),x86_64)
ALL += $(TOP)/libtcc1-filc.a $(TOP)/filc_crt.a $(TOP)/filc_libc.a $(TOP)/filc_libdl.a $(TOP)/filc_libpthread.a
# Assembly cannot be checked by passing -filc. va_list.c can: filc_va_start
# publishes reg_save_area and the overflow cursor before __va_arg runs.
FILC1_C = libtcc1.c stdatomic.c builtin.c dsohandle.c tcov.c va_list.c
FILC1_O = $(FILC1_C:.c=-filc.o)
FILC1_ASM = alloca.o atomic.o alloca-bt.o
endif

all: $(ALL)

$(TOP)/$(X)libtcc1.a : $(OBJ-libtcc1) $(TCC)
	$S$(XAR) rcs $@ $(OBJ-libtcc1)

ifeq ($(X)$(T),x86_64)
$(TOP)/libtcc1-filc.a : $(FILC1_O) $(FILC1_ASM) $(TCC)
	$S$(XAR) rcs $@ $(FILC1_O) $(FILC1_ASM)

$(TOP)/filc_crt.a : $(TOP)/filc_crt1.o $(TCC)
	$S$(XAR) rcs $@ $(TOP)/filc_crt1.o

# Member names stay under the 16-byte ar limit. One ar invocation
# keeps every member; tcc -ar rcs of a single file replaces the archive.
LIBC_NAMES = strlen memcpy memmove memset memcmp write exit malloc free calloc realloc realarr open read close lseek strcmp strncmp strcpy strncpy strchr strrchr strcat strncat strdup strnlen strndup stpcpy stpncpy memccpy bzero exbzero bcopy bcmp index rindex mempcpy strchrnul strsep strlcpy strlcat wcsnlen wcsdup wcpcpy wcpncpy memrchr rawmemchr memfrob strverscmp swab basename dirname memchr strstr strspn strcspn strpbrk strtok strtok_r strerror strcoll strxfrm setlocale localeconv strtol strtol_l strtoul strtoul_l strtoll strtoll_l strtoull strtoull_l atoi atol atoll atof strtod strtof strtold strtod_l strtof_l strtold_l stdio c99 fs
LIBC_OBJS = $(addprefix $(TOP)/lc_,$(addsuffix .o,$(LIBC_NAMES)))
$(TOP)/filc_libc.a : filc_libc.c filc_c99.c filc_math.c $(TCC)
	$Srm -f $@ $(LIBC_OBJS) $(TOP)/lc_rest.o $(TOP)/lc_math.o
	$Sfor name in $(LIBC_NAMES); do \
	  $(XCC) -filc -c filc_libc.c -o $(TOP)/lc_$$name.o $(XFLAGS) -DFILC_LIBC_$$name || exit 1; \
	done
	$S$(XCC) -filc -c filc_c99.c -o $(TOP)/lc_rest.o $(XFLAGS)
	$S$(XCC) -filc -c filc_math.c -o $(TOP)/lc_math.o $(XFLAGS)
	$S$(XAR) rcs $@ $(LIBC_OBJS) $(TOP)/lc_rest.o $(TOP)/lc_math.o

$(TOP)/filc_libdl.a : filc_libdl.c $(TCC)
	$Srm -f $@ $(TOP)/ld_dl.o
	$S$(XCC) -filc -c filc_libdl.c -o $(TOP)/ld_dl.o $(XFLAGS)
	$S$(XAR) rcs $@ $(TOP)/ld_dl.o

# lp_pt.o is the checked entry points. lp_thr.o is clone and the futex.
# One ar invocation keeps both; a second tcc -ar of one file replaces it.
$(TOP)/filc_libpthread.a : filc_libpthread.c filc_thr.c $(TCC)
	$Srm -f $@ $(TOP)/lp_pt.o $(TOP)/lp_thr.o
	$S$(XCC) -filc -c filc_libpthread.c -o $(TOP)/lp_pt.o $(XFLAGS)
	$S$(XCC) -c filc_thr.c -o $(TOP)/lp_thr.o $(XFLAGS)
	$S$(XAR) rcs $@ $(TOP)/lp_pt.o $(TOP)/lp_thr.o

%-filc.o : %.c $(TCC)
	$S$(XCC) -filc -c $< -o $@ $(XFLAGS)
endif

$(X)%.o : %.c $(TCC)
	$S$(XCC) -c $< -o $@ $(XFLAGS)

$(X)%.o : %.S $(TCC)
	$S$(XCC) -c $< -o $@ $(XFLAGS)

$(TOP)/%.o : %.c $(TCC)
	$S$(XCC) -c $< -o $@ $(XFLAGS)

FILC_RT_INC = filc_core.inc filc_mem.inc filc_wchar.inc filc_time.inc \
	filc_string.inc filc_frame.inc filc_posix.inc filc_dl.inc filc_stdio.inc \
	filc_fmt.inc filc_scan.inc filc_map.inc filc_entry.inc filc_adapt.inc \
	filc_gc.inc
$(TOP)/filc_rt.o : filc_rt.c $(FILC_RT_INC) $(TCC)
	$S$(XCC) -c filc_rt.c -o $@ $(XFLAGS)

$(TOP)/bcheck.o : XFLAGS += $(BFLAGS)
$(TOP)/bcheck_run.o : bcheck.c $(TCC)
	$S$(XCC) -c bcheck.c -o $@ $(XFLAGS)  $(BFLAGS) -DBCHECK_RUN

$(X)crt1w.o : crt1.c
$(X)wincrt1w.o : wincrt1.c

# don't try to make it
$(TCC) : ;

clean :
	rm -f *.o $(addprefix $(TOP)/,*libtcc1.a libtcc1-filc.a filc_crt.a filc_libc.a filc_libdl.a filc_libpthread.a lc_*.o ld_dl.o lp_pt.o lp_thr.o filc_libc_*.o $(EXTRA_O))
