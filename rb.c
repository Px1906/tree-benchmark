#include <stdlib.h>
#include <limits.h>
#include "rb.h"

// Árvore Rubro-Negra seguindo Cormen et al. (2012), com ponteiro para o pai.
// Não usa nó sentinela: as folhas nulas (NIL) são representadas por NULL e
// contam como pretas (propriedade 3).
//
// Propriedades:
//   1. todo nó é vermelho ou preto;
//   2. a raiz é preta;
//   3. toda folha (NIL) é preta;
//   4. se um nó é vermelho, os dois filhos são pretos;
//   5. todos os caminhos de um nó até as folhas descendentes têm o mesmo
//      número de nós pretos.
//
// Convenção de altura: em arestas (folha = 0, árvore vazia = -1), igual à AVL.

// ---------------------------------------------------------------------------
// Auxiliares
// ---------------------------------------------------------------------------

// NULL conta como preto (propriedade 3).
static Cor cor(const NoRB *no) {
    return no == NULL ? PRETO : no->cor;
}

static NoRB *criar_no(int chave, NoRB *pai) {
    NoRB *novo = (NoRB *) malloc(sizeof(NoRB));
    if (novo == NULL) {
        abort();
    }
    novo->chave = chave;
    novo->cor = VERMELHO;               // todo nó novo entra vermelho
    novo->esq = NULL;
    novo->dir = NULL;
    novo->pai = pai;
    return novo;
}

static NoRB *minimo(NoRB *no) {
    while (no->esq != NULL) {
        no = no->esq;
    }
    return no;
}

// ---------------------------------------------------------------------------
// Rotações simples (cada uma incrementa o contador em 1)
// ---------------------------------------------------------------------------

/*
 *      x                    y
 *     / \                  / \
 *    A   y      ==>       x   C
 *       / \              / \
 *      B   C            A   B
 */
static void rotacao_esquerda(ArvoreRB *t, NoRB *x) {
    NoRB *y = x->dir;

    x->dir = y->esq;
    if (y->esq != NULL) {
        y->esq->pai = x;
    }

    y->pai = x->pai;
    if (x->pai == NULL) {
        t->raiz = y;
    } else if (x == x->pai->esq) {
        x->pai->esq = y;
    } else {
        x->pai->dir = y;
    }

    y->esq = x;
    x->pai = y;
    t->rotacoes++;
}

/*
 *        y                x
 *       / \              / \
 *      x   C    ==>     A   y
 *     / \                  / \
 *    A   B                B   C
 */
static void rotacao_direita(ArvoreRB *t, NoRB *y) {
    NoRB *x = y->esq;

    y->esq = x->dir;
    if (x->dir != NULL) {
        x->dir->pai = y;
    }

    x->pai = y->pai;
    if (y->pai == NULL) {
        t->raiz = x;
    } else if (y == y->pai->esq) {
        y->pai->esq = x;
    } else {
        y->pai->dir = x;
    }

    x->dir = y;
    y->pai = x;
    t->rotacoes++;
}

// ---------------------------------------------------------------------------
// Inserção
// ---------------------------------------------------------------------------

// Corrige a violação da propriedade 4 (nó vermelho com pai vermelho) depois
// de inserir z. Quem decide o caso é o TIO de z (irmão do pai):
//   caso 1: tio vermelho           -> só recoloração, sobe para o avô;
//   caso 2: tio preto, z "interno" -> rotação no pai, vira o caso 3;
//   caso 3: tio preto, z "externo" -> recoloração + rotação no avô, termina.
static void corrigir_insercao(ArvoreRB *t, NoRB *z) {
    while (cor(z->pai) == VERMELHO) {
        NoRB *pai = z->pai;
        NoRB *avo = pai->pai;           // existe: pai vermelho nunca é a raiz

        if (pai == avo->esq) {
            NoRB *tio = avo->dir;

            if (cor(tio) == VERMELHO) {
                // Caso 1: pai e tio vermelhos. Pai e tio viram pretos, avô
                // vira vermelho e o problema pode ter subido para o avô.
                pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                z = avo;
            } else {
                if (z == pai->dir) {
                    // Caso 2: z é filho direito de um pai que é filho
                    // esquerdo. Rotação à esquerda no pai: z e pai trocam de
                    // papel e a situação vira o caso 3.
                    z = pai;
                    rotacao_esquerda(t, z);
                    pai = z->pai;
                }
                // Caso 3: z e pai do mesmo lado (esquerdo). Pai vira preto,
                // avô vira vermelho e rotação à direita no avô.
                pai->cor = PRETO;
                avo->cor = VERMELHO;
                rotacao_direita(t, avo);
            }
        } else {                        // simétrico: pai é filho direito
            NoRB *tio = avo->esq;

            if (cor(tio) == VERMELHO) {
                // Caso 1 (simétrico)
                pai->cor = PRETO;
                tio->cor = PRETO;
                avo->cor = VERMELHO;
                z = avo;
            } else {
                if (z == pai->esq) {
                    // Caso 2 (simétrico): rotação à direita no pai.
                    z = pai;
                    rotacao_direita(t, z);
                    pai = z->pai;
                }
                // Caso 3 (simétrico): rotação à esquerda no avô.
                pai->cor = PRETO;
                avo->cor = VERMELHO;
                rotacao_esquerda(t, avo);
            }
        }
    }

    t->raiz->cor = PRETO;               // propriedade 2
}

