#include <stdlib.h>
#include "avl.h"

// TODO: implementar a árvore AVL (rotações LL, RR, LR, RL).

void avl_iniciar(ArvoreAVL *t) {
    t->raiz = NULL;
    t->rotacoes = 0;
}

void avl_liberar(ArvoreAVL *t) {
    // TODO
    (void)t;
}

void avl_inserir(ArvoreAVL *t, int chave) {
    // TODO
    (void)t; (void)chave;
}

bool avl_buscar(const ArvoreAVL *t, int chave) {
    // TODO
    (void)t; (void)chave;
    return false;
}

int avl_altura(const ArvoreAVL *t) {
    // TODO
    (void)t;
    return 0;
}

long avl_rotacoes(const ArvoreAVL *t) {
    return t->rotacoes;
}

bool avl_validar(const ArvoreAVL *t) {
    // TODO
    (void)t;
    return false;
}

void avl_remover(ArvoreAVL *t, int chave) {
    // TODO (bônus)
    (void)t; (void)chave;
}
