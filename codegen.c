/* codegen.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "codegen.h"

#define MAX_CODE 2000
#define MAX_VARS 200
#define MAX_STACK 1000

typedef struct {
    char name[32];
    int address;
} Symbol;

Symbol symbolTable[MAX_VARS];
int symbolCount = 0;

int get_symbol_address(char* name) {
    for(int i=0; i<symbolCount; i++) {
        if(strcmp(symbolTable[i].name, name) == 0) {
            return symbolTable[i].address;
        }
    }
    strcpy(symbolTable[symbolCount].name, name);
    symbolTable[symbolCount].address = symbolCount;
    return symbolCount++;
}

Instruction code[MAX_CODE];
int codeIndex = 0;

void emit(OpCode op, int arg) {
    code[codeIndex].op = op;
    code[codeIndex].arg = arg;
    codeIndex++;
}

void gen(ASTNode* node) {
    if (node == NULL) return;

    switch (node->type) {
        case NODE_CONSTANT:
            emit(OP_PUSH, node->intValue);
            break;

        case NODE_VAR:
            emit(OP_LOAD, get_symbol_address(node->idValue));
            break;

        case NODE_ADD: gen(node->left); gen(node->right); emit(OP_ADD, 0); break;
        case NODE_SUB: gen(node->left); gen(node->right); emit(OP_SUB, 0); break;
        case NODE_MUL: gen(node->left); gen(node->right); emit(OP_MUL, 0); break;
        case NODE_DIV: gen(node->left); gen(node->right); emit(OP_DIV, 0); break;
        case NODE_GT:  gen(node->left); gen(node->right); emit(OP_GT, 0); break;
        case NODE_LT:  gen(node->left); gen(node->right); emit(OP_LT, 0); break;
        case NODE_EQ:  gen(node->left); gen(node->right); emit(OP_EQ, 0); break;

        case NODE_ASSIGN:
            gen(node->right);
            emit(OP_STORE, get_symbol_address(node->idValue));
            break;

        case NODE_PRINT:
            gen(node->left);
            emit(OP_PRINT, 0);
            break;

        case NODE_SEQ:
            gen(node->left);
            gen(node->next);
            break;

        case NODE_IF: {
            gen(node->left);
            int jumpIndex = codeIndex; 
            emit(OP_JZ, 0);
            
            gen(node->right);
            
            code[jumpIndex].arg = codeIndex;
            break;
        }

        case NODE_WHILE: {
            int loopStart = codeIndex;
            gen(node->left);
            
            int jumpIndex = codeIndex;
            emit(OP_JZ, 0);
            
            gen(node->right); // Gövde
            emit(OP_JMP, loopStart);
            
            code[jumpIndex].arg = codeIndex;
            break;
        }
    }

    // Statement listesi için zincirleme (SEQ dışındaki next'ler için)
    if (node->type != NODE_SEQ && node->next != NULL) {
        gen(node->next);
    }
}

void run_vm() {
    int stack[MAX_STACK];
    int sp = -1;
    int memory[MAX_VARS] = {0};
    int pc = 0;

    printf("\n--- PROGRAM OUTPUT ---\n");

    while (pc < codeIndex) {
        Instruction instr = code[pc];
        switch (instr.op) {
            case OP_PUSH: stack[++sp] = instr.arg; break;
            case OP_LOAD: stack[++sp] = memory[instr.arg]; break;
            case OP_STORE: memory[instr.arg] = stack[sp--]; break;
            
            case OP_ADD: stack[sp-1] += stack[sp]; sp--; break;
            case OP_SUB: stack[sp-1] -= stack[sp]; sp--; break;
            case OP_MUL: stack[sp-1] *= stack[sp]; sp--; break;
            case OP_DIV: stack[sp-1] /= stack[sp]; sp--; break;
            
            case OP_GT:  stack[sp-1] = (stack[sp-1] > stack[sp]); sp--; break;
            case OP_LT:  stack[sp-1] = (stack[sp-1] < stack[sp]); sp--; break;
            case OP_EQ:  stack[sp-1] = (stack[sp-1] == stack[sp]); sp--; break;
            
            case OP_PRINT: printf("%d\n", stack[sp--]); break;
            
            case OP_JZ:  if (stack[sp--] == 0) pc = instr.arg - 1; break;
            case OP_JMP: pc = instr.arg - 1; break;
            
            case OP_HALT: return;
        }
        pc++;
    }
    printf("--- END OF PROGRAM ---\n");
}

void generate_code(ASTNode* root) {
    codeIndex = 0;
    symbolCount = 0;
    
    // 1. Kod Üret
    gen(root);
    emit(OP_HALT, 0);

    // 2. Kodu Çalıştır
    run_vm();
}