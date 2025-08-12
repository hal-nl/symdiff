/*
 * File:   lexer.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "lexer.hpp"

Lexer::Lexer(std::string s) : input(std::move(s)) {;}

Token Lexer::next_token()
{
   while (pos < input.size() && std::isspace(input[pos]))
   {
      ++pos;
   }

   if (pos >= input.size())
   {
      return {TokenType::End, ""};
   }

   char c = input[pos];

   if (std::isdigit(c) || c == '.')
   {
      size_t start = pos;
      while (pos < input.size() && (std::isdigit(input[pos]) || input[pos] == '.'))
      {
         ++pos;
      }
      return {TokenType::Number, input.substr(start, pos - start)};
   }

   if (std::isalpha(c))
   {
      size_t start = pos;
      while (pos < input.size() && std::isalnum(input[pos]))
      {
         ++pos;
      }
      return {TokenType::Identifier, input.substr(start, pos - start)};
   }

   switch (input[pos++])
   {
      case '+': return {TokenType::Plus,           "+"};
      case '-': return {TokenType::Minus,          "-"};
      case '*': return {TokenType::Mult,           "*"};
      case '/': return {TokenType::Div,            "/"};
      case '^': return {TokenType::Power,          "^"};
      case '(': return {TokenType::OpenBracket,    "("};
      case ')': return {TokenType::CloseBracket,   ")"};
   }
   throw std::runtime_error("Unexpected character");
}

