#include <stdio.h>
#include <string.h>

#include "Scanner.h" //También lo incluyo en parser.h, sino no reconoce el token de los prototipos de dcl y dcl-direct
#include "parser.h"

int SyntaxError;
Token token_p;
static char salida [1000];

//Funciones que oculto al usuario
static void declaration();
static void dcl();
static void dcl_direct();
static void consumir_declaracion();

int Parsear(){ //Recibe una linea y devuelve lo que es
    
    SyntaxError = 0;
    salida[0]='\0';
    token_p = getNextToken(stdin);

    while (token_p.type != FIN) {
        //si el scanner devolvió un token ERROR 
        if (token_p.type == ERROR) {
            consumir_declaracion();
            if (token_p.type == FIN) break;
        }

        if (token_p.type != ERROR) {
            declaration();
            printf("%s\n", salida);

            if (SyntaxError) {
                consumir_declaracion();
                SyntaxError = 0; // reseteamos 
                if (token_p.type == FIN) break;
            } else {
                //caso normal, avanzamos al siguiente token después del ;
                token_p = getNextToken(stdin);
                salida[0] = '\0';
            }
        }
    }

    if(token_p.type==FIN) //si entra el fin del archivo sale automaticamente y termina
        printf("FIN\n");

    return SyntaxError;

}


void declaration(){
    char tipo[tamanioLexema];
    if(token_p.type == ID){ 
        strcpy(tipo, token_p.lexema); //lo guardo para el msj

        dcl();
        if(!(SyntaxError) && token_p.type != SEMICOL){//Si dsp de la declaración no hay un ; es un error. Si falta un ] o ) lo indica primero
            strcpy(salida, "Error Sintactico: ; esperado \n");
            SyntaxError=1;//Indico el error para cortar el programa
        }
        if(!SyntaxError){
            strcat(salida, tipo);//lo pongo al final del msj "Que retorna ..." "Array de ..."
        }
    } else {
        strcpy(salida, "Error Sintactico: tipo de dato esperado \n");
        SyntaxError = 1;
    }

    return;
}

static void consumir_declaracion(){
    while (token_p.type != SEMICOL && token_p.type != FIN && token_p.type != ID) {
        token_p = getNextToken(stdin);
    }

    if (token_p.type == SEMICOL) {
        //consumir el ; y posicionar token_p en el siguiente token
        token_p = getNextToken(stdin);
    }

    //volvemos y dejmos token_p en el siguiente elemento
    return;
}

void dcl(){

    int cantAsteriscos = 0;
    token_p = getNextToken(stdin);

    while(token_p.type == AST){
        cantAsteriscos++;
        token_p = getNextToken(stdin);
    }

    dcl_direct();

    if(!SyntaxError)//Control para evitar que los mensajes de error se concatenen con la salida
        for (cantAsteriscos; cantAsteriscos>0; cantAsteriscos--)
            strcat(salida, "puntero a ");
        
    return;
}

void dcl_direct(){
    
    char *name;
    char *tam;

    switch (token_p.type)
    {
        case LPAR:  //(dcl)
            dcl();
            if (token_p.type != RPAR){
                strcpy(salida, "Error Sintactico: ) esperado \n");
                SyntaxError=1;
            }
            break;
        case ID: //name
            if (!SyntaxError){//Control para evitar que los mensajes de error se concatenen con la salida
                name=token_p.lexema;
                strcat(salida, name);
                strcat(salida, ": ");
            }
            break;
        default:
            strcpy(salida, "Error Sintactico: (dcl) o name esperado \n");
            SyntaxError=1;
    }

    token_p=getNextToken(stdin);

    while(token_p.type == LPAR || token_p.type == LBRACE){
        if(token_p.type == LPAR){
            token_p=getNextToken(stdin);
            if(token_p.type != RPAR){
                strcpy(salida, "Error Sintactico: ) esperado \n");
                SyntaxError=1;
            }
            
            if (!SyntaxError)
                strcat(salida, "funcion que retorna ");
            token_p=getNextToken(stdin);  
        } else{
            token_p=getNextToken(stdin);
            switch (token_p.type){
                case LIT:   //tam array
                    tam=token_p.lexema; //
                    token_p=getNextToken(stdin);
                    if (token_p.type != RBRACE){
                        strcpy(salida, "Error Sintactico: ] esperado \n"); 
                        SyntaxError=1;
                    }
                    if (!SyntaxError){
                        strcat(salida, "array [");
                        strcat(salida, tam);
                        strcat(salida, "] de ");
                    }
                    token_p=getNextToken(stdin);
                    break;

                case RBRACE: //fin del array
                    if (!SyntaxError)
                        strcat(salida, "array de ");

                    token_p=getNextToken(stdin);        
                    break;

                default:
                    strcpy(salida, "Error Sintactico: Tamano del array o ] esperado \n");
                    SyntaxError=1;
            }
        }
    }
    return;
}