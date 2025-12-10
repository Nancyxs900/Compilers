# Compiler Construction Project

This repository contains a multi-stage compiler developed throughout a semester-long Compilers course. The project was built incrementally, with each phase extending the previous one to eventually support parsing, semantic analysis, intermediate representation (IR) generation, and register allocation.

---

## Project Overview

The goal of this project was to design and implement a working compiler for a simplified programming language. The compiler was developed in multiple stages, each focusing on a different core component of modern compiler design.

---

## Major Components Implemented

### **1. Lexical Analysis (Scanner)**
- Implemented tokenization of identifiers, keywords, operators, literals, and punctuation.
- Constructed regular expressions and finite automata to recognize tokens.
- Built the scanner to detect lexical errors and generate meaningful messages.

### **2. Syntax Analysis (Parser)**
- Implemented an LR-based parser (LR(0), SLR, or LALR depending on design).
- Constructed FIRST and FOLLOW sets.
- Generated parsing tables and resolved shift/reduce or reduce/reduce conflicts.
- Built parse trees for valid input programs.
- Detected and reported syntax errors with graceful recovery where possible.

### **3. Semantic Analysis**
- Implemented type checking, scope resolution, and symbol table management.
- Built AST (Abstract Syntax Tree) representations from parser output.
- Verified variable declarations, function parameters, and type rules.
- Reported meaningful semantic errors (undeclared variables, type mismatches, etc.).

### **4. Intermediate Representation (IR) Generation**
- Translated AST constructs into a low-level IR (quadruples, three-address code, or tree-based IR).
- Implemented rules for:
  - arithmetic and boolean expressions  
  - control-flow constructs (`if`, `while`, etc.)  
  - memory access and address computation  
- Ensured correctness of temporary variable creation and evaluation order.

### **5. Instruction Selection & Tiling**
- Applied tree-tiling techniques to generate assembly-like instructions from the IR.
- Mapped IR patterns to machine instructions (load, store, arithmetic ops).
- Optimized for fewer instructions by selecting cost-effective tiles.

### **6. Liveness Analysis & Register Allocation**
- Computed live-in / live-out sets for each instruction.
- Built interference graphs from liveness results.
- Performed graph coloring to assign registers efficiently.
- Allocated spill slots when registers were insufficient.
- Produced final code with proper register assignments.

---

## Final Output

The completed compiler is capable of:

- Tokenizing and parsing source programs  
- Detecting syntax and semantic errors  
- Generating intermediate code  
- Performing optimizations through IR transformations  
- Allocating registers using graph coloring  
- Producing final low-level code output

This represents a full mini-compiler pipeline similar to those used in real compilers.

---

## Tools & Techniques

- Lexing: Regular Expressions, DFA construction  
- Parsing: LR(0), SLR, LALR, FIRST/FOLLOW, parsing tables  
- Semantic Analysis: Symbol tables, scope management, type checking  
- IR: Tree-structured IR, three-address code, TAC  
- Optimization: Tree tiling, instruction selection  
- Register Allocation: Liveness analysis, interference graphs, graph coloring  
- Implementation: (Your language — Java, Python, C++, etc.)

