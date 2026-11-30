#ifndef RB_H
#define RB_H

#include <stdbool.h>

typedef enum { VERMELHO, PRETO } Cor;

typedef struct NoRB {
    int chave;
    Cor cor;
    struct NoRB *esq, *dir, *pai;
} NoRB;

typedef struct {
    NoRB *raiz;
    long rotacoes;
} ArvoreRB;

void rb_iniciar(ArvoreRB *t);
void rb_liberar(ArvoreRB *t);

void rb_inserir(ArvoreRB *t, int chave);
bool rb_buscar(const ArvoreRB *t, int chave);
int  rb_altura(const ArvoreRB *t);
long rb_rotacoes(const ArvoreRB *t);

// Valida: propriedade de BST e as cinco propriedades da Rubro-Negra.
bool rb_validar(const ArvoreRB *t);

// Bônus
void rb_remover(ArvoreRB *t, int chave);

#endif
