#include "AP.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

AP* inicializa_AP(AP* ap, int id_estado_inicial, int* id_estados_finais, int num_estados_finais){
    printf("Inicializando AP...\n");
    ap = malloc(sizeof(AP));
    ap->quant_estados = 1;
    ap->estados = malloc(sizeof(Estado*));
    
    ap->estado_inicial = criarEstado(id_estado_inicial);
    ap->estados[0] = ap->estado_inicial;

    printf("Estado %d inicial criado\n", id_estado_inicial);

    ap->estados_finais = malloc(sizeof(Estado*) * num_estados_finais);
    ap->quant_estados_finais = num_estados_finais;
    for(int i = 0; i < num_estados_finais; i++){
        ap->estados_finais[i] = criarEstado(id_estados_finais[i]);
        ap->estados = realloc(ap->estados, sizeof(Estado*) * (ap->quant_estados + 1));
        ap->estados[ap->quant_estados] = ap->estados_finais[i];
        ap->quant_estados++;
    }

    for(int i = 0; i < num_estados_finais; i++){
        printf("Estado %d final criado\n", id_estados_finais[i]);
    }

    printf("AP inicializado com sucesso.\n");
    return ap;
}

Estado* criarEstado(int id){
    Estado* estado = malloc(sizeof(Estado));
    estado->estadoId = id;
    estado->quant_transicoes = 0;
    estado->dados_transicao = NULL;
    estado->estados_transicao = NULL;
    return estado;
}

void criarTransicao(AP* ap, Estado* inicio, int inicioId, char leitura, char desempilha, char empilha, int fimId, Estado* fim){
    printf("Criando transicao para o estado %d...\n", inicioId);
    inicio->quant_transicoes++;
    inicio->dados_transicao = realloc(inicio->dados_transicao, sizeof(Transicao*) * inicio->quant_transicoes);
    inicio->estados_transicao = realloc(inicio->estados_transicao, sizeof(Estado*) * inicio->quant_transicoes);
    Transicao* transicao = malloc(sizeof(Transicao));
    transicao->inicioId = inicioId;
    transicao->leitura = leitura;
    transicao->desempilha = desempilha;
    transicao->empilha = empilha;
    transicao->fimId = fimId;
    inicio->dados_transicao[inicio->quant_transicoes - 1] = transicao;
    inicio->estados_transicao[inicio->quant_transicoes - 1] = fim;
    printf("Transicao criada para o estado %d.\n", inicioId);
}

Estado* transicao(AP* ap, int inicioId, char leitura, char desempilha, char empilha, int fimId){
    printf("Iniciando transicao do estado %d para o estado %d\n", inicioId, fimId);

    Estado* inicio = estadoExiste(ap, inicioId);
    if (inicio == NULL) {
        ap->quant_estados++;
        ap->estados = realloc(ap->estados, sizeof(Estado*) * ap->quant_estados);
        inicio = criarEstado(inicioId);
        ap->estados[ap->quant_estados - 1] = inicio;
        printf("Estado %d criado\n", inicioId);
    }

    Estado* fim = estadoExiste(ap, fimId);
    if (fim == NULL) {
        ap->quant_estados++;
        ap->estados = realloc(ap->estados, sizeof(Estado*) * ap->quant_estados);
        fim = criarEstado(fimId);
        ap->estados[ap->quant_estados - 1] = fim;
        printf("Estado %d criado\n", fimId);
    }

    criarTransicao(ap, inicio, inicioId, leitura, desempilha, empilha, fimId, fim);

    printf("Transicao do estado %d para o estado %d finalizada.\n", inicioId, fimId);
}

Estado* estadoExiste(AP* ap, int estadoId){
    for (int i = 0; i < ap->quant_estados; i++) {
        if (ap->estados[i]->estadoId == estadoId) {
            return ap->estados[i];
        }
    }
    return NULL;
}

Estado* estadoFinal(AP* ap, int estadoId){
    for (int i = 0; i < ap->quant_estados_finais; i++) {
        if (ap->estados[i]->estadoId == estadoId) {
            return ap->estados[i];
        }
    }
    return NULL;
}

