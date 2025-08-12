/*
 * File:   node_binary.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

#include "symdiff.hpp"


struct DLL_LOCAL BinaryOp : ASTNode
{
   BinaryOpType   _op;
   ASTNodePtr     _left, _right;

   BinaryOp(BinaryOpType t, ASTNodePtr l, ASTNodePtr r);
   ASTNodePtr clone() const override;

   std::string DLL_PUBLIC ToString()   const;
   ASTNodePtr  DLL_PUBLIC Simplify()   const;

   ASTNodePtr  DLL_PUBLIC Derivative() const override;
};
