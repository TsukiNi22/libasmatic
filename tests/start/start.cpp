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
##  @file start.cpp

File Description:
##  Unit tests of _start (src/asmatic/start.asm): runs tests/start/program.cpp
##  (linked without libc) and checks the order of the arrays, the arguments,
##  the globals, the stack alignment, the exit code and the exit points
##  (exit0, exit1, exit, exit2, exit3, _exit) called from each step, atexit,
##  the panic when a step is started twice, the end on a changed canary,
##  the tls (tests/start/tls.cpp: thread_local, canary, limits, PIE)
\**************************************************************/

#include <gtest/gtest.h>
#include <sys/syscall.h>
#include <sys/wait.h>
#include <asmatic.h>
#include <unistd.h>
#include <ostream>
#include <cerrno>
#include <string>
#include <vector>
#include <set>

#ifndef TESTS_START_PROGRAM
    #error "TESTS_START_PROGRAM (path of the program started by the _start of libasmatic) is not defined"
#endif
#ifndef TESTS_TLS_PROGRAM
    #error "TESTS_TLS_PROGRAM (start of the path of the programs built from tests/start/tls.cpp) is not defined"
#endif

/* Helpers */
struct ProgramResult {
    std::string out; // stdout
    std::string err; // stderr (message of a panic)
    int status = -1; // exit code, -1 if killed
};

// reads fd until its end, then closes it
static std::string readAll(int fd)
{
    std::string content;
    char buffer[512];

    for (ssize_t size; (size = read(fd, buffer, sizeof(buffer))) != 0;) {
        if (size < 0 && errno == EINTR)
            continue;
        if (size < 0)
            break;
        content.append(buffer, static_cast<size_t>(size));
    }
    close(fd);
    return content;
}

// runs the program with exactly these arguments and environment (timeout: 10 s)
static ProgramResult runProgram(std::vector<std::string> args, std::vector<std::string> env, const std::string& path = TESTS_START_PROGRAM)
{
    ProgramResult result;
    int fds[2];
    int errFds[2];

    if (pipe(fds) != 0 || pipe(errFds) != 0)
        return result;
    const pid_t pid = fork();
    if (pid == 0) {
        std::vector<char *> argv;
        std::vector<char *> envp;

        for (std::string& arg: args)
            argv.push_back(arg.data());
        argv.push_back(nullptr);
        for (std::string& var: env)
            envp.push_back(var.data());
        envp.push_back(nullptr);
        alarm(10); // kept by execve: a stuck program is killed
        (void) dup2(fds[1], STDOUT_FILENO); // a failure shows as an empty output
        (void) dup2(errFds[1], STDERR_FILENO);
        close(fds[0]);
        close(fds[1]);
        close(errFds[0]);
        close(errFds[1]);
        (void) execve(path.c_str(), argv.data(), envp.data()); // returns only on error
        syscall(SYS_exit_group, 127); // not _exit: the one of libasmatic would pull its _start into the tests
    }
    close(fds[1]);
    close(errFds[1]);
    result.out = readAll(fds[0]);
    result.err = readAll(errFds[0]); // after stdout: a panic message is far under the size of a pipe, never blocking

    int status = 0;
    if (waitpid(pid, &status, 0) != pid)
        return result;
    result.status = WIFEXITED(status) ? WEXITSTATUS(status) : -1;
    return result;
}

static const std::vector<std::string> args = {"prog", "one", "two three", ""};
static const std::vector<std::string> env = {"ASMATIC_A=1", "ASMATIC_B=two"};

/* ------------------------------- _start ------------------------------- */

TEST(Start, ExitCodeIsTheReturnOfMain) {
    EXPECT_EQ(runProgram(args, env).status, 42);
}

TEST(Start, ArraysInOrderAndFiniReversed) {
    const std::string out = runProgram(args, env).out;

    // preinit, init, main in the order of the arrays, fini last to first
    EXPECT_EQ(out.rfind("P1 P2 I1 I2 M ", 0), 0u) << out;
    EXPECT_NE(out.find(" F2 F1"), std::string::npos) << out;
    EXPECT_EQ(out.substr(out.size() - 6), " F2 F1") << out;
}

