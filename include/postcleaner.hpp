/*
 * File:   postcleaner.hpp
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

/**
 * @brief Class to clean the derivative expression
 *
 */
class DLL_LOCAL PostCleaner
{
public:
   std::string DLL_PUBLIC Clean(const std::string& expr) const;
private:
   std::string eval_simple_expr        (const std::string& expression);
   std::string clean_expression        (const std::string& expression);
   std::string fold_chained_powers     (const std::string& expression) const;
   std::string eval_simple_constants   (const std::string& expression) const;
   std::string strip_outer_brackets    (const std::string& expression) const;
};
