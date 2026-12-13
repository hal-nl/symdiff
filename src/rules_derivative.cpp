/*
 * File:   rules_derivative.cpp
 *
 * Copyright (c) 2025 Haluk Ates
 * Licensed under the MIT License.
 *
 */

#include "symdiff.hpp"
#include "rules_derivative.hpp"
#include "helper.hpp"
#include "node_unary.hpp"
#include "node_binary.hpp"
#include "node_variable.hpp"
#include "node_constant.hpp"

/**
 * @brief Function types map depending on name
 *
 */
std::map <std::string, FuncType > DerivativeRule::DerivativeMap =
{
   { "EXP",       FuncType::FN_EXP   },
   { "EXP2",      FuncType::FN_EXP2  },
   { "EXPM1",     FuncType::FN_EXPM1 },

   { "SQRT",      FuncType::FN_SQRT  },
   { "LN",        FuncType::FN_LN    },
   { "LOG",       FuncType::FN_LOG   },
   { "LOG2",      FuncType::FN_LOG2  },
   { "LOG10",     FuncType::FN_LOG10 },
   { "LOG1P",     FuncType::FN_LOG1P },

   // Trigonometric functions:
   { "SIN",       FuncType::FN_SIN   },
   { "COS",       FuncType::FN_COS   },
   { "TAN",       FuncType::FN_TAN   },
   { "SEC",       FuncType::FN_SEC   },
   { "COSEC",     FuncType::FN_COSEC },
   { "COT",       FuncType::FN_COT   },

   // Hyperbolic functions:
   { "SINH",      FuncType::FN_SINH  },
   { "COSH",      FuncType::FN_COSH  },
   { "TANH",      FuncType::FN_TANH  },
   { "COTH",      FuncType::FN_COTH  },

   // Inverse trigonometric functions:
   { "ASIN",      FuncType::FN_ASIN   },
   { "ACOS",      FuncType::FN_ACOS   },
   { "ATAN",      FuncType::FN_ATAN   },
   { "ACOT",      FuncType::FN_ACOT   },

   // Inverse hyperbolic functions:
   { "ASINH",     FuncType::FN_ASINH  },
   { "ACOSH",     FuncType::FN_ACOSH  },
   { "ATANH",     FuncType::FN_ATANH  },
   { "ACOTH",     FuncType::FN_ACOTH  },
};

/**
 * @brief Function names map depending on type
 *
 */
std::map <FuncType, std::string> DerivativeRule::DerivativeName =
{
   { FuncType::FN_EXP,    "EXP"    },
   { FuncType::FN_EXP2,   "EXP2"   },
   { FuncType::FN_EXPM1,  "EXPM1"  },

   { FuncType::FN_SQRT,   "SQRT"   },
   { FuncType::FN_LN,     "LN"     },
   { FuncType::FN_LOG,    "LOG"    },
   { FuncType::FN_LOG2,   "LOG2"   },
   { FuncType::FN_LOG10,  "LOG10"  },
   { FuncType::FN_LOG1P,  "LOG1P"  },

   // Trigonometric functions:
   { FuncType::FN_SIN,    "SIN"    },
   { FuncType::FN_COS,    "COS"    },
   { FuncType::FN_TAN,    "TAN"    },
   { FuncType::FN_SEC,    "SEC"    },
   { FuncType::FN_COSEC,  "COSEC"  },
   { FuncType::FN_COT,    "COT"    },

   // Hyperbolic functions:
   { FuncType::FN_SINH,   "SINH"   },
   { FuncType::FN_COSH,   "COSH"   },
   { FuncType::FN_TANH,   "TANH"   },
   { FuncType::FN_COTH,   "COTH"   },

   // Inverse trigonometric functions:
   { FuncType::FN_ASIN,   "ASIN"   },
   { FuncType::FN_ACOS,   "ACOS"   },
   { FuncType::FN_ATAN,   "ATAN"   },
   { FuncType::FN_ACOT,   "ACOT"   },

   // Inverse hyperbolic functions:
   { FuncType::FN_ASINH,  "ASINH"  },
   { FuncType::FN_ACOSH,  "ACOSH"  },
   { FuncType::FN_ATANH,  "ATANH"  },
   { FuncType::FN_ACOTH,  "ACOTH"  },
};

/**
 * @brief Map to select the chain rule lambda depending on the function type
 *
 */