TEST(Start, ArgumentsEnvironmentAndAuxv) {
    const std::string out = runProgram(args, env).out;

    EXPECT_EQ(out, "P1 P2 I1 I2 M argc=4 argv=prog(4)|one(3)|two three(9)|(0) env=ASMATIC_A=1|ASMATIC_B=two pagesz="
        + std::to_string(sysconf(_SC_PAGESIZE)) + " F2 F1");
}

TEST(Start, SameArgumentsAndGlobalsEverywhere) {
    const std::string out = runProgram(args, env).out;

    EXPECT_EQ(out.find("!args"), std::string::npos) << out;
    EXPECT_EQ(out.find("!argv-null"), std::string::npos) << out;
    EXPECT_EQ(out.find("!auxv-place"), std::string::npos) << out;
}

TEST(Start, AlignedStackForEveryCall) {
    const std::string out = runProgram(args, env).out;

    EXPECT_EQ(out.find("!align"), std::string::npos) << out;
}

TEST(Start, NoArgumentAndEmptyEnvironment) {
    const ProgramResult result = runProgram({"prog"}, {});

    EXPECT_EQ(result.status, 42);
    EXPECT_EQ(result.out, "P1 P2 I1 I2 M argc=1 argv=prog(4) env= pagesz=" + std::to_string(sysconf(_SC_PAGESIZE)) + " F2 F1");
}

TEST(Start, ManyArgumentsAndVariables) {
    std::vector<std::string> manyArgs = {"prog"};
    std::vector<std::string> manyEnv;
    std::string expectedArgs = "prog(4)";
    std::string expectedEnv;

    for (int i = 0; i < 20; ++i) {
        manyArgs.push_back("a" + std::to_string(i));
        manyEnv.push_back("V" + std::to_string(i) + "=" + std::to_string(i));
        expectedArgs += "|a" + std::to_string(i) + "(" + std::to_string(manyArgs.back().size()) + ")";
        expectedEnv += (i > 0 ? "|" : "") + manyEnv.back();
    }

    const ProgramResult result = runProgram(manyArgs, manyEnv);
    EXPECT_EQ(result.status, 42);
    EXPECT_EQ(result.out, "P1 P2 I1 I2 M argc=21 argv=" + expectedArgs + " env=" + expectedEnv + " pagesz="
        + std::to_string(sysconf(_SC_PAGESIZE)) + " F2 F1");
}

/* ------------------------------- exit points ------------------------------- */

struct ExitCase {
    const char* scenario; // ASMATIC_EXIT=<step>-<action> (tests/start/program.cpp)
    const char* out;      // steps run, in order
    int status;           // exit code
};

static std::ostream& operator<<(std::ostream& os, const ExitCase& data)
{
    return os << data.scenario;
}

class StartExitPoints: public ::testing::TestWithParam<ExitCase> {};

TEST_P(StartExitPoints, StepsRunAndExitCode) {
    const ExitCase data = GetParam();
    const ProgramResult result = runProgram({"prog"}, {std::string("ASMATIC_EXIT=") + data.scenario});

    EXPECT_EQ(result.out, data.out); // a "!align:<step>" in it: a step called with a misaligned stack
    EXPECT_EQ(result.status, data.status);
}

