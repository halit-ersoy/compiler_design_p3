/* codegen.h */
#ifndef CODEGEN_H
#define CODEGEN_H

#include "ast.h"

typedef enum {
    OP_PUSH,    // Stack'e sayı at
    OP_LOAD,    // Değişkenin değerini Stack'e al
    OP_STORE,   // Stack'teki değeri değişkene yaz
    OP_ADD,     // Topla
    OP_SUB,     // Çıkar
    OP_MUL,     // Çarp
    OP_DIV,     // Böl
    OP_GT,      // Büyüktür
    OP_LT,      // Küçüktür
    OP_EQ,      // Eşittir
    OP_JZ,      // Sıfırsa Atla (Jump if Zero) -> IF/WHILE için
    OP_JMP,     // Şartsız Atla (Jump) -> WHILE döngüsü için
    OP_PRINT,   // Ekrana yaz
    OP_HALT     // Programı bitir
} OpCode;

typedef struct {
    OpCode op;
    int arg;
} Instruction;

void generate_code(ASTNode* node);

#endif