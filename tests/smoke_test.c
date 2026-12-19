// Smoke tests for libprg: exercises the implemented operations of each
// data structure and exits with a non-zero status on the first failure.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <libprg/libprg.h>
#include <libprg/thash.h>
#include <libprg/apb.h>

static int failures = 0;

#define CHECK(cond)                                                        \
    do {                                                                   \
        if (!(cond)) {                                                     \
            fprintf(stderr, "  FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond); \
            failures++;                                                    \
        }                                                                  \
    } while (0)

static int STREQ(const char *a, const char *b) {
    return a != NULL && strcmp(a, b) == 0;
}

static void test_lista_linear(void) {
    puts("lista_linear (array list)");
    lista_linear_t *l = lista_linear_cria();
    CHECK(l != NULL);
    CHECK(lista_linear_vazia(l));

    // more items than the initial capacity, to force a resize
    char buf[8];
    for (int i = 0; i < 20; i++) {
        sprintf(buf, "%02d", 19 - i);
        CHECK(lista_linear_adiciona(l, buf));
    }
    CHECK(lista_linear_comprimento(l) == 20);
    CHECK(STREQ(lista_linear_primeiro(l), "19"));
    CHECK(STREQ(lista_linear_ultimo(l), "00"));
    CHECK(lista_linear_procura(l, "05") >= 0);
    CHECK(lista_linear_procura(l, "xx") == -1);

    lista_linear_ordena(l);
    CHECK(STREQ(lista_linear_obtem(l, 0), "00"));
    CHECK(STREQ(lista_linear_obtem(l, 19), "19"));

    CHECK(lista_linear_remove(l, "05"));
    CHECK(lista_linear_procura(l, "05") == -1);
    CHECK(lista_linear_comprimento(l) == 19);
    lista_linear_destroi(l);
}

static void test_lista(void) {
    puts("lista (linked list)");
    lista_t *l = lista_cria();
    CHECK(l != NULL);
    CHECK(lista_vazia(l));
    CHECK(lista_adiciona(l, "c"));
    CHECK(lista_adiciona(l, "a"));
    CHECK(lista_adiciona(l, "d"));
    CHECK(lista_insere(l, 1, "b"));           // c b a d
    CHECK(lista_comprimento(l) == 4);
    CHECK(lista_procura(l, "a") == 2);
    CHECK(lista_procura(l, "z") == -1);

    CHECK(lista_ordena(l));                   // a b c d
    CHECK(STREQ(lista_obtem_primeiro(l), "a"));
    CHECK(STREQ(lista_obtem_ultimo(l), "d"));

    CHECK(lista_remove(l, 3));                // remove the tail: a b c
    CHECK(lista_comprimento(l) == 3);
    CHECK(STREQ(lista_obtem_ultimo(l), "c"));
    CHECK(lista_adiciona(l, "e"));            // tail must still be valid
    CHECK(STREQ(lista_obtem(l, 3), "e"));
    CHECK(lista_remove(l, 0));                // b c e
    CHECK(STREQ(lista_obtem_primeiro(l), "b"));
    CHECK(lista_remove(l, 10) == 0);

    CHECK(lista_inverte(l));                  // e c b
    CHECK(STREQ(lista_obtem_primeiro(l), "e"));
    CHECK(STREQ(lista_obtem_ultimo(l), "b"));
    lista_destroi(l);
}

static void test_fila(void) {
    puts("fila (circular queue)");
    fila_t *f = fila_cria();
    CHECK(f != NULL);
    CHECK(fila_vazia(f));
    CHECK(fila_adiciona(f, "1"));
    CHECK(fila_adiciona(f, "2"));
    CHECK(fila_adiciona(f, "3"));
    CHECK(!fila_vazia(f));
    CHECK(fila_comprimento(f) == 3);
    CHECK(STREQ(fila_frente(f), "1"));
    CHECK(STREQ(fila_fim(f), "3"));
    CHECK(STREQ(fila_remove(f), "1"));
    CHECK(STREQ(fila_frente(f), "2"));

    // wrap around the circular buffer
    char buf[8];
    for (int i = 0; i < 20; i++) {
        sprintf(buf, "%d", i);
        fila_adiciona(f, buf);
        fila_remove(f);
    }
    CHECK(fila_comprimento(f) == 2);
    fila_limpa(f);
    CHECK(fila_vazia(f));
    CHECK(fila_remove(f) == NULL);
    fila_destroi(f);
}

static void test_pilha(void) {
    puts("pilha (stack)");
    pilha_t *p = pilha_cria();
    CHECK(p != NULL);
    CHECK(pilha_vazia(p));
    CHECK(pilha_adiciona(p, "a"));
    CHECK(pilha_adiciona(p, "b"));
    CHECK(pilha_comprimento(p) == 2);
    CHECK(STREQ(pilha_topo(p), "b"));
    CHECK(STREQ(pilha_remove(p), "b"));
    CHECK(STREQ(pilha_remove(p), "a"));
    CHECK(pilha_vazia(p));
    CHECK(pilha_remove(p) == NULL);
    CHECK(pilha_topo(p) == NULL);
    pilha_destroi(p);
}

static void test_thash(void) {
    puts("thash (hash table)");
    thash_t *t = thash_cria();
    CHECK(t != NULL);
    CHECK(thash_vazia(t));

    char key[16], val[16];
    for (int i = 0; i < 100; i++) {
        sprintf(key, "key%d", i);
        sprintf(val, "val%d", i);
        CHECK(thash_adiciona(t, key, val));
    }
    CHECK(!thash_vazia(t));
    CHECK(thash_existe(t, "key42"));
    CHECK(!thash_existe(t, "nope"));
    CHECK(STREQ(thash_obtem(t, "key42"), "val42"));
    CHECK(thash_obtem(t, "nope") == NULL);

    lista_linear_t *keys = thash_chaves(t);
    CHECK(keys != NULL && lista_linear_comprimento(keys) == 100);
    lista_linear_t *vals = thash_valores(t);
    CHECK(vals != NULL && lista_linear_comprimento(vals) == 100);

    CHECK(thash_remove(t, "key42"));
    CHECK(!thash_existe(t, "key42"));
    thash_destroi(t);
}

static void test_apb(void) {
    puts("apb (binary search tree)");
    apb_t *arv = apb_cria("m");
    CHECK(arv != NULL);
    const char *dados[] = {"f", "t", "c", "h", "p", "w"};
    for (int i = 0; i < 6; i++) {
        CHECK(apb_adiciona(arv, (char *)dados[i]));
    }
    CHECK(apb_procura(arv, "h"));
    CHECK(!apb_procura(arv, "z"));

    // in-order traversal visits every node exactly once
    lista_linear_t *ordem = apb_em_ordem(arv);
    CHECK(ordem != NULL && lista_linear_comprimento(ordem) == 7);
    // larger keys go to the left subtree, so in-order is descending
    CHECK(STREQ(lista_linear_obtem(ordem, 0), "w"));
    CHECK(STREQ(lista_linear_obtem(ordem, 6), "c"));
    CHECK(STREQ(lista_linear_obtem(apb_pre_ordem(arv), 0), "m"));
    CHECK(STREQ(lista_linear_obtem(apb_pos_ordem(arv), 6), "m"));
}

int main(void) {
    setvbuf(stdout, NULL, _IONBF, 0);
    test_lista_linear();
    test_lista();
    test_fila();
    test_pilha();
    test_thash();
    test_apb();
    if (failures) {
        printf("\n%d check(s) failed\n", failures);
        return 1;
    }
    puts("\nall checks passed");
    return 0;
}
