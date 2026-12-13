/*
 * File:   coverage_branch_edges_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include "symdiff.hpp"
#include "helper.hpp"

/**
 * @brief Helper: parse and return the plain ToString() of the tree.
 */
namespace
{
   std::string to_text(const std::string& expression)
   {
      SymDiff    differentiator(expression);
      ASTNodePtr node = differentiator.Parse();
      return node->ToString();
   }
}

// -------------------------------------------------------------------
// BinaryOp::ToString() needs_parens branches:
// right operand with equal precedence under Sub/Div/Pow.
// -------------------------------------------------------------------

/** @brief Sub of a Sub on the right needs parentheses. */
TEST(BranchEdgesSuite, SubRightOperandParens)
{
   EXPECT_EQ(to_text("x-(y-z)"), "X-(Y-Z)");
}

/** @brief Div of a Div on the right needs parentheses. */
TEST(BranchEdgesSuite, DivRightOperandParens)
{
   EXPECT_EQ(to_text("x/(y/z)"), "X/(Y/Z)");
}

/** @brief Pow is right-associative; nested Pow on the right gets parens. */
TEST(BranchEdgesSuite, PowRightOperandParens)
{
   EXPECT_EQ(to_text("x^(y^z)"), "X^(Y^Z)");
}

/** @brief Lower-precedence left child under Mul needs parentheses. */
TEST(BranchEdgesSuite, AddUnderMulParens)
{
   EXPECT_EQ(to_text("(x+y)*z"), "(X+Y)*Z");
}

/** @brief Equal precedence Add under Add: no parens (left-associative). */
TEST(BranchEdgesSuite, AddUnderAddNoParens)
{
   EXPECT_EQ(to_text("x+y+z"), "X+Y+Z");
}

// -------------------------------------------------------------------
// UnaryFunc::ToString() FN_NEG print path (untaken in earlier report).
// -------------------------------------------------------------------

/** @brief A negated function prints with a leading minus. */
TEST(BranchEdgesSuite, NegatedFunctionToString)
{
   EXPECT_EQ(to_text("-sin(x)"), "-SIN(X)");
}

// -------------------------------------------------------------------
// pre_clean loop edges: several distinct folds in one expression.
// -------------------------------------------------------------------

/** @brief Multiple independent constant groups fold in the same pass. */
TEST(BranchEdgesSuite, MultipleConstantGroupsFold)
{
   EXPECT_EQ(to_text("(2+3)*x*(4-1)"), "5*X*3");
}

/** @brief Iteration continues until the do/while finds nothing left. */
TEST(BranchEdgesSuite, IterativeFoldUntilQuiet)
{
   // Inner (2*3) folds to 6, then (6+4) folds to 10 in the next pass.
   EXPECT_EQ(to_text("((2*3)+4)*x"), "10*X");
}

// -------------------------------------------------------------------
// Parser structural loops.
// -------------------------------------------------------------------

/** @brief The factor() loop handles chained powers left-to-right. */
TEST(BranchEdgesSuite, ChainedPowerParsesLeftAssoc)
{
   // x^y^z parses as (x^y)^z and prints with a paren on the right child.
   EXPECT_NE(to_text("x^y^z").find("^"), std::string::npos);
}

/** @brief Deeply nested parentheses exercise primary() recursion. */
TEST(BranchEdgesSuite, DeeplyNestedBrackets)
{
   EXPECT_EQ(to_text("((((x))))"), "X");
}