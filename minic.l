/* minic.l */
%{
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "ast.h"
#include "parser.tab.h"
%}

DIGIT       [0-9]
LETTER      [a-zA-Z_]
IDENTIFIER  {LETTER}({LETTER}|{DIGIT})*
NUMBER      {DIGIT}+

%%

"if"        { return TOKEN_IF; }
"while"     { return TOKEN_WHILE; }
"int"       { return TOKEN_INT; }
"print"     { return TOKEN_PRINT; } /* YENİ */

{IDENTIFIER} { 
    yylval.stringValue = strdup(yytext); 
    return TOKEN_ID; 
}

{NUMBER}     { 
    yylval.intValue = atoi(yytext); 
    return TOKEN_NUMBER; 
}

"+"         { return TOKEN_PLUS; }
"-"         { return TOKEN_MINUS; }
"*"         { return TOKEN_STAR; }
"/"         { return TOKEN_SLASH; }
"="         { return TOKEN_ASSIGN; }
"=="        { return TOKEN_EQ; }
">"         { return TOKEN_GT; }
"<"         { return TOKEN_LT; }

"("         { return TOKEN_LPAREN; }
")"         { return TOKEN_RPAREN; }
"{"         { return TOKEN_LBRACE; }
"}"         { return TOKEN_RBRACE; }
";"         { return TOKEN_SEMICOLON; }

[ \t\n]+    { /* Boşlukları yut */ }
.           { printf("Unknown character: %s\n", yytext); }

%%
int yywrap(void) { return 1; }