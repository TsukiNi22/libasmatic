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
##  @file call.cpp

File Description:
##  Unit tests of call_array, call_rarray (array ended by NULL) and of their
##  range versions call_array_, call_rarray_ ([start, end))
\**************************************************************/

#include "../tools/abi.hpp"
#include <gtest/gtest.h>
#include <asmatic.h>
#include <cstdint>
#include <string>
#include <vector>

using Fn = void (*)(void);
using tests::tools::arg;

/* Helpers */
static std::vector<int> calls; // filled by the C++ functions below

static void pushOne(void)
{
    calls.push_back(1);
}

static void pushTwo(void)
{
    calls.push_back(2);
}

// probes cycling 1, 2, 3 (count items, then NULL)
static std::vector<Fn> cycle(size_t count)
{
    const Fn probes[] = {tests_probe1, tests_probe2, tests_probe3};
    std::vector<Fn> array;

    for (size_t i = 0; i < count; ++i)
        array.push_back(probes[i % 3]);
    array.push_back(nullptr);
    return array;
}

static std::string repeat(const std::string& pattern, size_t count)
{
    std::string str;

    for (size_t i = 0; i < count; ++i)
        str += pattern[i % pattern.size()];
    return str;
}

/* ------------------------------- call_array ------------------------------- */

TEST(CallArray, CallsFirstToLast) {
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3, nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_array(array), OK);
    EXPECT_EQ(tests::tools::order(), "123");
}

TEST(CallArray, SingleItem) {
    const Fn array[] = {tests_probe2, nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_array(array), OK);
    EXPECT_EQ(tests::tools::order(), "2");
}

TEST(CallArray, EmptyArray) {
    const Fn array[] = {nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_array(array), OK);
    EXPECT_EQ(tests::tools::order(), "");
}

TEST(CallArray, StopsAtTheFirstNull) {
    const Fn array[] = {tests_probe1, tests_probe2, nullptr, tests_probe3, nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_array(array), OK);
    EXPECT_EQ(tests::tools::order(), "12");
}

TEST(CallArray, SameFunctionSeveralTimes) {
    const Fn array[] = {tests_probe1, tests_probe1, tests_probe1, nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_array(array), OK);
    EXPECT_EQ(tests::tools::order(), "111");
}

TEST(CallArray, ManyItems) {
    const std::vector<Fn> array = cycle(60);

    tests::tools::resetLog();
    EXPECT_EQ(call_array(array.data()), OK);
    EXPECT_EQ(tests::tools::order(), repeat("123", 60));
}

TEST(CallArray, CxxFunctions) {
    const Fn array[] = {pushOne, pushTwo, pushTwo, nullptr};

    calls.clear();
    EXPECT_EQ(call_array(array), OK);
    EXPECT_EQ(calls, (std::vector<int>{1, 2, 2}));
}

TEST(CallArray, KeepsTheCalleeSavedRegistersAndAlignsTheStack) {
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3, nullptr};

    tests::tools::resetLog();
    const TestsCall result = tests::tools::call(reinterpret_cast<const void *>(call_array), arg(array));
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "123");
    EXPECT_TRUE(tests::tools::allAligned());
}

TEST(CallArray, NullArray) {
    tests::tools::resetLog();
    const TestsCall result = tests::tools::call(reinterpret_cast<const void *>(call_array), 0);
    EXPECT_EQ(result.ret, KO);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(call_array(nullptr), KO);
    EXPECT_EQ(tests::tools::order(), "");
}

/* ------------------------------- call_rarray ------------------------------- */

TEST(CallRarray, CallsLastToFirst) {
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3, nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray(array), OK);
    EXPECT_EQ(tests::tools::order(), "321");
}

TEST(CallRarray, SingleItem) {
    const Fn array[] = {tests_probe2, nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray(array), OK);
    EXPECT_EQ(tests::tools::order(), "2");
}

TEST(CallRarray, EmptyArray) {
    const Fn array[] = {nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray(array), OK);
    EXPECT_EQ(tests::tools::order(), "");
}

TEST(CallRarray, StartsBeforeTheFirstNull) {
    const Fn array[] = {tests_probe1, tests_probe2, nullptr, tests_probe3, nullptr};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray(array), OK);
    EXPECT_EQ(tests::tools::order(), "21");
}

TEST(CallRarray, ManyItems) {
    const std::vector<Fn> array = cycle(60);

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray(array.data()), OK);
    EXPECT_EQ(tests::tools::order(), repeat("321", 60)); // 60 items: the last one is probe3
}

TEST(CallRarray, CxxFunctions) {
    const Fn array[] = {pushOne, pushTwo, pushTwo, nullptr};

    calls.clear();
    EXPECT_EQ(call_rarray(array), OK);
    EXPECT_EQ(calls, (std::vector<int>{2, 2, 1}));
}

TEST(CallRarray, KeepsTheCalleeSavedRegistersAndAlignsTheStack) {
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3, nullptr};

    tests::tools::resetLog();
    const TestsCall result = tests::tools::call(reinterpret_cast<const void *>(call_rarray), arg(array));
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "321");
    EXPECT_TRUE(tests::tools::allAligned());
}

