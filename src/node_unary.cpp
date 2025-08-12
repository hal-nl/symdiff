/*
 * File:   node_unary.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "rules_derivative.hpp"
#include "helper.hpp"
#include "node_constant.hpp"
#include "node_unary.hpp"
#include "node_binary.hpp"

UnaryFunc::UnaryFunc(FuncType f, ASTNodePtr a)
   : _functype(f), _node(std::move(a)) {}


std::string UnaryFunc::ToString() const
{
   if (_functype == FuncType::FN_NEG)
   {
      return "-" + _node->ToString();
   }

   std::string name;
   if (DerivativeRule::DerivativeName.find(_functype) != DerivativeRule::DerivativeName.end())
   {
      name = DerivativeRule::DerivativeName[_functype];
   }
   else
   {
      throw std::runtime_error("Function name not defined " + name);
   }

   std::string raw = name + "(" + _node->ToString() + ")";
   raw = cleanupExpression(raw);
   return raw;
}

ASTNodePtr UnaryFunc::clone() const
{
   return std::make_unique<UnaryFunc>(_functype, _node->clone());
}

ASTNodePtr UnaryFunc::Derivative() const
{
   // ASTNodePtr node, left, right, mult;
   if (_functype == FuncType::FN_NEG)
   {
      return std::make_unique<UnaryFunc>(FuncType::FN_NEG, _node->Derivative());
   }
   else if (DerivativeRule::DerivativeFunction.find(_functype) != DerivativeRule::DerivativeFunction.end())
   {
      ASTNodePtr node = _node->clone();
      return DerivativeRule::DerivativeFunction[_functype](std::move(node));
   }
   else
   {
      throw std::runtime_error("Chain rule not implemented for function " + DerivativeRule::DerivativeName[_functype]);
   }
}

ASTNodePtr UnaryFunc::Simplify() const
{
   auto arg_s = _node->Simplify();

   if (auto *c = dynamic_cast<Constant *>(arg_s.get()))
   {
      double val = c->value;
      double result;

      try
      {
         switch (_functype)
         {
            case FuncType::FN_NEG:      // x all real numbers
               result = -val;
               break;
            case FuncType::FN_EXP:      // x all real numbers
               result = std::exp(val);
               break;
            case FuncType::FN_EXP2:     // x all real numbers
               result = std::exp2(val);
               break;
            case FuncType::FN_EXPM1:    // x all real numbers
               result = std::expm1(val);
               break;

            case FuncType::FN_SQRT:     // x > 0
               result = std::sqrt(val);
               break;
            case FuncType::FN_LN:       // x > 0
            case FuncType::FN_LOG:      // x > 0
               result = std::log(val);
               break;
            case FuncType::FN_LOG2:     // x > 0
               result = std::log2(val);
               break;
            case FuncType::FN_LOG10:    // x > 0
               result = std::log10(val);
               break;
            case FuncType::FN_LOG1P:    // x > -1
               result = std::log1p(val);
               break;

            case FuncType::FN_SIN:      // x all real numbers
               result = std::sin(val);
               break;
            case FuncType::FN_COS:      // x all real numbers
               result = std::cos(val);
               break;
            case FuncType::FN_TAN:      // x all real numbers
               result = std::tan(val);
               break;
            case FuncType::FN_SEC:      // cos(x) != 0
               result = 1/std::cos(val);
               break;
            case FuncType::FN_COSEC:    // sin(x) != 0
               result = 1/std::sin(val);
               break;
            case FuncType::FN_COT:      // tan(x) != 0
               result = 1/std::tan(val);
               break;

            case FuncType::FN_SINH:     // x all real numbers
               result = std::sinh(val);
               break;
            case FuncType::FN_COSH:     // x all real numbers
               result = std::cosh(val);
               break;
            case FuncType::FN_TANH:     // x all real numbers
               result = std::tanh(val);
               break;
            case FuncType::FN_COTH:     // sinh(x) != 0
               result = std::cosh(val)/std::sinh(val);
               break;

            case FuncType::FN_ASIN:     // x in [-1.0, +1.0]
               result = std::asin(val);
               break;
            case FuncType::FN_ACOS:     // x in [-1.0, +1.0]
               result = std::acos(val);
               break;
            case FuncType::FN_ATAN:     // x all real numbers
               result = std::atan(val);
               break;
            case FuncType::FN_ACOT:     // x all real numbers
               result = std::numbers::pi / 2 - std::atan(val);
               break;

            case FuncType::FN_ASINH:    // x all real numbers
               result = std::asinh(val);
               break;
            case FuncType::FN_ACOSH:     // x >= 1
               result = std::acosh(val);
               break;
            case FuncType::FN_ATANH:     // |x| < 1
               result = std::atanh(val);
               break;
            case FuncType::FN_ACOTH:     // |x| > 1
               result = 0.5L * std::log((val + 1.0L) / (val - 1.0L));
               break;
         }
      }
      catch(const std::exception& e)
      {
         throw std::runtime_error("Simplification not supported for " + DerivativeRule::DerivativeName[_functype]);
      }
      return std::make_unique<Constant>(result);
   }

   return std::make_unique<UnaryFunc>(_functype, std::move(arg_s));
}
