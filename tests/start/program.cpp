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
##  @file program.cpp

File Description:
##  Program started by the _start of libasmatic (no libc, static, non-PIE),
##  run by tests/start/start.cpp: writes the trace of the preinit / init / main /
##  fini calls and of what they received, main returns 42.
##  ASMATIC_EXIT=<step>-<action> in the environment: the step (preinit, init,
##  main, fini, all of them with all) calls an exit point (exit0, exit1, exit1-odd, exit2, exit3), exit(n)
##  (code<n>), _exit(n) (quick<n>), stack_smashed (smashed), __stack_chk_fail (chkfail)
##  or registers atexit functions (atexit...)
\**************************************************************/

// xstyle: ignore-file CPP-THIS (_argc / _argv are the globals of _start, not members)
// xstyle: ignore-file CPP-BRACE-OWN-LINE (functions: brace on its own line, like the other tests)

#define _Start
#define _String
#include <asmatic.h>

/* Helpers */
namespace {
    char trace[1024];         // written on stdout by the last fini function
    unsigned long traceLen = 0;

    long sysWrite(int fd, const char* buf, unsigned long size)
    {
        long ret;

        asm volatile("syscall" : "=a"(ret) : "a"(1), "D"(fd), "S"(buf), "d"(size) : "rcx", "r11", "memory");
        return ret;
    }

    void add(const char* str)
    {
        for (; *str != '\0' && traceLen < sizeof(trace); ++str)
            trace[traceLen++] = *str;
    }

    // writes the trace on stdout (nothing to do on error: the test sees a missing trace)
    void flush(void)
    {
        (void) sysWrite(1, trace, traceLen);
        traceLen = 0;
    }

    // rest of str after prefix, nullptr if str does not start with it
    const char* after(const char* str, const char* prefix)
    {
        for (; *prefix != '\0'; ++str, ++prefix)
            if (*str != *prefix)
                return nullptr;
        return str;
    }

    bool same(const char* str, const char* other)
    {
        const char* rest = after(str, other);

        return rest != nullptr && *rest == '\0';
    }

    // value of ASMATIC_EXIT, "" when it is not in the environment
    const char* scenario(void)
    {
        for (char** var = _environ; *var != nullptr; ++var)
            if (const char* value = after(*var, "ASMATIC_EXIT="); value != nullptr)
                return value;
        return "";
    }

    // exit point called with rsp + 8 off by 8 (what an assembly caller can do): _start must realign
    [[noreturn]] void exit1Odd(void)
    {
        asm volatile("sub $8, %%rsp\n\tcall exit1" ::: "memory");
        __builtin_unreachable();
    }

    void checkAligned(const char* tag); // defined with the steps

    /* the functions registered by atexit (run before the fini array, last registered first) */
    void atexit1(void)
    {
        checkAligned("A1");
        add("A1 ");
    }

    void atexit2(void)
    {
        checkAligned("A2");
        add("A2 ");
    }

    void atexitFill(void)
    {
        add("a");
    }

    // registers atexit1 then atexit2, a NULL function must be refused
    void registerAtexit(void)
    {
        if (atexit(nullptr) != ASMATIC_KO)
            add("!null ");
        if (atexit(atexit1) != ASMATIC_OK || atexit(atexit2) != ASMATIC_OK)
            add("!atexit ");
    }

    // fills the 32 slots, the 33rd must be refused
    void fillAtexit(void)
    {
        for (int i = 0; i < 32; ++i)
            if (atexit(atexitFill) != ASMATIC_OK)
                add("!atexit ");
        if (atexit(atexitFill) != ASMATIC_KO)
            add("!full ");
    }

    // calls the exit point of the scenario when it targets this step, returns otherwise
    void runScenario(const char* step)
    {
        const char* action = after(scenario(), step);

        // all-<action>: every step calls the exit point, the trace is written at each one (a panic would lose it)
        if (action == nullptr && (action = after(scenario(), "all")) != nullptr)
            flush();
        if (action == nullptr || *action != '-')
            return;
        ++action;
        if (same(action, "exit0"))
            exit0();
        if (same(action, "exit1"))
            exit1();
        if (same(action, "exit1-odd"))
            exit1Odd();
        if (same(action, "exit2"))
            exit2();
        if (same(action, "exit3")) {
            flush(); // the fini array (which writes the trace) is skipped
            exit3();
        }
        if (same(action, "smashed"))
            stack_smashed();
        if (same(action, "chkfail"))
            __stack_chk_fail();
        if (same(action, "atexit"))
            registerAtexit();
        if (same(action, "atexit-full"))
            fillAtexit();
        if (same(action, "atexit-exit2")) {
            registerAtexit();
            exit2();
        }
        if (const char* code = after(action, "atexit-code"); code != nullptr) {
            registerAtexit();
            exit(*code - '0');
        }
        if (const char* code = after(action, "quick"); code != nullptr) {
            flush(); // the atexit functions and the fini array are skipped
            _exit(*code - '0');
        }
        if (const char* code = after(action, "code"); code != nullptr) {
            int value = 0;

            for (; *code >= '0' && *code <= '9'; ++code)
                value = value * 10 + (*code - '0');
            exit(value);
        }
    }

