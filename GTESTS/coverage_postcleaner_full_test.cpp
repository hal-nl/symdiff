/*
 * File:   coverage_postcleaner_full_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include "symdiff.hpp"
#include "postcleaner.hpp"

/**
 * @brief Cover every reachable path of PostCleaner::Clean and helpers.
 */
namespace
{
   PostCleaner _cleaner_instance;

   std::string clean(const std::string& expression)
   {
      return _cleaner_instance.Clean(expression);
   }
}

/** @brief Chained-power fold executes and exits the loop. */
TEST(PostCleanerFullSuite, ChainedPowerFold)
{
   EXPECT_EQ(clean("X^2^3"), "X^8");
}

/** @brief Multiple chained powers in one expression. */
TEST(PostCleanerFullSuite, ChainedPowerFoldRepeated)
{
   EXPECT_EQ(clean("X^2^3*Y^2^2"), "X^8*Y^4");
}

/** @brief Constant multiplication folding, loop iteration and exit. */
TEST(PostCleanerFullSuite, ConstantMultiplyFold)
{
   EXPECT_EQ(clean("2*3"), "6");
   EXPECT_EQ(clean("2*3*4"), "24");   // iterative folding in one pass
}

/** @brief Constant power folding. */
TEST(PostCleanerFullSuite, ConstantPowerFold)
{
   EXPECT_EQ(clean("2^3"), "8");
}

/** @brief Folding must not touch variables. */
TEST(PostCleanerFullSuite, VariablesNotFolded)
{
   EXPECT_EQ(clean("X*Y"), "X*Y");
}

/** @brief Signed constants fold through the +/- regex classes. */
TEST(PostCleanerFullSuite, SignedConstantFold)
{
   std::string result = clean("-2*3");
   EXPECT_EQ(result, "-6");
}

/** @brief Strip brackets: single level. */
TEST(PostCleanerFullSuite, StripSingleBracketPair)
{
   EXPECT_EQ(clean("(X+1)"), "X+1");
}

/** @brief Strip brackets: repeated levels until mismatch. */
TEST(PostCleanerFullSuite, StripNestedBrackets)
{
   EXPECT_EQ(clean("((X))"), "X");
}

/** @brief String with no leading/trailing bracket is left alone. */
TEST(PostCleanerFullSuite, NoBracketsUntouched)
{
   EXPECT_EQ(clean("X+1"), "X+1");
}

/** @brief Removal of 1* and -1* prefixes. */
TEST(PostCleanerFullSuite, OneFactorRemoval)
{
   EXPECT_EQ(clean("1*X"),  "X");
   EXPECT_EQ(clean("-1*X"), "-X");
}

/** @brief Zero multiplied away. */
TEST(PostCleanerFullSuite, ZeroMultiplicationRemoved)
{
   EXPECT_EQ(clean("0*X"), "0");
}

/** @brief Inputs where no rule matches keep every regex miss arm. */
TEST(PostCleanerFullSuite, NoRuleMatchesLeavesInputUnchanged)
{
   EXPECT_EQ(clean("X"),     "X");
   EXPECT_EQ(clean("A-B"),   "A-B");
   EXPECT_EQ(clean("X+Y"),   "X+Y");
}

/** @brief Fold loop re-entry: multiple multiplications collapse one by one. */
TEST(PostCleanerFullSuite, MultipleMultipliesFoldIteratively)
{
   EXPECT_EQ(clean("2*3*4"),  "24");
}

/** @brief Fold loop re-entry for powers of numbers. */
TEST(PostCleanerFullSuite, MultiplePowersFoldIteratively)
{
   // eval_simple_constants folds 2^2 -> 4, then 4^2 -> 16.
   EXPECT_EQ(clean("2^2^2"), "16");
}

/** @brief Signed exponent matches the [-+]? class in the pow regex. */
TEST(PostCleanerFullSuite, SignedExponentFolds)
{
   // 2^-3 = 0.125
   std::string result = clean("2^-3");
   EXPECT_NEAR(std::stod(result), 0.125, 1e-9);
}

/** @brief Signed factors match the [-+]? class in the mul regex. */
TEST(PostCleanerFullSuite, SignedFactorsFold)
{
   // (-1)*(-2) = 2, expressed in text form the regex can see.
   std::string result = clean("-1*-2");
   result = clean(result.c_str());
   EXPECT_NEAR(std::stod(result), 2.0, 1e-9);
}

/** @brief Chain of three exponents folds through the while-loop twice. */
TEST(PostCleanerFullSuite, TripleChainedPowerFolds)
{
   // X^2^2 -> X^4, then X^4^2? uses single pass; a triple chain needs
   // re-entry: X^2^2^2 -> X^4^2 -> X^16.
   EXPECT_EQ(clean("X^2^2^2"), "X^16");
}
