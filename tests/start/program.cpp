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
##  @file program.cpp

File Description:
##  Program started by the _start of libasmatic (no libc, static, non-PIE),
##  run by tests/start/start.cpp: writes the trace of the preinit / init / main /
##  fini calls and of what they received, main returns 42
\**************************************************************/

// xstyle: ignore-file CPP-THIS (_argc / _argv are the globals of _start, not members)
// xstyle: ignore-file CPP-BRACE-OWN-LINE (functions: brace on its own line, like the other tests)

#define _AsmStart
#define _AsmString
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
        (void) sysWrite(1, trace, traceLen); // nothing to do on error: the test sees a missing trace
    }

    void fini2(void)
    {
        checkAligned("F2");
        add("F2 ");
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
