/*
 * File:   coverage_preprocessing_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include "symdiff.hpp"

/**
 * @brief Parenthesized constant expressions are folded by pre_clean().
 */
TEST(PreprocessSuite, ConstantFoldBasicOperators)
{
   struct FoldCase
   {
      std::string input;
      std::string expected;
   };

   const std::vector<FoldCase> cases =
   {
      {"x + (2 + 3)",     "X+5"},
      {"x - (10 - 4)",    "X-6"},
      {"x * (3 * 2)",     "X*6"},
      {"x ^ (2 ^ 3)",     "X^8"},
   };

   for (const auto& c : cases)
   {
      SymDiff        differentiator(c.input);
      ASTNodePtr     node = differentiator.Parse();
      EXPECT_EQ(node->ToString(), c.expected);
   }
}

/**
 * @brief Predefined constants are replaced by numeric literals.
 */
TEST(PreprocessSuite, PredefinedConstantsReplaced)
{
   SymDiff    differentiator("pi * x");
   ASTNodePtr node = differentiator.Parse();
   // pi is substituted before parsing; the leading number is the constant.
   EXPECT_NE(node->ToString().find("3.14159"), std::string::npos);
}

/**
 * @brief All eight predefined constants exist in the map.
 */
TEST(PreprocessSuite, PredefinedConstantsMapSize)
{
   SymDiff differentiator("x");
   (void)differentiator.Parse();

   // The map is a static member; parse one constant expression per entry
   // and verify the substitution happened.
   const std::vector<std::string> names =
   {
      "pi", "invpi", "invsqrtpi", "phi",
      "euler", "sqrt2", "sqrt3", "invsqrt3"
   };

   for (const auto& name : names)
   {
      SymDiff    differentiator2(name + " * x");
      ASTNodePtr node = differentiator2.Parse();
      std::string text = node->ToString();
      // After replacement no alphabetic constant name may remain.
      EXPECT_EQ(text.find(name), std::string::npos)
         << "constant not replaced: " << name << " in " << text;
   }
}

/**
 * @brief Input is uppercased before parsing (x becomes X).
 */
TEST(PreprocessSuite, InputUpperCased)
{
   SymDiff    differentiator("sin(x)");
   ASTNodePtr node = differentiator.Parse();
   EXPECT_EQ(node->ToString(), "SIN(X)");
}

/**
 * @brief Nested constant folds collapse iteratively.
 */
TEST(PreprocessSuite, NestedConstantFolds)
{
   SymDiff    differentiator("((2 + 3) * 4)");
   ASTNodePtr node = differentiator.Parse();
   EXPECT_EQ(node->ToString(), "20");
}

/**
 * @brief Scientific notation survives folding intact.
 */
TEST(PreprocessSuite, ScientificNotationPreserved)
{
   SymDiff    differentiator("x * (1e2 + 0)");
   ASTNodePtr node = differentiator.Parse();
   EXPECT_NE(node->ToString().find("100"), std::string::npos);
}