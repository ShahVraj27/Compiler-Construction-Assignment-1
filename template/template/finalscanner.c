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
    int is_identifier_start(char c){ return c=='_' || isalpha(c); }
    int is_identifier_char(char c){ return c=='_' || isalnum(c); }
    int is_keyword(char* c){
        if(strcmp(c,"if")==0) return IF;
        else if(strcmp(c,"else")==0) return ELSE;
        else if(strcmp(c,"while")==0) return WHILE;
        else if(strcmp(c,"print")==0) return PRINT;
        else return 0;
    }
    void append_char(char** word,int* len,int* cap,char c){
        if((*len)+1>=(*cap)) {
            int new_cap=(((*cap)==0)?32:((*cap)*2));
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
        
        char c = next_char();
        if(is_identifier_start(c)){
            char *buf=NULL;
            int len=0,cap=0;
            append_char(&buf,&len,&cap,c);
            while(peek!=EOF && is_identifier_char(peek)) append_char(&buf,&len,&cap,next_char());
            int kw=is_keyword(buf);
            if(kw){
                free(buf);
                return kw;
            }
            if(peek==EOF || isspace(peek)){
                yylval.id=strdup(buf);
                free(buf);
                return IDENT;
            }
            // while(peek!=EOF&&!isspace(peek)) append_char(&buf,&len,&cap,next_char());
            printf("Error: Invalid token '%s' at line %d\n",buf,yylineno);
            free(buf);
            return yylex();
        }
        else if(isdigit(c)){
            char *buf=NULL;
            int len=0,cap=0;
            append_char(&buf,&len,&cap,c);
            while(peek!=EOF && isdigit(peek)) append_char(&buf,&len,&cap,next_char());
            if(peek==EOF || isspace(peek)){
                yylval.num=atoi(buf);
                free(buf);
                return NUMBER;
            }
            // while(peek!=EOF&&!isspace(peek)) append_char(&buf,&len,&cap,next_char());
            printf("Error: Invalid token '%s' at line %d\n",buf,yylineno);
            free(buf);
            return yylex();
        }
        else if(c=='>'){
            if(peek=='='){
                next_char();
                return GE;
            }
            return GT;
        }
        else if(c=='<'){
            if(peek=='='){
                next_char();
                return LE;
            }
            return LT;
        }
        else if(c=='='){
            if(peek=='='){
                next_char();
                return EQ;
            }
            return ASSIGN;
        }
        else if(c=='!'&&peek=='='){
            next_char();
            return NE;
        }
        else if(c=='+') return PLUS;
        else if(c=='-') return MINUS;
        else if(c=='*') return MULT;
        else if(c=='/') return DIV;
        else if(c=='('||c==')'||c=='{'||c=='}'||c==';'||c==',') return c; 
        /* Unknown character */
        printf("Error: Unknown character: %c at line %d\n", c, yylineno);
        return yylex(); /* This recursive call skips and continues with the next character. This helps to recover from errors and continue scanning. */
    }

    int yywrap(void) {
        return 1;
    }
