# BLAGO — Language Design and Semantic Analysis

**Document status:** Working technical specification  
**Purpose:** Consolidate the agreed language design decisions and define the direction for future implementation.

## Status Labels

- ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- ![Refactor](https://img.shields.io/badge/status-refactor-red)
- ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

Status labels apply to individual features, not entire sections.

## 1. Core Principles

- BLAGO is a statically typed programming language and interpreter.
- Semantic analysis runs before interpretation.
- If semantic errors are found, the program is not executed.
- Runtime checks remain in the interpreter as an additional layer of safety.
- The semantic analyzer and interpreter have separate responsibilities.
- The architecture should support future language extensions without requiring unnecessary changes to existing components.

## 2. Currently Implemented Language Features

The following features are already implemented:

- Variable declarations and assignments ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Basic types: `int`, `float`, `bool`, `char`, `string`, and `void` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Numeric and logical expressions and operators ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Comparison operators ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Scopes and nested scopes ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- `if`, `else`, and `else if` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- `while` and `for` loops ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- `break` and `continue` statements ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Function declarations and calls ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Recursion and function overloading ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Default parameter values and skipping default arguments using empty argument positions ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Basic regression testing infrastructure and tests for literals, expressions, variables, control flow, and functions ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)

## 3. Semantic Analysis

### 3.1. Analysis Execution

- A separate static semantic analyzer runs before interpretation ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- If the analyzer finds at least one semantic error, the program is not executed ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Runtime checks remain in the interpreter as an additional safety measure ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The analyzer and interpreter have clearly separated responsibilities ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 3.2. Analyzer Architecture

- A separate `BlagoSemanticAnalyzer` class is planned ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The analyzer is not part of the `BlagoInterpreter` class ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Types, symbols, function signatures, and other shared representations are defined in shared data structures ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The design allows future extensions for user-defined types and generic constructs ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 3.3. Error Reporting

- The analyzer reports all semantic errors it can reliably detect ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Analysis continues after an error whenever safe recovery is possible ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Cascading diagnostics caused solely by an earlier error should be avoided ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Interpretation does not begin if any semantic errors are present ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 3.4. Warnings

The following situations are reported as warnings rather than errors:

- Unreachable code ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Unused variables ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Unused parameters ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

Warnings do not prevent program execution.

## 4. Variables, Scopes, and Initialization

### 4.1. Declarations and Visibility

- A variable must be declared before it can be used ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Redeclaring a variable with the same name within the same scope is not allowed ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Shadowing variables in nested scopes is allowed ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- After leaving an inner scope, the outer variable becomes visible again ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)

### 4.2. Initialization

An ordinary local variable declared without an initial value starts in the `uninitialized` state.

```blago
int age;
```

- `uninitialized` is not a value of the variable's type ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- It is distinct from `None` and `nullptr` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Reading a variable before initialization is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- After a valid assignment, the variable becomes initialized ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)

### 4.3. Nullable Types

The planned syntax for nullable types is `T?`.

```blago
int? age = None;
int? score = 20;
```

- Nullable local variables must be initialized at declaration ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `int? age;` is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `None` represents the absence of a value and is distinct from `uninitialized` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- An ordinary value can be implicitly assigned to its corresponding nullable type ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A nullable value cannot be implicitly assigned to an ordinary type ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Explicitly extracting a nullable value may cause a runtime error if the value is `None` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Nullable numeric conversions follow the rules of their underlying types and preserve the `None` state ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

Agreed nullable operation semantics:

- Nullable comparisons return an ordinary `bool` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `None == None` evaluates to `true` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `None == value` evaluates to `false` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `None != value` evaluates to `true` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Relational comparisons involving `None` evaluate to `false` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Different nullable numeric types can be compared using the dedicated comparison rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Nullable arithmetic propagates `None` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Division or modulo by zero remains a runtime error when the operands are present ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `bool?` does not introduce three-valued logic ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Nullable values cannot be used directly as conditions ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

The exact syntax for checking whether a value is present, extracting its value, and using the null-coalescing operator has not yet been defined. Concepts such as `HasValue`, `.Value`, and `??` have been considered.

## 5. Type System and Conversions

### 5.1. Basic Types

