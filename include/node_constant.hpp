/*
 * File:   node_constant.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

#include "symdiff.hpp"

struct DLL_LOCAL Constant : ASTNode
{
   double value;
   Constant(double v);
   ASTNodePtr clone() const override;
   std::string doubleToString(double value) const;

   std::string DLL_PUBLIC ToString()   const;
   ASTNodePtr  DLL_PUBLIC Simplify()   const;

   ASTNodePtr  DLL_PUBLIC Derivative() const override;
};

