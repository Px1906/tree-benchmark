#ifndef AVL_H
#define AVL_H

#include <stdbool.h>

typedef struct NoAVL {
    int chave;
    int altura;
    struct NoAVL *esq, *dir;
} NoAVL;

typedef struct {
    NoAVL *raiz;
    long rotacoes; // rotação dupla conta como duas
} ArvoreAVL;

void avl_iniciar(ArvoreAVL *t);
void avl_liberar(ArvoreAVL *t);

void avl_inserir(ArvoreAVL *t, int chave);
bool avl_buscar(const ArvoreAVL *t, int chave);
int  avl_altura(const ArvoreAVL *t);
long avl_rotacoes(const ArvoreAVL *t);

// Valida: propriedade de BST e fator de balanceamento em [-1, 1] em todos os nós.
bool avl_validar(const ArvoreAVL *t);

// Bônus
void avl_remover(ArvoreAVL *t, int chave);

#endif
