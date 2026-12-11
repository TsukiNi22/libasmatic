/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 11/12/2026 by @author Tsukini

File Name:
##  @file len.cpp

File Description:
##  Unit tests of strlen (compared to a reference loop, the symbol is the one of libasmatic)
\**************************************************************/

#include "../tools/abi.hpp"
#include <gtest/gtest.h>
#include <sys/mman.h>
#include <asmatic.h>
#include <cstdint>
#include <string>
#include <vector>

/* Helpers */
// the call goes through a volatile pointer: the compiler can't fold strlen("...") (the asm one must run)
static size_t (*volatile asm_strlen)(const char *) = &strlen;

static size_t reference(const char* str)
{
    size_t len = 0;

    while (str[len] != '\0')
        ++len;
    return len;
}

/* Nominal */
TEST(Strlen, SameAsReference)
{
    const char* const strs[] = {"a", "Hello, World!", "tab\tand\nnewline", "\xff\x80 non ascii"};

    for (const char* str: strs)
        EXPECT_EQ(asm_strlen(str), reference(str)) << "str: " << str;
}

TEST(Strlen, EveryLengthAndAlignment)
{
    std::vector<char> buffer(512, 'x');

    for (size_t align = 0; align < 16; ++align)
        for (size_t len = 0; len < 300; ++len) {
            buffer[align + len] = '\0';
            EXPECT_EQ(asm_strlen(buffer.data() + align), len) << "align: " << align << ", len: " << len;
            buffer[align + len] = 'x'; // back to a plain byte for the next length
        }
}

TEST(Strlen, LongString)
{
    const std::string str(1 << 20, 'x'); // 1 MiB

    EXPECT_EQ(asm_strlen(str.c_str()), str.size());
}

/* Edge */
TEST(Strlen, EmptyString)
{
    EXPECT_EQ(asm_strlen(""), 0u);
}

TEST(Strlen, StopsAtTheFirstNul)
{
    const char str[] = "abc\0def";

    EXPECT_EQ(asm_strlen(str), 3u);
}

TEST(Strlen, EveryByteValueButZero)
{
    std::string str;

    for (int byte = 1; byte < 256; ++byte)
        str.push_back(static_cast<char>(byte));
    EXPECT_EQ(asm_strlen(str.c_str()), 255u);
}

TEST(Strlen, NeverReadsAfterTheNul)
{
    // the string ends exactly at the end of a page, the next page can't be read
    const size_t page = 4096;
    char* const map = static_cast<char *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));

    ASSERT_NE(map, MAP_FAILED);
    ASSERT_EQ(mprotect(map + page, page, PROT_NONE), 0);

    char* const str = map + page - 6; // "hello" + NUL: the NUL is the last readable byte
    for (size_t i = 0; i < 5; ++i)
        str[i] = 'a' + static_cast<char>(i);
    str[5] = '\0';

    EXPECT_EQ(asm_strlen(str), 5u);
    EXPECT_EQ(munmap(map, 2 * page), 0);
}

/* Error */
TEST(Strlen, NullPointer)
{
    EXPECT_EQ(asm_strlen(nullptr), static_cast<size_t>(KO)); // SIZE_MAX, the error value of the library
    EXPECT_EQ(asm_strlen(nullptr), SIZE_MAX);
}

/* ABI */
TEST(Strlen, KeepsTheCalleeSavedRegisters)
{
    const TestsCall found = tests::tools::call(reinterpret_cast<const void*>(strlen), tests::tools::arg("hello"));
    const TestsCall null = tests::tools::call(reinterpret_cast<const void*>(strlen), 0);

    EXPECT_EQ(found.ret, 5);
    EXPECT_EQ(found.regsOk, 1u);
    EXPECT_EQ(null.ret, KO);
    EXPECT_EQ(null.regsOk, 1u);
}
