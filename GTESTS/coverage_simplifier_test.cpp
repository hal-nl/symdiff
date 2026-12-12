/*
 * File:   coverage_simplifier_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include "symdiff.hpp"
#include "simplifier.hpp"
#include "helper.hpp"

/**
 * @brief Helper that parses, simplifies with the standalone Simplifier,
 *        and returns the result as a string.
 */
namespace
{
   std::string simplify(const std::string& expression)
   {
      SymDiff       differentiator(expression);
      ASTNodePtr    node = differentiator.Parse();
      Simplifier    simplifier;
      return simplifier.Simplify(node)->ToString();
   }
}

/** @brief Constant folding for every binary operator. */
TEST(SimplifierSuite, ConstantFoldingAllOperators)
{
   EXPECT_EQ(simplify("(2 + 3)"),  "5");
   EXPECT_EQ(simplify("(2 - 3)"),  "-1");
   EXPECT_EQ(simplify("(2 * 3)"),  "6");
   EXPECT_EQ(simplify("(6 / 3)"),  "2");
   EXPECT_EQ(simplify("(2 ^ 3)"),  "8");
}

/** @brief Plain constants and variables are cloned unchanged. */
TEST(SimplifierSuite, ConstantAndVariablePassThrough)
{
   EXPECT_EQ(simplify("2"),    "2");
   EXPECT_EQ(simplify("x"),    "X");
}

/** @brief Identity elimination: additive zero. */
TEST(SimplifierSuite, AdditiveIdentity)
{
   EXPECT_EQ(simplify("x + 0"), "X");
   EXPECT_EQ(simplify("0 + x"), "X");
}

/** @brief Identity elimination: subtractive zero. */
TEST(SimplifierSuite, SubtractIdentity)
{
   EXPECT_EQ(simplify("x - 0"), "X");
}

/** @brief Identity elimination: multiplicative one and zero. */
TEST(SimplifierSuite, MultiplicativeIdentity)
{
   EXPECT_EQ(simplify("x * 1"), "X");
   EXPECT_EQ(simplify("1 * x"), "X");
   EXPECT_EQ(simplify("x * 0"), "0");
   EXPECT_EQ(simplify("0 * x"), "0");
}

/** @brief Identity elimination: zero divided, divide by one. */
TEST(SimplifierSuite, DivisionIdentity)
{
   EXPECT_EQ(simplify("0 / x"), "0");
   EXPECT_EQ(simplify("x / 1"), "X");
}

/** @brief Unary negation of a constant folds to a negative constant. */
TEST(SimplifierSuite, NegatedConstantFolds)
{
   EXPECT_EQ(simplify("-x"),   "-X");
   EXPECT_EQ(simplify("-(2)"), "-2");
}

/** @brief A left-nested subtraction is not reduced further than identities. */
TEST(SimplifierSuite, LeftNestedSubtractionKept)
{
   EXPECT_EQ(simplify("x - x"), "X-X");
}

/** @brief Unary functions inside binaries recurse correctly. */
TEST(SimplifierSuite, UnaryInsideBinary)
{
   // The standalone Simplifier rebuilds the Add node with the unfolded
   // SIN(0); it does not fold unary calls (that is UnaryFunc::Simplify's job).
   EXPECT_EQ(simplify("sin(0) + x"), "SIN(0)+X");
}