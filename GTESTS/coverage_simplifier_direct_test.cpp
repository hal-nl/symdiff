/*
 * File:   coverage_simplifier_direct_test.cpp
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
 * @brief A node type the Simplifier does not know; drives the final throw.
 */
struct DLL_LOCAL OpaqueNode : ASTNode
{
   ASTNodePtr  clone() const override { return std::make_unique<OpaqueNode>(); }
   std::string DLL_PUBLIC ToString()   const override { return "opaque"; }
   ASTNodePtr  DLL_PUBLIC Simplify()   const override { return clone(); }
   ASTNodePtr  DLL_PUBLIC Derivative() const override { return clone(); }
};

/**
 * @brief Constant folding for every binary operator, built directly.
 */
TEST(SimplifierDirectSuite, FoldsBinaryConstantNodes)
{
   Simplifier simplifier;

   auto fold = [&](BinaryOpType op, double a, double b, double expected)
   {
      ASTNodePtr node = make_binary(op, make_const(a), make_const(b));
      ASTNodePtr result = simplifier.Simplify(node);

      auto *constant = dynamic_cast<Constant *>(result.get());
      ASSERT_NE(constant, nullptr);
      EXPECT_NEAR(constant->value, expected, 1e-12);
   };

   fold(BinaryOpType::Add, 2.0, 3.0,  5.0);
   fold(BinaryOpType::Sub, 2.0, 3.0, -1.0);
   fold(BinaryOpType::Mul, 2.0, 3.0,  6.0);
   fold(BinaryOpType::Div, 6.0, 3.0,  2.0);
   fold(BinaryOpType::Pow, 2.0, 3.0,  8.0);
}

/**
 * @brief Direct unary fold: FN_NEG of a constant becomes one constant.
 */
TEST(SimplifierDirectSuite, DirectNegatedConstantFolds)
{
   Simplifier simplifier;

   ASTNodePtr node   = make_unary(FuncType::FN_NEG, make_const(2.0));
   ASTNodePtr result = simplifier.Simplify(node);

   auto *constant = dynamic_cast<Constant *>(result.get());
   ASSERT_NE(constant, nullptr);
   EXPECT_DOUBLE_EQ(constant->value, -2.0);
}

/**
 * @brief Rebuild arms: no identity applies, the node is reconstructed.
 */
TEST(SimplifierDirectSuite, RebuildsNonIdentityNodes)
{
   Simplifier simplifier;

   // Mul: no zero, no one -> break -> rebuild.
   SymDiff d1("x*y");
   EXPECT_EQ(simplifier.Simplify(d1.Parse())->ToString(), "X*Y");

   // Div: left non-zero, right non-one -> break -> rebuild.
   SymDiff d2("x/y");
   EXPECT_EQ(simplifier.Simplify(d2.Parse())->ToString(), "X/Y");

   // Pow: no identity rules exist -> default arm -> rebuild.
   SymDiff d3("x^y");
   EXPECT_EQ(simplifier.Simplify(d3.Parse())->ToString(), "X^Y");
}

/**
 * @brief Unknown node types are rejected with the documented exception.
 */
TEST(SimplifierDirectSuite, UnknownNodeTypeThrows)
{
   Simplifier simplifier;
   ASTNodePtr node = std::make_unique<OpaqueNode>();

   EXPECT_THROW(simplifier.Simplify(node), std::runtime_error);
}