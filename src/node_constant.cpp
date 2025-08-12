/*
 * File:   node_constant.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "helper.hpp"
#include "node_constant.hpp"
#include "node_binary.hpp"
#include "node_variable.hpp"
#include "node_unary.hpp"

#include <iostream>
#include <iomanip>
#include <sstream>

Constant::Constant(double v) : value(v) {;}

std::string Constant::doubleToString(double value) const
{
   std::ostringstream oss;
   oss << std::setprecision(std::numeric_limits<long double>::max_digits10) << value;
   return oss.str();
}

std::string Constant::ToString() const
{
   return doubleToString(value);
}
ASTNodePtr Constant::clone() const
{
   return std::make_unique<Constant>(value);
}
ASTNodePtr Constant::Derivative() const
{
   return std::make_unique<Constant>(0.0);
}

ASTNodePtr Constant::Simplify() const
{
   return clone();
}
