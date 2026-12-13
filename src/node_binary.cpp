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


/**
 * @brief Derivative of a binary operation.
 *
 * Power rule handles all combinations of base and exponent:
 * - f^n        -> n * f^(n-1) * f'
 * - a^u        -> a^u * ln(a) * u'   (a > 0 required)
 * - f^g        -> f^g * (g' * ln(f) + g * f' / f)
 *
 * A negated constant base, written (-2)^x, arrives as FN_NEG(Constant(2));
 * the effective base value is the negated constant and must be rejected.
 *
 * @return ASTNodePtr tree
 */
ASTNodePtr BinaryOp::Derivative() const
{
   ASTNodePtr node;

   switch (_op)
   {
      case BinaryOpType::Add:
      case BinaryOpType::Sub:
      {
         node = std::make_unique<BinaryOp>(_op, _left->Derivative(), _right->Derivative());
         return node;
      }

      case BinaryOpType::Mul:
      {
         // Product rule: f'*g + f*g'
         ASTNodePtr left  = std::make_unique<BinaryOp>(BinaryOpType::Mul, _left->Derivative(), _right->clone());
         ASTNodePtr right = std::make_unique<BinaryOp>(BinaryOpType::Mul, _left->clone(), _right->Derivative());
         node = std::make_unique<BinaryOp>(BinaryOpType::Add, std::move(left), std::move(right));
         return node;
      }

      case BinaryOpType::Div:
      {
         // Quotient rule: (f'*g - f*g') / g^2
         ASTNodePtr f_prime = _left->Derivative();
         ASTNodePtr g_prime = _right->Derivative();
         ASTNodePtr f_clone = _left->clone();
         ASTNodePtr g_clone = _right->clone();

         ASTNodePtr left_term   = make_mul(std::move(f_prime), g_clone->clone());
         ASTNodePtr right_term  = make_mul(std::move(f_clone), std::move(g_prime));
         ASTNodePtr numerator   = make_sub(std::move(left_term), std::move(right_term));
         ASTNodePtr denominator = make_pow(std::move(g_clone), make_const(2.0));

         return make_div(std::move(numerator), std::move(denominator));
      }

      case BinaryOpType::Pow:
      {
         const Constant *const_base = dynamic_cast<const Constant *>(_left.get());
         const Constant *const_expo = dynamic_cast<const Constant *>(_right.get());

         // f^n with constant exponent n: power rule.
         if (const_expo)
         {
            double n = const_expo->value;

            ASTNodePtr left  = std::make_unique<BinaryOp>(BinaryOpType::Pow, _left->clone(),
                                std::make_unique<Constant>(n - 1));
            ASTNodePtr right = std::make_unique<BinaryOp>(BinaryOpType::Mul, std::move(left),
                                _left->Derivative());
            return std::make_unique<BinaryOp>(BinaryOpType::Mul, std::make_unique<Constant>(n),
                                std::move(right));
         }

         // Peel a leading negation: (-2)^x arrives as FN_NEG(Constant(2)).
         // The effective base value includes the negated sign.
         bool negated_base = false;
         if (const_base == nullptr)
         {
            const UnaryFunc *neg_base = dynamic_cast<const UnaryFunc *>(_left.get());
            if (neg_base != nullptr && neg_base->_functype == FuncType::FN_NEG)
            {
               const_base     = dynamic_cast<const Constant *>(neg_base->_node.get());
               negated_base   = (const_base != nullptr);
            }
         }

         // a^u with constant base a: exponential rule; a must be positive.
         if (const_base != nullptr)
         {
            double base_value = negated_base ? -const_base->value : const_base->value;

            if (base_value <= 0.0)
            {
               throw std::runtime_error("Power with non-positive constant base is not differentiable.");
            }

            ASTNodePtr base    = clone();
            ASTNodePtr ln_base = make_const(std::log(base_value));
            ASTNodePtr u_prime = _right->Derivative();

            return make_mul(std::move(base), make_mul(std::move(ln_base), std::move(u_prime)));
         }

         // General case f^g: f^g * (g'*ln(f) + g*f'/f).
         ASTNodePtr f_clone = _left->clone();
         ASTNodePtr g_clone = _right->clone();
         ASTNodePtr f_prime = _left->Derivative();
         ASTNodePtr g_prime = _right->Derivative();

         ASTNodePtr preserved  = make_pow(f_clone->clone(), g_clone->clone());
         ASTNodePtr expo_term  = make_mul(std::move(g_prime), make_unary(FuncType::FN_LN, f_clone->clone()));
         ASTNodePtr ratio_term = make_div(make_mul(std::move(g_clone), std::move(f_prime)),
                                 f_clone->clone());
         ASTNodePtr inner_sum  = make_add(std::move(expo_term), std::move(ratio_term));

         return make_mul(std::move(preserved), std::move(inner_sum));
      }
   }

   throw std::runtime_error("Unknown binary operator");  // LCOV_EXCL_LINE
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
         if (lc && lc->value == 0) return std::make_unique<Constant>(0);
         if (rc && rc->value == 1) return lhs;
         break;
      case BinaryOpType::Pow:
         if (rc && rc->value == 1) return lhs;
         if (rc && rc->value == 0) return std::make_unique<Constant>(1);
         break;
   }
   return std::make_unique<BinaryOp>(_op, std::move(lhs), std::move(rhs));
}
