#include <stdlib.h>
#include <limits.h>
#include "avl.h"

// Árvore AVL com inserção e remoção recursivas, no mesmo estilo da BST
// (a função recebe a raiz da subárvore e devolve a nova raiz).
//
// Convenção de altura: contada em arestas. Folha tem altura 0 e a
// subárvore vazia (NULL) tem altura -1, de modo que uma lista com n nós
// tem altura n - 1, como no relatório.

// ---------------------------------------------------------------------------
// Auxiliares
// ---------------------------------------------------------------------------

static int altura_no(const NoAVL *no) {
    return no == NULL ? -1 : no->altura;
}

static int maior(int a, int b) {
    return a > b ? a : b;
}

static void atualizar_altura(NoAVL *no) {
    no->altura = 1 + maior(altura_no(no->esq), altura_no(no->dir));
}

// Fator de balanceamento = altura(esq) - altura(dir). Deve ficar em [-1, 1].
static int fator(const NoAVL *no) {
    return altura_no(no->esq) - altura_no(no->dir);
}

static NoAVL *criar_no(int chave) {
    NoAVL *novo = (NoAVL *) malloc(sizeof(NoAVL));
    if (novo == NULL) {
        abort();
    }
    novo->chave = chave;
    novo->altura = 0;
    novo->esq = NULL;
    novo->dir = NULL;
    return novo;
}

// ---------------------------------------------------------------------------
// Rotações simples (cada uma incrementa o contador em 1)
// ---------------------------------------------------------------------------

/*
 *        y                x
 *       / \              / \
 *      x   C    ==>     A   y
 *     / \                  / \
 *    A   B                B   C
 */
static NoAVL *rotacao_direita(NoAVL *y, long *rotacoes) {
    NoAVL *x = y->esq;
    y->esq = x->dir;
    x->dir = y;
    atualizar_altura(y);
    atualizar_altura(x);
    (*rotacoes)++;
    return x;
}

/*
 *      x                    y
 *     / \                  / \
 *    A   y      ==>       x   C
 *       / \              / \
 *      B   C            A   B
 */
static NoAVL *rotacao_esquerda(NoAVL *x, long *rotacoes) {
    NoAVL *y = x->dir;
    x->dir = y->esq;
    y->esq = x;
    atualizar_altura(x);
    atualizar_altura(y);
    (*rotacoes)++;
    return y;
}

// ---------------------------------------------------------------------------
// Rebalanceamento: os quatro casos da AVL
// ---------------------------------------------------------------------------

// Chamada no caminho de volta da recursão, depois de atualizar a altura do nó.
// Se o fator for +2 ou -2, aplica o caso correspondente e devolve a nova raiz
// da subárvore. Rotação dupla = duas rotações simples = conta como duas.
static NoAVL *balancear(NoAVL *no, long *rotacoes) {
    int fb = fator(no);

    if (fb > 1) {                       // pesado à esquerda
        if (fator(no->esq) < 0) {
            // Caso LR: o desequilíbrio veio da subárvore DIREITA do filho
            // ESQUERDO (o caminho até a chave faz um "zigue-zague").
            // Rotação à esquerda no filho, depois à direita no nó.
            no->esq = rotacao_esquerda(no->esq, rotacoes);
        }
        // Caso LL: o desequilíbrio veio da subárvore ESQUERDA do filho
        // ESQUERDO (caminho em linha reta). Uma rotação à direita resolve.
        return rotacao_direita(no, rotacoes);
    }

    if (fb < -1) {                      // pesado à direita
        if (fator(no->dir) > 0) {
            // Caso RL: o desequilíbrio veio da subárvore ESQUERDA do filho
            // DIREITO. Rotação à direita no filho, depois à esquerda no nó.
            no->dir = rotacao_direita(no->dir, rotacoes);
        }
        // Caso RR: o desequilíbrio veio da subárvore DIREITA do filho
        // DIREITO. Uma rotação à esquerda resolve.
        return rotacao_esquerda(no, rotacoes);
    }

    return no;                          // já balanceado
}

// ---------------------------------------------------------------------------
// Inserção
// ---------------------------------------------------------------------------

static NoAVL *inserir_no(NoAVL *raiz, int chave, long *rotacoes) {
    if (raiz == NULL) {
        return criar_no(chave);
    }

    if (chave < raiz->chave) {
        raiz->esq = inserir_no(raiz->esq, chave, rotacoes);
    } else if (chave > raiz->chave) {
        raiz->dir = inserir_no(raiz->dir, chave, rotacoes);
    } else {
        return raiz;                    // chave repetida: ignora
    }

    atualizar_altura(raiz);
    return balancear(raiz, rotacoes);
}

// ---------------------------------------------------------------------------
// Remoção (bônus)
// ---------------------------------------------------------------------------

