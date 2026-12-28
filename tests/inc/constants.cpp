/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 28/12/2026 by @author Tsukini

File Name:
##  @file constants.cpp

File Description:
##  Unit tests of the NASM include files (exception/define.inc, the system and
##  utils folders): values compared to the libc / kernel headers and to the C headers
\**************************************************************/

#include <linux/auxvec.h>
#include <linux/limits.h>
#include <gtest/gtest.h>
#include <sys/syscall.h>
#include <asm/prctl.h>
#include <asmatic.h>
#include <sys/uio.h>
#include <unistd.h>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <cstdio>
#include <elf.h>

// xstyle: ignore-file CPP-NULL (INC(NULL) is the constant NULL of utils/define.inc, pasted by ##, never expanded)

/* the qwords exported by tests/tools/constants.asm */
#define INC(name) tests_inc_##name

extern "C" {
    extern const uint64_t
        INC(OK), INC(KO),
        INC(ARGS_ARGC_OFFSET), INC(ARGS_ARGV_OFFSET), INC(ARGS_COUNT), INC(MAX_ARG_STRLEN), INC(MAX_ARG_STRINGS),
        INC(AUXV_TYPE), INC(AUXV_VALUE), INC(AUXV_SIZE),
        INC(AUXV_AT_NULL), INC(AUXV_AT_IGNORE), INC(AUXV_AT_EXECFD), INC(AUXV_AT_PHDR), INC(AUXV_AT_PHENT), INC(AUXV_AT_PHNUM),
        INC(AUXV_AT_BASE), INC(AUXV_AT_FLAGS), INC(AUXV_AT_ENTRY), INC(AUXV_AT_NOTELF), INC(AUXV_AT_EXECFN),
        INC(AUXV_AT_UID), INC(AUXV_AT_EUID), INC(AUXV_AT_GID), INC(AUXV_AT_EGID), INC(AUXV_AT_SECURE),
        INC(AUXV_AT_PLATFORM), INC(AUXV_AT_HWCAP), INC(AUXV_AT_BASE_PLATFORM), INC(AUXV_AT_HWCAP2), INC(AUXV_AT_HWCAP3), INC(AUXV_AT_HWCAP4),
        INC(AUXV_AT_PAGESZ), INC(AUXV_AT_CLKTCK), INC(AUXV_AT_RANDOM), INC(AUXV_AT_RSEQ_FEATURE_SIZE),
        INC(AUXV_AT_RSEQ_ALIGN), INC(AUXV_AT_SYSINFO_EHDR), INC(AUXV_AT_MINSIGSTKSZ),
        INC(SYS_READ), INC(SYS_WRITE), INC(SYS_OPEN), INC(SYS_CLOSE), INC(SYS_LSEEK), INC(SYS_PIPE), INC(SYS_DUP), INC(SYS_DUP2),
        INC(SYS_GETCWD), INC(SYS_CHDIR), INC(SYS_MKDIR), INC(SYS_UNLINK),
        INC(SYS_MMAP), INC(SYS_MPROTECT), INC(SYS_MUNMAP), INC(SYS_BRK),
        INC(SYS_GETPID), INC(SYS_FORK), INC(SYS_EXECVE), INC(SYS_EXIT), INC(SYS_EXIT_GROUP), INC(SYS_WAIT4), INC(SYS_KILL), INC(SYS_ARCH_PRCTL),
        INC(SYS_NANOSLEEP), INC(SYS_CLOCK_GETTIME), INC(SYS_GETRANDOM),
        INC(CANARY_OFFSET), INC(ARCH_SET_GS), INC(ARCH_SET_FS), INC(ARCH_GET_FS), INC(ARCH_GET_GS),
        INC(EHDR_OFFSET_TYPE), INC(EHDR_OFFSET_ENTRY), INC(EHDR_OFFSET_PHOFF), INC(EHDR_OFFSET_PHNUM), INC(EHDR_ET_DYN),
        INC(PHDR_PT_INTERP), INC(PHDR_PT_TLS), INC(PHDR_SIZE),
        INC(PHDR_OFFSET_VADDR), INC(PHDR_OFFSET_FILESZ), INC(PHDR_OFFSET_MEMSZ), INC(PHDR_OFFSET_ALIGN),
        INC(DYN_SIZE), INC(DYN_OFFSET_TAG), INC(DYN_OFFSET_VALUE), INC(DYN_DT_NULL), INC(DYN_DT_RELA), INC(DYN_DT_RELASZ),
        INC(RELA_SIZE), INC(RELA_OFFSET_WHERE), INC(RELA_OFFSET_TYPE), INC(RELA_OFFSET_ADDEND), INC(RELA_RELATIVE),
        INC(TLS_ALIGN), INC(TLS_SIZE), INC(TCB_SIZE), INC(TCB_SELF), INC(TCB_CANARY), INC(GOLDEN_RATIO64),
        INC(NATIVE_SIZE), INC(PAGE_SIZE), INC(STACK_ALIGN), INC(STACK_SLOT_SIZE), INC(STDIN_FILENO), INC(STDOUT_FILENO), INC(STDERR_FILENO),
        INC(PATH_MAX), INC(NAME_MAX), INC(PIPE_BUF), INC(IOV_MAX), INC(REG_ARGS_MAX),
        INC(BYTE_SIZE), INC(WORD_SIZE), INC(DWORD_SIZE), INC(QWORD_SIZE), INC(PTR_SIZE), INC(REG_SIZE),
        INC(INT8_SIGN_BIT), INC(INT16_SIGN_BIT), INC(INT32_SIGN_BIT), INC(INT64_SIGN_BIT),
        INC(LOW8_MASK), INC(HIGH8_MASK), INC(LOW16_MASK), INC(HIGH16_MASK), INC(LOW32_MASK), INC(HIGH32_MASK),
        INC(null), INC(NULL), INC(false), INC(true), INC(FALSE), INC(TRUE), INC(eof), INC(EOF),
        INC(ASCII_NULL), INC(ASCII_SOH), INC(ASCII_STX), INC(ASCII_ETX), INC(ASCII_EOT), INC(ASCII_ENQ), INC(ASCII_ACK), INC(ASCII_BEL),
        INC(ASCII_BS), INC(ASCII_HT), INC(ASCII_LF), INC(ASCII_VT), INC(ASCII_FF), INC(ASCII_CR), INC(ASCII_SO), INC(ASCII_SI),
        INC(ASCII_DLE), INC(ASCII_DC1), INC(ASCII_DC2), INC(ASCII_DC3), INC(ASCII_DC4), INC(ASCII_NAK), INC(ASCII_SYN), INC(ASCII_ETB),
        INC(ASCII_CAN), INC(ASCII_EM), INC(ASCII_SUB), INC(ASCII_ESC), INC(ASCII_FS), INC(ASCII_GS), INC(ASCII_RS), INC(ASCII_US),
        INC(ASCII_DEL),
        INC(INT8_MIN), INC(INT8_MAX), INC(UINT8_MAX), INC(INT16_MIN), INC(INT16_MAX), INC(UINT16_MAX),
        INC(INT32_MIN), INC(INT32_MAX), INC(UINT32_MAX), INC(INT64_MIN), INC(INT64_MAX), INC(UINT64_MAX),
        INC(TESTS_ENUM_A), INC(TESTS_ENUM_B), INC(TESTS_ENUM_C), INC(TESTS_ENUM_D);
}