Pilha* copia_pilha(Pilha* p) {
    Pilha* pilha = malloc(sizeof(Pilha));
    pilha->topo = p->topo;
    pilha->capacidade = p->capacidade;
    pilha->dados = malloc(sizeof(char) * p->capacidade);
    memcpy(pilha->dados, p->dados, sizeof(char) * p->capacidade);
    return pilha;
}

Estado* lerFita(AP* ap, Pilha* p, Estado* estado, char* fita, int i){
    printf("Lendo fita para o estado %d...\n", estado->estadoId);

    Pilha* pilha = copia_pilha(p);

    while(fita[i] != '\0'){
        printf("Analisando caractere '%c' na posicao %d...\n", fita[i], i);

        int transicao_encontrada = 0;

        for(int j = 0; j < estado->quant_transicoes; j++){
            // Verificar transicao aceita
            if((estado->dados_transicao[j]->leitura == fita[i] || estado->dados_transicao[j]->leitura == 'E') &&
               (estado->dados_transicao[j]->desempilha == 'E' || (pilha->topo > 0 && estado->dados_transicao[j]->desempilha == pilha->dados[pilha->topo - 1]))) {
                printf("Transicao encontrada para o caractere '%c'\n", fita[i]);
                Estado* transicao = estado->estados_transicao[j];

                Pilha* nova_pilha = copia_pilha(pilha);
                if (estado->dados_transicao[j]->empilha != 'E') {
                    printf("Empilhando '%c'\n", estado->dados_transicao[j]->empilha);
                    empilha(nova_pilha, estado->dados_transicao[j]->empilha);
                }

                if (estado->dados_transicao[j]->desempilha != 'E') {
                    char valor_desempilhado;
                    printf("Desempilhando '%c'\n", estado->dados_transicao[j]->desempilha);
                    desempilha(nova_pilha, &valor_desempilhado);
                }

                transicao_encontrada = 1;
                
                if (estado->dados_transicao[j]->leitura != 'E') {
                    Estado* resultado = lerFita(ap, nova_pilha, transicao, fita, i + 1);
                    if (resultado != NULL) {
                        desaloca_pilha(nova_pilha);
                        return resultado;
                    }
                } else {
                    Estado* resultado = lerFita(ap, nova_pilha, transicao, fita, i);
                    if (resultado != NULL) {
                        desaloca_pilha(nova_pilha);
                        return resultado;
                    }
                }
                desaloca_pilha(nova_pilha);
            }
        }

        if (!transicao_encontrada) {
            break;
        }
    }

    if(fita[i] == '\0'){
        printf("Fim da fita alcancado. Verificando condicoes finais...\n");

        for(int j = 0; j < estado->quant_transicoes; j++){
            if(estado->dados_transicao[j]->leitura == '?' && 
                estado->dados_transicao[j]->desempilha == '?' && 
                estado->dados_transicao[j]->empilha == 'E'){
                if(pilha_vazia(*pilha)){
                    printf("Condicao final aceita. Estado final encontrado.\n");
                    desaloca_pilha(pilha);
                    return estado;
                }
            }
        }
    }

    printf("Estado %d nao aceita a fita nessa posicao.\n", estado->estadoId);
    desaloca_pilha(pilha);
    return NULL;
}

void resultado(AP* ap, Pilha* p, Estado* estado, char* fita, int i){
    if(lerFita(ap, p, estado, fita, i) != NULL){
        printf("Aceita\n");
    }else{
        printf("Recusa\n");
    }
}

void desaloca_transicoes(Estado* estado) {
    if (estado == NULL) return;

    for (int i = 0; i < estado->quant_transicoes; i++) {
        Transicao* transicao = estado->dados_transicao[i];
        free(transicao);
    }

    free(estado->dados_transicao);
    free(estado->estados_transicao);
    free(estado);
}

void desaloca_AP(AP* ap){
    if (ap == NULL) return;

    // Desaloca estados finais
    for (int i = 0; i < ap->quant_estados_finais; i++) {
        Estado* estado_final = ap->estados_finais[i];
        desaloca_transicoes(estado_final);
    }
    free(ap->estados_finais);

    // Desaloca estados (incluindo estado inicial)
    for (int i = 0; i < ap->quant_estados; i++) {
        Estado* estado = ap->estados[i];
        desaloca_transicoes(estado);
    }
    free(ap->estados);

    free(ap);
}