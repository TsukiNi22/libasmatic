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
##  @file tls.cpp

File Description:
##  Program started by the _start of libasmatic (no libc), built several times by
##  tests/CMakeLists.txt and run by tests/start/start.cpp: checks what tls_setup
##  prepared and the corrected addresses (PIE), writes canary=<hex> then one !<check> per failed check, main returns 42.
##  With an argument: overflows a buffer, the changed canary must end the program.
##  TLS_NONE: no thread_local, TLS_NO_RANDOM: AT_RANDOM hidden from _start,
##  TLS_BYTES / TLS_ALIGNMENT: only one thread_local array of this size / alignment
\**************************************************************/

// xstyle: ignore-file CPP-BRACE-OWN-LINE (functions: brace on its own line, like the other tests)

#ifndef TLS_ALIGNMENT
    #define TLS_ALIGNMENT 1
#endif

#ifdef TLS_NO_RANDOM
    // entry point set before _start: turns AT_RANDOM (25) into AT_IGNORE (1) in the auxv
    asm(R"(
        .pushsection .text
        .globl tls_entry
        tls_entry:
            mov (%rsp), %rax
            lea 16(%rsp, %rax, 8), %rdi
        1:  mov (%rdi), %rax
            add $8, %rdi
            test %rax, %rax
            jnz 1b
        2:  mov (%rdi), %rax
            test %rax, %rax
            jz 4f
            cmp $25, %rax
            jne 3f
            movq $1, (%rdi)
        3:  add $16, %rdi
            jmp 2b
        4:  jmp _start
        .popsection
    )");
#endif

/* Helpers */
namespace {
#if defined(TLS_BYTES)
    alignas(TLS_ALIGNMENT) thread_local volatile char bytes[TLS_BYTES] = {1};
#elif !defined(TLS_NONE)
    thread_local volatile double real = 1.5;         // .tdata
    thread_local volatile int number = 5;            // .tdata
    thread_local volatile int zero;                  // .tbss
    alignas(32) thread_local volatile int wide = 7;  // .tdata, biggest alignment
#endif

    void write(const char* str)
    {
        unsigned long size = 0;
        long ret;

        while (str[size] != '\0')
            ++size;
        asm volatile("syscall" : "=a"(ret) : "a"(1), "D"(1), "S"(str), "d"(size) : "rcx", "r11", "memory");
    }

    void check(bool valid, const char* message)
    {
        if (!valid)
            write(message);
    }

    void writeHex(unsigned long value)
    {
        char text[17];

        for (int i = 0; i < 16; ++i)
            text[i] = "0123456789abcdef"[(value >> (60 - 4 * i)) & 0xf];
        text[16] = '\0';
        write(text);
    }

    // writes size bytes in a buffer of 16
    void fill(int size)
    {
        volatile char buffer[16];

        for (volatile int i = 0; i < size; i = i + 1)
            buffer[i] = 1;
    }

    #ifndef TLS_BYTES
        // addresses stored in the data: wrong in a static PIE until _start corrects them
        const char* const volatile texts[] = {"ab", "cde"};
        int preinitCount = 0;
        int initCount = 0;

        void preinit(void)
        {
            ++preinitCount;
        }
        [[gnu::section(".preinit_array"), gnu::used]] void (*const preinitEntry)(void) = preinit;

        [[gnu::constructor]] void init(void)
        {
            ++initCount;
        }

        // called at a wrong address: crash, the exit code is not 42
        [[gnu::destructor]] void fini(void)
        {
            check(initCount == 1, " !fini");
        }

        #ifndef TLS_NONE
            thread_local int* volatile address = &initCount; // address stored in .tdata
            int initNumber = 0;

            [[gnu::constructor]] void initTls(void)
            {
                initNumber = number;
            }
        #endif
    #endif
}

// C name: -ffreestanding makes main a plain (mangled) function
extern "C" int main(int argc, char**)
{
    unsigned long self;
    unsigned long canary;

    if (argc > 1)
        fill(64);

    asm volatile("mov %%fs:0, %0" : "=r"(self));
    asm volatile("mov %%fs:0x28, %0" : "=r"(canary));
    write("canary=");
    writeHex(canary);
    check(self != 0 && *reinterpret_cast<unsigned long *>(self) == self, " !self");
    check(canary != 0 && (canary & 0xff) == 0, " !canary");
    fill(16); // full, not over: nothing detected

    #if defined(TLS_BYTES)
        check(bytes[0] == 1 && bytes[TLS_BYTES - 1] == 0, " !bytes");
    #elif !defined(TLS_NONE)
        volatile int* ptr = &number;

        check(real == 1.5 && number == 5 && wide == 7, " !tdata");
        check(zero == 0, " !tbss");
        check(reinterpret_cast<unsigned long>(&wide) % 32 == 0, " !align");
        number = 6;
        check(*ptr == 6, " !pointer"); // [fs:0] + offset: same variable as the direct access
        check(initNumber == 5, " !initTls"); // tls ready before the init array
        check(address == &initCount, " !address");
    #endif
    #ifndef TLS_BYTES
        check(preinitCount == 1, " !preinit"); // by ld.so or by _start, never both
        check(initCount == 1, " !init");
        check(texts[0][1] == 'b' && texts[1][2] == 'e', " !texts");
    #endif
    return 42;
}
