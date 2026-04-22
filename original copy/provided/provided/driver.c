/*
 * driver.c - Test driver for lexical scanner
 * 
 * DO NOT MODIFY THIS FILE
 * This file will be used by the autograder
 */

#include "scanner.h"
#include <stdlib.h>

const char* token_name(int token) {
    switch(token) {
        case IF: return "IF";
        case ELSE: return "ELSE";
        case WHILE: return "WHILE";
        case PRINT: return "PRINT";
        case EQ: return "EQ";
        case NE: return "NE";
        case LE: return "LE";
        case GE: return "GE";
        case LT: return "LT";
        case GT: return "GT";
        case ASSIGN: return "ASSIGN";
        case PLUS: return "PLUS";
        case MINUS: return "MINUS";
        case MULT: return "MULT";
        case DIV: return "DIV";
        case NUMBER: return "NUMBER";
        case IDENT: return "IDENT";
        case ';': return "SEMICOLON";
        case '(': return "LPAREN";
        case ')': return "RPAREN";
        case '{': return "LBRACE";
        case '}': return "RBRACE";
        case ',': return "COMMA";
        default: return "UNKNOWN";
    }
}

int main(int argc, char **argv) {
    yyin = (argc > 1) ? fopen(argv[1], "r") : stdin;
    if (!yyin) {
        perror("fopen");
        return 1;
    }
    
    int token;
    while ((token = yylex()) != 0) {
        printf("Token: %-10s", token_name(token));
        if (token == NUMBER) printf(" (value: %d)", yylval.num);
        if (token == IDENT) printf(" (name: %s)", yylval.id);
        printf(" [line %d]\n", yylineno);
    }
    
    if (yyin != stdin) fclose(yyin);
    return 0;
}
