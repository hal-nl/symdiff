/*
 * File:   node_variable.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

#include "symdiff.hpp"

struct DLL_LOCAL Variable : ASTNode
{
   std::string name;
   Variable(std::string n);
   ASTNodePtr clone() const override;

   std::string DLL_PUBLIC ToString()   const override;
   ASTNodePtr  DLL_PUBLIC Derivative() const override;
   ASTNodePtr  DLL_PUBLIC Simplify()   const;
};