/* signed value of an exported qword */
static int64_t sig(uint64_t value)
{
    return static_cast<int64_t>(value);
}

/* ------------------------------- exception/define.inc ------------------------------- */

TEST(ExceptionDefineInc, SameReturnCodesAsTheCHeader) {
    EXPECT_EQ(sig(INC(OK)), ASMATIC_OK);
    EXPECT_EQ(sig(INC(KO)), ASMATIC_KO);
    EXPECT_EQ(sig(INC(KO)), -1);
}

/* ------------------------------- system/args.inc ------------------------------- */

TEST(SystemArgsInc, StackAtTheStart) {
    EXPECT_EQ(INC(ARGS_ARGC_OFFSET), 0u);
    EXPECT_EQ(INC(ARGS_ARGV_OFFSET), sizeof(long)); // after argc
    EXPECT_EQ(INC(ARGS_COUNT), 4u);          // argc, argv, envp, auxv
}

TEST(SystemArgsInc, LimitsOfExecve) {
    EXPECT_EQ(INC(MAX_ARG_STRLEN), static_cast<uint64_t>(sysconf(_SC_PAGESIZE)) * 32); // <linux/binfmts.h>
    EXPECT_EQ(INC(MAX_ARG_STRINGS), 0x7fffffffu);
}

TEST(SystemArgsInc, LayoutOfAnAuxvEntry) {
    EXPECT_EQ(INC(AUXV_TYPE), 0u);
    EXPECT_EQ(INC(AUXV_VALUE), sizeof(unsigned long));
    EXPECT_EQ(INC(AUXV_SIZE), 2 * sizeof(unsigned long));
}

