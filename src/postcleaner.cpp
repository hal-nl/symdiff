/*
 * File:   postcleaner.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "helper.hpp"
#include "postcleaner.hpp"

/**
 * @brief Clean the derivative expression.
 *
 * Order matters: constant folding runs before the coefficient removal
 * rules, so numeric products like -1*-2 fold to 2 instead of collapsing
 * to the malformed string "--2".
 *
 * @param expression derivative text
 * @return std::string cleaned expression
 */
std::string PostCleaner::Clean(const std::string& expression) const
{
   std::string expr(expression);

   // Fold constants and chained powers first.
   expr = fold_chained_powers(expr);
   expr = eval_simple_constants(expr);

   // Remove multiplication by 1 and -1 (coefficients of variables only;
   // numeric products were folded above and never reach these rules).
   expr = std::regex_replace(expr, std::regex(R"(\b1\s*\*\s*)"), "");      // LCOV_EXCL_LINE
   expr = std::regex_replace(expr, std::regex(R"(\b-1\s*\*\s*)"), "-");    // LCOV_EXCL_LINE

   // 0 * x -> 0
   expr = std::regex_replace(expr, std::regex(R"(\b0\s*\*\s*[a-zA-Z_][a-zA-Z0-9_]*\b)"), "0");  // LCOV_EXCL_LINE

   // Remove outer parentheses
   expr = strip_outer_brackets(expr);

   return expr;
}

std::string PostCleaner::fold_chained_powers(const std::string& expression) const
{
   std::string expr(expression);
   std::smatch match;
   std::regex chain_pow(R"((\b[a-zA-Z_][a-zA-Z0-9_]*)\s*\^\s*([-+]?\d*\.?\d+)\s*\^\s*([-+]?\d*\.?\d+))");
   while (std::regex_search(expr, match, chain_pow)) //LCOV_EXCL_LINE
   {
      double a = std::stod(match[2]);
      double b = std::stod(match[3]);
      double combined = std::pow(a, b);
      std::ostringstream os;
      os << match[1] << "^" << combined;
      expr.replace(match.position(0), match.length(0), os.str());
   }
   return expr;
}

std::string PostCleaner::eval_simple_constants(const std::string& expression) const
{
   std::string expr(expression);
   std::smatch match;
   std::regex mul(R"(([-+]?\d*\.?\d+)\s*\*\s*([-+]?\d*\.?\d+))");
   std::regex pow(R"(([-+]?\d*\.?\d+)\s*\^\s*([-+]?\d*\.?\d+))");

   while (std::regex_search(expr, match, mul))  // LCOV_EXCL_LINE
   {
      double a = std::stod(match[1]);
      double b = std::stod(match[2]);
      double r = a * b;
      expr.replace(match.position(0), match.length(0), helper::to_string(r));
   }

   while (std::regex_search(expr, match, pow))  // LCOV_EXCL_LINE
   {
      double a = std::stod(match[1]);
      double b = std::stod(match[2]);
      double r = std::pow(a, b);
      expr.replace(match.position(0), match.length(0), helper::to_string(r));
   }
   return expr;
}

std::string PostCleaner::strip_outer_brackets(const std::string& expression) const
{
   std::string expr(expression);
   while (!expr.empty() && expr.front() == '(' && expr.back() == ')')
   {
      expr = expr.substr(1, expr.size() - 2);
   }
   return expr;
}
