#ifndef SCANNER_H_
#define SCANNER_H_
#include <stdio.h>

#define tamanioLexema 32

typedef enum {
    ID,     // Identificador
    LIT,    // Número
    SEMICOL,// ;
    LPAR,   // (
    RPAR,   // )
    LBRACE, // [
    RBRACE, // ]
    AST,    // *
    FIN,    // Fin de archivo
    ERROR   // Error léxico
} type_token;

typedef struct {
    type_token type;
    char lexema[32]; // Tomamos este valor porque es el mínimo que indica la especificación
} Token;

extern Token getNextToken(FILE *flujo);

extern const char* nombreTokenType(type_token type);

#endif

