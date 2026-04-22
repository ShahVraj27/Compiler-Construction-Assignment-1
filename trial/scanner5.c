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
    while (isspace(peek)) next_char(); /* Skip whitespace */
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
    
    /* Unknown character */
    printf("Error: Unknown character: %c at line %d\n", c, yylineno);
    return yylex(); /* This recursive call skips and continues with the next character. This helps to recover from errors and continue scanning. */
}

int yywrap(void) {
    return 1;
}
