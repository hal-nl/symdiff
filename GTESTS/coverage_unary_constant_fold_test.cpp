/*
 * File:   coverage_unary_constant_fold_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include <cmath>

#include "symdiff.hpp"
#include "helper.hpp"

/**
 * @brief Parse an expression, simplify it (which triggers the constant
 *        folding in UnaryFunc::Simplify for constant arguments) and return
 *        the resulting string.
 */
namespace
{
   std::string simplify_to_string(const std::string& expression)
   {
      SymDiff    differentiator(expression);
      ASTNodePtr node = differentiator.Parse();
      return node->Simplify()->ToString();
   }

   void expect_folds_to(const std::string& expression, double expected)
   {
      std::string result = simplify_to_string(expression);
      EXPECT_NEAR(std::stod(result), expected, 1e-9)
         << expression << " -> " << result;
   }
}

TEST(UnaryConstantFoldSuite, ExponentialFamily)
{
   expect_folds_to("exp(1)",   std::exp(1.0));
   expect_folds_to("exp2(3)",  std::exp2(3.0));
   expect_folds_to("expm1(1)", std::expm1(1.0));
}

TEST(UnaryConstantFoldSuite, RootAndLogFamily)
{
   expect_folds_to("sqrt(4)",  2.0);
   expect_folds_to("ln(euler)", 1.0);        // ln(e) = 1
   expect_folds_to("log(100)",  std::log(100.0));  // FN_LOG folds via std::log (natural)
   expect_folds_to("log2(8)",  3.0);
   expect_folds_to("log10(100)", 2.0);
   expect_folds_to("log1p(0)", 0.0);
}

TEST(UnaryConstantFoldSuite, TrigonometricFamily)
{
   expect_folds_to("sin(0)",    0.0);
   expect_folds_to("cos(0)",    1.0);
   expect_folds_to("tan(0)",    0.0);
   expect_folds_to("sec(0)",    1.0);        // 1/cos(0)
   expect_folds_to("cosec(1)",  1.0 / std::sin(1.0));
   expect_folds_to("cot(1)",    1.0 / std::tan(1.0));
}

TEST(UnaryConstantFoldSuite, HyperbolicFamily)
{
   expect_folds_to("sinh(0)",   0.0);
   expect_folds_to("cosh(0)",   1.0);
   expect_folds_to("tanh(0)",   0.0);
   expect_folds_to("coth(2)",   std::cosh(2.0) / std::sinh(2.0));
}

TEST(UnaryConstantFoldSuite, InverseTrigonometricFamily)
{
   expect_folds_to("asin(0.5)", std::asin(0.5));
   expect_folds_to("acos(0.5)", std::acos(0.5));
   expect_folds_to("atan(1)",   std::atan(1.0));
   expect_folds_to("acot(1)",   std::numbers::pi / 2 - std::atan(1.0));
}

TEST(UnaryConstantFoldSuite, InverseHyperbolicFamily)
{
   expect_folds_to("asinh(1)",  std::asinh(1.0));
   expect_folds_to("acosh(2)",  std::acosh(2.0));
   expect_folds_to("atanh(0)",  std::atanh(0.0));
   expect_folds_to("acoth(2)",  0.5 * std::log(3.0 / 1.0));
}

/**
 * @brief Variable argument: no folding, the function node is rebuilt.
 */
TEST(UnaryConstantFoldSuite, VariableArgumentNotFolded)
{
   std::string result = simplify_to_string("sin(x)");
   EXPECT_EQ(result, "SIN(X)");
}

/**
 * @brief Domain-error values fold to NaN (cmath semantics, no throw).
 */
TEST(UnaryConstantFoldSuite, DomainErrorPath)
{
   std::string result = simplify_to_string("acosh(0.5)");

   EXPECT_TRUE(std::isnan(std::stod(result)))
      << "acosh(0.5) should fold to NaN, got: " << result;
}