// ---------------------------------------------------------------------------
// Remoção (bônus)
// ---------------------------------------------------------------------------

// Coloca a subárvore v no lugar da subárvore u (v pode ser NULL).
static void transplantar(ArvoreRB *t, NoRB *u, NoRB *v) {
    if (u->pai == NULL) {
        t->raiz = v;
    } else if (u == u->pai->esq) {
        u->pai->esq = v;
    } else {
        u->pai->dir = v;
    }
    if (v != NULL) {
        v->pai = u->pai;
    }
}

// Corrige a falta de um nó preto no caminho de x ("x duplamente preto").
// Como x pode ser NULL, o pai de x é passado separadamente. Quem decide o
// caso é o IRMÃO w de x:
//   caso 1: w vermelho                          -> rotação no pai, vira 2, 3 ou 4;
//   caso 2: w preto, filhos de w pretos         -> w vira vermelho, sobe;
//   caso 3: w preto, filho "externo" de w preto -> rotação em w, vira o 4;
//   caso 4: w preto, filho "externo" vermelho   -> rotação no pai, termina.
static void corrigir_remocao(ArvoreRB *t, NoRB *x, NoRB *pai) {
    while (x != t->raiz && cor(x) == PRETO) {
        if (x == pai->esq) {
            NoRB *w = pai->dir;         // não é NULL: há um preto a mais nesse lado

            if (cor(w) == VERMELHO) {
                // Caso 1
                w->cor = PRETO;
                pai->cor = VERMELHO;
                rotacao_esquerda(t, pai);
                w = pai->dir;
            }
            if (cor(w->esq) == PRETO && cor(w->dir) == PRETO) {
                // Caso 2
                w->cor = VERMELHO;
                x = pai;
                pai = x->pai;
            } else {
                if (cor(w->dir) == PRETO) {
                    // Caso 3
                    w->esq->cor = PRETO;
                    w->cor = VERMELHO;
                    rotacao_direita(t, w);
                    w = pai->dir;
                }
                // Caso 4
                w->cor = pai->cor;
                pai->cor = PRETO;
                w->dir->cor = PRETO;
                rotacao_esquerda(t, pai);
                x = t->raiz;
            }
        } else {                        // simétrico: x é filho direito
            NoRB *w = pai->esq;

            if (cor(w) == VERMELHO) {
                // Caso 1 (simétrico)
                w->cor = PRETO;
                pai->cor = VERMELHO;
                rotacao_direita(t, pai);
                w = pai->esq;
            }
            if (cor(w->esq) == PRETO && cor(w->dir) == PRETO) {
                // Caso 2 (simétrico)
                w->cor = VERMELHO;
                x = pai;
                pai = x->pai;
            } else {
                if (cor(w->esq) == PRETO) {
                    // Caso 3 (simétrico)
                    w->dir->cor = PRETO;
                    w->cor = VERMELHO;
                    rotacao_esquerda(t, w);
                    w = pai->esq;
                }
                // Caso 4 (simétrico)
                w->cor = pai->cor;
                pai->cor = PRETO;
                w->esq->cor = PRETO;
                rotacao_direita(t, pai);
                x = t->raiz;
            }
        }
    }

    if (x != NULL) {
        x->cor = PRETO;
    }
}

// ---------------------------------------------------------------------------
// Liberação, altura e validação
// ---------------------------------------------------------------------------

static void liberar_no(NoRB *no) {
    if (no == NULL) return;
    liberar_no(no->esq);
    liberar_no(no->dir);
    free(no);
}

static int altura_no(const NoRB *no) {
    if (no == NULL) {
        return -1;
    }
    int he = altura_no(no->esq);
    int hd = altura_no(no->dir);
    return 1 + (he > hd ? he : hd);
}

