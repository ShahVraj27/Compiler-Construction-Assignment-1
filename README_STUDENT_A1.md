# Lexical Scanner Assignment

## Objective
Implement a lexical scanner (tokenizer) for a simple programming language.

## What You Need to Do
Implement the `scanner.c` file. You will be provided with:
- `driver.c` - Test driver (DO NOT MODIFY)
- `scanner.h` - Interface definitions (DO NOT MODIFY)
- `Makefile` - Build script (DO NOT MODIFY)
- `scanner.c` - Your implementation (IMPLEMENT THIS)

## Language Specification

Your scanner must recognize the following tokens:

### Keywords
- `if`
- `else`
- `while`
- `print`

### Operators
- `==` (equal)
- `!=` (not equal)
- `<=` (less than or equal)
- `>=` (greater than or equal)
- `<` (less than)
- `>` (greater than)
- `=` (assignment)
- `+` (plus)
- `-` (minus)
- `*` (multiply)
- `/` (divide)

### Delimiters
- `;` (semicolon)
- `(` (left parenthesis)
- `)` (right parenthesis)
- `{` (left brace)
- `}` (right brace)
- `,` (comma)

### Numbers
- Integer literals (e.g., `123`, `456`)

### Identifiers
- Start with letter or underscore
- Followed by letters, digits, or underscores
- Examples: `x`, `myvar`, `count_1`, `_temp`

## IMPORTANT RULES

### 1. Numbers MUST be followed by a space
✅ **Valid**:
- `123 ` (followed by space)
- `456 ;` (space, then semicolon)

❌ **Invalid** (should generate error):
- `123abc` (number followed by letters)

### 2. Identifiers MUST be followed by a space
✅ **Valid**:
- `myvar ` (followed by space)
- `xyz )` (space, then parenthesis)

❌ **Invalid** (should generate error):
- `myvar(` (identifier followed by parenthesis)

### 3. Keywords do NOT require a space delimiter
✅ **Valid**:
- `if(` (keyword followed by parenthesis)
- `while{` (keyword followed by brace)

### 4. Error Handling
When encountering an invalid token:
- Print an error message to `stdout` and must follow a specific syntax
- Continue scanning the rest of the input
- Example: `printf("Error: Invalid token '%s' at line %d\n", .....);` - here you must print the incorrect string you received from the input and the lineno of the testcase file.
- Example: `printf("Error: Unknown character: %c at line %d\n",....);`- here you must print the invalid character you received from the input and the lineno of the testcase file.

## Implementation Guide

### Required Functions

1. **`int yylex(void)`**
   - Main scanning function
   - Returns token code (or 0 for EOF)
   - Sets `yylval` for NUMBER and IDENT tokens
   - Updates `yylineno` for line tracking

2. **`int yywrap(void)`**
   - Return 1 (no more input files)

### Required Variables

- `YYSTYPE yylval` - Token value
  - For NUMBER: set `yylval.num`
  - For IDENT: set `yylval.id` (use `strdup()`)
- `int yylineno` - Current line number
- `FILE *yyin` - Input file pointer

### Tips

1. **Skip whitespace** at the beginning of `yylex()`
2. **Check for EOF** before processing
3. **Read ahead** to check delimiters (use a peek character)
4. **Distinguish** between single-char (`<`) and two-char (`<=`) operators
5. **Keyword vs Identifier**: Read the whole word first, then check if it's a keyword
6. **Line numbers**: Increment `yylineno` when you see `\n`
7. Use `strdup()` for identifier strings
8. Be careful about handling <= and < 
9. Use functions like isspace(), isdigit(), isalpha()

## Building and Testing

### Compile:
```bash
make
```

### Clean:
```bash
make clean
```

### Test:
```bash
# From file
./scanner_test input.txt

# From stdin
echo "if 123 print x " | ./scanner_test
```

### Example Output:
```
Token: IF         [line 1]
Token: NUMBER     (value: 123) [line 1]
Token: PRINT      [line 1]
Token: IDENT      (name: x) [line 1]
```

## Grading

Your submission will be tested with 10 test cases:
- A set of valid test cases (no errors expected)
- A set of invalid test cases (should generate appropriate errors)
- 10 points per test case (10 marks total)
- Exact output match required (including error messages)

## Submission

Submit only your `scanner.c` file. Do not modify `driver.c`, `scanner.h`, or `Makefile`.

## Common Mistakes to Avoid

1. ❌ Requiring space after keywords (they should work without spaces)
2. ❌ Not requiring space after numbers/identifiers
3. ❌ Not handling multi-character operators (`==`, `!=`, etc.)
4. ❌ Forgetting to use `strdup()` for identifier strings
5. ❌ Not incrementing line numbers
6. ❌ Not printing errors to stdout
7. ❌ Stopping after first error (should continue scanning)
