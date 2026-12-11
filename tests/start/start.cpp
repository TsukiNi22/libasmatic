/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
Edition:
##  @date 11/12/2026 by @author Tsukini

File Name:
##  @file start.cpp

File Description:
##  Unit tests of _start (src/asmatic/start.asm): runs tests/start/program.cpp
##  (linked without libc) and checks the order of the arrays, the arguments,
##  the globals, the stack alignment and the exit code (not the exit points)
\**************************************************************/

#include <gtest/gtest.h>
#include <sys/wait.h>
#include <unistd.h>
#include <cerrno>
#include <string>
#include <vector>

#ifndef TESTS_START_PROGRAM
    #error "TESTS_START_PROGRAM (path of the program started by the _start of libasmatic) is not defined"
#endif

/* Helpers */
struct ProgramResult {
    std::string out; // stdout
    int status = -1; // exit code, -1 if killed
};

// runs the program with exactly these arguments and environment (timeout: 10 s)
static ProgramResult runProgram(std::vector<std::string> args, std::vector<std::string> env)
{
    ProgramResult result;
    int fds[2];

    if (pipe(fds) != 0)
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
        close(fds[0]);
        close(fds[1]);
        (void) execve(TESTS_START_PROGRAM, argv.data(), envp.data()); // returns only on error
        _exit(127);
    }
    close(fds[1]);

    char buffer[512];
    for (ssize_t size; (size = read(fds[0], buffer, sizeof(buffer))) != 0;) {
        if (size < 0 && errno == EINTR)
            continue;
        if (size < 0)
            break;
        result.out.append(buffer, static_cast<size_t>(size));
    }
    close(fds[0]);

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
