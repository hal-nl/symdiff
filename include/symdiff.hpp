/*
 * File:   symdiff.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <map>
#include <vector>
#include <cctype>
#include <stdexcept>
#include <sstream>
#include <cmath>
#include <regex>
#include <functional>
#include <optional>
#include <iomanip>
#include <fmt/core.h>

#include "visibility.hpp"
#include "expression.hpp"
#include "lexer.hpp"


/**
 * @brief Differentiator to calculate derivatives of symbolic expressions
 *
 */
class DLL_LOCAL SymDiff
{
public:
   explicit    DLL_PUBLIC SymDiff(const std::string& expression);
   ASTNodePtr  DLL_PUBLIC Parse();
   double      DLL_PUBLIC numerical_derivative(std::function<double(double)> f, double x, double tolerance = 1e-8);

private:
   static std::map <std::string, double>  PredefinedConstantsMap;

   std::optional<Lexer> _lexer;
   Token                _token;

   void consume(TokenType expected);

   ASTNodePtr expression();
   ASTNodePtr term();
   ASTNodePtr factor();
   ASTNodePtr unary();
   ASTNodePtr primary();

   std::string    pre_clean(const std::string &expr);
   std::string    replacePredefinedConstants(std::string& expr);
};
