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
##  @file fatal.cpp

File Description:
##  Unit tests of fatal, panic and terminate (src/asmatic/exception/fatal.asm):
##  message on stderr and exit code, each one in its own process (they never return)
\**************************************************************/

#include <gtest/gtest.h>
#include <asmatic.h>
#include <climits>
#include <cstdint>
#include <ostream>
#include <string>

/* Helpers */
// regex of the whole stderr of fatal: [FATAL] <message>, then the end line (random text between the parentheses)
static std::string output(const std::string& message)
{
    return "^\\[FATAL\\] " + message + "\nProgram terminated without proper cleanup \\([^\n]+\\)\n$";
}

/* ------------------------------- fatal ------------------------------- */

struct FatalCase {
    int code;            // code given to fatal
    int status;          // exit code expected
    const char* message; // default message
};

static std::ostream& operator<<(std::ostream& os, const FatalCase& data)
{
    return os << "code " << data.code;
}

class FatalDefault: public ::testing::TestWithParam<FatalCase> {};

TEST_P(FatalDefault, MessageAndExitCode) {
    const FatalCase data = GetParam();

    EXPECT_EXIT(fatal(nullptr, data.code), ::testing::ExitedWithCode(data.status), output(data.message));
}

INSTANTIATE_TEST_SUITE_P(Codes, FatalDefault, ::testing::Values(
    FatalCase{FATAL_RAW, 1, "no information given"},
    FatalCase{FATAL_BAD_CODE, 2, "invalid fatal code given"},
    FatalCase{FATAL_PANIC, 3, "panic without a message"},
    FatalCase{FATAL_STACK_SMASH, 4, "stack smashing detected"},
    FatalCase{FATAL_TLS, 5, "thread local storage setup failed"},
    FatalCase{FATAL_NESTED, 6, "exception raised while handling another one"},
    FatalCase{FATAL_ASSERT, 7, "assertion failed"},
    FatalCase{FATAL_UNREACHABLE, 8, "unreachable code reached"},
    FatalCase{0, FATAL_BAD_CODE, "invalid fatal code given"},                     // under the first code
    FatalCase{FATAL_UNREACHABLE + 1, FATAL_BAD_CODE, "invalid fatal code given"}, // over the last code
    FatalCase{-1, FATAL_BAD_CODE, "invalid fatal code given"},
    FatalCase{INT_MIN, FATAL_BAD_CODE, "invalid fatal code given"}
));

TEST(Fatal, CustomMessage) {
    EXPECT_EXIT(fatal("custom\n", FATAL_TLS), ::testing::ExitedWithCode(FATAL_TLS), output("custom"));
}

TEST(Fatal, MessageWithoutNewline) {
    EXPECT_EXIT(fatal("custom", FATAL_TLS), ::testing::ExitedWithCode(FATAL_TLS), output("custom")); // newline added
}

TEST(Fatal, EmptyMessage) {
    EXPECT_EXIT(fatal("", FATAL_TLS), ::testing::ExitedWithCode(FATAL_TLS), output(""));
    EXPECT_EXIT(fatal("\n", FATAL_TLS), ::testing::ExitedWithCode(FATAL_TLS), output("")); // no second newline
}

TEST(Fatal, HighBitsOfTheCodeIgnored) {
    // an int argument: the 32 high bits of rsi can hold anything
    EXPECT_EXIT({
        asm volatile("call fatal" :: "D"(0L), "S"(0x1234567800000004L) : "memory");
        __builtin_unreachable();
    }, ::testing::ExitedWithCode(FATAL_STACK_SMASH), output("stack smashing detected"));
}

/* ------------------------------- panic ------------------------------- */

TEST(Panic, CustomMessage) {
    EXPECT_EXIT(panic("custom\n"), ::testing::ExitedWithCode(FATAL_PANIC), output("custom"));
}

TEST(Panic, NullMessage) {
    EXPECT_EXIT(panic(nullptr), ::testing::ExitedWithCode(FATAL_PANIC), output("panic without a message"));
}

/* ------------------------------- terminate ------------------------------- */

TEST(Terminate, ExitCodeWithoutMessage) {
    EXPECT_EXIT(terminate(0), ::testing::ExitedWithCode(0), "^$");
    EXPECT_EXIT(terminate(42), ::testing::ExitedWithCode(42), "^$");
    EXPECT_EXIT(terminate(300), ::testing::ExitedWithCode(300 & 0xff), "^$"); // low byte only
}

/* ------------------------------- exception/fatal.inc ------------------------------- */

#define INC(name) tests_inc_##name // exported by tests/tools/constants.asm

extern "C" {
    extern const uint64_t
        INC(FATAL_RAW), INC(FATAL_BAD_CODE), INC(FATAL_PANIC), INC(FATAL_STACK_SMASH),
        INC(FATAL_TLS), INC(FATAL_NESTED), INC(FATAL_ASSERT), INC(FATAL_UNREACHABLE);
}

TEST(ExceptionFatalInc, SameAsTheHeader) {
    EXPECT_EQ(INC(FATAL_RAW), static_cast<uint64_t>(FATAL_RAW));
    EXPECT_EQ(INC(FATAL_BAD_CODE), static_cast<uint64_t>(FATAL_BAD_CODE));
    EXPECT_EQ(INC(FATAL_PANIC), static_cast<uint64_t>(FATAL_PANIC));
    EXPECT_EQ(INC(FATAL_STACK_SMASH), static_cast<uint64_t>(FATAL_STACK_SMASH));
    EXPECT_EQ(INC(FATAL_TLS), static_cast<uint64_t>(FATAL_TLS));
    EXPECT_EQ(INC(FATAL_NESTED), static_cast<uint64_t>(FATAL_NESTED));
    EXPECT_EQ(INC(FATAL_ASSERT), static_cast<uint64_t>(FATAL_ASSERT));
    EXPECT_EQ(INC(FATAL_UNREACHABLE), static_cast<uint64_t>(FATAL_UNREACHABLE));
}
