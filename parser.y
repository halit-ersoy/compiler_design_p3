/* parser.y */
%{
#include <stdio.h>
#include <stdlib.h>
#include "ast.h"
#include "codegen.h"

int yylex(void);
void yyerror(const char *s);
ASTNode* root;
%}

%union {
    int intValue;
    char* stringValue;
    struct ASTNode* node;
}

%token <intValue> TOKEN_NUMBER
%token <stringValue> TOKEN_ID
%token TOKEN_IF TOKEN_WHILE TOKEN_INT TOKEN_ASSIGN TOKEN_SEMICOLON TOKEN_PRINT
%token TOKEN_PLUS TOKEN_MINUS TOKEN_STAR TOKEN_SLASH
%token TOKEN_LPAREN TOKEN_RPAREN TOKEN_LBRACE TOKEN_RBRACE
%token TOKEN_GT TOKEN_LT TOKEN_EQ

%left TOKEN_GT TOKEN_LT TOKEN_EQ
%left TOKEN_PLUS TOKEN_MINUS
%left TOKEN_STAR TOKEN_SLASH

%type <node> program statements statement expression

%%

program:
    statements { root = $1; }
    ;

statements:
    statement { $$ = $1; }
    | statement statements { 
        $1->next = $2;
        $$ = $1; 
    }
    ;

statement:
    TOKEN_INT TOKEN_ID TOKEN_ASSIGN expression TOKEN_SEMICOLON {
        $$ = create_assign($2, $4);
    }
    | TOKEN_ID TOKEN_ASSIGN expression TOKEN_SEMICOLON {
        $$ = create_assign($1, $3);
    }
    | TOKEN_IF TOKEN_LPAREN expression TOKEN_RPAREN TOKEN_LBRACE statements TOKEN_RBRACE {
        $$ = create_if($3, $6);
    }
    | TOKEN_WHILE TOKEN_LPAREN expression TOKEN_RPAREN TOKEN_LBRACE statements TOKEN_RBRACE {
        $$ = create_while($3, $6);
    }
    | TOKEN_PRINT TOKEN_LPAREN expression TOKEN_RPAREN TOKEN_SEMICOLON {
        $$ = create_print($3);
    }
    ;

expression:
    TOKEN_NUMBER            { $$ = create_const($1); }
    | TOKEN_ID              { $$ = create_var($1); }
    | expression TOKEN_PLUS expression  { $$ = create_binary_op(NODE_ADD, $1, $3); }
    | expression TOKEN_MINUS expression { $$ = create_binary_op(NODE_SUB, $1, $3); }
    | expression TOKEN_STAR expression  { $$ = create_binary_op(NODE_MUL, $1, $3); }
    | expression TOKEN_SLASH expression { $$ = create_binary_op(NODE_DIV, $1, $3); }
    | expression TOKEN_GT expression    { $$ = create_binary_op(NODE_GT, $1, $3); }
    | expression TOKEN_LT expression    { $$ = create_binary_op(NODE_LT, $1, $3); }
    | expression TOKEN_EQ expression    { $$ = create_binary_op(NODE_EQ, $1, $3); }
    | TOKEN_LPAREN expression TOKEN_RPAREN { $$ = $2; }
    ;

%%

void yyerror(const char *s) {
    fprintf(stderr, "Error: %s\n", s);
}

int main() {
    // printf("--- Parsing Started ---\n");
    if (yyparse() == 0) {
        // printf("--- AST Created. Generating Code... ---\n");
        generate_code(root);
    }
    return 0;
}