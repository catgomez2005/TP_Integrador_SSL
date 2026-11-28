#include "Scanner.h"
#include <stdio.h>
#include <ctype.h>
#include <string.h> //biblioteca con la función strcmp

typedef enum{//los posibles tipos de caracter, para hacer las transiciones
    LITERAL,
    CARACTER,
    OP_PUNT,
    ESPACIO,
    ERRORLEX,
    FINAL
} Caracter;

static Caracter TipoCaracter(int c) {//funcion q recibe un int e indica que tipo de caracter es
    if(isalpha((unsigned char)c) || c == '_') {
        return CARACTER;
    }
    if (isdigit((unsigned char)c)) {
        return LITERAL;
    }
    if(isspace((unsigned char)c)){
        return ESPACIO;
    }
    switch (c) {
        case ';':
        case '(':
        case ')':
        case '*':
        case '[':
        case ']':
            return OP_PUNT;
        case EOF:
            return FINAL;        
        default:
            return ERRORLEX;
    }
    
}

static type_token op_punt(int c){ // funcion que recibe un int e indica el tipo de puntuator u operador que es
    switch(c){
        case '(':
            return LPAR;
        case ')':
            return RPAR;
        case '[':
            return LBRACE;
        case ']':
            return RBRACE;
        case '*':
            return AST;
        case ';':
            return SEMICOL;
        default:
            return ERROR;
    }
}

static void agregarCaracterALexema(Token* token, int *i, int c) {
    if (*i < tamanioLexema - 1) {
        token->lexema[(*i)++] = c;
    }
    if (*i == tamanioLexema - 1) {
        token->lexema[*i] = '\0';
    }
}


extern Token getNextToken(FILE* flujo) {
    int c;
    Token token;
    int i=0;
    OUT: 
        switch (TipoCaracter(c = getchar())) {
            case CARACTER:
                agregarCaracterALexema(&token, &i, c);
                goto ID;
            case LITERAL:
                if(c == '0'){
                    printf("Error lexico: literal numerico invalido '0'\n");
                    token.type = ERROR;
                    return token;
                } else {
                    agregarCaracterALexema(&token, &i, c);
                    goto LIT;                    
                }
            case OP_PUNT:
                type_token tipo = op_punt(c);
                token.type = tipo;
                return token;
                 
            case ERRORLEX:
                printf("Error lexico: caracter no valido '%c'\n", c);
                token.type = ERROR;
                return token;
            case FINAL:
                token.type = FIN;
                return token;
            case ESPACIO:
                goto OUT;        
        }

    ID:
        switch (TipoCaracter(c = getchar())) {
            case CARACTER:
            case LITERAL:
                agregarCaracterALexema(&token, &i, c);
                goto ID;
            case OP_PUNT:
            case ESPACIO:
                ungetc(c, flujo);
            case FINAL:
                token.type=ID;
                agregarCaracterALexema(&token , &i, '\0');
                return token;
            case ERRORLEX:
                printf("Error lexico: transicion invalida en identificador con '%c'\n", c);
                token.type=ERROR;
                return token;
            
        }

    LIT:
        switch (TipoCaracter(c = getchar())) {
            case LITERAL:
                agregarCaracterALexema(&token, &i, c);
                goto LIT;
            case OP_PUNT:
            case ESPACIO: 
                ungetc(c, flujo);
            case FINAL:
                token.type = LIT;
                agregarCaracterALexema(&token, &i, '\0');
                return token;
            case ERRORLEX:
            case CARACTER:
                printf("Error lexico: transicion invalida en literal con '%c'\n", c);
                token.type = ERROR;
                return token;
        }
token.type = ERROR;
token.lexema[0] = '\0';
printf("Error lexico: situacion inesperada\n");
return token;

} 

extern const char* nombreTokenType(type_token type){
    switch (type) {
        case ID:        return "ID";
        case LIT:       return "LIT";
        case SEMICOL:   return "SEMICOL";
        case LPAR:      return "LPAR";
        case RPAR:      return "RPAR";
        case LBRACE:    return "LBRACE";
        case RBRACE:    return "RBRACE";
        case AST:       return "AST";
        
        case ERROR:     return "ERROR";
        case FIN:       return "FIN";
        default:        return "UNKNOWN";
    }
}