TEST(SystemArgsInc, SameAuxvTypesAsLinux) {
    EXPECT_EQ(INC(AUXV_AT_NULL), static_cast<uint64_t>(AT_NULL));
    EXPECT_EQ(INC(AUXV_AT_IGNORE), static_cast<uint64_t>(AT_IGNORE));
    EXPECT_EQ(INC(AUXV_AT_EXECFD), static_cast<uint64_t>(AT_EXECFD));
    EXPECT_EQ(INC(AUXV_AT_PHDR), static_cast<uint64_t>(AT_PHDR));
    EXPECT_EQ(INC(AUXV_AT_PHENT), static_cast<uint64_t>(AT_PHENT));
    EXPECT_EQ(INC(AUXV_AT_PHNUM), static_cast<uint64_t>(AT_PHNUM));
    EXPECT_EQ(INC(AUXV_AT_BASE), static_cast<uint64_t>(AT_BASE));
    EXPECT_EQ(INC(AUXV_AT_FLAGS), static_cast<uint64_t>(AT_FLAGS));
    EXPECT_EQ(INC(AUXV_AT_ENTRY), static_cast<uint64_t>(AT_ENTRY));
    EXPECT_EQ(INC(AUXV_AT_NOTELF), static_cast<uint64_t>(AT_NOTELF));
    EXPECT_EQ(INC(AUXV_AT_EXECFN), static_cast<uint64_t>(AT_EXECFN));
    EXPECT_EQ(INC(AUXV_AT_UID), static_cast<uint64_t>(AT_UID));
    EXPECT_EQ(INC(AUXV_AT_EUID), static_cast<uint64_t>(AT_EUID));
    EXPECT_EQ(INC(AUXV_AT_GID), static_cast<uint64_t>(AT_GID));
    EXPECT_EQ(INC(AUXV_AT_EGID), static_cast<uint64_t>(AT_EGID));
    EXPECT_EQ(INC(AUXV_AT_SECURE), static_cast<uint64_t>(AT_SECURE));
    EXPECT_EQ(INC(AUXV_AT_PLATFORM), static_cast<uint64_t>(AT_PLATFORM));
    EXPECT_EQ(INC(AUXV_AT_HWCAP), static_cast<uint64_t>(AT_HWCAP));
    EXPECT_EQ(INC(AUXV_AT_BASE_PLATFORM), static_cast<uint64_t>(AT_BASE_PLATFORM));
    EXPECT_EQ(INC(AUXV_AT_HWCAP2), static_cast<uint64_t>(AT_HWCAP2));
    EXPECT_EQ(INC(AUXV_AT_PAGESZ), static_cast<uint64_t>(AT_PAGESZ));
    EXPECT_EQ(INC(AUXV_AT_CLKTCK), static_cast<uint64_t>(AT_CLKTCK));
    EXPECT_EQ(INC(AUXV_AT_RANDOM), static_cast<uint64_t>(AT_RANDOM));
    EXPECT_EQ(INC(AUXV_AT_SYSINFO_EHDR), static_cast<uint64_t>(AT_SYSINFO_EHDR));
    #ifdef AT_HWCAP3 // recent kernel headers only
        EXPECT_EQ(INC(AUXV_AT_HWCAP3), static_cast<uint64_t>(AT_HWCAP3));
    #endif
    #ifdef AT_HWCAP4 // recent kernel headers only
        EXPECT_EQ(INC(AUXV_AT_HWCAP4), static_cast<uint64_t>(AT_HWCAP4));
    #endif
    #ifdef AT_RSEQ_FEATURE_SIZE // recent kernel headers only
        EXPECT_EQ(INC(AUXV_AT_RSEQ_FEATURE_SIZE), static_cast<uint64_t>(AT_RSEQ_FEATURE_SIZE));
    #endif
    #ifdef AT_RSEQ_ALIGN // recent kernel headers only
        EXPECT_EQ(INC(AUXV_AT_RSEQ_ALIGN), static_cast<uint64_t>(AT_RSEQ_ALIGN));
    #endif
    #ifdef AT_MINSIGSTKSZ // recent kernel headers only
        EXPECT_EQ(INC(AUXV_AT_MINSIGSTKSZ), static_cast<uint64_t>(AT_MINSIGSTKSZ));
    #endif
}

