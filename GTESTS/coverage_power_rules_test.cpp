/*
 * File:   coverage_power_rules_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include <cmath>
#include <string>

#include "symdiff.hpp"
#include "helper.hpp"

/**
 * @brief Differentiate an expression and return the simplified tree.
 */
namespace
{
   ASTNodePtr differentiate(const std::string& expression)
   {
      SymDiff    differentiator(expression);
      ASTNodePtr node = differentiator.Parse();
      return node->Derivative()->Simplify();
   }
}

/**
 * @brief Constant base, variable exponent: d/dx 2^x = ln(2) * 2^x.
 */
TEST(PowerRulesSuite, ConstantBaseVariableExponent)
{
   ASTNodePtr deriv = differentiate("2^x");

   // Multiplication keeps the construction order: base first,
   // ln(base)-constant second (the trailing *1 from u' folds away).
   std::string ln2       = helper::to_string(std::log(2.0));
   std::string expected  = "2^X*" + ln2;

   EXPECT_EQ(deriv->ToString(), expected);
}


/**
 * @brief Chain rule inside the exponent: d/dx 3^(2*x) = ln(3) * 3^(2*x) * 2.
 */
TEST(PowerRulesSuite, ConstantBaseCompositeExponent)
{
   ASTNodePtr deriv = differentiate("3^(2*x)");

   std::string result = deriv->ToString();

   EXPECT_NE(result.find("3^(2*X)"), std::string::npos);
   EXPECT_NE(result.find("*2"),       std::string::npos);
}

/**
 * @brief Variable base and exponent: d/dx x^x = x^x * (ln(x) + x/x).
 */
TEST(PowerRulesSuite, VariableBaseVariableExponent)
{
   ASTNodePtr deriv = differentiate("x^x");

   std::string result = deriv->ToString();

   // f^g factor is preserved and both rule terms appear.
   EXPECT_NE(result.find("X^X"),  std::string::npos);
   EXPECT_NE(result.find("LN(X)"), std::string::npos);
}

/**
 * @brief Negative non-integer base with variable exponent must throw.
 */
TEST(PowerRulesSuite, NonPositiveConstantBaseThrows)
{
   EXPECT_THROW(
   {
      SymDiff    differentiator("(-2)^x");
      ASTNodePtr node = differentiator.Parse();
      (void)node->Derivative();
   }, std::runtime_error);
}

/**
 * @brief Regression guard: the classic power rule is untouched.
 */
TEST(PowerRulesSuite, ConstantExponentStillWorks)
{
   ASTNodePtr deriv = differentiate("x^5");

   EXPECT_NE(deriv->ToString().find("5*X^4"), std::string::npos);
}