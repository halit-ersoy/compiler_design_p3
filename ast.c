/* ast.c */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"

ASTNode* create_node(NodeType type) {
    ASTNode* node = (ASTNode*)malloc(sizeof(ASTNode));
    node->type = type;
    node->left = NULL;
    node->right = NULL;
    node->next = NULL;
    node->idValue = NULL;
    return node;
}

ASTNode* create_const(int value) {
    ASTNode* node = create_node(NODE_CONSTANT);
    node->intValue = value;
    return node;
}

ASTNode* create_var(char* name) {
    ASTNode* node = create_node(NODE_VAR);
    node->idValue = strdup(name);
    return node;
}

ASTNode* create_binary_op(NodeType type, ASTNode* left, ASTNode* right) {
    ASTNode* node = create_node(type);
    node->left = left;
    node->right = right;
    return node;
}

ASTNode* create_assign(char* varName, ASTNode* expr) {
    ASTNode* node = create_node(NODE_ASSIGN);
    node->idValue = strdup(varName);
    node->right = expr;
    return node;
}

ASTNode* create_if(ASTNode* condition, ASTNode* body) {
    ASTNode* node = create_node(NODE_IF);
    node->left = condition;
    node->right = body;
    return node;
}

ASTNode* create_while(ASTNode* condition, ASTNode* body) {
    ASTNode* node = create_node(NODE_WHILE);
    node->left = condition;
    node->right = body;
    return node;
}

ASTNode* create_print(ASTNode* expr) {
    ASTNode* node = create_node(NODE_PRINT);
    node->left = expr;
    return node;
}