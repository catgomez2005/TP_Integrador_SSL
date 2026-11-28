#include <stdio.h>
#include "Scanner.h"

int main() {
    Token token;

    token = getNextToken(stdin);

    while (token.type != ERROR && token.type != FIN) {
        printf("%s", nombreTokenType(token.type));

        if (token.type == ID || token.type == LIT) {
            printf(", %s", token.lexema); 
        }

        printf("\n");

        token = getNextToken(stdin);
    }

    printf("%s\n", nombreTokenType(token.type));
    return 0;
}

