/*
 * File:   node_binary.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "helper.hpp"
#include "node_constant.hpp"
#include "node_binary.hpp"


BinaryOp::BinaryOp(BinaryOpType t, ASTNodePtr l, ASTNodePtr r)
      : _op(t), _left(std::move(l)), _right(std::move(r)) {}

std::string BinaryOp::ToString() const
{
    auto needs_parens = [](const ASTNode* node, BinaryOpType parent_op) -> bool {
        if (auto bin = dynamic_cast<const BinaryOp*>(node)) {
            int current_prec = helper::get_precedence(bin->_op);
            int parent_prec = helper::get_precedence(parent_op);
            if (current_prec < parent_prec) return true;
            if (current_prec == parent_prec && (parent_op == BinaryOpType::Sub || parent_op == BinaryOpType::Div || parent_op == BinaryOpType::Pow))
                return true; // non-associative or right-associative operators
        }
        return false;
    };

    std::string lhs_str = _left->ToString();
    std::string rhs_str = _right->ToString();

    if (needs_parens(_left.get(), _op)) lhs_str = "(" + lhs_str + ")";
    if (needs_parens(_right.get(),_op)) rhs_str = "(" + rhs_str + ")";

    std::string op_str;
    switch (_op) {
        case BinaryOpType::Add: op_str = " + "; break;
        case BinaryOpType::Sub: op_str = " - "; break;
        case BinaryOpType::Mul: op_str = " * "; break;
        case BinaryOpType::Div: op_str = " / "; break;
        case BinaryOpType::Pow: op_str = "^"; break;
    }

    std::string raw = lhs_str + op_str + rhs_str;
    raw = cleanupExpression(raw);
    return raw;
}


ASTNodePtr BinaryOp::clone() const
{
   return std::make_unique<BinaryOp>(_op, _left->clone(), _right->clone());
}

ASTNodePtr BinaryOp::Derivative() const
{
   ASTNodePtr node;
   ASTNodePtr left, right;
   ASTNodePtr nodeDiv, nodeDivLeft, nodeDivRight;

   ASTNodePtr f_prime;  // f'
   ASTNodePtr g_prime;  // g'
   ASTNodePtr f_clone;  // f
   ASTNodePtr g_clone;  // g

   ASTNodePtr left_term;
   ASTNodePtr right_term;
   ASTNodePtr numerator;
   ASTNodePtr denominator;

   switch (_op)
   {
      case BinaryOpType::Add:
      case BinaryOpType::Sub:
         node = std::make_unique<BinaryOp>(_op, _left->Derivative(), _right->Derivative());
         return node;

      case BinaryOpType::Mul:
         left  = std::make_unique<BinaryOp>(BinaryOpType::Mul, _left->Derivative(), _right->clone());
         right = std::make_unique<BinaryOp>(BinaryOpType::Mul, _left->clone(), _right->Derivative());
         node  = std::make_unique<BinaryOp>(BinaryOpType::Add, std::move(left), std::move(right));
         return node;

      case BinaryOpType::Div: // f/g => (f'*g - f*g') / g^2
         f_prime = _left->Derivative();       // f'
         g_prime = _right->Derivative();      // g'
         f_clone = _left->clone();            // f
         g_clone = _right->clone();           // g

         // f'*g
         left_term = make_mul(std::move(f_prime), g_clone->clone());
         // f * g'
         right_term = make_mul(std::move(f_clone), std::move(g_prime));
         // numerator = f'*g - f*g'
         numerator = make_sub(std::move(left_term), std::move(right_term));
         // denominator = g^2
         denominator = make_pow(std::move(g_clone), make_const(2.0));

         return make_div(std::move(numerator), std::move(denominator));

      case BinaryOpType::Pow:
      {
         auto *const_right = dynamic_cast<Constant *>(_right.get());
         if (const_right)
         {
            double n = const_right->value;
            ASTNodePtr left   = std::make_unique<BinaryOp>(BinaryOpType::Pow, _left->clone(), std::make_unique<Constant>(n - 1));
            ASTNodePtr right  = std::make_unique<BinaryOp>(BinaryOpType::Mul, std::move(left), _left->Derivative());
            ASTNodePtr node   = std::make_unique<BinaryOp>(BinaryOpType::Mul, std::make_unique<Constant>(n), std::move(right));
            return node;
         }
         else
         {
            std::cout << "Not a constant: _right = " << _right->ToString() << "\n";
            throw std::runtime_error("Exponent differentiation for non-constant not supported.");
         }
      }
   }
   throw std::runtime_error("Unknown binary operator");
}

ASTNodePtr BinaryOp::Simplify() const
{
   auto lhs = _left->Simplify();
   auto rhs = _right->Simplify();

   auto lc = dynamic_cast<Constant *>(lhs.get());
   auto rc = dynamic_cast<Constant *>(rhs.get());

   // Constant folding
   if (lc && rc)
   {
      double a = lc->value, b = rc->value, result;
      switch (_op)
      {
         case BinaryOpType::Add:
            result = a + b;
            break;
         case BinaryOpType::Sub:
            result = a - b;
            break;
         case BinaryOpType::Mul:
            result = a * b;
            break;
         case BinaryOpType::Div:
            result = a / b;
            break;
         case BinaryOpType::Pow:
            result = std::pow(a, b);
            break;
      }
      return std::make_unique<Constant>(result);
   }

   // Simplify known identities
   switch (_op)
   {
      case BinaryOpType::Add:
         if (lc && lc->value == 0) return rhs;
         if (rc && rc->value == 0) return lhs;
         break;
      case BinaryOpType::Sub:
         if (rc && rc->value == 0) return lhs;
         break;
      case BinaryOpType::Mul:
         if ((lc && lc->value == 0) || (rc && rc->value == 0)) return std::make_unique<Constant>(0);
         if (lc && lc->value == 1) return rhs;
         if (rc && rc->value == 1) return lhs;
         break;
      case BinaryOpType::Div:
         if (rc && rc->value == 1) return lhs;
         break;
      case BinaryOpType::Pow:
         if (rc && rc->value == 1) return lhs;
         if (rc && rc->value == 0) return std::make_unique<Constant>(1);
         break;
   }
   return std::make_unique<BinaryOp>(_op, std::move(lhs), std::move(rhs));
}
