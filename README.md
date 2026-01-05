# ============================================================
# Project 3: Semantic Analysis & Code Generation (MiniC Compiler)
# ============================================================

# Course        : Compiler Design
# Student Name  : Halit ERSOY
# Student ID    : 22120205022

# ------------------------------------------------------------
# 1. Project Overview
# ------------------------------------------------------------
# This project is the final phase of the MiniC Compiler.
# It extends Project 1 (Lexer) and Project 2 (Parser) by adding:
#   - Semantic Analysis
#   - Code Generation
#   - Execution on a custom Stack-Based Virtual Machine
#
# Pipeline:
#   Source Code
#       → Lexer (Flex)
#       → Parser (Bison)
#       → AST
#       → Semantic Analysis + Symbol Table
#       → Bytecode Generation
#       → Virtual Machine Execution
#       → Output

# ------------------------------------------------------------
# 2. Key Features
# ------------------------------------------------------------
# Supported:
#   - int variables
#   - Assignments
#   - Arithmetic (+,-,*,/)
#   - Comparisons (>,<,==)
#   - Control Flow:
#       * if
#       * while
#   - print() function
#   - Stack-Based Virtual Machine (VM)

# ------------------------------------------------------------
# 3. Project Structure
# ------------------------------------------------------------
# Files:
#   minic.l        → Flex lexer
#   parser.y       → Bison parser + AST
#   ast.h / ast.c  → AST definitions
#   codegen.h / codegen.c → Symbol Table + Code Generator + VM
#   Makefile       → Build automation
#   final_test.mc  → Comprehensive MiniC test program

# ------------------------------------------------------------
# 4. Compiler Architecture (Data Flow)
# ------------------------------------------------------------
# [Source Code]
#     |
#     v
# [Flex Lexer]  → Tokens
#     |
#     v
# [Bison Parser] → AST
#     |
#     v
# [Code Generator] → Symbol Table + Bytecode
#     |
#     v
# [Virtual Machine] → Execution + Output

# ------------------------------------------------------------
# 5. Instruction Set Architecture (ISA)
# ------------------------------------------------------------
# Stack Machine Opcodes:
#   OP_PUSH value      : push integer constant
#   OP_LOAD addr       : push value at memory[addr]
#   OP_STORE addr      : pop and store into memory[addr]
#   OP_ADD             : add
#   OP_SUB             : subtract
#   OP_MUL             : multiply
#   OP_DIV             : divide
#   OP_GT/LT/EQ        : comparison (1 or 0)
#   OP_JZ addr         : jump-if-zero
#   OP_JMP addr        : unconditional jump
#   OP_PRINT           : pop and print
#   OP_HALT            : stop execution

# ------------------------------------------------------------
# 6. Build & Run Instructions
# ------------------------------------------------------------

# Build command:
build:
	@echo "Building MiniC Compiler..."
	flex minic.l
	bison -d parser.y
	gcc -o minic_compiler lex.yy.c parser.tab.c ast.c codegen.c -lfl
	@echo "Build complete."

# Run command:
run:
	@echo "Running final_test.mc..."
	./minic_compiler < final_test.mc

# Clean command:
clean:
	@echo "Cleaning project..."
	rm -f minic_compiler lex.yy.c parser.tab.c parser.tab.h
	@echo "Clean complete."

# ------------------------------------------------------------
# 7. Implementation Details
# ------------------------------------------------------------
# Backpatching:
#   - Used for if/while jumps with unknown target addresses.
#
# Symbol Table:
#   - Maps variable names to memory indices.
#
# Virtual Machine:
#   - Stack-based execution model.
#   - Simplifies translating AST into bytecode.

# ------------------------------------------------------------
# 8. Sample Output
# ------------------------------------------------------------
# Program output for final_test.mc:
#
# --- PROGRAM OUTPUT ---
# 10
# 20
# 50
# 111
# 0
# 1
# 2
# --- END OF PROGRAM ---