- Basic types: `int`, `float`, `bool`, `char`, `string`, and `void` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Additional integer widths and unsigned integer types are postponed for a later design decision ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 5.2. Implicit Conversions

- Variable initialization, assignment, and arithmetic expressions follow the agreed rules ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Function arguments, return values, and default arguments still need to be refactored to follow the agreed rules ![Refactor](https://img.shields.io/badge/status-refactor-red)

Agreed rules:

- An implicit conversion is allowed when the destination type can represent every possible value of the source type without information loss ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Conversions that may lose information require an explicit conversion ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- These rules apply to assignments, function arguments, return values, default arguments, and arithmetic expressions ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The complete conversion table still needs to be defined ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Comparisons may use separate, more permissive conversion rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

Examples of the agreed principle:

- Converting a narrower integer type to a wider integer type may be implicit if the entire value range is preserved ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Implicit conversion from `float` to `int` is not allowed ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Implicit conversion from `int` to `float` is not allowed because it is potentially lossy ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Explicit conversions between `int` and `float`; the cast syntax is still to be defined (see Section 10) ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Converting `char` to `int` is allowed implicitly using the character's Unicode code point value ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)

### 5.3. `bool` and Numeric Types

- `bool` is a separate type from the numeric types ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- `bool` converts implicitly to `int`, `float`, and `char` in variable initialization and assignment: `true` becomes `1` and `false` becomes `0`; the other contexts are covered in Section 5.2 ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- When converting to `char`, the result is the character with code point 1 or 0, not `'1'` or `'0'` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Implicit conversions from `int`, `float`, or `char` to `bool` are not allowed ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Explicit conversions to `bool` may be supported separately, but their exact rules have not yet been defined ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 5.4. Conditions and Truthy/Falsy Behavior

Truthy/falsy behavior is used in conditions, but it does not represent a general implicit type conversion.

- `bool` values can be used directly as conditions ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Numeric zero is falsy, while non-zero values are truthy ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `0.0` and `-0.0` are falsy ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `NaN` is truthy ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `char` is evaluated according to its Unicode code point value; `'\0'` is falsy ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `nullptr` is falsy, while a valid non-null pointer is truthy ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `string` cannot be used as a condition ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Nullable values cannot be used directly as conditions ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `void` is not a value and cannot be used in a context that requires one ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 5.5. `const`

- Variables are mutable by default ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Immutability is specified explicitly using `const` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A `const` variable must be initialized at declaration ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Assigning a new value to a `const` variable is not allowed ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Rules for `const` qualifiers on complex types and pointers need further definition ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

## 6. Expressions, Arithmetic, and Comparisons

### 6.1. Arithmetic

- Basic arithmetic operators and their evaluation ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Division-by-zero and modulo-by-zero protection ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Integer overflow protection for multiplication, division, and modulo ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Floating-point overflow protection for multiplication ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Integer overflow protection for addition and subtraction ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Floating-point overflow protection for addition, subtraction, and division ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Operand types determine the type and semantics of an operation ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- The destination variable's type does not change how an expression is evaluated ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `int / int` performs integer division, truncating toward zero ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- `float / float` produces a `float` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- `float % float` produces a `float`, and the result takes the sign of the left operand, as in Rust ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Floating-point division or modulo by zero is a runtime error, unlike in Rust, where it produces an infinity or `NaN` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Mixed numeric operands follow the general rules for safe implicit conversions ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- `bool` and `char` operands are converted to `int`, or to `float` when the other operand is a `float`: `true + 5` is `6` and `'a' + 'b'` is `195` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Arithmetic between `int` and `float` is not allowed without an explicit conversion ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Nullable arithmetic propagates `None` when an operand has no value ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 6.2. Comparisons

- Different numeric types can be compared using separate comparison rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- When compared with a numeric type, `char` is treated according to its Unicode code point value ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `bool` supports `==` and `!=`, but not relational operators ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Strings are compared lexicographically according to Unicode code point values ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- String comparisons are case-sensitive ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `NaN` follows IEEE 754 behavior: `NaN == NaN` is `false`, `NaN != NaN` is `true`, and all relational comparisons involving `NaN` are `false` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Nullable comparisons return an ordinary `bool` and follow the rules defined in Section 4.3 ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Pointer comparisons support `==` and `!=` as well as relational operators, following the agreed pointer comparison rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 6.3. Assignment

- Assignment is a statement, not an expression ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Assignment does not produce a value ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- The expression `int b = (a = 10);` is not allowed ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)

