/*
 * File:   differentiator_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 *
 * Unit tests
 */

#include <bits/stdc++.h>
#include <cmath>
#include <random>
#include <limits>
#include <numbers>
#include <algorithm>
#include <cctype>

#include <gtest/gtest.h>

#include "symdiff.hpp"
#include "postcleaner.hpp"

// Expression
// X
// Y
using DIFFERENTIATOR_EXPRESSION_VALUES= std::tuple < std::string, std::string>;
using DIFFERENTIATOR_VALUES  = std::vector<std::string>;

class DifferentiatorSuite : public ::testing::Test,
    public ::testing::WithParamInterface< DIFFERENTIATOR_EXPRESSION_VALUES >
{
protected:
public:
   void SetUp() override {}
   void TearDown() override {}
};

std::vector<DIFFERENTIATOR_EXPRESSION_VALUES> diff_functions = {
   {"exp(2*x)",      "EXP(2*X)*2"},
   {"exp(x^2)",      "EXP(X^2)*2*X"},
   {"ln(x)",         "1/X"},
   {"log(2*x)",      "1/(2*X)*2"},           // => 1/X
   {"15*sin(x)",     "15*COS(X)"},
   {"sin(2*x)",      "COS(2*X)*2"},
   {"x^5",           "5*X^4"},
   {"1/(x^5)",       "(0-5*X^4)/(X^5)^2"},
};
INSTANTIATE_TEST_SUITE_P(
   diff_functions,
   DifferentiatorSuite,
   testing::ValuesIn(diff_functions)
);
TEST_P(DifferentiatorSuite, diff_functions)
{
   DIFFERENTIATOR_EXPRESSION_VALUES values = GetParam();

   std::string expression = std::get<0>(values);
   std::string result = std::get<1>(values);

   SymDiff differentiator(expression);
   ASTNodePtr node = differentiator.Parse();
   ASTNodePtr deriv = node->Derivative();

   PostCleaner postcleaner;
   auto simplified = deriv->Simplify();
   std::string raw = simplified->ToString();
   std::string simplifiedExpression = postcleaner.Clean(raw);

   EXPECT_EQ(result, simplifiedExpression);
}

using SYMDIFF_PREDEFINED_VALUES= std::tuple < std::string, double>;

class Symdiff_PREDEFINED_CONSTANTS_Suite : public ::testing::Test,
    public ::testing::WithParamInterface< SYMDIFF_PREDEFINED_VALUES >
{
protected:
public:
   void SetUp() override {}
   void TearDown() override {}
};


std::vector<SYMDIFF_PREDEFINED_VALUES > symdiff_expr_predefined_constants = {
   {"pi*x",          std::numbers::pi},
   {"invpi*x",       std::numbers::inv_pi},
   {"x*invsqrtpi",   std::numbers::inv_sqrtpi},
   {"x*phi",         std::numbers::phi},
   {"x*euler",       std::numbers::e},
   {"x*sqrt2",       std::numbers::sqrt2},
   {"x*sqrt3",       std::numbers::sqrt3},
   {"x*invsqrt3",    std::numbers::inv_sqrt3},
   {"x*pi",          std::numbers::pi},
};
INSTANTIATE_TEST_SUITE_P(
   symdiff_expr_predefined_constants_test,
   Symdiff_PREDEFINED_CONSTANTS_Suite,
   testing::ValuesIn(symdiff_expr_predefined_constants)
);
TEST_P(Symdiff_PREDEFINED_CONSTANTS_Suite, symdiff_expr_predefined_constants_test)
{
   SYMDIFF_PREDEFINED_VALUES values = GetParam();

   std::string expression  = std::get<0>(values);
   double      result      = std::get<1>(values);

   SymDiff differentiator(expression);
   ASTNodePtr node = differentiator.Parse();
   ASTNodePtr deriv = node->Derivative();

   PostCleaner postcleaner;
   auto simplified = deriv->Simplify();
   std::string raw = simplified->ToString();
   std::string simplifiedExpression = postcleaner.Clean(raw);

   std::cout << simplifiedExpression << std::endl;
   std::cout << result << std::endl;

   EXPECT_EQ(helper::to_string(result), simplifiedExpression);
}

