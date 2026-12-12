/*
 * File:   coverage_helper_precedence_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include "symdiff.hpp"
#include "helper.hpp"

TEST(HelperPrecedenceSuite, PrecedenceOfNodeOverload)
{
   // Binary nodes: 1 (Add/Sub), 2 (Mul/Div), 3 (Pow)
   SymDiff d1("x + y");      EXPECT_EQ(helper::get_precedence(*d1.Parse()), 1);
   SymDiff d2("x - y");      EXPECT_EQ(helper::get_precedence(*d2.Parse()), 2 - 1);
   SymDiff d3("x * y");      EXPECT_EQ(helper::get_precedence(*d3.Parse()), 2);
   SymDiff d4("x / y");      EXPECT_EQ(helper::get_precedence(*d4.Parse()), 2);
   SymDiff d5("x ^ y");      EXPECT_EQ(helper::get_precedence(*d5.Parse()), 3);

   // Unary function node: 4
   SymDiff d6("sin(x)");     EXPECT_EQ(helper::get_precedence(*d6.Parse()), 4);

   // Constant and Variable: 5
   SymDiff d7("2");          EXPECT_EQ(helper::get_precedence(*d7.Parse()), 5);
   SymDiff d8("x");          EXPECT_EQ(helper::get_precedence(*d8.Parse()), 5);
}

TEST(HelperPrecedenceSuite, PrecedenceOfOperatorOverload)
{
   EXPECT_EQ(helper::get_precedence(BinaryOpType::Add), 1);
   EXPECT_EQ(helper::get_precedence(BinaryOpType::Sub), 1);
   EXPECT_EQ(helper::get_precedence(BinaryOpType::Mul), 2);
   EXPECT_EQ(helper::get_precedence(BinaryOpType::Div), 2);
   EXPECT_EQ(helper::get_precedence(BinaryOpType::Pow), 3);
   EXPECT_EQ(helper::get_precedence(BinaryOpType::Pow), 3); // dup intentional? remove one
}