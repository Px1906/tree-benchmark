#include <stdlib.h>
#include "rb.h"

// TODO: implementar a árvore Rubro-Negra (casos de ajuste da inserção).

void rb_iniciar(ArvoreRB *t) {
    t->raiz = NULL;
    t->rotacoes = 0;
}

void rb_liberar(ArvoreRB *t) {
    // TODO
    (void)t;
}

void rb_inserir(ArvoreRB *t, int chave) {
    // TODO
    (void)t; (void)chave;
}

bool rb_buscar(const ArvoreRB *t, int chave) {
    // TODO
    (void)t; (void)chave;
    return false;
}

int rb_altura(const ArvoreRB *t) {
    // TODO
    (void)t;
    return 0;
}

long rb_rotacoes(const ArvoreRB *t) {
    return t->rotacoes;
}

bool rb_validar(const ArvoreRB *t) {
    // TODO
    (void)t;
    return false;
}

void rb_remover(ArvoreRB *t, int chave) {
    // TODO (bônus)
    (void)t; (void)chave;
}
