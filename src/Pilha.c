#include <stdio.h>
#include <stdlib.h>
#include "Pilha.h"

void inicializa_pilha(Pilha *p) {
    p->topo = -1;
    p->capacidade = 1;
    p->dados = malloc(sizeof(char) * p->capacidade);
}

int pilha_vazia(Pilha p) {
    return p.topo == -1;
}

int pilha_cheia(Pilha p) {
    return p.topo == p.capacidade - 1;
}

int empilha(Pilha *p, char info) {
    if (info == 'E') {
        return 0;
    }

    if (pilha_cheia(*p)) {
        p->capacidade += 1;
        p->dados = realloc(p->dados, sizeof(char) * p->capacidade);
    }

    p->topo++;
    p->dados[p->topo] = info;
    return 1; // Sucesso
}

int desempilha(Pilha *p, char *info) {
    if (pilha_vazia(*p)) {
        return ERRO_PILHA_VAZIA;
    }

	p->topo--;
    *info = p->dados[p->topo];
    return 1; // Sucesso
}

int le_topo(Pilha p, char *info) {
    if (pilha_vazia(p)) {
        return ERRO_PILHA_VAZIA;
    }

    *info = p.dados[p.topo];
    return 1; // Sucesso
}

void mostra_pilha(Pilha p) {
    if (pilha_vazia(p)) {
        printf("Pilha vazia!\n");
    } else {
        printf("Dados da Pilha:\n");
        for (int i = 0; i <= p.topo; i++) {
            printf("%c\n", p.dados[i]);
        }
    }
}

int desaloca_pilha(Pilha* pilha) {
    if (pilha == NULL) return 1;
    free(pilha->dados);
    free(pilha);
}
