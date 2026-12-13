/*
 * File:   helper.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "helper.hpp"
#include "node_unary.hpp"
#include "node_binary.hpp"
#include "node_variable.hpp"
#include "node_constant.hpp"

std::string helper::to_string(double val)
{
   std::ostringstream oss;
   oss << std::setprecision(std::numeric_limits<long double>::max_digits10) << val;
   return oss.str();
}

int helper::get_precedence(const ASTNode &expr)
{
   if (dynamic_cast<const BinaryOp *>(&expr))
   {
      auto op = static_cast<const BinaryOp &>(expr)._op;
      switch (op)
      {
         case BinaryOpType::Add:
         case BinaryOpType::Sub:
            return 1;
         case BinaryOpType::Mul:
         case BinaryOpType::Div:
            return 2;
         case BinaryOpType::Pow:
            return 3;
      }
   }
   else if (dynamic_cast<const UnaryFunc *>(&expr))
   {
      return 4;
   }
   return 5; // Constant or Variable
}


int helper::get_precedence(BinaryOpType op)
{
   switch (op)
   {
      case BinaryOpType::Add:
      case BinaryOpType::Sub:
         return 1;
      case BinaryOpType::Mul:
      case BinaryOpType::Div:
         return 2;
      case BinaryOpType::Pow:
         return 3;
   }
   return 0; // LCOV_EXCL_LINE (defensive: unreachable with valid
}


ASTNodePtr make_binary(BinaryOpType type, ASTNodePtr lhs, ASTNodePtr rhs)
{
   return std::make_unique<BinaryOp>(type, std::move(lhs), std::move(rhs));
}

ASTNodePtr make_add(ASTNodePtr lhs, ASTNodePtr rhs)
{
   return make_binary(BinaryOpType::Add, std::move(lhs), std::move(rhs));
}

ASTNodePtr make_sub(ASTNodePtr lhs, ASTNodePtr rhs)
{
   return make_binary(BinaryOpType::Sub, std::move(lhs), std::move(rhs));
}

ASTNodePtr make_mul(ASTNodePtr lhs, ASTNodePtr rhs)
{
   return make_binary(BinaryOpType::Mul, std::move(lhs), std::move(rhs));
}

ASTNodePtr make_div(ASTNodePtr lhs, ASTNodePtr rhs)
{
   return make_binary(BinaryOpType::Div, std::move(lhs), std::move(rhs));
}

ASTNodePtr make_pow(ASTNodePtr lhs, ASTNodePtr rhs)
{
   return make_binary(BinaryOpType::Pow, std::move(lhs), std::move(rhs));
}

ASTNodePtr make_sqrt(ASTNodePtr arg)
{
   return std::make_unique<UnaryFunc>(FuncType::FN_SQRT, std::move(arg));
}

ASTNodePtr make_const(double val)
{
   return std::make_unique<Constant>(val);
}

ASTNodePtr make_var(const std::string& name)
{
   return std::make_unique<Variable>(name);
}

ASTNodePtr make_unary(FuncType func, ASTNodePtr arg)
{
    return std::make_unique<UnaryFunc>(func, std::move(arg));
}