INSTANTIATE_TEST_SUITE_P(Start, StartExitPoints, ::testing::Values(
    ExitCase{"none", "P1 P2 I1 I2 M F2 F1", 42},                  // no exit point: every step, code of main
    ExitCase{"preinit-exit0", "P1 I1 I2 M F2 F1", 42},            // rest of preinit skipped
    ExitCase{"preinit-exit1", "P1 M F2 F1", 42},                  // preinit and init skipped
    ExitCase{"init-exit1", "P1 P2 I1 M F2 F1", 42},               // rest of init skipped
    ExitCase{"init-exit1-odd", "P1 P2 I1 M F2 F1", 42},           // called with rsp off by 8: realigned
    ExitCase{"preinit-code3", "P1 F2 F1", 3},                     // exit before main: fini, code given
    ExitCase{"main-code7", "P1 P2 I1 I2 M F2 F1", 7},             // exit code instead of the return of main
    ExitCase{"main-code300", "P1 P2 I1 I2 M F2 F1", 300 & 0xff},  // low byte only
    ExitCase{"main-code256", "P1 P2 I1 I2 M F2 F1", 0},           // low byte 0: success
    ExitCase{"preinit-exit2", "P1 F2 F1", 0},                     // atexit skipped, fini run, 0 before main
    ExitCase{"main-exit2", "P1 P2 I1 I2 M F2 F1", 0},             // main never returned: code still 0
    ExitCase{"preinit-exit3", "P1 ", 0},                          // atexit and fini skipped, 0 before main
    ExitCase{"main-exit3", "P1 P2 I1 I2 M ", 0},                  // main never returned: code still 0
    ExitCase{"fini-exit3", "P1 P2 I1 I2 M F2 ", 42},              // rest of fini skipped, code of main kept
    ExitCase{"main-quick5", "P1 P2 I1 I2 M ", 5},                 // _exit: code given, atexit and fini skipped
    ExitCase{"main-atexit", "P1 P2 I1 I2 M A2 A1 F2 F1", 42},     // last registered first, before fini
    ExitCase{"preinit-atexit", "P1 P2 I1 I2 M A2 A1 F2 F1", 42},  // registered before main
    ExitCase{"main-atexit-code5", "P1 P2 I1 I2 M A2 A1 F2 F1", 5}, // exit runs them too
    ExitCase{"main-atexit-exit2", "P1 P2 I1 I2 M F2 F1", 0},      // exit2 skips them
    ExitCase{"main-atexit-full", "P1 P2 I1 I2 M aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaF2 F1", 42} // 32 slots, the 33rd refused
), [](const ::testing::TestParamInfo<ExitCase>& info)
{
    std::string name = info.param.scenario;

    for (char& c: name)
        c = c == '-' ? '_' : c;
    return name;
});

/* ------------------------------- step guards ------------------------------- */

struct GuardCase {
    const char* scenario; // ASMATIC_EXIT=<step>-<action> (tests/start/program.cpp)
    const char* out;      // steps written before the panic ("" when only one step calls the exit point)
    const char* message;  // message of the panic
};

static std::ostream& operator<<(std::ostream& os, const GuardCase& data)
{
    return os << data.scenario;
}

class StartGuards: public ::testing::TestWithParam<GuardCase> {};

TEST_P(StartGuards, PanicWhenTheStepIsStartedTwice) {
    const GuardCase data = GetParam();
    const ProgramResult result = runProgram({"prog"}, {std::string("ASMATIC_EXIT=") + data.scenario});

    EXPECT_EQ(result.out, data.out);
    EXPECT_NE(result.err.find(data.message), std::string::npos) << result.err;
    EXPECT_EQ(result.status, FATAL_PANIC);
}

INSTANTIATE_TEST_SUITE_P(Start, StartGuards, ::testing::Values(
    GuardCase{"init-exit0", "", "exit0 called during or after init"},
    GuardCase{"main-exit0", "", "exit0 called during or after init"},
    GuardCase{"main-exit1", "", "exit1 called during or after main"},
    GuardCase{"fini-exit1", "", "exit1 called during or after main"},
    GuardCase{"fini-code7", "", "exit called during or after prefini"},
    GuardCase{"fini-atexit", "", "atexit called during or after prefini"}, // would never run
    GuardCase{"fini-exit2", "", "exit2 called during or after fini"},
    GuardCase{"all-exit2", "P1 F2 ", "exit2 called during or after fini"},  // steps skipped: fini run once, not until the counter catches up
    GuardCase{"all-code7", "P1 F2 ", "exit called during or after prefini"} // same with exit
), [](const ::testing::TestParamInfo<GuardCase>& info)
{
    std::string name = info.param.scenario;

    for (char& c: name)
        c = c == '-' ? '_' : c;
    return name;
});

