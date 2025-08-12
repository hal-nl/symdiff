/*
 * File:   lexer.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

#include "symdiff.hpp"

enum class DLL_LOCAL TokenType
{
   Number,
   Identifier,
   Plus,
   Minus,
   Mult,
   Div,
   Power,
   OpenBracket,
   CloseBracket,
   End
};

struct DLL_LOCAL Token
{
   TokenType type;
   std::string text;
};


class DLL_LOCAL Lexer
{
   std::string input;
   size_t pos = 0;

public:
   explicit Lexer(std::string s);
   Token next_token();
};
