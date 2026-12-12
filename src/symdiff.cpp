/*
 * File:   symdiff.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "helper.hpp"
#include "rules_derivative.hpp"
#include "simplifier.hpp"
#include "lexer.hpp"
#include "node_constant.hpp"
#include "node_unary.hpp"
#include "node_binary.hpp"
#include "node_variable.hpp"

std::string ASTNode::cleanupOperators(const std::string& input, const std::string& regExpression, const std::string& replaceBy) const
{
   std::regex e(regExpression);
   return std::regex_replace(input, e, replaceBy);
}

/**
 * @brief Clean up the expression by combining operators
 *
 * - '+'  -> Remove unary +
 * - '--' -> +
 * - '+-' -> -
 * - '-+' -> -
 * - '++' -> remove
 *
 * @param expression
 * @return std::string
 */
std::string ASTNode::cleanupExpression(const std::string& expression) const
{
   std::string cleanedExpression(expression);

   // Remove all spaces
   cleanedExpression =  cleanupOperators(cleanedExpression, " ", "");         // Space
   cleanedExpression =  cleanupOperators(cleanedExpression, "\\t", "");       // Tabs
   cleanedExpression =  cleanupOperators(cleanedExpression, "\\n", "");       // End-of-lines
   return cleanedExpression;
}


DLL_LOCAL std::map <std::string, double> SymDiff::PredefinedConstantsMap =
{
   // -----------------------------------------------------------
   // Predefined constants
   // -----------------------------------------------------------
   { "PI",        std::numbers::pi        }, // pi
   { "INVPI",     std::numbers::inv_pi    }, // 1/pi
   { "INVSQRTPI", std::numbers::inv_sqrtpi}, // 1/(sqrt(pi))
   { "PHI",       std::numbers::phi       }, // golden ratio
   { "EULER",     std::numbers::e         }, // euler's constant
   { "SQRT2",     std::numbers::sqrt2     }, // sqrt(2)
   { "SQRT3",     std::numbers::sqrt3     }, // sqrt(3)
   { "INVSQRT3",  std::numbers::inv_sqrt3 }, // 1/(sqrt(3))
};


SymDiff::SymDiff(const std::string& expression)
{
   std::string cleaned = pre_clean(expression);
   cleaned = replacePredefinedConstants(cleaned);

   _lexer.emplace(std::move(cleaned));
   _token = _lexer->next_token();
}


/**
 * @brief Parse the full expression.
 *
 * Parses the expression and verifies that the whole input was consumed.
 * Trailing tokens indicate malformed input, for example "sin x)" or "x x",
 * and are rejected.
 *
 * @return ASTNodePtr root of the syntax tree
 */
ASTNodePtr SymDiff::Parse()
{
   ASTNodePtr node = expression();

   if (_token.type != TokenType::End)
   {
      throw std::runtime_error("Unexpected trailing token: " + _token.text);
   }

   return node;
}


void SymDiff::consume(TokenType expected)
{
   if (_token.type != expected)
   {
      throw std::runtime_error("Unexpected _token: " + _token.text);
   }
   _token = _lexer->next_token();
}

ASTNodePtr SymDiff::expression()
{
   auto node = term();
   while (_token.type == TokenType::Plus || _token.type == TokenType::Minus)
   {
      auto op = _token.type;
      consume(op);
      auto rhs = term();
      node = make_binary(
            op == TokenType::Plus ? BinaryOpType::Add : BinaryOpType::Sub,
            std::move(node), std::move(rhs));
   }
   return node;
}

ASTNodePtr SymDiff::term()
{
   auto node = factor();
   while (_token.type == TokenType::Mult || _token.type == TokenType::Div)
   {
      auto op = _token.type;
      consume(op);
      auto rhs = factor();
      node = make_binary(
            op == TokenType::Mult ? BinaryOpType::Mul : BinaryOpType::Div,
            std::move(node), std::move(rhs));
   }
   return node;
}

