/*
 * File:   differentiator_primitives_test.cpp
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
using DIFFERENTIATOR_PRIMITIVES_VALUES= std::tuple < std::string, std::string>;
using DIFFERENTIATOR_VALUES  = std::vector<std::string>;

class DifferentiatorPrimitivesSuite : public ::testing::Test,
    public ::testing::WithParamInterface< DIFFERENTIATOR_PRIMITIVES_VALUES >
{
protected:
public:
   void SetUp() override {}
   void TearDown() override {}
};

std::vector<DIFFERENTIATOR_PRIMITIVES_VALUES> diff_primitive_functions = {
   {"x",             "1"},
   {"exp(x)",        "EXP(X)"},
   {"exp2(x)",       "2^X*0.693147180559945286227"},
   {"expm1(x)",      "EXP(X)"},
   {"sqrt(x)",       "1/(2*SQRT(X))"},
   {"ln(x)",         "1/X"},
   {"log(x)",        "1/X"},
   {"log2(x)",       "1.442695040888963387/X"},
   {"log10(x)",      "0.434294481903251761157/X"},
   {"log1p(x)",      "1/(X+1)"},
   {"sin(x)",        "COS(X)"},
   {"cos(x)",        "-SIN(X)"},
   {"tan(x)",        "1/COS(X)^2"},
   {"sec(x)",        "SEC(X)*TAN(X)"},
   {"cosec(x)",      "-COSEC(X)*COT(X)"},
   {"cot(x)",        "-1/SIN(X)^2"},
   {"sinh(x)",       "COSH(X)"},
   {"cosh(x)",       "SINH(X)"},
   {"tanh(x)",       "1/COSH(X)^2"},
   {"coth(x)",       "-1/SINH(X)^2"},
   {"asin(x)",       "1/SQRT(1-X^2)"},
   {"acos(x)",       "-1/SQRT(1-X^2)"},
   {"atan(x)",       "1/(1+X^2)"},
   {"acot(x)",       "-1/(1+X^2)"},
   {"asinh(x)",      "1/SQRT(X^2+1)"},
   {"acosh(x)",      "1/SQRT(X^2-1)"},
   {"atanh(x)",      "1/(1-X^2)"},
   {"acoth(x)",      "1/(1-X^2)"},
};
INSTANTIATE_TEST_SUITE_P(
   diff_primitive_test,
   DifferentiatorPrimitivesSuite,
   testing::ValuesIn(diff_primitive_functions)
);
TEST_P(DifferentiatorPrimitivesSuite, diff_primitive_test)
{
   DIFFERENTIATOR_PRIMITIVES_VALUES values = GetParam();

   std::string expression = std::get<0>(values);
   std::string resultDerivative = std::get<1>(values);

   std::string EXPRESSION = std::get<0>(values);
   std::transform(EXPRESSION.begin(), EXPRESSION.end(), EXPRESSION.begin(), [](unsigned char c) { return std::toupper(c); });

   SymDiff differentiator(expression);
   ASTNodePtr node = differentiator.Parse();
   ASTNodePtr derivative   = node->Derivative();

   auto simplifiedDerivative = derivative->Simplify();

   std::cout << "Expression      : " << node->ToString() << "\n";
   std::cout << "Derived         : " << derivative->ToString() << "\n";
   std::cout << "Simple derived  : " << simplifiedDerivative->ToString() << "\n";

   PostCleaner postcleaner;
   std::string rawDerivative = simplifiedDerivative->ToString();

   std::string simplifiedExpression = postcleaner.Clean(rawDerivative);
   EXPECT_EQ(resultDerivative, simplifiedExpression);
}
