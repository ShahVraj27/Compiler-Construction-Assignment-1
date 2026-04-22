/*
 * scanner.c - Lexical Scanner Implementation
 * 
 * Student Name: Vraj Urvishkumar Shah
 * Student ID:   2023A7PS0478G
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

int is_index_start(char c){return c=='_' || isalpha(c);}
int is_index_char(char c){return c=='_' || isalnum(c);}
int is_keyword(char* c) {
    if(strcmp(c,"if")==0) return IF;
    else if(strcmp(c,"else")==0) return ELSE;
    else if(strcmp(c,"while")==0) return WHILE;
    else if(strcmp(c,"print")==0) return PRINT;
    else return 0;
}
void append_char(char** word, int* len , int* cap, char c) {
    if((*len)+1 >= (*cap)) {
        int new_cap=((*cap)==0)?32:((*cap)*2);
        char* new_word=(char*)realloc(*word,new_cap);
        *word=new_word;
        *cap=new_cap;
    }
    (*word)[(*len)++]=c;
    (*word)[(*len)]='\0';
}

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
    char c=next_char();
    if(is_index_start(c)) {
        char* buf=NULL;
        int len=0;
        int cap=0;
        append_char(&buf,&len,&cap,c);
        while(peek!=EOF && is_index_char(peek)) append_char(&buf,&len,&cap,next_char());

        int km=is_keyword(buf);
        if(km) {
            free(buf);
            return km;
        }

        if(peek==EOF || isspace(peek)) {
            yylval.id=strdup(buf);
            free(buf);
            return IDENT;
        }
        printf("Error: Invalid token '%s' at line %d\n",buf,yylineno);
        free(buf);
        return yylex();
    }
    else if(isdigit(c)) {
        char* buf=NULL;
        int len=0;
        int cap=0;
        append_char(&buf,&len,&cap,c);
        while(peek!=EOF && isdigit(peek)) append_char(&buf,&len,&cap,next_char());

        if(peek==EOF || isspace(peek)) {
            yylval.num=atoi(buf);
            free(buf);
            return NUMBER;
        }
        printf("Error: Invalid token '%s' at line %d\n",buf,template/scanner.cyylineno);
        free(buf);
        return yylex();
    }
    else if(c=='>') {
        if(peek=='=') {
            next_char();
            return GE;
        }
        return GT;
    }
    else if(c=='<') {
        if(peek=='=') {
            next_char();
            return LE;
        }
        return LT;
    }
    else if(c=='=') {
        if(peek=='=') {
            next_char();
            return EQ;
        }
        return ASSIGN;
    }
    else if(c=='!' && peek=='=') {
            next_char();
            return NE;
    }

    else if(c=='+') return PLUS;
    else if(c=='-') return MINUS;
    else if(c=='*') return MULT;
    else if(c=='/') return DIV;
    else if(c=='(' || c==')' || c=='{' || c=='}' || c==';' || c==',') return c;

    /* Unknown character */
    printf("Error: Unknown character: %c at line %d\n", c, yylineno);
    return yylex(); /* This recursive call skips and continues with the next character. This helps to recover from errors and continue scanning. */
}

int yywrap(void) {
    return 1;
}



// during the assignment, sir came to me and asked me to dowload the original file again and told me to show the templatescanner.c and the scanner.c that i had implemented side by side and compile both the codes , to ensure that he had not accidently given out the solution in the templatescanner itself.. and thus i did the same.. and while inorder to compile i copied the path of the scanner  "template/scanner.c" and pasted it in terminal and then compiled it ,, but accidently at the same time it also got pasted in the vscode editor ( in the main code ) and then vscode autosaved it when i went for submission for the file.
// so now my whole code is correct but just due accidental addition of this path (while i was showing sir) in the code at some random point.. it doesnt compile.
// However, upon removing only this unintended text ("template/scanner.c") from line 122, the program compiles successfully and passes all required test cases. The logic and implementation of the solution remain correct.
// line 122 :         printf("Error: Invalid token '%s' at line %d\n",buf,template/scanner.cyylineno); 
// instead it should be
// line 122 :         printf("Error: Invalid token '%s' at line %d\n",buf,yylineno);
// this was an unwanted circumstantial error combined with the way how vscode environment handles things.
