/*
 * File:   simplifier.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include <regex>
#include <string>
#include <cmath>
#include <iostream>
#include <iomanip>
#include <sstream>

#include "symdiff.hpp"
#include "simplifier.hpp"

ASTNodePtr Simplifier::Simplify(const ASTNodePtr &expr) const
{
   if (dynamic_cast<Constant *>(expr.get()))
   {
      return expr->clone();
   }
   if (dynamic_cast<Variable *>(expr.get()))
   {
      return expr->clone();
   }

   if (auto bin = dynamic_cast<BinaryOp *>(expr.get()))
   {
      auto left = Simplify(bin->_left);
      auto right = Simplify(bin->_right);

      // Constant folding
      // NOTE: do not use the if-init form here; the condition must check
      // BOTH pointers. Checking only rc lets a non-constant left operand
      // enter the folding branch with lc == nullptr.
      auto lc = dynamic_cast<Constant *>(left.get());
      auto rc = dynamic_cast<Constant *>(right.get());
      if ((lc != nullptr) && (rc != nullptr))
      {
         switch (bin->_op)
         {
            case BinaryOpType::Add:
               return make_const(lc->value + rc->value);
            case BinaryOpType::Sub:
               return make_const(lc->value - rc->value);
            case BinaryOpType::Mul:
               return make_const(lc->value * rc->value);
            case BinaryOpType::Div:
               return make_const(lc->value / rc->value);
            case BinaryOpType::Pow:
               return make_const(std::pow(lc->value, rc->value));
         }
      }

      // Identity eliminations
      switch (bin->_op)
      {
         case BinaryOpType::Add:
            if (is_zero(left))   return right;
            if (is_zero(right))  return left;
            break;
         case BinaryOpType::Sub:
            if (is_zero(right))  return left;
            break;
         case BinaryOpType::Mul:
            if (is_zero(left) || is_zero(right))   return make_const(0);
            if (is_one(left))    return right;
            if (is_one(right))   return left;
            break;
         case BinaryOpType::Div:
            if (is_zero(left))  return make_const(0);
            if (is_one(right))  return left;
            break;
         default:
            break;
      }
      return std::make_unique<BinaryOp>(bin->_op, std::move(left), std::move(right));
   }

   if (auto un = dynamic_cast<UnaryFunc *>(expr.get()))
   {
      auto arg = Simplify(un->_node);
      if (un->_functype == FuncType::FN_NEG)
      {
         if (auto c = dynamic_cast<Constant *>(arg.get()))
         {
            return make_const(-c->value);
         }
      }
      return std::make_unique<UnaryFunc>(un->_functype, std::move(arg));
   }
   throw std::runtime_error("Unknown expression type in Simplifier");
}

bool Simplifier::is_zero(const ASTNodePtr &e) const
{
   if (auto c = dynamic_cast<Constant *>(e.get()))
   {
      return c->value == 0.0;
   }
   return false;
}

bool Simplifier::is_one(const ASTNodePtr &e) const
{
   if (auto c = dynamic_cast<Constant *>(e.get()))
   {
      return c->value == 1.0;
   }
   return false;
}