/* ------------------------------- system/canary.inc ------------------------------- */

TEST(SystemCanaryInc, OffsetOfTheAbi) {
    EXPECT_EQ(INC(CANARY_OFFSET), 0x28u);
}

/* ------------------------------- system/elf.inc ------------------------------- */

TEST(SystemElfInc, HeadersLikeElfH) {
    EXPECT_EQ(INC(EHDR_OFFSET_TYPE), offsetof(Elf64_Ehdr, e_type));
    EXPECT_EQ(INC(EHDR_OFFSET_ENTRY), offsetof(Elf64_Ehdr, e_entry));
    EXPECT_EQ(INC(EHDR_OFFSET_PHOFF), offsetof(Elf64_Ehdr, e_phoff));
    EXPECT_EQ(INC(EHDR_OFFSET_PHNUM), offsetof(Elf64_Ehdr, e_phnum));
    EXPECT_EQ(INC(EHDR_ET_DYN), static_cast<uint64_t>(ET_DYN));
    EXPECT_EQ(INC(PHDR_PT_INTERP), static_cast<uint64_t>(PT_INTERP));
    EXPECT_EQ(INC(PHDR_PT_TLS), static_cast<uint64_t>(PT_TLS));
    EXPECT_EQ(INC(PHDR_SIZE), sizeof(Elf64_Phdr));
    EXPECT_EQ(INC(PHDR_OFFSET_VADDR), offsetof(Elf64_Phdr, p_vaddr));
    EXPECT_EQ(INC(PHDR_OFFSET_FILESZ), offsetof(Elf64_Phdr, p_filesz));
    EXPECT_EQ(INC(PHDR_OFFSET_MEMSZ), offsetof(Elf64_Phdr, p_memsz));
    EXPECT_EQ(INC(PHDR_OFFSET_ALIGN), offsetof(Elf64_Phdr, p_align));
}

TEST(SystemElfInc, RelocationsLikeElfH) {
    EXPECT_EQ(INC(DYN_SIZE), sizeof(Elf64_Dyn));
    EXPECT_EQ(INC(DYN_OFFSET_TAG), offsetof(Elf64_Dyn, d_tag));
    EXPECT_EQ(INC(DYN_OFFSET_VALUE), offsetof(Elf64_Dyn, d_un));
    EXPECT_EQ(INC(DYN_DT_NULL), static_cast<uint64_t>(DT_NULL));
    EXPECT_EQ(INC(DYN_DT_RELA), static_cast<uint64_t>(DT_RELA));
    EXPECT_EQ(INC(DYN_DT_RELASZ), static_cast<uint64_t>(DT_RELASZ));
    EXPECT_EQ(INC(RELA_SIZE), sizeof(Elf64_Rela));
    EXPECT_EQ(INC(RELA_OFFSET_WHERE), offsetof(Elf64_Rela, r_offset));
    EXPECT_EQ(INC(RELA_OFFSET_TYPE), offsetof(Elf64_Rela, r_info)); // low half of r_info
    EXPECT_EQ(INC(RELA_OFFSET_ADDEND), offsetof(Elf64_Rela, r_addend));
    EXPECT_EQ(INC(RELA_RELATIVE), static_cast<uint64_t>(R_X86_64_RELATIVE));
}

/* ------------------------------- system/tls.inc ------------------------------- */

TEST(SystemTlsInc, SameCodesAsTheKernel) {
    EXPECT_EQ(INC(ARCH_SET_GS), static_cast<uint64_t>(ARCH_SET_GS));
    EXPECT_EQ(INC(ARCH_SET_FS), static_cast<uint64_t>(ARCH_SET_FS));
    EXPECT_EQ(INC(ARCH_GET_FS), static_cast<uint64_t>(ARCH_GET_FS));
    EXPECT_EQ(INC(ARCH_GET_GS), static_cast<uint64_t>(ARCH_GET_GS));
}