std::map <FuncType, std::function<ASTNodePtr(ASTNodePtr)> > DerivativeRule::DerivativeFunction =
{
   { FuncType::FN_EXP,    [](ASTNodePtr node) { return DerivativeRule::Exp(std::move(node));  } },
   { FuncType::FN_EXP2,   [](ASTNodePtr node) { return DerivativeRule::Exp2(std::move(node));  } },
   { FuncType::FN_EXPM1,  [](ASTNodePtr node) { return DerivativeRule::Expm1(std::move(node));  } },

   { FuncType::FN_SQRT,   [](ASTNodePtr node) { return DerivativeRule::Sqrt(std::move(node)); } },
   { FuncType::FN_LN,     [](ASTNodePtr node) { return DerivativeRule::Log(std::move(node)); } },
   { FuncType::FN_LOG,    [](ASTNodePtr node) { return DerivativeRule::Log(std::move(node)); } },
   { FuncType::FN_LOG2,   [](ASTNodePtr node) { return DerivativeRule::Log2(std::move(node)); } },
   { FuncType::FN_LOG10,  [](ASTNodePtr node) { return DerivativeRule::Log10(std::move(node)); } },
   { FuncType::FN_LOG1P,  [](ASTNodePtr node) { return DerivativeRule::Log1p(std::move(node)); } },

   // Trigonometric functions:
   { FuncType::FN_SIN,    [](ASTNodePtr node) { return DerivativeRule::Sin(std::move(node)); } },
   { FuncType::FN_COS,    [](ASTNodePtr node) { return DerivativeRule::Cos(std::move(node)); } },
   { FuncType::FN_TAN,    [](ASTNodePtr node) { return DerivativeRule::Tan(std::move(node)); } },

   { FuncType::FN_SEC,    [](ASTNodePtr node) { return DerivativeRule::Sec(std::move(node)); } },
   { FuncType::FN_COSEC,  [](ASTNodePtr node) { return DerivativeRule::Cosec(std::move(node)); } },
   { FuncType::FN_COT,    [](ASTNodePtr node) { return DerivativeRule::Cot(std::move(node)); } },

   // Hyperbolic functions:
   { FuncType::FN_SINH,   [](ASTNodePtr node) { return DerivativeRule::Sinh(std::move(node)); } },
   { FuncType::FN_COSH,   [](ASTNodePtr node) { return DerivativeRule::Cosh(std::move(node)); } },
   { FuncType::FN_TANH,   [](ASTNodePtr node) { return DerivativeRule::Tanh(std::move(node)); } },
   { FuncType::FN_COTH,   [](ASTNodePtr node) { return DerivativeRule::Coth(std::move(node)); } },

   // Inverse trigonometric functions:
   { FuncType::FN_ASIN,    [](ASTNodePtr node) { return DerivativeRule::Asin(std::move(node)); } },
   { FuncType::FN_ACOS,    [](ASTNodePtr node) { return DerivativeRule::Acos(std::move(node)); } },
   { FuncType::FN_ATAN,    [](ASTNodePtr node) { return DerivativeRule::Atan(std::move(node)); } },
   { FuncType::FN_ACOT,    [](ASTNodePtr node) { return DerivativeRule::Acot(std::move(node)); } },

   // Inverse hyperbolic functions:
   { FuncType::FN_ASINH,   [](ASTNodePtr node) { return DerivativeRule::Asinh(std::move(node)); } },
   { FuncType::FN_ACOSH,   [](ASTNodePtr node) { return DerivativeRule::Acosh(std::move(node)); } },
   { FuncType::FN_ATANH,   [](ASTNodePtr node) { return DerivativeRule::Atanh(std::move(node)); } },
   { FuncType::FN_ACOTH,   [](ASTNodePtr node) { return DerivativeRule::Acoth(std::move(node)); } },
};

// -----------------------------------------------------------------------------------------
// IMPLEMENTATION OF CHAIN RULES FOR STANDARD FUNCTIONS
// -----------------------------------------------------------------------------------------

