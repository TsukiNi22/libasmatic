/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 08/12/2026 by @author Tsukini

File Name:
##  @file asm_strlen.cpp

File Description:
##  Unit tests of asm_strlen (compared to the strlen of the libc)
\**************************************************************/

#include "libasmatic/asmatic.h"
#include <gtest/gtest.h>
#include <cstring>
#include <string>

/* Nominal */
TEST(AsmStrlen, SameAsLibc)
{
    const char* const strs[] = {"a", "Hello, World!", "tab\tand\nnewline", "\xff\x80 non ascii"};

    for (const char* str: strs)
        EXPECT_EQ(asm_strlen(str), std::strlen(str)) << "str: " << str;
}

TEST(AsmStrlen, LongString)
{
    const std::string str(1 << 20, 'x'); // 1 MiB

    EXPECT_EQ(asm_strlen(str.c_str()), str.size());
}

/* Edge */
TEST(AsmStrlen, EmptyString)
{
    EXPECT_EQ(asm_strlen(""), 0u);
}

TEST(AsmStrlen, StopsAtFirstNul)
{
    const char str[] = "abc\0def";

    EXPECT_EQ(asm_strlen(str), 3u);
}

/* Error */
TEST(AsmStrlen, NullPointer)
{
    EXPECT_EQ(asm_strlen(nullptr), 0u);
}
