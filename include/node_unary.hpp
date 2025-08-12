/*
 * File:   node_unary.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

#include "symdiff.hpp"

enum class DLL_LOCAL FuncType
{
   FN_NEG,
   FN_EXP,
   FN_EXP2,
   FN_EXPM1,
   FN_SQRT,
   FN_LN,
   FN_LOG,
   FN_LOG2,
   FN_LOG10,
   FN_LOG1P,
   FN_SIN,
   FN_COS,
   FN_TAN,
   FN_SEC,
   FN_COSEC,
   FN_COT,
   FN_SINH,
   FN_COSH,
   FN_TANH,
   FN_COTH,
   FN_ASIN,
   FN_ACOS,
   FN_ATAN,
   FN_ACOT,
   FN_ASINH,
   FN_ACOSH,
   FN_ATANH,
   FN_ACOTH,
};


struct DLL_LOCAL UnaryFunc : ASTNode
{
   FuncType    _functype;
   ASTNodePtr  _node;

   UnaryFunc(FuncType f, ASTNodePtr a);
   ASTNodePtr clone() const override;

   std::string DLL_PUBLIC ToString()   const;
   ASTNodePtr  DLL_PUBLIC Simplify()   const;

   ASTNodePtr  DLL_PUBLIC Derivative() const override;
};

