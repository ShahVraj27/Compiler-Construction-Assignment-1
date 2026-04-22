/*
 * scanner.h - Lexical Scanner Interface
 * 
 * DO NOT MODIFY THIS FILE
 * This file will be used by the autograder
 */

#ifndef SCANNER_H
#define SCANNER_H

#include <stdio.h>

/* Token definitions */
enum {
    IF = 256, ELSE, WHILE, PRINT,
    EQ, NE, LE, GE, LT, GT, ASSIGN,
    PLUS, MINUS, MULT, DIV,
    NUMBER, IDENT
};

typedef union {
    int num;
    char *id;
} YYSTYPE;

/* Global variables */
extern YYSTYPE yylval;
extern int yylineno;
extern FILE *yyin;

/* Function declarations */
int yylex(void);
int yywrap(void);

#endif /* SCANNER_H */