// Verifica recursivamente a subárvore. Devolve a altura negra (número de nós
// pretos de no até as folhas, contando a folha NIL) ou -1 se alguma
// propriedade falhar. As chaves devem estar no intervalo aberto (min, max).
//
// Ordem das verificações em cada nó:
//   1. propriedade de BST, pois sem ela não é árvore de busca;
//   2. ponteiro pai consistente (a remoção e as rotações dependem dele);
//   3. propriedade 1: cor válida;
//   4. propriedade 4: vermelho não tem filho vermelho;
//   5. propriedade 5: as duas subárvores têm a mesma altura negra.
// A propriedade 3 vale pela representação (NULL é preto e conta 1 aqui) e a
// propriedade 2 é verificada em rb_validar.
static int validar_no(const NoRB *no, const NoRB *pai, long min, long max) {
    if (no == NULL) {
        return 1;                                            // folha NIL preta
    }

    if (no->chave <= min || no->chave >= max) return -1;     // 1. BST
    if (no->pai != pai) return -1;                           // 2. pai
    if (no->cor != VERMELHO && no->cor != PRETO) return -1;  // 3. prop. 1
    if (no->cor == VERMELHO &&
        (cor(no->esq) == VERMELHO || cor(no->dir) == VERMELHO)) {
        return -1;                                           // 4. prop. 4
    }

    int ne = validar_no(no->esq, no, min, no->chave);
    if (ne < 0) return -1;
    int nd = validar_no(no->dir, no, no->chave, max);
    if (nd < 0) return -1;
    if (ne != nd) return -1;                                 // 5. prop. 5

    return ne + (no->cor == PRETO ? 1 : 0);
}

// ---------------------------------------------------------------------------
// Interface pública
// ---------------------------------------------------------------------------

void rb_iniciar(ArvoreRB *t) {
    t->raiz = NULL;
    t->rotacoes = 0;
}

void rb_liberar(ArvoreRB *t) {
    liberar_no(t->raiz);
    t->raiz = NULL;
}

// Inserção como numa BST (iterativa, guardando o pai), seguida do ajuste.
void rb_inserir(ArvoreRB *t, int chave) {
    NoRB *pai = NULL;
    NoRB *atual = t->raiz;

    while (atual != NULL) {
        pai = atual;
        if (chave < atual->chave) {
            atual = atual->esq;
        } else if (chave > atual->chave) {
            atual = atual->dir;
        } else {
            return;                     // chave repetida: ignora
        }
    }

    NoRB *z = criar_no(chave, pai);
    if (pai == NULL) {
        t->raiz = z;
    } else if (chave < pai->chave) {
        pai->esq = z;
    } else {
        pai->dir = z;
    }

    corrigir_insercao(t, z);
}

// Busca iterativa, igual à da AVL e à search_iteractive da BST.
bool rb_buscar(const ArvoreRB *t, int chave) {
    const NoRB *atual = t->raiz;

    while (atual != NULL) {
        if (chave == atual->chave) {
            return true;
        }
        atual = chave < atual->chave ? atual->esq : atual->dir;
    }

    return false;
}

// O nó da Rubro-Negra não guarda altura, então ela é calculada percorrendo a
// árvore: O(n). Só é chamada fora da medição de tempo.
int rb_altura(const ArvoreRB *t) {
    return altura_no(t->raiz);
}

long rb_rotacoes(const ArvoreRB *t) {
    return t->rotacoes;
}

bool rb_validar(const ArvoreRB *t) {
    if (cor(t->raiz) != PRETO) {
        return false;                   // propriedade 2
    }
    return validar_no(t->raiz, NULL, LONG_MIN, LONG_MAX) > 0;
}

void rb_remover(ArvoreRB *t, int chave) {
    NoRB *z = t->raiz;
    while (z != NULL && z->chave != chave) {
        z = chave < z->chave ? z->esq : z->dir;
    }
    if (z == NULL) {
        return;                         // chave não existe
    }

    NoRB *y = z;                        // nó que sai de fato da árvore
    Cor cor_original = y->cor;
    NoRB *x;                            // nó que ocupa o lugar de y
    NoRB *pai_x;                        // pai de x (x pode ser NULL)

    if (z->esq == NULL) {
        x = z->dir;
        pai_x = z->pai;
        transplantar(t, z, z->dir);
    } else if (z->dir == NULL) {
        x = z->esq;
        pai_x = z->pai;
        transplantar(t, z, z->esq);
    } else {
        // Dois filhos: o sucessor y toma o lugar de z, herdando a cor de z.
        y = minimo(z->dir);
        cor_original = y->cor;
        x = y->dir;
        if (y->pai == z) {
            pai_x = y;
        } else {
            pai_x = y->pai;
            transplantar(t, y, y->dir);
            y->dir = z->dir;
            y->dir->pai = y;
        }
        transplantar(t, z, y);
        y->esq = z->esq;
        y->esq->pai = y;
        y->cor = z->cor;
    }

    free(z);

    // Só remover um nó PRETO quebra a propriedade 5.
    if (cor_original == PRETO) {
        corrigir_remocao(t, x, pai_x);
    }
}