## 7. Control Flow and Functions

### 7.1. Control Flow

- Using `break` outside a loop is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Using `continue` outside a loop is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Using `return` outside a function is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Unreachable code is reported as a warning ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Initialization analysis tracks all possible execution paths ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A variable must be initialized on every possible execution path before it is read ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `while` and `for` loops may execute zero times; an assignment inside a loop does not guarantee initialization after the loop ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 7.2. Functions

- Functions are registered before program interpretation ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- A function can be called before its declaration appears in the source code ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Calling an undefined function is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Function overloading is supported ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Two functions with identical signatures are not allowed ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Recursion is supported ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- A `void` function can use `return;` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- A `void` function cannot return a value ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A function that returns a value must return one on every possible execution path, including `main` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A `void` function call cannot be used in an expression that requires a value ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Return expressions may use only implicit conversions permitted by the general conversion rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 7.3. Parameters and Default Arguments

- Every required parameter must receive an argument ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Default arguments can be skipped using empty positions in the argument list, for example `calculate(10,,50)` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Named arguments are not part of the currently selected design ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Default values are evaluated on every function call ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Default values can be expressions or function calls ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- Side effects in default argument expressions are allowed ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- In the first version, a default argument expression cannot reference other parameters of the same function ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Conversions of default arguments must follow the safe implicit conversion rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Function arguments may use implicit conversions permitted by the general conversion rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Overload resolution prefers the candidate requiring the best and least costly conversions ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- If multiple candidates are equally suitable, the call is ambiguous and a semantic error is reported ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 7.4. Output Statement

