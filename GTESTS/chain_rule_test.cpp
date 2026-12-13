/*
 * File:   chain_rule_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include "helper.hpp"
#include "symdiff.hpp"

/**
 * @brief Helper: differentiate and return the simplified string.
 */
namespace
{
   std::string diff_of(const std::string& expression)
   {
      SymDiff    differentiator(expression);
      ASTNodePtr node = differentiator.Parse();

      return node->Derivative()->Simplify()->ToString();
   }
}

/**
 * @brief Trig family: tan/sec/cosec/cot of 2*x must carry the *2 factor.
 */
TEST(ChainRuleSuite, TrigCompositeArguments)
{
   EXPECT_NE(diff_of("tan(2*x)").find("*2"), std::string::npos);
   EXPECT_NE(diff_of("sec(2*x)").find("*2"), std::string::npos);
   EXPECT_NE(diff_of("cosec(2*x)").find("*2"), std::string::npos);
   EXPECT_NE(diff_of("cot(2*x)").find("*2"), std::string::npos);
}

/**
 * @brief Hyperbolic family: tanh/coth of 2*x must carry the *2 factor.
 */
TEST(ChainRuleSuite, HyperbolicCompositeArguments)
{
   EXPECT_NE(diff_of("tanh(2*x)").find("*2"), std::string::npos);
   EXPECT_NE(diff_of("coth(2*x)").find("*2"), std::string::npos);
}

/**
 * @brief Inverse trig family: acos/atan/acot of x^3 carry the *3*x^2 factor.
 */
TEST(ChainRuleSuite, InverseTrigCompositeArguments)
{
   std::string acos_d = diff_of("acos(x^3)");
   std::string atan_d = diff_of("atan(x^3)");
   std::string acot_d = diff_of("acot(x^3)");

   EXPECT_NE(acos_d.find("*3*X^2"), std::string::npos);
   EXPECT_NE(atan_d.find("*3*X^2"), std::string::npos);
   EXPECT_NE(acot_d.find("*3*X^2"), std::string::npos);
}

/**
 * @brief Inverse hyperbolic family: asinh/acosh/atanh/acoth of x^3.
 */
TEST(ChainRuleSuite, InverseHyperbolicCompositeArguments)
{
   EXPECT_NE(diff_of("asinh(x^3)").find("*3*X^2"), std::string::npos);
   EXPECT_NE(diff_of("acosh(x^3)").find("*3*X^2"), std::string::npos);
   EXPECT_NE(diff_of("atanh(x^3)").find("*3*X^2"), std::string::npos);
   EXPECT_NE(diff_of("acoth(x^3)").find("*3*X^2"), std::string::npos);
}

/**
 * @brief exp2 and log1p respect their argument (were hardcoded to X).
 */
TEST(ChainRuleSuite, Exp2AndLog1pRespectArgument)
{
   // d/dx exp2(2*x) = 2^(2*x) * ln(2) * 2
   std::string exp2_d = diff_of("exp2(2*x)");
   EXPECT_NE(exp2_d.find("2^(2*X)"), std::string::npos);
   EXPECT_NE(exp2_d.find("*2"),       std::string::npos);

   // d/dx log1p(2*x) = 1 / (1 + 2*x) * 2
   std::string log1p_d = diff_of("log1p(2*x)");
   EXPECT_NE(log1p_d.find("2*X+1"), std::string::npos);
   EXPECT_NE(log1p_d.find("*2"),    std::string::npos);
}

/**
 * @brief Regression guard: the plain primitive forms are unchanged.
 */
TEST(ChainRuleSuite, PlainPrimitivesUnchanged)
{
   EXPECT_EQ(diff_of("tan(x)"),  "1/COS(X)^2");
   EXPECT_EQ(diff_of("cot(x)"),  "-1/SIN(X)^2");
   EXPECT_EQ(diff_of("tanh(x)"), "1/COSH(X)^2");
   EXPECT_EQ(diff_of("coth(x)"), "-1/SINH(X)^2");
   EXPECT_EQ(diff_of("atan(x)"), "1/(1+X^2)");
   EXPECT_EQ(diff_of("acot(x)"), "-1/(1+X^2)");
   EXPECT_EQ(diff_of("log1p(x)"), "1/(X+1)");

   EXPECT_EQ(diff_of("tan(2*x)"),  "1/COS(2*X)^2*2");
   EXPECT_EQ(diff_of("log1p(2*x)"), "1/(2*X+1)*2");
   EXPECT_EQ(diff_of("acos(x^3)"), "-1/SQRT(1-(X^3)^2)*3*X^2");

   // ln(2) is folded into a numeric constant by the Exp2 rule;
   // the exponent is parenthesized: Pow(2, Pow(X,2)) prints 2^(X^2).
   std::string ln2 = helper::to_string(std::log(2.0));
   EXPECT_EQ(diff_of("exp2(x^2)"), "2^(X^2)*" + ln2 + "*2*X");
}