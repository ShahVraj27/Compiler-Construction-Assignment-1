/*
 * scanner.c - Lexical Scanner Implementation
 * 
 * Student Name: _______________________
 * Student ID:   _______________________
 * 
 * INSTRUCTIONS:
 * Implement the lexical scanner that recognizes:
 * - Keywords: if, else, while, print
 * - Operators: ==, !=, <=, >=, <, >, =, +, -, *, /
 * - Delimiters: ; ( ) { } ,
 * - Numbers (integers)
 * - Identifiers (alphanumeric + underscore, must start with letter/underscore)
 * 
 * IMPORTANT RULES:
 * 1. Numbers MUST be followed by a space character ' '
 *    - Valid: "123 "
 *    - Invalid: "123abc" or "123("
 * 
 * 2. Identifiers MUST be followed by a space character ' '
 *    - Valid: "myvar "
 *    - Invalid: "myvar(" or "myvar;"
 * 
 * 3. Keywords do NOT require a space delimiter
 *    - Valid: "if(" or "while{"
 * 
 * 4. For invalid tokens, You must print error to stdout and continue scanning. The format is:
 *    Example: printf("Error: Invalid token '%s' at line %d\n", .....); Otherwise, your program may fail the autograder test.
 */

#define _POSIX_C_SOURCE 200809L
#include "scanner.h"
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

YYSTYPE yylval;
int yylineno = 1;
FILE *yyin = NULL;
static int peek = ' ';

static int next_char(void) {
    int c = peek;
    peek = fgetc(yyin);
    if (c == '\n') yylineno++;
    return c;
}
/* TODO: Add any helper variables or functions you need */

int yylex(void) {
    /* Skip whitespace (spaces, tabs, newlines) */
    while (isspace(peek)) next_char();

    /* End of file */
    if (peek == EOF) return 0;

        /* TODO: Implement the lexical scanner
     * 
     * Return value:
     * - 0 for end of file
     * - Token code (IF, ELSE, NUMBER, IDENT, etc.) for valid tokens - check scanner.h for token definitions
     * - Single character value for delimiters (';', '(', ')', etc.)
     * 
     * Set yylval appropriately:
     * - For NUMBER: set yylval.num
     * - For IDENT: set yylval.id (use strdup)
     * 
     * Update yylineno when encountering newline characters
     */

    /* ---- Two-character and single-character operators ---- */
//implementation starts from here
    if (peek == '=') {
        next_char();
        if (peek == '=') { next_char(); return EQ; }
        return ASSIGN;
    }
    if (peek == '!') {
        next_char();
        if (peek == '=') { next_char(); return NE; }
        printf("Error: Unknown character: ! at line %d\n", yylineno);
        return yylex();
    }
    if (peek == '<') {
        next_char();
        if (peek == '=') { next_char(); return LE; }
        return LT;
    }
    if (peek == '>') {
        next_char();
        if (peek == '=') { next_char(); return GE; }
        return GT;
    }

    if (peek == '+') { next_char(); return PLUS; }
    if (peek == '-') { next_char(); return MINUS; }
    if (peek == '*') { next_char(); return MULT; }
    if (peek == '/') { next_char(); return DIV; }

    /* ---- Delimiters ---- */

    if (peek == ';' || peek == '(' || peek == ')' ||
        peek == '{' || peek == '}' || peek == ',') {
        return next_char();
    }

    /* ---- Numbers ---- */

    if (isdigit(peek)) {
        int val = 0;
        char buf[256];
        int len = 0;

        /* Read all digits */
        while (isdigit(peek)) {
            buf[len++] = peek;
            val = val * 10 + (peek - '0');
            next_char();
        }
        buf[len] = '\0';

        /* Number followed by non-whitespace, non-EOF -> invalid */
        if (peek != EOF && !isspace(peek)) {
            printf("Error: Invalid token '%s' at line %d\n", buf, yylineno);
            return yylex();
        }

        yylval.num = val;
        return NUMBER;
    }

    /* ---- Identifiers and Keywords ---- */

    if (isalpha(peek) || peek == '_') {
        char buf[256];
        int len = 0;

        /* Read the whole word */
        while (isalpha(peek) || isdigit(peek) || peek == '_') {
            buf[len++] = peek;
            next_char();
        }
        buf[len] = '\0';

        /* Keywords – no space required after them */
        if (strcmp(buf, "if") == 0)    return IF;
        if (strcmp(buf, "else") == 0)  return ELSE;
        if (strcmp(buf, "while") == 0) return WHILE;
        if (strcmp(buf, "print") == 0) return PRINT;

        /* Identifiers – must be followed by whitespace or EOF */
        if (peek != EOF && !isspace(peek)) {
            printf("Error: Invalid token '%s' at line %d\n", buf, yylineno);
            return yylex();
        }

        yylval.id = strdup(buf);
        return IDENT;
    }
    /* ---- Unknown character ---- */
    {
        int c = next_char();
//implementation ends here
        printf("Error: Unknown character: %c at line %d\n", c, yylineno);
        return yylex(); /* This recursive call skips and continues with the next character. This helps to recover from errors and continue scanning. */

    }
}

int yywrap(void) {
    return 1;
}