ASTNodePtr SymDiff::factor()
{
   auto node = unary();
   while (_token.type == TokenType::Power)
   {
      consume(TokenType::Power);
      auto rhs = unary();
      node = make_binary(BinaryOpType::Pow, std::move(node), std::move(rhs));
   }
   return node;
}

ASTNodePtr SymDiff::unary()
{
   if (_token.type == TokenType::Minus)
   {
      consume(TokenType::Minus);
      return make_unary(FuncType::FN_NEG, unary());
   }
   return primary();
}

ASTNodePtr SymDiff::primary()
{
   if (_token.type == TokenType::Number)
   {
      double value = std::stod(_token.text);
      consume(TokenType::Number);
      return make_const(value);
   }
   else if (_token.type == TokenType::Identifier)
   {
      std::string name = _token.text;
      consume(TokenType::Identifier);
      if (_token.type == TokenType::OpenBracket)
      {
         consume(TokenType::OpenBracket);
         auto arg = expression();
         consume(TokenType::CloseBracket);
         FuncType func;
         if (DerivativeRule::DerivativeMap.find(name) != DerivativeRule::DerivativeMap.end())
         {
            func = DerivativeRule::DerivativeMap[name];
         }
         else
         {
            throw std::runtime_error("Unknown function type for " + name);
         }
         return make_unary(func, std::move(arg));
      }
      else
      {
         return make_var(name);
      }
   }
   else if (_token.type == TokenType::OpenBracket)
   {
      consume(TokenType::OpenBracket);
      auto node = expression();
      consume(TokenType::CloseBracket);
      return node;
   }
   throw std::runtime_error("Unexpected _token in primary()");
}


std::string SymDiff::pre_clean(const std::string &input)
{
   std::string output = input;
   std::regex re(R"(\(\s*([-+]?\d*\.?\d+(?:[eE][-+]?\d+)?)\s*([\+\-\*/\^])\s*([-+]?\d*\.?\d+(?:[eE][-+]?\d+)?)\s*\))");

   bool changed;
   do
   {
      changed = false;
      std::smatch match;
      std::string temp = output;

      while (std::regex_search(temp, match, re))
      {
         std::string full = match[0];
         double lhs = std::stod(match[1]);
         std::string op = match[2];
         double rhs = std::stod(match[3]);

         double result = 0.0;
         if (op == "+")
         {
            result = lhs + rhs;
         }
         else if (op == "-")
         {
            result = lhs - rhs;
         }
         else if (op == "*")
         {
            result = lhs * rhs;
         }
         else if (op == "/")
         {
            if (rhs == 0.0)
            {
               throw std::runtime_error("Division by zero");
            }
            result = lhs / rhs;
         }
         else if (op == "^")
         {
            result = std::pow(lhs, rhs);
         }
         else
         {
            throw std::runtime_error("Unknown operator");
         }

         std::ostringstream oss;
         oss.precision(17);
         oss << helper::to_string(result);

         // Replace match in original string
         output.replace(output.find(full), full.length(), oss.str());
         temp = output;
         changed = true;
      }
   } while (changed);

   // Also all in uppercase
   std::transform(output.begin(), output.end(), output.begin(), [](unsigned char c) { return std::toupper(c); });
   return output;
}

/**
 * @brief replace the whole word by numeric representation
 *
 */
std::string SymDiff::replacePredefinedConstants(std::string& expr)
{
   std::string expression(expr);
   for (auto& c: SymDiff::PredefinedConstantsMap)
   {
      std::string replaceBy = helper::to_string(c.second);
      std::regex word_regex(fmt::format(R"(\b{:s}\b)", c.first));
      expression = std::regex_replace(expression, word_regex, replaceBy);
   }
   return expression;
}

/**
 * @brief Numerical calculation of derivative of function f in point x with tolerance.
 *
 * @param f
 * @param x
 * @param tolerance default 1e-8
 * @return double
 */
double SymDiff::numerical_derivative(std::function<double(double)> f, double x, double tolerance)
{
   return (f(x + tolerance) - f(x - tolerance)) / (2.0 * tolerance);
}
