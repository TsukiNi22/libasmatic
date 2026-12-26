/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 26/12/2026 by @author Tsukini

File Name:
##  @file constants.cpp

File Description:
##  Unit tests of the NASM include files (exception/define.inc, the system and
##  utils folders): values compared to the libc / kernel headers and to the C headers
\**************************************************************/

#include <linux/limits.h>
#include <gtest/gtest.h>
#include <sys/syscall.h>
#include <asmatic.h>
#include <sys/uio.h>
#include <unistd.h>
#include <climits>
#include <cstdint>
#include <cstdio>

// xstyle: ignore-file CPP-NULL (INC(NULL) is the constant NULL of utils/define.inc, pasted by ##, never expanded)

/* the qwords exported by tests/tools/constants.asm */
#define INC(name) tests_inc_##name

extern "C" {
    extern const uint64_t
        INC(OK), INC(KO),
        INC(SYS_READ), INC(SYS_WRITE), INC(SYS_OPEN), INC(SYS_CLOSE), INC(SYS_LSEEK), INC(SYS_PIPE), INC(SYS_DUP), INC(SYS_DUP2),
        INC(SYS_GETCWD), INC(SYS_CHDIR), INC(SYS_MKDIR), INC(SYS_UNLINK),
        INC(SYS_MMAP), INC(SYS_MPROTECT), INC(SYS_MUNMAP), INC(SYS_BRK),
        INC(SYS_GETPID), INC(SYS_FORK), INC(SYS_EXECVE), INC(SYS_EXIT), INC(SYS_EXIT_GROUP), INC(SYS_WAIT4), INC(SYS_KILL),
        INC(SYS_NANOSLEEP), INC(SYS_CLOCK_GETTIME), INC(SYS_GETRANDOM),
        INC(PAGE_SIZE), INC(STACK_ALIGN), INC(STACK_SLOT_SIZE), INC(STDIN_FILENO), INC(STDOUT_FILENO), INC(STDERR_FILENO),
        INC(PATH_MAX), INC(NAME_MAX), INC(PIPE_BUF), INC(IOV_MAX), INC(REG_ARGS_MAX),
        INC(BYTE_SIZE), INC(WORD_SIZE), INC(DWORD_SIZE), INC(QWORD_SIZE), INC(PTR_SIZE),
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
    EXPECT_EQ(INC(SYS_NANOSLEEP), static_cast<uint64_t>(SYS_nanosleep));
    EXPECT_EQ(INC(SYS_CLOCK_GETTIME), static_cast<uint64_t>(SYS_clock_gettime));
    EXPECT_EQ(INC(SYS_GETRANDOM), static_cast<uint64_t>(SYS_getrandom));
}

/* ------------------------------- system/define.inc ------------------------------- */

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
