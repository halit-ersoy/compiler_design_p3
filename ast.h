/* ast.h */
#ifndef AST_H
#define AST_H

typedef enum {
    NODE_CONSTANT, NODE_VAR,
    NODE_ADD, NODE_SUB, NODE_MUL, NODE_DIV,
    NODE_ASSIGN, NODE_IF, NODE_WHILE,
    NODE_GT, NODE_LT, NODE_EQ,
    NODE_SEQ,
    NODE_PRINT
} NodeType;

typedef struct ASTNode {
    NodeType type;
    int intValue;
    char* idValue;
    struct ASTNode *left;
    struct ASTNode *right;
    struct ASTNode *next; 
} ASTNode;

ASTNode* create_node(NodeType type);
ASTNode* create_const(int value);
ASTNode* create_var(char* name);
ASTNode* create_binary_op(NodeType type, ASTNode* left, ASTNode* right);
ASTNode* create_assign(char* varName, ASTNode* expr);
ASTNode* create_if(ASTNode* condition, ASTNode* body);
ASTNode* create_while(ASTNode* condition, ASTNode* body);
ASTNode* create_print(ASTNode* expr);

#endif