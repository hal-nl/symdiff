# Mathematical expression differentiator

This library is a pure C++ library and has no dependencies like ANTLR.

It is a simple symbolic differentiator for mathematical expressions for a single variable 'x'.

It has been tested on ubuntu 24.04.

The differentiator handles the expression as follows:

- Pre clean expression
- Replace predefined constants
- Pre-calculate fractions (1/3 -> 0.33333333333)
- Differentiate
- Post clean result

## Supported Syntax

Operators:

- Binary       : +, -, *, / and ^ : plus, min, mult, divide, power
- Grouping     : (, ) :bracket open, bracket close

Predefined constants:

| constants    | value                                      | description                    |
|--------------|--------------------------------------------|------------------------------- |
|  PI          | 3.141592653589793238462643383279502884     | $\pi$                          |
|  INVPI       | 1/3.141592653589793238462643383279502884   | $1/\pi$                        |
|  INVSQRTPI   | 0.564189583547756286948079451560772586     | $1 / \sqrt{\pi}$               |
|  PHI         | 1.618033988749894848204586834365638118     | $(1+\sqrt{5})/2$   golden ratio|
|  EULER       | 2.718281828459045235360287471352662498     | euler's const                  |
|  SQRT2       | 1.414213562373095048801688724209698079     | $\sqrt{x}$                     |
|  SQRT3       | 1.732050807568877293527446341505872367     | $\sqrt[3]{x}$                  |
|  INVSQRT3    | 0.577350269189625764509148780501957456     | $1 / \sqrt[3]{x}$              |

Functions:

| function| defined for x:       | defined as               | derivative                     |
|---------|----------------------|--------------------------|--------------------------------|
|  EXP    | $x \in \mathbb{R}$   | $e^{x}$                  | $e^{x}$                        |
|  EXP2   | $x \in \mathbb{R}$   | $2^{x}$                  | $2^{x}*log(2)$                 |
|  EXPM1  | $x \in \mathbb{R}$   | $e^{x}-1$                | $e^{x}$                        |
|  SQRT   | $\lvert x \rvert$    | $\sqrt{x}$               | $1/(2\sqrt{x})$                |
|  LN     | $x > 0$              | natural logarithm        | 1/x                            |
|  LOG    | $x > 0$              | natural logarithm        | 1/x                            |
|  LOG2   | $x > 0$              | logarithm base 2         | 1/(x * log(2))                 |
|  LOG10  | $x > 0$              | logarithm base 10        | 1/(x * log(10))                |
|  LOG1P  | $x > -1$             | $\log(x+1)$              | 1/(x + 1))                     |
|  SIN    | $x \in \mathbb{R}$   |                          | cos(x)                         |
|  COS    | $x \in \mathbb{R}$   |                          | -sin(x)                        |
|  TAN    | $\cos(x) <> 0$       | $\sin(x)/\cos(x)$        | $1 / \cos^2{x}$                |
|  SEC    | $\cos(x) <> 0$       | $1/\cos(x)$              | $\sin{x}/(\cos^2{x})$          |
|  COSEC  | $\sin(x) <> 0$       | $1/\sin(x)$              | $-\cos{x}/(\sin^2{x})$         |
|  COT    | $\sin(x) <> 0$       | $\cos(x)/\sin(x)$        | $-1 / \sin^2{x}$               |
|  SINH   | $x \in \mathbb{R}$   | $(e^{x}-e^{-x})/2$       | $ \cosh{x}$                    |
|  COSH   | $x \in \mathbb{R}$   | $(e^{x}+e^{-x})/2$       | $ \sinh{x}$                    |
|  TANH   | $x \in \mathbb{R}$   | $\sinh(x)/\cosh(x)$      | $1 / \cosh^2{x}$               |
|  COTH   | $x \ne 0$            | $\cosh(x)/\sinh(x)$      | $-1 / \sinh^2{x}$              |
|  ASIN   | $x \in [-1, 1]$      |                          | $1 / \sqrt{1-x^2}$             |
|  ACOS   | $x \in [-1, 1]$      |                          | $-1 / \sqrt{1-x^2}$            |
|  ATAN   | $(-\infty, \infty)$  |                          | $1/(1+x^2)$                    |
|  ACOT   | $(-\infty, \infty)$  | $\pi / 2 - atan(x)$      | $-1/(1+x^2)$                   |
|  ASINH  | $(-\infty, \infty)$  | $ln(x + \sqrt{x^2 + 1})$ | $1 / \sqrt{x^2+1}$             |
|  ACOSH  | $[1, \infty)$        | $ln(x + \sqrt{x^2 - 1})$ | $1 / \sqrt{x^2-1}$             |
|  ATANH  | $x \in (-1, +1)$     | $0.5*\ln((1+x)/(1-x))$   | $1 / (1-x^2)$                  |
|  ACOTH  | $x \notin [-1, +1]$  | $0.5*\ln((x+1)/(x-1))$   | $1 / (1-x^2)$                  |

## Coverage

Daily use:

```bash
cmake --preset linux-coverage
cmake --build --preset linux-coverage
cmake --build --preset linux-coverage --target coverage
```

Open `build-coverage/coverage-html/index.html` in a browser, or read coverage.txt in the terminal. The XML report (coverage.xml, Cobertura format) can be loaded into VS Code coverage extensions (such as Coverage Gutters) or uploaded in CI pipelines.

Without presets (plain command line):

```BASH
cmake -S . -B build-coverage -G Ninja -DCMAKE_BUILD_TYPE=Debug -DSYMDIFF_ENABLE_COVERAGE=ON
cmake --build build-coverage
cmake --build build-coverage --target coverage
```