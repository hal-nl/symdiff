/*
 * File:   expression.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */


/**
 * @brief Abstract syntax tree
 *
 */
struct DLL_LOCAL ASTNode
{
   virtual ~ASTNode() = default;
   virtual std::unique_ptr<ASTNode> clone() const = 0;

   virtual std::string              DLL_PUBLIC ToString()   const = 0;
   virtual std::unique_ptr<ASTNode> DLL_PUBLIC Simplify()   const = 0;

   virtual std::unique_ptr<ASTNode> DLL_PUBLIC Derivative() const = 0;

   virtual std::string cleanupOperators(const std::string& input, const std::string& regExpression, const std::string& replaceBy) const;
   virtual std::string cleanupExpression(const std::string& expression) const;
};

using ASTNodePtr = std::unique_ptr<ASTNode>;

enum class DLL_LOCAL BinaryOpType
{
   Add,
   Sub,
   Mul,
   Div,
   Pow
};
