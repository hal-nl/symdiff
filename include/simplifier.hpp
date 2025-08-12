/*
 * File:   simplifier.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#pragma once

#include "symdiff.hpp"
#include "helper.hpp"
#include "node_constant.hpp"
#include "node_binary.hpp"

struct Simplifier
{
   ASTNodePtr Simplify(const ASTNodePtr& expr) const;

private:
   bool is_zero(const ASTNodePtr& e) const;
   bool is_one(const ASTNodePtr& e) const;
};
