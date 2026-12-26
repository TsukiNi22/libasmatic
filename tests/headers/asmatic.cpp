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
##  @file asmatic.cpp

File Description:
##  Unit tests of the sections of asmatic.h (_Start, _String, _Array, _Asmatic):
##  only the headers of the sections defined are included, each include adds
##  the sections defined since the last one
\**************************************************************/

#include <gtest/gtest.h> // first: the standard headers are included before the section defines

/* first include: _String only */
#define _String
#include <asmatic.h>

#ifdef ASMATIC_DEFINE_H
    static constexpr bool defineFirst = true;
#else
    static constexpr bool defineFirst = false;
#endif
#ifdef ASMATIC_STRING_LEN_H
    static constexpr bool stringFirst = true;
#else
    static constexpr bool stringFirst = false;
#endif
#if defined(ASMATIC_ARRAY_LEN_H) || defined(ASMATIC_ARRAY_CALL_H) || defined(ASMATIC_ARRAY_CALL2_H)
    static constexpr bool arrayFirst = true;
#else
    static constexpr bool arrayFirst = false;
#endif
#ifdef ASMATIC_START_H
    static constexpr bool startFirst = true;
#else
    static constexpr bool startFirst = false;
#endif
#ifdef ASMATIC_EXCEPTION_FATAL_H
    static constexpr bool exceptionFirst = true;
#else
    static constexpr bool exceptionFirst = false;
#endif

/* second include: _Array added */
#define _Array
#include <asmatic.h>

#if defined(ASMATIC_ARRAY_LEN_H) && defined(ASMATIC_ARRAY_CALL_H) && defined(ASMATIC_ARRAY_CALL2_H)
    static constexpr bool arraySecond = true;
#else
    static constexpr bool arraySecond = false;
#endif
#ifdef ASMATIC_START_H
    static constexpr bool startSecond = true;
#else
    static constexpr bool startSecond = false;
#endif
#ifdef ASMATIC_EXCEPTION_FATAL_H
    static constexpr bool exceptionSecond = true;
#else
    static constexpr bool exceptionSecond = false;
#endif

/* third include: _Asmatic (every section) */
#define _Asmatic
#include <asmatic.h>

#ifdef ASMATIC_START_H
    static constexpr bool startThird = true;
#else
    static constexpr bool startThird = false;
#endif
#ifdef ASMATIC_EXCEPTION_FATAL_H
    static constexpr bool exceptionThird = true;
#else
    static constexpr bool exceptionThird = false;
#endif

/* ------------------------------- sections ------------------------------- */

TEST(AsmaticH, CommonMacrosWithAnySection) {
    EXPECT_TRUE(defineFirst);
}

TEST(AsmaticH, OnlyTheSectionDefined) {
    EXPECT_TRUE(stringFirst);
    EXPECT_FALSE(arrayFirst);
    EXPECT_FALSE(startFirst);
    EXPECT_FALSE(exceptionFirst);
}

TEST(AsmaticH, NextIncludeAddsTheNewSection) {
    EXPECT_TRUE(arraySecond);
    EXPECT_FALSE(startSecond);
    EXPECT_FALSE(exceptionSecond);
}

TEST(AsmaticH, AsmaticSelectsEverySection) {
    EXPECT_TRUE(startThird);
    EXPECT_TRUE(exceptionThird);
}

TEST(AsmaticH, DeclarationsOfTheSections) {
    EXPECT_EQ(strlen("four"), 4u);
    EXPECT_EQ(arraylen(nullptr, sizeof(int)), ASMATIC_KO);
}
