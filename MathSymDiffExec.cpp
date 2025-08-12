/*
 * File:   MathDifferentiatorExec.hpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

 #include "symdiff.hpp"


// Main function
int main()
{
   SymDiff differentiator("x^2 + 3*sin(x)");
   try
   {
      ASTNodePtr node = differentiator.Parse();
      ASTNodePtr deriv = node->Derivative();

      std::cout << "Original  : " << node->ToString() << "\n";
      std::cout << "Derived   : " << deriv->ToString() << "\n";

      auto simplified = deriv->Simplify();
      std::cout << "Simplified: " << simplified->ToString() << "\n";
   }
   catch (const std::exception &ex)
   {
      std::cerr << "Error: " << ex.what() << "\n";
   }
}