TEST(SystemTlsInc, BlockAndTcb) {
    EXPECT_EQ(INC(TLS_ALIGN) & (INC(TLS_ALIGN) - 1), 0u);              // power of 2
    EXPECT_EQ((INC(TLS_SIZE) - INC(TCB_SIZE)) % INC(TLS_ALIGN), 0u);   // fs aligned like the block
    EXPECT_EQ(INC(TLS_SIZE) - INC(TCB_SIZE), 4032u);                   // limit used by the tls programs (tests/CMakeLists.txt)
    EXPECT_EQ(INC(TCB_SELF), 0u);
    EXPECT_EQ(INC(TCB_CANARY), INC(CANARY_OFFSET));
    EXPECT_GE(INC(TCB_SIZE), INC(TCB_CANARY) + sizeof(uint64_t));      // the canary fits in the tcb
}

/* ------------------------------- utils/constant.inc ------------------------------- */

TEST(UtilsConstantInc, GoldenRatio) {
    EXPECT_EQ(INC(GOLDEN_RATIO64), 0x9E3779B97F4A7C15u);
    EXPECT_EQ(INC(GOLDEN_RATIO64) & 1, 1u); // odd: no information lost by the multiplication
}

/* ------------------------------- system/call.inc ------------------------------- */

TEST(SystemCallInc, SameNumbersAsTheKernel) {
    EXPECT_EQ(INC(SYS_READ), static_cast<uint64_t>(SYS_read));
    EXPECT_EQ(INC(SYS_WRITE), static_cast<uint64_t>(SYS_write));
    EXPECT_EQ(INC(SYS_OPEN), static_cast<uint64_t>(SYS_open));
    EXPECT_EQ(INC(SYS_CLOSE), static_cast<uint64_t>(SYS_close));
    EXPECT_EQ(INC(SYS_LSEEK), static_cast<uint64_t>(SYS_lseek));
    EXPECT_EQ(INC(SYS_PIPE), static_cast<uint64_t>(SYS_pipe));
    EXPECT_EQ(INC(SYS_DUP), static_cast<uint64_t>(SYS_dup));
    EXPECT_EQ(INC(SYS_DUP2), static_cast<uint64_t>(SYS_dup2));
    EXPECT_EQ(INC(SYS_GETCWD), static_cast<uint64_t>(SYS_getcwd));
    EXPECT_EQ(INC(SYS_CHDIR), static_cast<uint64_t>(SYS_chdir));
    EXPECT_EQ(INC(SYS_MKDIR), static_cast<uint64_t>(SYS_mkdir));
    EXPECT_EQ(INC(SYS_UNLINK), static_cast<uint64_t>(SYS_unlink));
    EXPECT_EQ(INC(SYS_MMAP), static_cast<uint64_t>(SYS_mmap));
    EXPECT_EQ(INC(SYS_MPROTECT), static_cast<uint64_t>(SYS_mprotect));
    EXPECT_EQ(INC(SYS_MUNMAP), static_cast<uint64_t>(SYS_munmap));
    EXPECT_EQ(INC(SYS_BRK), static_cast<uint64_t>(SYS_brk));
    EXPECT_EQ(INC(SYS_GETPID), static_cast<uint64_t>(SYS_getpid));
    EXPECT_EQ(INC(SYS_FORK), static_cast<uint64_t>(SYS_fork));
    EXPECT_EQ(INC(SYS_EXECVE), static_cast<uint64_t>(SYS_execve));
    EXPECT_EQ(INC(SYS_EXIT), static_cast<uint64_t>(SYS_exit));
    EXPECT_EQ(INC(SYS_EXIT_GROUP), static_cast<uint64_t>(SYS_exit_group));
    EXPECT_EQ(INC(SYS_WAIT4), static_cast<uint64_t>(SYS_wait4));
    EXPECT_EQ(INC(SYS_KILL), static_cast<uint64_t>(SYS_kill));
    EXPECT_EQ(INC(SYS_ARCH_PRCTL), static_cast<uint64_t>(SYS_arch_prctl));
    EXPECT_EQ(INC(SYS_NANOSLEEP), static_cast<uint64_t>(SYS_nanosleep));
    EXPECT_EQ(INC(SYS_CLOCK_GETTIME), static_cast<uint64_t>(SYS_clock_gettime));
    EXPECT_EQ(INC(SYS_GETRANDOM), static_cast<uint64_t>(SYS_getrandom));
}

/* ------------------------------- system/define.inc ------------------------------- */

TEST(SystemDefineInc, NativeSizeIsARegister) {
    EXPECT_EQ(INC(NATIVE_SIZE), 8u);
    EXPECT_EQ(INC(REG_SIZE), INC(NATIVE_SIZE));
}

