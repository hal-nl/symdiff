/*
 * File:   postcleaner.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "helper.hpp"
#include "postcleaner.hpp"

std::string PostCleaner::eval_simple_expr(const std::string& expression)
{
   std::string expr(expression);
   std::smatch match;
   std::regex mul(R"(([-+]?\d*\.?\d+)\s*\*\s*([-+]?\d*\.?\d+))");
   std::regex pow(R"(([-+]?\d*\.?\d+)\s*\^\s*([-+]?\d*\.?\d+))");

   std::string result = expr;

   while (std::regex_search(result, match, mul))
   {
      double a = std::stod(match[1]);
      double b = std::stod(match[2]);
      double r = a * b;
      result.replace(match.position(0), match.length(0), helper::to_string(r));
   }

   while (std::regex_search(result, match, pow))
   {
      double a = std::stod(match[1]);
      double b = std::stod(match[2]);
      double r = std::pow(a, b);
      result.replace(match.position(0), match.length(0), helper::to_string(r));
   }

   return result;
}

std::string PostCleaner::clean_expression(const std::string& expression)
{
   std::string expr(expression);
   // Remove multiplication by 1 and -1
   expr = std::regex_replace(expr, std::regex(R"(\b1\s*\*\s*)"), "");
   expr = std::regex_replace(expr, std::regex(R"(\b-1\s*\*\s*)"), "-");

   // Replace 0 - x with -x
   expr = std::regex_replace(expr, std::regex(R"(\b0\s*-\s*)"), "-");

   // Combine chained exponents x^a^b = x^(a*b) only if both constants
   std::smatch match;
   std::regex chain_pow(R"((\b[a-zA-Z_][a-zA-Z0-9_]*?)\s*\^\s*([-+]?\d*\.?\d+)\s*\^\s*([-+]?\d*\.?\d+))");
   while (std::regex_search(expr, match, chain_pow))
   {
      double a = std::stod(match[2]);
      double b = std::stod(match[3]);
      double combined = std::pow(a, b);
      std::ostringstream os;
      os << match[1] << "^" << combined;
      expr.replace(match.position(0), match.length(0), os.str());
   }

   // Fold numeric multiplications like 3.14*2 → 6.28
   expr = eval_simple_expr(expr);

   // Optionally remove outer parentheses
   if (expr.size() >= 2 && expr.front() == '(' && expr.back() == ')')
   {
      expr = expr.substr(1, expr.size() - 2);
   }

   return expr;
}

std::string PostCleaner::Clean(const std::string& expression) const
{
   // TODO : Improve
   std::string expr(expression);
   // Remove multiplication by 1
   expr = std::regex_replace(expr, std::regex(R"(\b1\s*\*\s*)"), "");
   // Remove multiplication by -1
   expr = std::regex_replace(expr, std::regex(R"(\b-1\s*\*\s*)"), "-");
   // // Replace 0 - x with -x
   // expr = std::regex_replace(expr, std::regex(R"(\b0\s*-\s*)"), "-");
   // // x + 0 -> x, x - 0 → x
   // expr = std::regex_replace(expr, std::regex(R"((\b[a-zA-Z_][a-zA-Z0-9_]*|\([^()]+\))\s*[\+\-]\s*0\b)"), "$1");
   // 0 * x -> 0
   expr = std::regex_replace(expr, std::regex(R"(\b0\s*\*\s*[a-zA-Z_][a-zA-Z0-9_]*\b)"), "0");
   // Fold chained powers like x^3^2 → x^9
   expr = fold_chained_powers(expr);
   // Fold constant multiplications and powers
   expr = eval_simple_constants(expr);
   // Remove outer parentheses
   expr = strip_outer_brackets(expr);
   return expr;
}

std::string PostCleaner::fold_chained_powers(const std::string& expression) const
{
   std::string expr(expression);
   std::smatch match;
   std::regex chain_pow(R"((\b[a-zA-Z_][a-zA-Z0-9_]*)\s*\^\s*([-+]?\d*\.?\d+)\s*\^\s*([-+]?\d*\.?\d+))");
   while (std::regex_search(expr, match, chain_pow))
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

   while (std::regex_search(expr, match, mul))
   {
      double a = std::stod(match[1]);
      double b = std::stod(match[2]);
      double r = a * b;
      expr.replace(match.position(0), match.length(0), helper::to_string(r));
   }

   while (std::regex_search(expr, match, pow))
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