TEST(CallRarray, NullArray) {
    tests::tools::resetLog();
    const TestsCall result = tests::tools::call(reinterpret_cast<const void *>(call_rarray), 0);
    EXPECT_EQ(result.ret, KO);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(call_rarray(nullptr), KO);
    EXPECT_EQ(tests::tools::order(), "");
}

/* ------------------------------- call_array_ ------------------------------- */

TEST(CallArrayRange, CallsFirstToLast) {
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3};

    tests::tools::resetLog();
    EXPECT_EQ(call_array_(array, array + 3), OK);
    EXPECT_EQ(tests::tools::order(), "123");
}

TEST(CallArrayRange, OnlyTheRange) {
    const Fn array[] = {tests_probe0, tests_probe1, tests_probe2, tests_probe3};

    tests::tools::resetLog();
    EXPECT_EQ(call_array_(array + 1, array + 3), OK); // no NULL needed, array[0] and array[3] not called
    EXPECT_EQ(tests::tools::order(), "12");
}

TEST(CallArrayRange, SingleItem) {
    const Fn array[] = {tests_probe2};

    tests::tools::resetLog();
    EXPECT_EQ(call_array_(array, array + 1), OK);
    EXPECT_EQ(tests::tools::order(), "2");
}

TEST(CallArrayRange, EmptyRange) {
    const Fn array[] = {tests_probe1};

    tests::tools::resetLog();
    EXPECT_EQ(call_array_(array, array), OK);
    EXPECT_EQ(tests::tools::order(), "");
}

TEST(CallArrayRange, ManyItems) {
    const std::vector<Fn> array = cycle(60);

    tests::tools::resetLog();
    EXPECT_EQ(call_array_(array.data(), array.data() + 60), OK);
    EXPECT_EQ(tests::tools::order(), repeat("123", 60));
}

TEST(CallArrayRange, KeepsTheCalleeSavedRegistersAndAlignsTheStack) {
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3};

    tests::tools::resetLog();
    const TestsCall result = tests::tools::call(reinterpret_cast<const void *>(call_array_), arg(array), arg(array + 3));
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "123");
    EXPECT_TRUE(tests::tools::allAligned());
}

TEST(CallArrayRange, NullBounds) {
    const Fn array[] = {tests_probe1};

    tests::tools::resetLog();
    EXPECT_EQ(call_array_(nullptr, array + 1), KO);
    EXPECT_EQ(call_array_(array, nullptr), KO);
    EXPECT_EQ(call_array_(nullptr, nullptr), KO);
    EXPECT_EQ(tests::tools::call(reinterpret_cast<const void *>(call_array_), 0, arg(array + 1)).regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "");
}

/* ------------------------------- call_rarray_ ------------------------------- */

TEST(CallRarrayRange, CallsLastToFirst) {
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray_(array, array + 3), OK);
    EXPECT_EQ(tests::tools::order(), "321");
}

TEST(CallRarrayRange, OnlyTheRange) {
    const Fn array[] = {tests_probe0, tests_probe1, tests_probe2, tests_probe3};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray_(array + 1, array + 3), OK);
    EXPECT_EQ(tests::tools::order(), "21");
}

TEST(CallRarrayRange, SingleItem) {
    const Fn array[] = {tests_probe2};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray_(array, array + 1), OK);
    EXPECT_EQ(tests::tools::order(), "2");
}

TEST(CallRarrayRange, EmptyRange) {
    const Fn array[] = {tests_probe1};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray_(array, array), OK);
    EXPECT_EQ(tests::tools::order(), "");
}

TEST(CallRarrayRange, ManyItems) {
    const std::vector<Fn> array = cycle(60);

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray_(array.data(), array.data() + 60), OK);
    EXPECT_EQ(tests::tools::order(), repeat("321", 60));
}

TEST(CallRarrayRange, KeepsTheCalleeSavedRegistersAndAlignsTheStack) {
    const Fn array[] = {tests_probe1, tests_probe2, tests_probe3};

    tests::tools::resetLog();
    const TestsCall result = tests::tools::call(reinterpret_cast<const void *>(call_rarray_), arg(array), arg(array + 3));
    EXPECT_EQ(result.ret, OK);
    EXPECT_EQ(result.regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "321");
    EXPECT_TRUE(tests::tools::allAligned());
}

TEST(CallRarrayRange, NullBounds) {
    const Fn array[] = {tests_probe1};

    tests::tools::resetLog();
    EXPECT_EQ(call_rarray_(nullptr, array + 1), KO);
    EXPECT_EQ(call_rarray_(array, nullptr), KO);
    EXPECT_EQ(call_rarray_(nullptr, nullptr), KO);
    EXPECT_EQ(tests::tools::call(reinterpret_cast<const void *>(call_rarray_), 0, arg(array + 1)).regsOk, 1u);
    EXPECT_EQ(tests::tools::order(), "");
}