TEST(SystemDefineInc, PageSizeOfTheSystem) {
    EXPECT_EQ(INC(PAGE_SIZE), static_cast<uint64_t>(sysconf(_SC_PAGESIZE)));
}

TEST(SystemDefineInc, StackOfTheAbi) {
    EXPECT_EQ(INC(STACK_ALIGN), 16u);
    EXPECT_EQ(INC(STACK_SLOT_SIZE), sizeof(void *));
}

TEST(SystemDefineInc, StandardDescriptors) {
    EXPECT_EQ(INC(STDIN_FILENO), static_cast<uint64_t>(STDIN_FILENO));
    EXPECT_EQ(INC(STDOUT_FILENO), static_cast<uint64_t>(STDOUT_FILENO));
    EXPECT_EQ(INC(STDERR_FILENO), static_cast<uint64_t>(STDERR_FILENO));
}

/* ------------------------------- system/limits.inc ------------------------------- */

TEST(SystemLimitsInc, SameLimitsAsLinux) {
    EXPECT_EQ(INC(PATH_MAX), static_cast<uint64_t>(PATH_MAX));
    EXPECT_EQ(INC(NAME_MAX), static_cast<uint64_t>(NAME_MAX));
    EXPECT_EQ(INC(PIPE_BUF), static_cast<uint64_t>(PIPE_BUF));
    EXPECT_EQ(INC(IOV_MAX), static_cast<uint64_t>(sysconf(_SC_IOV_MAX)));
}

TEST(SystemLimitsInc, RegisterArgumentsOfTheAbi) {
    EXPECT_EQ(INC(REG_ARGS_MAX), 6u); // rdi, rsi, rdx, rcx, r8, r9
}

/* ------------------------------- utils/define.inc ------------------------------- */

TEST(UtilsDefineInc, Sizes) {
    EXPECT_EQ(INC(BYTE_SIZE), sizeof(uint8_t));
    EXPECT_EQ(INC(WORD_SIZE), sizeof(uint16_t));
    EXPECT_EQ(INC(DWORD_SIZE), sizeof(uint32_t));
    EXPECT_EQ(INC(QWORD_SIZE), sizeof(uint64_t));
    EXPECT_EQ(INC(PTR_SIZE), sizeof(void *));
    EXPECT_EQ(INC(PTR_SIZE), sizeof(size_t));
}

TEST(UtilsDefineInc, SignBits) {
    EXPECT_EQ(INC(INT8_SIGN_BIT), static_cast<uint8_t>(INT8_MIN));
    EXPECT_EQ(INC(INT16_SIGN_BIT), static_cast<uint16_t>(INT16_MIN));
    EXPECT_EQ(INC(INT32_SIGN_BIT), static_cast<uint32_t>(INT32_MIN));
    EXPECT_EQ(INC(INT64_SIGN_BIT), static_cast<uint64_t>(INT64_MIN));
}

TEST(UtilsDefineInc, Masks) {
    EXPECT_EQ(INC(LOW8_MASK), 0xFFu);
    EXPECT_EQ(INC(HIGH8_MASK), 0xFF00u);
    EXPECT_EQ(INC(LOW16_MASK), 0xFFFFu);
    EXPECT_EQ(INC(HIGH16_MASK), 0xFFFF0000u);
    EXPECT_EQ(INC(LOW32_MASK), 0xFFFFFFFFu);
    EXPECT_EQ(INC(HIGH32_MASK), 0xFFFFFFFF00000000u);

    // the low and high masks of a size cover it without overlapping
    EXPECT_EQ(INC(LOW8_MASK) & INC(HIGH8_MASK), 0u);
    EXPECT_EQ(INC(LOW8_MASK) | INC(HIGH8_MASK), INC(LOW16_MASK));
    EXPECT_EQ(INC(LOW16_MASK) & INC(HIGH16_MASK), 0u);
    EXPECT_EQ(INC(LOW16_MASK) | INC(HIGH16_MASK), INC(LOW32_MASK));
    EXPECT_EQ(INC(LOW32_MASK) & INC(HIGH32_MASK), 0u);
    EXPECT_EQ(INC(LOW32_MASK) | INC(HIGH32_MASK), UINT64_MAX);
}

TEST(UtilsDefineInc, NullAndBooleans) {
    EXPECT_EQ(INC(NULL), reinterpret_cast<uint64_t>(nullptr));
    EXPECT_EQ(INC(null), INC(NULL));
    EXPECT_EQ(INC(FALSE), static_cast<uint64_t>(false));
    EXPECT_EQ(INC(TRUE), static_cast<uint64_t>(true));
    EXPECT_EQ(INC(false), INC(FALSE));
    EXPECT_EQ(INC(true), INC(TRUE));
}

