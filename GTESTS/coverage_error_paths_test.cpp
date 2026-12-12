/*
 * File:   coverage_error_parse_test.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <gtest/gtest.h>

#include <string>

#include "symdiff.hpp"
#include "lexer.hpp"

/**
 * @brief Helper that expects a rejection for a bad expression.
 *
 * Construction and parse are both inside the checked statement: some
 * inputs are rejected by the lexer inside the SymDiff constructor,
 * others by the parser inside Parse().
 */
namespace
{
   void expect_parse_failure(const std::string& expression)
   {
      EXPECT_THROW(
      {
         SymDiff differentiator(expression);
         differentiator.Parse();
      }, std::runtime_error);
   }
}

/**
 * @brief Unknown function names must throw in primary().
 */
TEST(ErrorPathsSuite, UnknownFunctionThrows)
{
   expect_parse_failure("foo(x)");
}

/**
 * @brief Unbalanced brackets exercise consume() failures.
 */
TEST(ErrorPathsSuite, MissingCloseBracketThrows)
{
   expect_parse_failure("sin(x");
}

/**
 * @brief A call without brackets parses as a variable, and the strict
 *        end-of-input check rejects the trailing tokens.
 */
TEST(ErrorPathsSuite, MissingOpenBracketThrows)
{
   expect_parse_failure("sin x)");
}

/**
 * @brief Trailing garbage after a complete expression is rejected.
 */
TEST(ErrorPathsSuite, TrailingGarbageThrows)
{
   expect_parse_failure("x x");
}

/**
 * @brief Garbage input reaches the lexer default branch in the constructor.
 */
TEST(ErrorPathsSuite, UnexpectedCharacterThrows)
{
   expect_parse_failure("@");
}

TEST(ErrorPathsSuite, DanglingOperatorThrows)
{
   expect_parse_failure("x +");
}

/**
 * @brief Constant folding: division by zero must throw before parsing.
 */
TEST(ErrorPathsSuite, DivisionByZeroInConstantFoldThrows)
{
   EXPECT_THROW(
   {
      SymDiff differentiator("(2/0)");
   }, std::runtime_error);
}

/**
 * @brief Empty input reaches primary() with the End token and throws.
 */
TEST(ErrorPathsSuite, EmptyInputThrows)
{
   expect_parse_failure("");
}

/**
 * @brief Whitespace-only input takes the same End path.
 */
TEST(ErrorPathsSuite, WhitespaceOnlyInputThrows)
{
   expect_parse_failure("   \t\n ");
}

/**
 * @brief Lexer returns End after exhausting every token.
 */
TEST(LexerSuite, EndTokenAfterExhaustion)
{
   Lexer lexer("x");
   (void)lexer.next_token();
   EXPECT_EQ(lexer.next_token().type, TokenType::End);
}

/**
 * @brief Lexer skips whitespace before returning a token.
 */
TEST(LexerSuite, WhitespaceSkipped)
{
   Lexer lexer("  +  ");
   EXPECT_EQ(lexer.next_token().type, TokenType::Plus);
   EXPECT_EQ(lexer.next_token().type, TokenType::End);
}

/**
 * @brief Number token accepts multiple dots (lexer keeps scanning).
 */
TEST(LexerSuite, NumberWithDot)
{
   Lexer lexer("3.14");
   Token token = lexer.next_token();
   EXPECT_EQ(token.type, TokenType::Number);
   EXPECT_EQ(token.text, "3.14");
}

/**
 * @brief Identifiers may contain digits after the first alpha character.
 */
TEST(LexerSuite, AlphaNumericIdentifier)
{
   Lexer lexer("x12");
   Token token = lexer.next_token();
   EXPECT_EQ(token.type, TokenType::Identifier);
   EXPECT_EQ(token.text, "x12");
}

/**
 * @brief Every operator character maps to its token type.
 */
TEST(LexerSuite, OperatorTokens)
{
   struct OpCase
   {
      char      input;
      TokenType expected;
   };

   const std::vector<OpCase> cases =
   {
      {'+', TokenType::Plus},
      {'-', TokenType::Minus},
      {'*', TokenType::Mult},
      {'/', TokenType::Div},
      {'^', TokenType::Power},
      {'(', TokenType::OpenBracket},
      {')', TokenType::CloseBracket},
   };

   for (const auto& c : cases)
   {
      Lexer lexer(std::string(1, c.input));
      EXPECT_EQ(lexer.next_token().type, c.expected);
   }
}

/**
 * @brief Direct use of numerical_derivative (public helper, otherwise dead).
 */
TEST(ErrorPathsSuite, NumericalDerivativeCentralDifference)
{
   SymDiff differentiator("x^2");
   double  slope = differentiator.numerical_derivative([](double x) { return x * x; }, 2.0);
   EXPECT_NEAR(slope, 4.0, 1e-6);
}