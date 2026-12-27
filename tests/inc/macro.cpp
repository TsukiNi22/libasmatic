/**************************************************************\

 ██╗  ██╗ █████╗ ██████╗ ████████╗ █████╗ ███╗   ██╗██╗ █████╗
 ╚██╗██╔╝██╔══██╗██╔══██╗╚══██╔══╝██╔══██╗████╗  ██║██║██╔══██╗
  ╚███╔╝ ███████║██████╔╝   ██║   ███████║██╔██╗ ██║██║███████║
  ██╔██╗ ██╔══██║██╔══██╗   ██║   ██╔══██║██║╚██╗██║██║██╔══██║
 ██╔╝ ██╗██║  ██║██║  ██║   ██║   ██║  ██║██║ ╚████║██║██║  ██║
 ╚═╝  ╚═╝╚═╝  ╚═╝╚═╝  ╚═╝   ╚═╝   ╚═╝  ╚═╝╚═╝  ╚═══╝╚═╝╚═╝  ╚═╝

Edition:
##  @date 27/12/2026 by @author Tsukini

File Name:
##  @file macro.cpp

File Description:
##  Unit tests of the stack macros of utils/macro.inc (salign, usalign, salignz)
##  and of the canary macros of system/canary.inc, through the probes of tests/tools/macro.asm
\**************************************************************/

#include <gtest/gtest.h>
#include <asmatic.h>
#include <cstdint>

/* Helpers */
struct TestsRsp {
    uint64_t first;  // rax
    uint64_t second; // rdx
};

extern "C" {
    extern const uint64_t tests_inc_STACK_ALIGN;     // tests/tools/constants.asm
    extern const uint64_t tests_inc_STACK_SLOT_SIZE; // tests/tools/constants.asm
    TestsRsp tests_salign(void);                     // bytes taken by salign, bytes left after usalign
    TestsRsp tests_salignz(uint64_t shift);          // rsp before salignz (rsp moved down by shift), rsp after
    int tests_canary(uint64_t size);                 // writes size bytes in a buffer of 16 bytes, returns 42

    // called by _canary_fini, same end as the one of start.asm (not linked: it would pull the _start of libasmatic)
    void stack_smashed(void) noexcept
    {
        fatal(nullptr, FATAL_STACK_SMASH);
    }
}

/* ------------------------------- salign / usalign ------------------------------- */

TEST(MacroInc, SalignTakesOneStackSlot) {
    EXPECT_EQ(tests_salign().first, tests_inc_STACK_SLOT_SIZE);
}

TEST(MacroInc, UsalignGivesTheSlotBack) {
    EXPECT_EQ(tests_salign().second, 0u);
}

/* ------------------------------- salignz ------------------------------- */

class MacroIncSalignz: public ::testing::TestWithParam<uint64_t> {};

TEST_P(MacroIncSalignz, RspDownToTheNextAlignedValue) {
    const TestsRsp rsp = tests_salignz(GetParam());

    EXPECT_EQ(rsp.second % tests_inc_STACK_ALIGN, 0u);
    EXPECT_LE(rsp.second, rsp.first);                        // never up: what is above rsp stays untouched
    EXPECT_LT(rsp.first - rsp.second, tests_inc_STACK_ALIGN); // the closest aligned value
}

TEST(MacroInc, SalignzKeepsAnAlignedRsp) {
    for (uint64_t shift = 0; shift < 16; ++shift) {
        const TestsRsp rsp = tests_salignz(shift);

        if (rsp.first % tests_inc_STACK_ALIGN == 0)
            EXPECT_EQ(rsp.second, rsp.first) << "shift " << shift;
    }
}

INSTANTIATE_TEST_SUITE_P(MacroInc, MacroIncSalignz, ::testing::Range<uint64_t>(0, 16)); // every rsp % 16

/* ------------------------------- _canary_init / _canary_fini ------------------------------- */

TEST(CanaryInc, ReturnValueKeptWithoutOverflow) {
    EXPECT_EQ(tests_canary(0), 42);
    EXPECT_EQ(tests_canary(16), 42); // buffer full
}

TEST(CanaryInc, OverflowDetected) {
    EXPECT_EXIT((void) tests_canary(17), ::testing::ExitedWithCode(FATAL_STACK_SMASH), "stack smashing detected"); // one byte is enough
    EXPECT_EXIT((void) tests_canary(32), ::testing::ExitedWithCode(FATAL_STACK_SMASH), "stack smashing detected"); // return address changed too
}