/* ------------------------------- utils/ascii.inc ------------------------------- */

TEST(UtilsAsciiInc, Eof) {
    EXPECT_EQ(sig(INC(EOF)), EOF);
    EXPECT_EQ(INC(eof), INC(EOF));
}

TEST(UtilsAsciiInc, ControlCharacters) {
    const uint64_t codes[] = {
        INC(ASCII_NULL), INC(ASCII_SOH), INC(ASCII_STX), INC(ASCII_ETX), INC(ASCII_EOT), INC(ASCII_ENQ), INC(ASCII_ACK), INC(ASCII_BEL),
        INC(ASCII_BS), INC(ASCII_HT), INC(ASCII_LF), INC(ASCII_VT), INC(ASCII_FF), INC(ASCII_CR), INC(ASCII_SO), INC(ASCII_SI),
        INC(ASCII_DLE), INC(ASCII_DC1), INC(ASCII_DC2), INC(ASCII_DC3), INC(ASCII_DC4), INC(ASCII_NAK), INC(ASCII_SYN), INC(ASCII_ETB),
        INC(ASCII_CAN), INC(ASCII_EM), INC(ASCII_SUB), INC(ASCII_ESC), INC(ASCII_FS), INC(ASCII_GS), INC(ASCII_RS), INC(ASCII_US),
    };

    // 0 to 31 in the order of the ASCII table
    for (uint64_t i = 0; i < sizeof(codes) / sizeof(codes[0]); ++i)
        EXPECT_EQ(codes[i], i) << "control character " << i;
    EXPECT_EQ(INC(ASCII_DEL), 127u);

    // the escapes of C
    EXPECT_EQ(INC(ASCII_NULL), static_cast<uint64_t>('\0'));
    EXPECT_EQ(INC(ASCII_BEL), static_cast<uint64_t>('\a'));
    EXPECT_EQ(INC(ASCII_BS), static_cast<uint64_t>('\b'));
    EXPECT_EQ(INC(ASCII_HT), static_cast<uint64_t>('\t'));
    EXPECT_EQ(INC(ASCII_LF), static_cast<uint64_t>('\n'));
    EXPECT_EQ(INC(ASCII_VT), static_cast<uint64_t>('\v'));
    EXPECT_EQ(INC(ASCII_FF), static_cast<uint64_t>('\f'));
    EXPECT_EQ(INC(ASCII_CR), static_cast<uint64_t>('\r'));
    EXPECT_EQ(INC(ASCII_ESC), 0x1Bu);
}

/* ------------------------------- utils/limits.inc ------------------------------- */

TEST(UtilsLimitsInc, SameAsStdint) {
    EXPECT_EQ(sig(INC(INT8_MIN)), INT8_MIN);
    EXPECT_EQ(sig(INC(INT8_MAX)), INT8_MAX);
    EXPECT_EQ(INC(UINT8_MAX), UINT8_MAX);
    EXPECT_EQ(sig(INC(INT16_MIN)), INT16_MIN);
    EXPECT_EQ(sig(INC(INT16_MAX)), INT16_MAX);
    EXPECT_EQ(INC(UINT16_MAX), UINT16_MAX);
    EXPECT_EQ(sig(INC(INT32_MIN)), INT32_MIN);
    EXPECT_EQ(sig(INC(INT32_MAX)), INT32_MAX);
    EXPECT_EQ(INC(UINT32_MAX), UINT32_MAX);
    EXPECT_EQ(sig(INC(INT64_MIN)), INT64_MIN);
    EXPECT_EQ(sig(INC(INT64_MAX)), INT64_MAX);
    EXPECT_EQ(INC(UINT64_MAX), UINT64_MAX);
}

/* ------------------------------- utils/enum.inc ------------------------------- */

TEST(UtilsEnumInc, AutoIncrementAndForcedValue) {
    EXPECT_EQ(INC(TESTS_ENUM_A), 0u);
    EXPECT_EQ(INC(TESTS_ENUM_B), 1u);
    EXPECT_EQ(INC(TESTS_ENUM_C), 10u); // forced
    EXPECT_EQ(INC(TESTS_ENUM_D), 11u); // continues from the forced value
}
