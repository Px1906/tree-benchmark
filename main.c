#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <sys/stat.h>
#include "avl.h"
#include "rb.h"

#define QTD(v) (int)(sizeof(v) / sizeof((v)[0]))

// ====================== CONFIGURAÇÃO ======================

const char *arvores[] = {"avl", "rb"};

const char *cenarios[] = {"crescente", "decrescente", "aleatorio"};

const int tamanhos_vetor[] = {1000, 2000, 5000, 10000, 20000, 50000, 100000, 200000, 500000, 1000000};

#define REPETICOES 50

// 1 = mede também a remoção de todas as chaves em ordem aleatória (bônus)
#define MEDIR_REMOCAO 1

// cenarios:   0 = crescente, 1 = decrescente, 2 = aleatorio
const int cenarios_a_rodar[] = {0, 1, 2};

// tamanhos:   0 = 1000,   1 = 2000,   2 = 5000,   3 = 10000,  4 = 20000,
//             5 = 50000,  6 = 100000, 7 = 200000, 8 = 500000, 9 = 1000000
const int tamanhos_a_rodar[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
// ==========================================================

// ---------------- Interface comum às duas árvores ----------------
// Permite que o mesmo código de medição rode a AVL e a Rubro-Negra.

typedef union {
    ArvoreAVL avl;
    ArvoreRB rb;
} Arvore;

typedef struct {
    void (*iniciar)(Arvore *);
    void (*liberar)(Arvore *);
    void (*inserir)(Arvore *, int);
    bool (*buscar)(const Arvore *, int);
    int  (*altura)(const Arvore *);
    long (*rotacoes)(const Arvore *);
    bool (*validar)(const Arvore *);
    void (*remover)(Arvore *, int);
} Operacoes;

static void avl_iniciar_(Arvore *t)               { avl_iniciar(&t->avl); }
static void avl_liberar_(Arvore *t)               { avl_liberar(&t->avl); }
static void avl_inserir_(Arvore *t, int c)        { avl_inserir(&t->avl, c); }
static bool avl_buscar_(const Arvore *t, int c)   { return avl_buscar(&t->avl, c); }
static int  avl_altura_(const Arvore *t)          { return avl_altura(&t->avl); }
static long avl_rotacoes_(const Arvore *t)        { return avl_rotacoes(&t->avl); }
static bool avl_validar_(const Arvore *t)         { return avl_validar(&t->avl); }
static void avl_remover_(Arvore *t, int c)        { avl_remover(&t->avl, c); }

static void rb_iniciar_(Arvore *t)                { rb_iniciar(&t->rb); }
static void rb_liberar_(Arvore *t)                { rb_liberar(&t->rb); }
static void rb_inserir_(Arvore *t, int c)         { rb_inserir(&t->rb, c); }
static bool rb_buscar_(const Arvore *t, int c)    { return rb_buscar(&t->rb, c); }
static int  rb_altura_(const Arvore *t)           { return rb_altura(&t->rb); }
static long rb_rotacoes_(const Arvore *t)         { return rb_rotacoes(&t->rb); }
static bool rb_validar_(const Arvore *t)          { return rb_validar(&t->rb); }
static void rb_remover_(Arvore *t, int c)         { rb_remover(&t->rb, c); }

// Mesma ordem de arvores[]
const Operacoes operacoes[] = {
    {avl_iniciar_, avl_liberar_, avl_inserir_, avl_buscar_, avl_altura_, avl_rotacoes_, avl_validar_, avl_remover_},
    {rb_iniciar_,  rb_liberar_,  rb_inserir_,  rb_buscar_,  rb_altura_,  rb_rotacoes_,  rb_validar_,  rb_remover_},
};

// ---------------- Geração das entradas ----------------

static void preencher_crescente(int *v, int n) {
    for (int k = 0; k < n; k++) {
        v[k] = k + 1;
    }
}

static void preencher_decrescente(int *v, int n) {
    for (int k = 0; k < n; k++) {
        v[k] = n - k;
    }
}

// Permutação aleatória de 1..n (Fisher-Yates): chaves distintas.
static void preencher_aleatorio(int *v, int n) {
    preencher_crescente(v, n);
    for (int k = n - 1; k > 0; k--) {
        int j = rand() % (k + 1);
        int tmp = v[k];
        v[k] = v[j];
        v[j] = tmp;
    }
}

static void preencher(int c, int *v, int n) {
    switch (c) {
    case 0:
        preencher_crescente(v, n);
        break;
    case 1:
        preencher_decrescente(v, n);
        break;
    case 2:
        preencher_aleatorio(v, n);
        break;
    default:
        break;
    }
}

// n chaves existentes (1..n) sorteadas com reposição.
static void preencher_buscas(int *v, int n) {
    for (int k = 0; k < n; k++) {
        v[k] = rand() % n + 1;
    }
}

// ---------------- Medição ----------------

static double agora(void) {
    struct timespec t;
    clock_gettime(CLOCK_MONOTONIC, &t);
    return t.tv_sec + t.tv_nsec / 1e9;
}

typedef struct {
    double tempo_construcao;
    double tempo_busca;
    int altura;
    long rotacoes;
    double tempo_remocao;
    long rotacoes_remocao;
} Medicao;

static void falhar(const char *arvore, const char *cenario, int n, int rep, const char *motivo) {
    fprintf(stderr, "ERRO: %s, %s, n = %d, repetição %d: %s\n", arvore, cenario, n, rep, motivo);
    exit(EXIT_FAILURE);
}

// Executa uma repetição completa para uma árvore. A validação e o cálculo da
// altura ficam sempre fora dos trechos cronometrados.
static Medicao executar(int a, int c, int n, int rep,
                        const int *chaves, const int *buscas, const int *remocoes) {
    const Operacoes *op = &operacoes[a];
    Medicao m = {0};
    Arvore t;
    double inicio;

    op->iniciar(&t);

    // Construção
    inicio = agora();
    for (int k = 0; k < n; k++) {
        op->inserir(&t, chaves[k]);
    }
    m.tempo_construcao = agora() - inicio;

    m.altura = op->altura(&t);
    m.rotacoes = op->rotacoes(&t);
    if (!op->validar(&t)) {
        falhar(arvores[a], cenarios[c], n, rep, "árvore inválida após a construção");
    }

    // Busca (o contador impede que as chamadas sejam descartadas pelo compilador
    // e confirma que todas as chaves foram encontradas)
    int encontradas = 0;
    inicio = agora();
    for (int k = 0; k < n; k++) {
        encontradas += op->buscar(&t, buscas[k]);
    }
    m.tempo_busca = agora() - inicio;

    if (encontradas != n) {
        falhar(arvores[a], cenarios[c], n, rep, "busca não encontrou uma chave existente");
    }

#if MEDIR_REMOCAO
    // Remoção de todas as chaves em ordem aleatória, em duas metades, para
    // validar a árvore no meio do processo sem incluir a validação no tempo.
    long rotacoes_antes = op->rotacoes(&t);
    int metade = n / 2;

    inicio = agora();
    for (int k = 0; k < metade; k++) {
        op->remover(&t, remocoes[k]);
    }
    m.tempo_remocao = agora() - inicio;

    if (!op->validar(&t)) {
        falhar(arvores[a], cenarios[c], n, rep, "árvore inválida após remover metade das chaves");
    }

    inicio = agora();
    for (int k = metade; k < n; k++) {
        op->remover(&t, remocoes[k]);
    }
    m.tempo_remocao += agora() - inicio;

    m.rotacoes_remocao = op->rotacoes(&t) - rotacoes_antes;
    if (!op->validar(&t) || op->altura(&t) != -1) {
        falhar(arvores[a], cenarios[c], n, rep, "árvore não ficou vazia e válida após as remoções");
    }
#else
    (void)remocoes;
#endif

    op->liberar(&t);
    return m;
}

int main(void) {
    mkdir("resultados", 0755);
    double inicio_total = agora();

    for (int ic = 0; ic < QTD(cenarios_a_rodar); ic++) {
        int c = cenarios_a_rodar[ic];
        for (int it = 0; it < QTD(tamanhos_a_rodar); it++) {
            int i = tamanhos_a_rodar[it];
            int n = tamanhos_vetor[i];

            int *chaves = malloc(n * sizeof(int));
            int *buscas = malloc(n * sizeof(int));
            int *remocoes = malloc(n * sizeof(int));
            if (!chaves || !buscas || !remocoes) {
                fprintf(stderr, "ERRO: memória insuficiente para n = %d\n", n);
                return EXIT_FAILURE;
            }

            // resultados/<arvore>/<cenario>/<n>.csv (mkdir cria um nível por vez)
            FILE *arquivos[QTD(arvores)];
            for (int a = 0; a < QTD(arvores); a++) {
                char pasta[96], nome[128];
                snprintf(pasta, sizeof(pasta), "resultados/%s", arvores[a]);
                mkdir(pasta, 0755);
                snprintf(pasta, sizeof(pasta), "resultados/%s/%s", arvores[a], cenarios[c]);
                mkdir(pasta, 0755);
                snprintf(nome, sizeof(nome), "%s/%07d.csv", pasta, n);
                arquivos[a] = fopen(nome, "w");
                if (!arquivos[a]) {
                    perror(nome);
                    return EXIT_FAILURE;
                }
                fprintf(arquivos[a], "arvore,cenario,n,repeticao,tempo_construcao_s,tempo_busca_s,"
                                     "altura,rotacoes,tempo_remocao_s,rotacoes_remocao\n");
            }

            double inicio_bloco = agora();
            for (int j = 0; j < REPETICOES; j++) {
                srand(j + 1);   // mesma entrada aleatória para as duas árvores
                preencher(c, chaves, n);
                preencher_buscas(buscas, n);
                preencher_aleatorio(remocoes, n);

                // As duas árvores recebem os mesmos vetores. A ordem de execução
                // alterna a cada repetição para não favorecer nenhuma delas
                // (cache, estado do alocador de memória).
                for (int k = 0; k < QTD(arvores); k++) {
                    int a = (j % 2 == 0) ? k : QTD(arvores) - 1 - k;
                    Medicao m = executar(a, c, n, j + 1, chaves, buscas, remocoes);
                    fprintf(arquivos[a], "%s,%s,%d,%d,%.9f,%.9f,%d,%ld,%.9f,%ld\n",
                            arvores[a], cenarios[c], n, j + 1,
                            m.tempo_construcao, m.tempo_busca, m.altura, m.rotacoes,
                            m.tempo_remocao, m.rotacoes_remocao);
                    fflush(arquivos[a]);
                }
            }

            for (int a = 0; a < QTD(arvores); a++) {
                fclose(arquivos[a]);
            }
            free(chaves);
            free(buscas);
            free(remocoes);

            fprintf(stderr, "%-11s n = %7d  ok  (%.1f s)\n", cenarios[c], n, agora() - inicio_bloco);
        }
    }

    fprintf(stderr, "Concluído em %.1f s. Resultados em resultados/\n", agora() - inicio_total);
    return 0;
}
