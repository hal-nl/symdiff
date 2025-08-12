/*
 * File:   node_variable.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "helper.hpp"
#include "node_binary.hpp"
#include "node_constant.hpp"
#include "node_variable.hpp"

Variable::Variable(std::string n) : name(std::move(n)) {;}
std::string Variable::ToString() const
{
   return name;
}
ASTNodePtr Variable::clone() const
{
   return std::make_unique<Variable>(name);
}
ASTNodePtr Variable::Derivative() const
{
   return std::make_unique<Constant>(1.0);
}

ASTNodePtr Variable::Simplify() const
{
   return clone();
}
