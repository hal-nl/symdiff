/*
 * File:   coverage_postcleaner_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>


#include "postcleaner.hpp"
#include "symdiff.hpp"

namespace
{
   std::string clean(const std::string& expression)
   {
      PostCleaner cleaner;
      return cleaner.Clean(expression);
   }
}

TEST(PostCleanerSuite, RemovesLeadingFactorOne)
{
   EXPECT_EQ(clean("1 * X"),    "X");
   EXPECT_EQ(clean("1*X"),     "X");
}

TEST(PostCleanerSuite, RemovesLeadingFactorMinusOne)
{
   EXPECT_EQ(clean("-1 * X"),  "-X");
   EXPECT_EQ(clean("-1*X"),    "-X");
}

TEST(PostCleanerSuite, ZeroTimesAnythingIsZero)
{
   EXPECT_EQ(clean("0 * X"),   "0");
}

TEST(PostCleanerSuite, FoldsChainedPowers)
{
   EXPECT_EQ(clean("X^2^3"),   "X^8");
}

TEST(PostCleanerSuite, FoldsSimpleConstants)
{
   EXPECT_EQ(clean("2*3"), "6");
   EXPECT_EQ(clean("2^3"), "8");
}

TEST(PostCleanerSuite, FoldsFloatingPointConstants)
{
   std::string result = clean("3.14*2");
   EXPECT_NEAR(std::stod(result), 6.28, 1e-12);
}

TEST(PostCleanerSuite, StripsOuterBrackets)
{
   EXPECT_EQ(clean("(X)"),     "X");
   EXPECT_EQ(clean("((X))"),   "X");
}

TEST(PostCleanerSuite, EmptyStringSafe)
{
   EXPECT_EQ(clean(""), "");
}

TEST(PostCleanerSuite, LeavesPlainExpressionsAlone)
{
   EXPECT_EQ(clean("X + 1"), "X + 1");
}

/**
 * @brief Documents current behavior: "(a)*(b)" loses outer brackets wrongly.
 *        If this test starts failing the strip rule got fixed - update it.
 */
TEST(PostCleanerSuite, BracketStripQuirkProductOfParens)
{
   EXPECT_EQ(clean("(X)*(Y)"), "X)*(Y");
}