/* ------------------------------- stack canary ------------------------------- */

TEST(Start, StackSmashedEndsTheProgramAtOnce) {
    for (const char* action: {"smashed", "chkfail"}) { // stack_smashed, __stack_chk_fail: same function
        const ProgramResult result = runProgram({"prog"}, {std::string("ASMATIC_EXIT=main-") + action});

        EXPECT_EQ(result.out, "") << action; // no fini function: the trace is never written
        EXPECT_NE(result.err.find("stack smashing detected"), std::string::npos) << result.err;
        EXPECT_EQ(result.status, FATAL_STACK_SMASH) << action;
    }
}

TEST(Start, RandomEndOfTheFatalMessage) {
    std::set<std::string> messages;

    for (int i = 0; i < 20; ++i)
        messages.insert(runProgram({"prog"}, {"ASMATIC_EXIT=main-smashed"}).err);
    EXPECT_GT(messages.size(), 1u) << *messages.begin(); // 16 texts: 20 times the same one is not luck
}

/* ------------------------------- tls ------------------------------- */

// runs one of the programs built from tests/start/tls.cpp
static ProgramResult runTls(const std::string& name, const std::vector<std::string>& argv = {"prog"})
{
    return runProgram(argv, {}, TESTS_TLS_PROGRAM + name);
}

class StartTls: public ::testing::TestWithParam<const char *> {};

TEST_P(StartTls, VariablesAndTcb) {
    const ProgramResult result = runTls(GetParam());

    EXPECT_EQ(result.out.find('!'), std::string::npos) << result.out; // one "!<check>" per failed check
    EXPECT_EQ(result.err, "");
    EXPECT_EQ(result.status, 42);
}

TEST_P(StartTls, CanaryChangesAtEachStart) {
    const std::string first = runTls(GetParam()).out;
    const std::string second = runTls(GetParam()).out;

    ASSERT_EQ(first.rfind("canary=", 0), 0u) << first;
    EXPECT_NE(first, second);
}

TEST_P(StartTls, OverflowDetected) {
    const ProgramResult result = runTls(GetParam(), {"prog", "smash"});

    EXPECT_NE(result.err.find("stack smashing detected"), std::string::npos) << result.err;
    EXPECT_EQ(result.status, FATAL_STACK_SMASH);
}

INSTANTIATE_TEST_SUITE_P(Start, StartTls, ::testing::Values("static", "static_pie", "pie", "none", "no_random"),
[](const ::testing::TestParamInfo<const char *>& info)
{
    return std::string(info.param);
});

// ld.so ./prog: AT_BASE is 0, the addresses and the preinit array are still done by ld.so
TEST(Start, PieGivenToLdSo) {
    const std::string loader = "/lib64/ld-linux-x86-64.so.2";

    if (access(loader.c_str(), X_OK) != 0)
        GTEST_SKIP() << loader << " not found";
    const ProgramResult result = runProgram({"ld.so", TESTS_TLS_PROGRAM "pie"}, {}, loader);

    EXPECT_EQ(result.out.find('!'), std::string::npos) << result.out;
    EXPECT_EQ(result.err, "");
    EXPECT_EQ(result.status, 42);
}

TEST(Start, TlsBlockFull) {
    const ProgramResult result = runTls("full");

    EXPECT_EQ(result.out.find('!'), std::string::npos) << result.out;
    EXPECT_EQ(result.status, 42);
}

TEST(Start, TlsThatDoesNotFitIsFatal) {
    for (const char* name: {"too_big", "too_aligned"}) {
        const ProgramResult result = runTls(name);

        EXPECT_EQ(result.out, "") << name; // main never called
        EXPECT_NE(result.err.find("thread local storage setup failed"), std::string::npos) << result.err;
        EXPECT_EQ(result.status, FATAL_TLS) << name;
    }
}
