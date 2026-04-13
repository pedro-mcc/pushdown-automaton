#include "AP.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Funções já definidas anteriormente...

void processar_transicao(AP* ap, char* linha);
AP* inicializar_automato(const char* nome_arquivo);

int main() {
    const char* nome_arquivo = "entrada.txt"; // Nome do arquivo de entrada
    AP* automato = inicializar_automato(nome_arquivo);

    if (automato != NULL) {
        // Inicializa a pilha corretamente
        Pilha* pilha = malloc(sizeof(Pilha));
        if (pilha == NULL) {
            perror("Erro ao alocar memoria para a pilha");
            desaloca_AP(automato);
            return 1;
        }
        inicializa_pilha(pilha);

        // Aqui você pode realizar outras operações com o autômato, como testar entradas
        // e verificar se são aceitas ou recusadas.
        // Exemplo:
        Estado* estadoInicial = automato->estado_inicial;
        char fita[] = "ab";
        resultado(automato, pilha, estadoInicial, fita, 0);

        // Libere recursos
        desaloca_AP(automato);
        desaloca_pilha(pilha);
    }

    return 0;
}

// Função para processar uma linha de transição
void processar_transicao(AP* ap, char* linha) {
    int inicioId, fimId;
    char leitura, desempilha, empilha;

    sscanf(linha, "%d, %c, %c, %c, %d", &inicioId, &leitura, &desempilha, &empilha, &fimId);

    // Cria a transição no autômato
    transicao(ap, inicioId, leitura, desempilha, empilha, fimId);
}

// Função para ler o arquivo de entrada e inicializar o autômato
AP* inicializar_automato(const char* nome_arquivo) {
    FILE* arquivo = fopen(nome_arquivo, "r");
    if (arquivo == NULL) {
        perror("Erro ao abrir o arquivo");
        return NULL;
    }

    AP* ap = NULL;
    int estadoInicial;
    int numEstadosFinais;
    int* estadosFinais = NULL;
    char linha[100];

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {
        if (strncmp(linha, "Estado Inicial:", 15) == 0) {
            sscanf(linha + 15, "%d", &estadoInicial);
        } else if (strncmp(linha, "Estado(s) Finais:", 17) == 0) {
            char* token = strtok(linha + 17, ", \n");
            numEstadosFinais = 0;
            estadosFinais = malloc(sizeof(int));

            while (token != NULL) {
                sscanf(token, "%d", &estadosFinais[numEstadosFinais]);
                numEstadosFinais++;
                estadosFinais = realloc(estadosFinais, sizeof(int) * (numEstadosFinais + 1));
                token = strtok(NULL, ", \n");
            }
        } else if (strncmp(linha, "Transicoes:", 11) == 0) {
            // Inicializa o autômato AP
            ap = inicializa_AP(ap, estadoInicial, estadosFinais, numEstadosFinais);

            // Processa as transições
            while (fgets(linha, sizeof(linha), arquivo) != NULL) {
                processar_transicao(ap, linha);
            }
        }
    }

    fclose(arquivo);
    free(estadosFinais);

    return ap;
}