    void addNumber(unsigned long number)
    {
        char digits[24];
        int len = 0;

        do {
            digits[len++] = static_cast<char>('0' + number % 10);
            number /= 10;
        } while (number != 0);
        while (len > 0) {
            const char digit[2] = {digits[--len], '\0'};
            add(digit);
        }
    }

    // System V: rsp + 8 is 16-aligned at the entry, rbp (frame pointer) is 16-aligned after the push
    void checkAligned(const char* tag)
    {
        if ((reinterpret_cast<unsigned long>(__builtin_frame_address(0)) & 15) != 0) {
            add("!align:");
            add(tag);
            add(" ");
        }
    }

    // the arguments given to preinit / init / main are the globals of _start
    void checkArgs(const char* tag, int argc, char** argv, char** envp, unsigned long* aux)
    {
        if (argc != _argc || argv != _argv || envp != _environ || aux != _auxv) {
            add("!args:");
            add(tag);
            add(" ");
        }
    }

    /* the functions of the arrays */
    void preinit1(int argc, char** argv, char** envp, unsigned long* aux)
    {
        checkAligned("P1");
        checkArgs("P1", argc, argv, envp, aux);
        add("P1 ");
        runScenario("preinit");
    }

    void preinit2(int argc, char** argv, char** envp, unsigned long* aux)
    {
        checkAligned("P2");
        checkArgs("P2", argc, argv, envp, aux);
        add("P2 ");
    }

    void init1(int argc, char** argv, char** envp, unsigned long* aux)
    {
        checkAligned("I1");
        checkArgs("I1", argc, argv, envp, aux);
        add("I1 ");
        runScenario("init");
    }

    void init2(int argc, char** argv, char** envp, unsigned long* aux)
    {
        checkAligned("I2");
        checkArgs("I2", argc, argv, envp, aux);
        add("I2 ");
    }

    void fini1(void) // first of the array: called last
    {
        checkAligned("F1");
        add("F1");
        flush();
    }

    void fini2(void)
    {
        checkAligned("F2");
        add("F2 ");
        runScenario("fini");
    }

    using InitFn = void (*)(int, char **, char **, unsigned long *);
    using FiniFn = void (*)(void);
}

/* the arrays read by _start (filled in this order by the linker) */
[[gnu::section(".preinit_array"), gnu::used]] const InitFn preinitArray[] = {preinit1, preinit2};
[[gnu::section(".init_array"), gnu::used]] const InitFn initArray[] = {init1, init2};
[[gnu::section(".fini_array"), gnu::used]] const FiniFn finiArray[] = {fini1, fini2};

// C name: -ffreestanding makes main a plain (mangled) function
extern "C" int main(int argc, char** argv, char** envp, unsigned long* aux)
{
    checkAligned("M");
    checkArgs("M", argc, argv, envp, aux);
    add("M ");

    // exit tests: only the trace of the steps
    if (*scenario() != '\0')
    {
        runScenario("main");
        return 42;
    }

    // argc and the arguments (strlen of libasmatic on each one)
    add("argc=");
    addNumber(static_cast<unsigned long>(argc));
    add(" argv=");
    for (int i = 0; i < argc; ++i)
    {
        add(argv[i]);
        add("(");
        addNumber(strlen(argv[i]));
        add(i + 1 < argc ? ")|" : ")");
    }
    if (argv[argc] != nullptr)
        add(" !argv-null");

    // the environment, ended by NULL
    long envc = 0;
    add(" env=");
    for (; envp[envc] != nullptr; ++envc)
    {
        add(envc > 0 ? "|" : "");
        add(envp[envc]);
    }

    // auxv: right after the NULL of the environment, pairs ended by AT_NULL, AT_PAGESZ (6) = page size
    if (reinterpret_cast<unsigned long *>(envp + envc + 1) != aux)
        add(" !auxv-place");
    unsigned long pageSize = 0;
    for (unsigned long* pair = aux; pair[0] != 0; pair += 2)
        if (pair[0] == 6)
            pageSize = pair[1];
    add(" pagesz=");
    addNumber(pageSize);
    add(" ");
    return 42;
}
