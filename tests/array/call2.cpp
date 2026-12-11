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
##  @file call2.cpp

File Description:
##  Unit tests of call_array2_ and call_rarray2_ (array of functions called
##  with n arguments taken from the caller stack, through tests_call)
\**************************************************************/

#include "../tools/abi.hpp"
#include <gtest/gtest.h>
#include <asmatic.h>
#include <cstdint>
#include <ostream>
#include <string>
#include <vector>

using Fn = void (*)(void);
using tests::tools::arg;

/* Helpers */
static constexpr uint64_t regArgs = 6; // rdi, rsi, rdx, rcx, r8, r9

// arguments 0x101, 0x102 ... pushed on the stack of the caller
static std::vector<uint64_t> makeArgs(uint64_t count)
{
    std::vector<uint64_t> args;

    for (uint64_t i = 0; i < count; ++i)
        args.push_back(0x101 + i);
    return args;
}

// calls fn(start, end, n) with the n arguments on the stack
static TestsCall run(const void* fn, const Fn* start, const Fn* end, uint64_t count)
{
    tests::tools::resetLog(count > regArgs ? count - regArgs : 0); // the probes overwrite their stack arguments
    return tests::tools::call(fn, arg(start), arg(end), count, makeArgs(count));
}

// first error on the arguments received by the logged calls, "" if every call got them
static std::string checkArgs(uint64_t count)
{
    const std::vector<uint64_t> args = makeArgs(count);

    for (uint64_t call = 0; call < tests_log_len; ++call)
        for (uint64_t i = 0; i < count && i < regArgs + 3; ++i) {
            const uint64_t got = i < regArgs ? tests_log[call].regs[i] : tests_log[call].stack[i - regArgs];

            if (got != args[i])
                return "call " + std::to_string(call) + ", arg " + std::to_string(i + 1) + ": " + std::to_string(got);
        }
    return "";
}

/* ------------------------------- call_array2_ / call_rarray2_ ------------------------------- */

struct Call2Case {
    bool reverse;   // call_rarray2_ instead of call_array2_
    uint64_t count; // number of arguments
};

static std::ostream& operator<<(std::ostream& os, const Call2Case& data)
{
    return os << (data.reverse ? "call_rarray2_" : "call_array2_") << " with " << data.count << " args";
}

class CallArray2Args: public ::testing::TestWithParam<Call2Case> {};

TEST_P(CallArray2Args, EveryCallGetsTheArguments) {
    const Call2Case data = GetParam();
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3};
    const void* fn = data.reverse ? reinterpret_cast<const void *>(call_rarray2_) : reinterpret_cast<const void *>(call_array2_);

    const TestsCall result = run(fn, array, array + 3, data.count);
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), data.reverse ? "321" : "123");
    EXPECT_TRUE(tests::tools::allAligned());
    EXPECT_EQ(checkArgs(data.count), "");
}

static std::vector<Call2Case> call2Cases(void)
{
    std::vector<Call2Case> cases;

    for (bool reverse: {false, true})
        for (uint64_t count = 0; count <= 12; ++count)
            cases.push_back({reverse, count});
    return cases;
}

static std::string call2Name(const ::testing::TestParamInfo<Call2Case>& info)
{
    const std::string direction = info.param.reverse ? "Reverse" : "Forward";

    return direction + std::to_string(info.param.count) + "Args";
}

INSTANTIATE_TEST_SUITE_P(Cases, CallArray2Args, ::testing::ValuesIn(call2Cases()), call2Name);

/* ------------------------------- call_array2_ ------------------------------- */

TEST(CallArray2, SingleItem) {
    const Fn array[] = {tests_probe2};

    const TestsCall result = run(reinterpret_cast<const void *>(call_array2_), array, array + 1, 4);
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(tests::tools::order(), "2");
    EXPECT_EQ(checkArgs(4), "");
}

TEST(CallArray2, OnlyTheRange) {
    const Fn array[] = {tests_probe0, tests_probe1, tests_probe2, tests_probe3};

    const TestsCall result = run(reinterpret_cast<const void *>(call_array2_), array + 1, array + 3, 2);
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(tests::tools::order(), "12");
}

TEST(CallArray2, ManyItemsManyArgs) {
    std::vector<Fn> array;

    for (int i = 0; i < 40; ++i)
        array.push_back(i % 2 ? tests_probe2 : tests_probe1);
    const TestsCall result = run(reinterpret_cast<const void *>(call_array2_), array.data(), array.data() + array.size(), 9);
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests_log_len, 40u);
    EXPECT_EQ(checkArgs(9), "");
}

TEST(CallArray2, EmptyRange) {
    const Fn array[] = {tests_probe1};

    const TestsCall result = run(reinterpret_cast<const void *>(call_array2_), array, array, 4);
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "");
}

TEST(CallArray2, NullBounds) {
    const Fn array[] = {tests_probe1};
    const void* fn = reinterpret_cast<const void *>(call_array2_);

    EXPECT_EQ(run(fn, nullptr, array + 1, 4).ret, KO);
    EXPECT_EQ(run(fn, array, nullptr, 4).ret, KO);
    const TestsCall result = run(fn, nullptr, nullptr, 8);
    EXPECT_EQ(result.ret, KO);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "");
}

/* ------------------------------- call_rarray2_ ------------------------------- */

TEST(CallRarray2, SingleItem) {
    const Fn array[] = {tests_probe2};

    const TestsCall result = run(reinterpret_cast<const void *>(call_rarray2_), array, array + 1, 4);
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(tests::tools::order(), "2");
    EXPECT_EQ(checkArgs(4), "");
}

TEST(CallRarray2, OnlyTheRange) {
    const Fn array[] = {tests_probe0, tests_probe1, tests_probe2, tests_probe3};

    const TestsCall result = run(reinterpret_cast<const void *>(call_rarray2_), array + 1, array + 3, 2);
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(tests::tools::order(), "21");
}

TEST(CallRarray2, EmptyRange) {
    const Fn array[] = {tests_probe1};

    const TestsCall result = run(reinterpret_cast<const void *>(call_rarray2_), array, array, 4);
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "");
}

TEST(CallRarray2, NullBounds) {
    const Fn array[] = {tests_probe1};
    const void* fn = reinterpret_cast<const void *>(call_rarray2_);

    EXPECT_EQ(run(fn, nullptr, array + 1, 4).ret, KO);
    EXPECT_EQ(run(fn, array, nullptr, 4).ret, KO);
    const TestsCall result = run(fn, nullptr, nullptr, 8);
    EXPECT_EQ(result.ret, KO);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "");
}