// Remove o menor nó da subárvore, devolvendo-o em *menor, e rebalanceia
// o caminho de volta.
static NoAVL *remover_minimo(NoAVL *raiz, NoAVL **menor, long *rotacoes) {
    if (raiz->esq == NULL) {
        *menor = raiz;
        return raiz->dir;
    }
    raiz->esq = remover_minimo(raiz->esq, menor, rotacoes);
    atualizar_altura(raiz);
    return balancear(raiz, rotacoes);
}

static NoAVL *remover_no(NoAVL *raiz, int chave, long *rotacoes) {
    if (raiz == NULL) {
        return NULL;                    // chave não existe
    }

    if (chave < raiz->chave) {
        raiz->esq = remover_no(raiz->esq, chave, rotacoes);
    } else if (chave > raiz->chave) {
        raiz->dir = remover_no(raiz->dir, chave, rotacoes);
    } else {
        // Nó com no máximo um filho: o filho toma o seu lugar.
        if (raiz->esq == NULL || raiz->dir == NULL) {
            NoAVL *filho = raiz->esq != NULL ? raiz->esq : raiz->dir;
            free(raiz);
            return filho;
        }
        // Dois filhos: o sucessor (menor da direita) toma o lugar do nó.
        NoAVL *sucessor;
        raiz->dir = remover_minimo(raiz->dir, &sucessor, rotacoes);
        sucessor->esq = raiz->esq;
        sucessor->dir = raiz->dir;
        free(raiz);
        raiz = sucessor;
    }

    // Diferente da inserção, a remoção pode precisar de correções em
    // vários níveis, por isso balanceia todos os nós do caminho.
    atualizar_altura(raiz);
    return balancear(raiz, rotacoes);
}

// ---------------------------------------------------------------------------
// Liberação e validação
// ---------------------------------------------------------------------------

static void liberar_no(NoAVL *no) {
    if (no == NULL) return;
    liberar_no(no->esq);
    liberar_no(no->dir);
    free(no);
}

// Verifica recursivamente a subárvore. Devolve a altura real (em arestas) ou
// INT_MIN se alguma propriedade falhar. As chaves devem estar no intervalo
// aberto (min, max), herdado dos ancestrais.
//
// Ordem das verificações em cada nó:
//   1. propriedade de BST (chave entre os limites dos ancestrais), pois sem
//      ela a árvore nem é uma árvore de busca e o resto não faz sentido;
//   2. as subárvores, recursivamente, para obter as alturas REAIS;
//   3. o campo altura armazenado confere com a altura real;
//   4. fator de balanceamento entre -1 e 1.
static int validar_no(const NoAVL *no, long min, long max) {
    if (no == NULL) {
        return -1;
    }

    if (no->chave <= min || no->chave >= max) {
        return INT_MIN;                                      // 1. BST
    }

    int he = validar_no(no->esq, min, no->chave);            // 2.
    if (he == INT_MIN) return INT_MIN;
    int hd = validar_no(no->dir, no->chave, max);
    if (hd == INT_MIN) return INT_MIN;

    int h = 1 + maior(he, hd);
    if (no->altura != h) {
        return INT_MIN;                                      // 3. altura
    }

    if (he - hd < -1 || he - hd > 1) {
        return INT_MIN;                                      // 4. fator
    }

    return h;
}

// ---------------------------------------------------------------------------
// Interface pública
// ---------------------------------------------------------------------------

void avl_iniciar(ArvoreAVL *t) {
    t->raiz = NULL;
    t->rotacoes = 0;
}

void avl_liberar(ArvoreAVL *t) {
    liberar_no(t->raiz);
    t->raiz = NULL;
}

void avl_inserir(ArvoreAVL *t, int chave) {
    t->raiz = inserir_no(t->raiz, chave, &t->rotacoes);
}

// Busca iterativa (como search_iteractive da BST): não usa pilha de recursão.
bool avl_buscar(const ArvoreAVL *t, int chave) {
    const NoAVL *atual = t->raiz;

    while (atual != NULL) {
        if (chave == atual->chave) {
            return true;
        }
        atual = chave < atual->chave ? atual->esq : atual->dir;
    }

    return false;
}

// Na AVL a altura já está guardada na raiz: O(1).
int avl_altura(const ArvoreAVL *t) {
    return altura_no(t->raiz);
}

long avl_rotacoes(const ArvoreAVL *t) {
    return t->rotacoes;
}

bool avl_validar(const ArvoreAVL *t) {
    return validar_no(t->raiz, LONG_MIN, LONG_MAX) != INT_MIN;
}

void avl_remover(ArvoreAVL *t, int chave) {
    t->raiz = remover_no(t->raiz, chave, &t->rotacoes);
}
