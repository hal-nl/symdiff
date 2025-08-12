/*
 * File:   rules_derivative.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

#include "symdiff.hpp"
#include "node_unary.hpp"
#include "node_binary.hpp"
#include "node_variable.hpp"
#include "node_constant.hpp"

/**
 * @brief Class containing the chain rules for standard defined functions
 *
 */
class DLL_LOCAL DerivativeRule
{
public:
   static std::map <std::string,    FuncType >   DerivativeMap;
   static std::map <FuncType,  std::string >     DerivativeName;
   static std::map <FuncType,  std::function<ASTNodePtr(ASTNodePtr)> > DerivativeFunction;

   static ASTNodePtr Exp   (ASTNodePtr node);
   static ASTNodePtr Exp2  (ASTNodePtr node);
   static ASTNodePtr Expm1 (ASTNodePtr node);
   static ASTNodePtr Sqrt  (ASTNodePtr node);
   static ASTNodePtr Log   (ASTNodePtr node);
   static ASTNodePtr Log2  (ASTNodePtr node);
   static ASTNodePtr Log10 (ASTNodePtr node);
   static ASTNodePtr Log1p (ASTNodePtr node);

   static ASTNodePtr Sin   (ASTNodePtr node);
   static ASTNodePtr Cos   (ASTNodePtr node);
   static ASTNodePtr Tan   (ASTNodePtr node);
   static ASTNodePtr Sec   (ASTNodePtr node);
   static ASTNodePtr Cosec (ASTNodePtr node);
   static ASTNodePtr Cot   (ASTNodePtr node);

   static ASTNodePtr Sinh  (ASTNodePtr node);
   static ASTNodePtr Cosh  (ASTNodePtr node);
   static ASTNodePtr Tanh  (ASTNodePtr node);
   static ASTNodePtr Coth  (ASTNodePtr node);

   static ASTNodePtr Asin  (ASTNodePtr node);
   static ASTNodePtr Acos  (ASTNodePtr node);
   static ASTNodePtr Atan  (ASTNodePtr node);
   static ASTNodePtr Acot  (ASTNodePtr node);

   static ASTNodePtr Asinh  (ASTNodePtr node);
   static ASTNodePtr Acosh  (ASTNodePtr node);
   static ASTNodePtr Atanh  (ASTNodePtr node);
   static ASTNodePtr Acoth  (ASTNodePtr node);
};