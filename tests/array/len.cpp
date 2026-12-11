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
##  Unit tests of arraylen (number of items before the all-zero one)
\**************************************************************/

#include "../tools/abi.hpp"
#include <gtest/gtest.h>
#include <sys/mman.h>
#include <asmatic.h>
#include <cstdint>
#include <cstring>
#include <random>
#include <vector>

/* Helpers */
static int64_t reference(const uint8_t* array, size_t item_size)
{
    for (int64_t i = 0;; ++i) {
        bool zero = true;

        for (size_t byte = 0; byte < item_size; ++byte)
            zero = zero && array[static_cast<size_t>(i) * item_size + byte] == 0;
        if (zero)
            return i;
    }
}

/* Nominal */
TEST(Arraylen, Bytes)
{
    const uint8_t array[] = {1, 2, 3, 0, 9};

    EXPECT_EQ(arraylen(array, sizeof(uint8_t)), 3);
}

TEST(Arraylen, Words)
{
    const uint16_t array[] = {1, 2, 3, 4, 0, 7};

    EXPECT_EQ(arraylen(array, sizeof(uint16_t)), 4);
}

TEST(Arraylen, Dwords)
{
    const int32_t array[] = {-1, 5, 0, 8};

    EXPECT_EQ(arraylen(array, sizeof(int32_t)), 2);
}

TEST(Arraylen, Pointers)
{
    const char* const array[] = {"a", "b", "c", nullptr, "d"}; // argv / envp like

    EXPECT_EQ(arraylen(array, sizeof(char *)), 3);
}

TEST(Arraylen, OddAndBigItemSize)
{
    uint8_t three[3 * 4] = {1, 0, 0, 0, 2, 0, 0, 0, 0, 3, 0, 0}; // items {1,0,0} {0,2,0} {0,0,0}... 3 bytes each

    EXPECT_EQ(arraylen(three, 3), 2); // the third item is the first all-zero one ({0,3,0} is not)

    uint8_t big[5 * 40] = {};
    std::memset(big, 1, 4 * 40);
    EXPECT_EQ(arraylen(big, 40), 4);
}

/* Edge */
TEST(Arraylen, EmptyArray)
{
    const uint32_t array[] = {0};

    EXPECT_EQ(arraylen(array, sizeof(uint32_t)), 0);
}

TEST(Arraylen, ItemWithZeroBytesIsNotTheEnd)
{
    // only one byte of the item is not zero: the item is not zero
    const uint32_t array[] = {0x00000100u, 0x01000000u, 0x00010000u, 0x00000001u, 0};

    EXPECT_EQ(arraylen(array, sizeof(uint32_t)), 4);
}

TEST(Arraylen, LastByteOfTheItemDecides)
{
    const uint16_t array[] = {0x0100, 0x0001, 0x0000, 0x0001};

    EXPECT_EQ(arraylen(array, sizeof(uint16_t)), 2);
}

TEST(Arraylen, NeverReadsAfterTheZeroItem)
{
    // the zero item ends exactly at the end of a page, the next page can't be read
    const size_t page = 4096;
    uint8_t* const map = static_cast<uint8_t *>(mmap(nullptr, 2 * page, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0));

    ASSERT_NE(map, MAP_FAILED);
    ASSERT_EQ(mprotect(map + page, page, PROT_NONE), 0);

    uint32_t* const array = reinterpret_cast<uint32_t *>(map + page - 3 * sizeof(uint32_t));
    array[0] = 11;
    array[1] = 22;
    array[2] = 0;

    EXPECT_EQ(arraylen(array, sizeof(uint32_t)), 2);
    EXPECT_EQ(munmap(map, 2 * page), 0);
}

TEST(Arraylen, RandomAgainstReference)
{
    std::mt19937 gen(42);

    for (size_t item_size = 1; item_size <= 33; ++item_size)
        for (int run = 0; run < 50; ++run) {
            const size_t count = gen() % 40;
            std::vector<uint8_t> array((count + 1) * item_size);

            for (size_t item = 0; item < count; ++item) {
                for (size_t byte = 0; byte < item_size; ++byte)
                    array[item * item_size + byte] = (gen() % 3 == 0) ? 0 : static_cast<uint8_t>(gen() | 1); // sparse zero bytes
                array[item * item_size + gen() % item_size] = 1; // but never a whole zero item before the end
            }
            // the last item is all zero (already: vector zero init)
            EXPECT_EQ(arraylen(array.data(), item_size), reference(array.data(), item_size))
                << "item size: " << item_size << ", count: " << count;
        }
}

/* Error */
TEST(Arraylen, NullArray)
{
    EXPECT_EQ(arraylen(nullptr, 4), KO);
}

TEST(Arraylen, ZeroItemSize)
{
    const uint32_t array[] = {1, 0};

    EXPECT_EQ(arraylen(array, 0), KO);
}

/* ABI */
TEST(Arraylen, KeepsTheCalleeSavedRegisters)
{
    const uint32_t array[] = {1, 2, 0};
    const TestsCall found = tests::tools::call(reinterpret_cast<const void*>(arraylen), tests::tools::arg(array), sizeof(uint32_t));
    const TestsCall null = tests::tools::call(reinterpret_cast<const void*>(arraylen), 0, sizeof(uint32_t));
    const TestsCall zero = tests::tools::call(reinterpret_cast<const void*>(arraylen), tests::tools::arg(array), 0);

    EXPECT_EQ(found.ret, 2);
    EXPECT_EQ(found.regsOk, 1u);
    EXPECT_EQ(null.ret, KO);
    EXPECT_EQ(null.regsOk, 1u);
    EXPECT_EQ(zero.ret, KO);
    EXPECT_EQ(zero.regsOk, 1u);
}