- Output is currently produced with `print(expression);`, which accepts a single expression of type `int`, `float`, `bool`, `char`, or `string` ![Implemented](https://img.shields.io/badge/status-implemented-2ea44f)
- The output statement must not append a newline automatically; a newline is printed only when the program writes one explicitly, for example with the `\n` escape sequence ![Refactor](https://img.shields.io/badge/status-refactor-red)
- `print` will be replaced with a distinctive output syntax unique to BLAGO; the final syntax is still to be defined (see Section 10) ![Refactor](https://img.shields.io/badge/status-refactor-red)
- Passing a `void` expression to the output statement is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Existing regression tests and their `.expected` files must be updated to use the new output syntax and explicit newlines ![Refactor](https://img.shields.io/badge/status-refactor-red)

## 8. Pointers and Memory

This section records the agreed direction. The final syntax and detailed implementation model have not yet been defined.

### 8.1. Basic Pointer Rules

- Pointers are typed, for example `int*` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Implicit conversions between different pointer types are not allowed ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A pointer cannot be implicitly converted to `bool` during assignment ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- In conditions, `nullptr` is falsy and a valid non-null pointer is truthy ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Dereferencing `nullptr` causes a runtime error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A pointer declared without an initial value starts in the `uninitialized` state, not as `nullptr` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Reading an uninitialized pointer is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 8.2. Pointer Arithmetic and Comparisons

- Pointer arithmetic is allowed with restrictions ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `ptr + n` and `ptr - n` move the pointer by `n` elements of its pointed-to type ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Pointer subtraction is valid only for pointers into the same array, following the agreed C++-style rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Adding two pointers is not allowed ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Pointer comparisons follow C++ semantics for `==`, `!=`, `<`, `>`, `<=`, and `>=`, including the associated validity rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Direct comparison between a pointer and `nullptr` is allowed ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Generic `void*` pointers are supported ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Object pointers can be implicitly converted to `void*` ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Converting `void*` back to an object pointer requires an explicit cast ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- `void*` cannot be dereferenced directly ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Casting will use dedicated BLAGO operations, but their syntax has not yet been chosen ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 8.3. Validity and Lifetime

- The runtime checks whether an address belongs to an active memory region ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Accesses are checked to ensure they remain within the region's bounds and that the region is still active ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Dereferencing a pointer to a freed or invalid memory region causes a runtime error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A function cannot return a pointer to a local variable or a function-local memory region ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A function can return a pointer to memory that outlives the function call ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Functions can receive pointers as parameters, subject to lifetime rules ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 8.4. Memory Regions

- BLAGO will support explicit memory regions (`region`) ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Memory allocated within a region is automatically released when the region is exited ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Nested regions are supported ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Exiting a child region releases only the memory belonging to that region ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A parent region cannot retain a pointer to memory belonging to a child region ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A child region can use memory belonging to a parent region ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A shorter-lived context can use longer-lived memory, but not the other way around ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 8.5. Ownership and Memory Management

- BLAGO will have an explicit ownership model for dynamically allocated memory ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Every allocation has a clearly defined owner ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The owner is responsible for releasing the memory ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Ownership transfer uses move semantics ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- After a move, the source variable can no longer be used as the owner ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Each allocation has exactly one owner ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Shared ownership is not part of the initial model ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- BLAGO will combine manual memory management with region-based memory management ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- A garbage collector is not planned for the first version ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 8.6. Borrowing

- BLAGO supports temporary access to memory without transferring ownership ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Immutable borrowing allows read-only access ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Mutable borrowing allows reading and modification ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Multiple simultaneous immutable borrows or one mutable borrow of the same memory are allowed ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Borrowing ends after the last relevant use, not necessarily at the end of the scope ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Memory cannot be released while active borrows exist ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Ownership cannot be transferred while active borrows exist ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Double-free is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Using a pointer after `free` is a semantic error ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

The final syntax for `region`, allocation, deallocation, `move`, and borrowing declarations has not yet been defined. Any examples discussed so far describe intended semantics and should not be treated as final syntax.

## 9. Future Features and Architectural Requirements

The following features are planned for the language but are not part of the current implementation phase. Existing components should be designed so these features can be added later without major architectural changes.

### 9.1. Generic Types and Functions

- BLAGO will support generic functions and types ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Generics are planned for the later stages of implementation ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The type representation and semantic analyzer architecture must be extensible to support generic constructs ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The design should not assume that every type must be one of a fixed set of primitive types ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 9.2. User-Defined Types

- Support for complex user-defined types, including `struct` and `enum`, is planned ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The semantic analyzer must be extensible to support new types ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- The design should not assume that all types are predefined primitive types ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

### 9.3. Modules

- BLAGO will support programs consisting of multiple source files ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Modules will be able to import and export functions and types ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Semantic analysis will need to resolve declarations across module boundaries ![Planned](https://img.shields.io/badge/status-planned-lightgrey)
- Modularity should be considered in the architecture, but it is not a priority for the current implementation phase ![Planned](https://img.shields.io/badge/status-planned-lightgrey)

## 10. Open Design Decisions

The following details still need to be defined before or during implementation:

1. The complete table of implicit and explicit conversions.
2. The syntax for explicit cast operations.
3. The syntax for nullable presence checks, value extraction, and the `??` operator.
4. The complete comparison rules for nullable and ordinary types.
5. The final syntax and rules for `region`, memory allocation, and deallocation.
6. The syntax for ownership, `move`, immutable borrowing, and mutable borrowing.
7. Details of lifetime analysis across functions, scopes, and memory regions.
8. Rules for pointers to arrays and future user-defined types.
9. Analyzer recovery behavior and the exact warning rules.
10. The final syntax of the output statement that replaces `print`, including whether it accepts multiple values.

If two design decisions turn out to conflict during implementation, the specification should be updated before introducing inconsistent behavior into the codebase.

## 11. Proposed Implementation Order

1. Review the existing code and confirm the current implementation state.
2. Compare the existing conversion and expression evaluation logic against this specification.
3. Refactor the existing conversion logic to follow the agreed rules.
4. Refactor the output statement: remove the automatic newline and introduce the new output syntax.
5. Add or update regression tests.
6. Define shared representations for types, symbols, and function signatures.
7. Implement `BlagoSemanticAnalyzer` as a separate component.
8. Add analysis for declarations, scopes, types, and function calls.
9. Add analysis for assignments, initialization, and control flow.
10. Add warnings and support for reporting multiple semantic errors.
11. In later stages, extend the analyzer to support pointers, ownership, borrowing, memory regions, generics, user-defined types, and modules.