/**
 * @brief exp(u)' = exp(u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Exp(ASTNodePtr node)
{
   auto exp_u = make_unary(FuncType::FN_EXP, node->clone());
   return make_mul(std::move(exp_u), node->Derivative());
}

/**
 * @brief exp2(u)' = 2^u * ln(2) * u'
 *
 * Builds the power on the argument (not on a hardcoded X).
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Exp2(ASTNodePtr node)
{
   auto base     = make_const(2.0);
   auto pow_expr = make_pow(std::move(base), node->clone());
   auto ln2      = make_const(std::log(2.0));

   // 2^u * ln(2)
   auto outer = make_mul(std::move(pow_expr), std::move(ln2));
   // ... * u'
   return make_mul(std::move(outer), node->Derivative());
}

/**
 * @brief expm1(u)' = exp(u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Expm1(ASTNodePtr node)
{
   return DerivativeRule::Exp(std::move(node));
}

/**
 * @brief sqrt(u)' = (1 / (2 * sqrt(u))) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Sqrt(ASTNodePtr node)
{
   auto sqrt_u = make_unary(FuncType::FN_SQRT, node->clone());
   auto denominator = make_mul(make_const(2.0), std::move(sqrt_u));
   auto fraction = make_div(make_const(1.0), std::move(denominator));
   return make_mul(std::move(fraction), node->Derivative());
}

/**
 * @brief log(u)' = (1 / u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Log(ASTNodePtr node)
{
   auto fraction = make_div(make_const(1.0), node->clone());
   return make_mul(std::move(fraction), node->Derivative());
}

/**
 * @brief log2(u)' = (1 / u) * u * (1/log(2))
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Log2(ASTNodePtr node)
{
   auto fraction = make_div(make_const(1.0/log(2)), node->clone());
   return make_mul(std::move(fraction), node->Derivative());
}


/**
 * @brief log10(u)' = (1 / u) * u * (1/log(10))
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Log10(ASTNodePtr node)
{
   auto fraction = make_div(make_const(1.0/log(10)), node->clone());
   return make_mul(std::move(fraction), node->Derivative());
}

/**
 * @brief log1p(u)' = 1 / (1 + u) * u'
 *
 * Builds the denominator on the argument (not on a hardcoded X).
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Log1p(ASTNodePtr node)
{
   auto denominator = make_add(node->clone(), make_const(1.0));
   auto quotient    = make_div(make_const(1.0), std::move(denominator));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief sin(u)' = cos(u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Sin(ASTNodePtr node)
{
   auto cos_expr = make_unary(FuncType::FN_COS, node->clone());
   return std::make_unique<BinaryOp>( BinaryOpType::Mul, std::move(cos_expr), node->Derivative());
}

/**
 * @brief cos(u)' = -sin(u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Cos(ASTNodePtr node)
{
   auto sin_u = make_unary(FuncType::FN_SIN, node->clone());
   auto neg_sin_u = make_mul(make_const(-1.0), std::move(sin_u));
   return make_mul(std::move(neg_sin_u), node->Derivative());
}

/**
 * @brief tan(u)' = 1 / cos(u)^2 * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Tan(ASTNodePtr node)
{
   auto cos_expr    = make_unary(FuncType::FN_COS, node->clone());
   auto cos_squared = make_pow(std::move(cos_expr), make_const(2.0));
   auto quotient    = make_div(make_const(1.0), std::move(cos_squared));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief sec(u)' = sec(u) * tan(u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Sec(ASTNodePtr node)
{
   auto sec    = make_unary(FuncType::FN_SEC, node->clone());
   auto tan    = make_unary(FuncType::FN_TAN, node->clone());
   auto secTan = make_mul(std::move(sec), std::move(tan));

   return make_mul(std::move(secTan), node->Derivative());
}

/**
 * @brief cosec(u)' = -1 * cosec(u) * cot(u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Cosec(ASTNodePtr node)
{
   auto c        = make_const(-1.0);
   auto cosec    = make_unary(FuncType::FN_COSEC, node->clone());
   auto cot      = make_unary(FuncType::FN_COT, node->clone());
   auto cosecCot = make_mul(std::move(cosec), std::move(cot));
   auto outer    = make_mul(std::move(c), std::move(cosecCot));

   return make_mul(std::move(outer), node->Derivative());
}

/**
 * @brief cot(u)' = -1 / sin(u)^2 * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Cot(ASTNodePtr node)
{
   auto sin_expr    = make_unary(FuncType::FN_SIN, node->clone());
   auto sin_squared = make_pow(std::move(sin_expr), make_const(2.0));
   auto quotient    = make_div(make_const(-1.0), std::move(sin_squared));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief sinh(u)' = cosh(u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Sinh(ASTNodePtr node)
{
   auto cosh_u = make_unary(FuncType::FN_COSH, node->clone());
   return make_mul(std::move(cosh_u), node->Derivative());
}

/**
 * @brief cosh(u)' = sinh(u) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Cosh(ASTNodePtr node)
{
   auto sinh_u = make_unary(FuncType::FN_SINH, node->clone());
   return make_mul(std::move(sinh_u), node->Derivative());
}

/**
 * @brief tanh(u)' = 1 / cosh(u)^2 * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Tanh(ASTNodePtr node)
{
   auto cosh_expr    = make_unary(FuncType::FN_COSH, node->clone());
   auto cosh_squared = make_pow(std::move(cosh_expr), make_const(2.0));
   auto quotient     = make_div(make_const(1.0), std::move(cosh_squared));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief coth(u)' = -1 / sinh(u)^2 * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Coth(ASTNodePtr node)
{
   auto sinh_expr    = make_unary(FuncType::FN_SINH, node->clone());
   auto sinh_squared = make_pow(std::move(sinh_expr), make_const(2.0));
   auto quotient     = make_div(make_const(-1.0), std::move(sinh_squared));

   return make_mul(std::move(quotient), node->Derivative());
}


/**
 * @brief asin(u)' = u' / sqrt(1- u^2)
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Asin(ASTNodePtr node)
{
   auto derivative = node->Derivative();
   auto fx_squared = make_pow(node->clone(), make_const(2));
   auto denom = make_unary(FuncType::FN_SQRT, make_sub(make_const(1), std::move(fx_squared)));
   return make_div(std::move(derivative), std::move(denom));
}

/**
 * @brief acos(u)' = -1 / sqrt(1 - u^2) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Acos(ASTNodePtr node)
{
   auto x_squared   = make_pow(node->clone(), make_const(2.0));
   auto one_minus   = make_sub(make_const(1.0), std::move(x_squared));
   auto sqrt_expr   = make_unary(FuncType::FN_SQRT, std::move(one_minus));
   auto quotient    = make_div(make_const(-1.0), std::move(sqrt_expr));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief atan(u)' = 1 / (1 + u^2) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Atan(ASTNodePtr node)
{
   auto x_squared = make_pow(node->clone(), make_const(2.0));
   auto denom     = make_add(make_const(1.0), std::move(x_squared));
   auto quotient  = make_div(make_const(1.0), std::move(denom));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief acot(u)' = -1 / (1 + u^2) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Acot(ASTNodePtr node)
{
   auto x_squared = make_pow(node->clone(), make_const(2.0));
   auto denom     = make_add(make_const(1.0), std::move(x_squared));
   auto quotient  = make_div(make_const(-1.0), std::move(denom));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief asinh(u)' = 1 / sqrt(u^2 + 1) * u'
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Asinh(ASTNodePtr node)
{
   auto x2     = make_pow(node->clone(), make_const(2.0));
   auto inner  = make_add(std::move(x2), make_const(1.0));
   auto root   = make_sqrt(std::move(inner));
   auto quotient = make_div(make_const(1.0), std::move(root));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief acosh(u)' = 1 / sqrt(u^2 - 1) * u', u >= 1
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Acosh(ASTNodePtr node)
{
   auto x2     = make_pow(node->clone(), make_const(2.0));
   auto inner  = make_sub(std::move(x2), make_const(1.0));
   auto root   = make_sqrt(std::move(inner));
   auto quotient = make_div(make_const(1.0), std::move(root));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief atanh(u)' = 1 / (1 - u^2) * u', |u| < 1
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Atanh(ASTNodePtr node)
{
   auto x2     = make_pow(node->clone(), make_const(2.0));
   auto denom  = make_sub(make_const(1.0), std::move(x2));
   auto quotient = make_div(make_const(1.0), std::move(denom));

   return make_mul(std::move(quotient), node->Derivative());
}

/**
 * @brief acoth(u)' = 1 / (1 - u^2) * u', |u| > 1
 *
 * @param node
 * @return ASTNodePtr
 */
ASTNodePtr DerivativeRule::Acoth(ASTNodePtr node)
{
   auto x2     = make_pow(node->clone(), make_const(2.0));
   auto denom  = make_sub(make_const(1.0), std::move(x2));
   auto quotient = make_div(make_const(1.0), std::move(denom));

   return make_mul(std::move(quotient), node->Derivative());
}
