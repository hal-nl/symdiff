/*
 * File:   helper.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "node_unary.hpp"
#include "node_binary.hpp"
#include "node_variable.hpp"
#include "node_constant.hpp"


namespace helper
{
   std::string to_string(double val);

   int get_precedence(const ASTNode &expr);
   int get_precedence(BinaryOpType op);
}

ASTNodePtr make_binary(BinaryOpType type, ASTNodePtr lhs, ASTNodePtr rhs);
ASTNodePtr make_add(ASTNodePtr lhs, ASTNodePtr rhs);
ASTNodePtr make_sub(ASTNodePtr lhs, ASTNodePtr rhs);
ASTNodePtr make_mul(ASTNodePtr lhs, ASTNodePtr rhs);
ASTNodePtr make_div(ASTNodePtr lhs, ASTNodePtr rhs);
ASTNodePtr make_pow(ASTNodePtr lhs, ASTNodePtr rhs);
ASTNodePtr make_sqrt(ASTNodePtr arg);
ASTNodePtr make_const(double val);
ASTNodePtr make_var(const std::string& name);
ASTNodePtr make_unary(FuncType func, ASTNodePtr arg);

