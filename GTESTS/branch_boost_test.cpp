/*
 * File:   branch_boost_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include "symdiff.hpp"
#include "helper.hpp"
#include "lexer.hpp"

/**
 * @brief Shortcuts for building trees directly.
 */
namespace
{
   ASTNodePtr c(double v)          { return make_const(v); }
   ASTNodePtr x()                 { return make_var("X"); }

   ASTNodePtr b(BinaryOpType op, ASTNodePtr l, ASTNodePtr r)
   {
      return make_binary(op, std::move(l), std::move(r));
   }

   std::string simp(const ASTNodePtr& n) { return n->Simplify()->ToString(); }
   std::string text(const ASTNodePtr& n) { return n->ToString(); }
}

// -------------------------------------------------------------------
// BinaryOp::Simplify() — constant folding for Sub/Div/Pow never ran:
// pre_clean folds them at string level, so build the nodes directly.
// -------------------------------------------------------------------

TEST(BranchBoostSuite, SimplifyFoldsSubDivPow)
{
   EXPECT_EQ(simp(b(BinaryOpType::Sub, c(5.0), c(2.0))), "3");
   EXPECT_EQ(simp(b(BinaryOpType::Div, c(6.0), c(3.0))), "2");
   EXPECT_EQ(simp(b(BinaryOpType::Pow, c(2.0), c(3.0))), "8");
}

// -------------------------------------------------------------------
// BinaryOp::Simplify() — every identity arm, left and right.
// -------------------------------------------------------------------

TEST(BranchBoostSuite, SimplifyIdentityArms)
{
   // Add: left zero and right zero
   EXPECT_EQ(simp(b(BinaryOpType::Add, c(0.0), x())), "X");
   EXPECT_EQ(simp(b(BinaryOpType::Add, x(), c(0.0))), "X");
   // Sub: right zero; non-zero exit
   EXPECT_EQ(simp(b(BinaryOpType::Sub, x(), c(0.0))), "X");
   EXPECT_EQ(simp(b(BinaryOpType::Sub, x(), make_var("Y"))), "X-Y");
   // Mul: left/right zero, left/right one, plain exit
   EXPECT_EQ(simp(b(BinaryOpType::Mul, c(0.0), x())), "0");
   EXPECT_EQ(simp(b(BinaryOpType::Mul, x(), c(0.0))), "0");
   EXPECT_EQ(simp(b(BinaryOpType::Mul, c(1.0), x())), "X");
   EXPECT_EQ(simp(b(BinaryOpType::Mul, x(), c(1.0))), "X");
   EXPECT_EQ(simp(b(BinaryOpType::Mul, x(), make_var("Y"))), "X*Y");
   // Div: zero numerator, denominator one, constant != 1, non-constant
   EXPECT_EQ(simp(b(BinaryOpType::Div, c(0.0), x())), "0");
   EXPECT_EQ(simp(b(BinaryOpType::Div, x(), c(1.0))), "X");
   EXPECT_EQ(simp(b(BinaryOpType::Div, x(), c(2.0))), "X/2");
   EXPECT_EQ(simp(b(BinaryOpType::Div, x(), make_var("Y"))), "X/Y");
   // Pow: exponent one, exponent zero, non-constant exponent exit
   EXPECT_EQ(simp(b(BinaryOpType::Pow, x(), c(1.0))), "X");
   EXPECT_EQ(simp(b(BinaryOpType::Pow, x(), c(0.0))), "1");
   EXPECT_EQ(simp(b(BinaryOpType::Pow, x(), make_var("Y"))), "X^Y");
}

// -------------------------------------------------------------------
// BinaryOp::ToString() — needs_parens for every operator parent,
// both operands, hit and miss.
// -------------------------------------------------------------------

TEST(BranchBoostSuite, ParenthesizationMatrix)
{
   // Sub parent, equal-precedence left child: parens on the left too
   // (Sub/Div/Pow parenthesize equal precedence on both sides).
   EXPECT_EQ(text(b(BinaryOpType::Sub,
                    b(BinaryOpType::Add, x(), make_var("Y")), x())), "(X+Y)-X");

   // Mul parent, lower-prec child on the right.
   EXPECT_EQ(text(b(BinaryOpType::Mul, x(),
                    b(BinaryOpType::Add, make_var("Y"), x()))), "X*(Y+X)");
   // Div parent, equal-precedence left child: parens on the left.
   EXPECT_EQ(text(b(BinaryOpType::Div,
                    b(BinaryOpType::Mul, x(), make_var("Y")), x())),
            "(X*Y)/X");
   // Pow parent, equal-precedence left child: parens on the left.
   EXPECT_EQ(text(b(BinaryOpType::Pow,
                    b(BinaryOpType::Pow, x(), c(2.0)), c(3.0))),
            "(X^2)^3");
   // Pow parent, unary right child: no parens (precedence 4 > 3).
   EXPECT_EQ(text(b(BinaryOpType::Pow, x(),
                    make_unary(FuncType::FN_SIN, x()))), "X^SIN(X)");
}

// -------------------------------------------------------------------
// BinaryOp::Derivative() — alternate evaluation arms of the general
// power rule and nested divisions.
// -------------------------------------------------------------------

TEST(BranchBoostSuite, DerivativeAlternateArms)
{
   // General f^g with composite exponent: exercises both clone/diff arms.
   auto d1 = b(BinaryOpType::Pow, x(), b(BinaryOpType::Pow, x(), c(2.0)));
   EXPECT_NE(d1->Derivative()->Simplify()->ToString().find("LN(X)"),
             std::string::npos);

   // Nested quotient rule: (x/sin(x))/x.
   auto inner = b(BinaryOpType::Div, x(), make_unary(FuncType::FN_SIN, x()));
   auto outer = b(BinaryOpType::Div, std::move(inner), x());
   EXPECT_NE(outer->Derivative()->ToString().find("SIN"), std::string::npos);
}

// -------------------------------------------------------------------
// Lexer — number starting with '.', multi-dot numbers (line 28 arms).
// -------------------------------------------------------------------

TEST(LexerBoostSuite, DotStartedNumber)
{
   Lexer lexer(".5");
   Token t = lexer.next_token();
   EXPECT_EQ(t.type, TokenType::Number);
   EXPECT_EQ(t.text, ".5");
}

TEST(LexerBoostSuite, MultiDotNumber)
{
   Lexer lexer("1.2.3");
   Token t = lexer.next_token();
   EXPECT_EQ(t.type, TokenType::Number);
   EXPECT_EQ(t.text, "1.2.3");
}

// -------------------------------------------------------------------
// pre_clean — scientific notation inside a fold group.
// -------------------------------------------------------------------

TEST(PreCleanBoostSuite, ScientificNotationFold)
{
   SymDiff    d("(1e2+5)");
   ASTNodePtr node = d.Parse();
   EXPECT_EQ(node->ToString(), "105");
}