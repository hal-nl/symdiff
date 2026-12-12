/*
 * File:   coverage_nodes_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include "helper.hpp"
#include "symdiff.hpp"
#include "node_constant.hpp"
#include "node_variable.hpp"
#include "node_unary.hpp"
#include "node_binary.hpp"

/**
 * @brief Helper to build binary nodes without a parser.
 */
namespace
{
   ASTNodePtr num(double value)
   {
      return make_const(value);
   }

   ASTNodePtr var()
   {
      return make_var("X");
   }

   ASTNodePtr binary(BinaryOpType op, ASTNodePtr left, ASTNodePtr right)
   {
      return make_binary(op, std::move(left), std::move(right));
   }
}

TEST(NodesSuite, ConstantToString)
{
   EXPECT_EQ(num(2.0)->ToString(), "2");
}

TEST(NodesSuite, VariableToString)
{
   EXPECT_EQ(var()->ToString(), "X");
}

TEST(NodesSuite, ConstantDerivativeIsZero)
{
   EXPECT_EQ(num(2.0)->Derivative()->Simplify()->ToString(), "0");
}

TEST(NodesSuite, VariableDerivativeIsOne)
{
   EXPECT_EQ(var()->Derivative()->Simplify()->ToString(), "1");
}

TEST(NodesSuite, CloneProducesEqualTree)
{
   auto original = binary(BinaryOpType::Add, num(2.0), var());
   auto copy     = original->clone();

   EXPECT_EQ(copy->ToString(), original->ToString());
}

TEST(NodesSuite, AllBinaryOperatorsRoundTrip)
{
   struct OpCase
   {
      BinaryOpType op;
      std::string  expected;
   };

   const std::vector<OpCase> cases =
   {
      {BinaryOpType::Add, "2+X"},
      {BinaryOpType::Sub, "2-X"},
      {BinaryOpType::Mul, "2*X"},
      {BinaryOpType::Div, "2/X"},
      {BinaryOpType::Pow, "2^X"},
   };

   for (const auto& c : cases)
   {
      auto node = binary(c.op, num(2.0), var());
      EXPECT_EQ(node->ToString(), c.expected);
   }
}

TEST(NodesSuite, ChildParenthesization)
{
   // (x+1)*x -> the Add child needs parens, the Multiplication root does not.
   auto add    = binary(BinaryOpType::Add, var(), num(1.0));
   auto mul    = binary(BinaryOpType::Mul, std::move(add), var());

   EXPECT_EQ(mul->ToString(), "(X+1)*X");
}


TEST(NodesSuite, UnaryNegDerivativeAndSimplify)
{
   SymDiff    differentiator("-x");
   ASTNodePtr node     = differentiator.Parse();
   ASTNodePtr deriv    = node->Derivative();
   ASTNodePtr cleaned  = deriv->Simplify();

   EXPECT_EQ(cleaned->ToString(), "-1");
}

TEST(NodesSuite, PowChainDerivative)
{
   SymDiff    differentiator("2^x");
   ASTNodePtr node  = differentiator.Parse();
   ASTNodePtr deriv = node->Derivative()->Simplify();

   // d/dx 2^x = 2^x * ln(2); ln(2) is folded into a numeric constant.
   std::string ln2      = helper::to_string(std::log(2.0));
   std::string expected = "2^X*" + ln2;

   EXPECT_EQ(deriv->ToString(), expected);
}

TEST(NodesSuite, SumRuleSplit)
{
   SymDiff    differentiator("x^2 + sin(x)");
   ASTNodePtr deriv = differentiator.Parse()->Derivative()->Simplify();
   // d/dx = 2*X + COS(X)
   EXPECT_NE(deriv->ToString().find("COS"), std::string::npos);
   EXPECT_NE(deriv->ToString().find("2*X"), std::string::npos);
}