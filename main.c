#include <stdio.h>
#include <stdlib.h>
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

// cenarios:   0 = crescente, 1 = decrescente, 2 = aleatorio
const int cenarios_a_rodar[] = {0, 1, 2};

// tamanhos:   0 = 1000,   1 = 2000,   2 = 5000,   3 = 10000,  4 = 20000,
//             5 = 50000,  6 = 100000, 7 = 200000, 8 = 500000, 9 = 1000000
const int tamanhos_a_rodar[] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9};
// ==========================================================

// TODO:
//  - gerar o vetor de chaves (crescente, decrescente ou permutação aleatória nova a cada repetição)
//  - gerar o vetor de buscas (n chaves existentes sorteadas), igual para as duas árvores
//  - medir com clock_gettime(): tempo de construção e tempo de busca
//  - registrar altura e rotações após a construção
//  - validar fora da medição de tempo
//  - gravar os resultados em CSV em resultados/

int main(void) {
    (void)arvores; (void)cenarios; (void)tamanhos_vetor;
    (void)cenarios_a_rodar; (void)tamanhos_a_rodar;
    return 0;
}
