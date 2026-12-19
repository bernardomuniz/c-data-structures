#include <stdio.h>
#include <string.h>
#include <libprg/libprg.h>

#include "libprg/thash.h"


int main() {
    thash_t *t = thash_cria();

    for (int i = 0; i < 10; i++)
    {
        char key[10];
        sprintf(key, "%d", i);
        thash_adiciona(t,key, "0");
    }



    lista_linear_t *l;
    l = thash_chaves(t);

    if(l->quantidade == 0)
    {
        printf("Não foi printado nada pois sua lista tem uma quantidade de %d elementos\n", l->quantidade);
    }else
    {
        for (int i = 0; i < l->quantidade; i++){

            printf("Chave %s\n", lista_linear_obtem(l, i));
        }
    }

    return 0;
}
