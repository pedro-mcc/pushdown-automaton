#include "Pilha.h"

typedef struct transicao{
    int inicioId;
    char leitura;
    char desempilha;
    char empilha;
    int fimId;
}Transicao;

typedef struct estado{
    int estadoId;
    int quant_transicoes;
    struct transicao** dados_transicao;
    struct estado** estados_transicao;
} Estado;

typedef struct ap{
    int quant_estados;
    int quant_estados_finais;
    struct estado* estado_inicial;
    struct estado** estados_finais;
    struct estado** estados;
} AP;

AP* inicializa_AP(AP* ap, int id_estado_inicial, int* id_estados_finais, int num_estados_finais);
Estado* criarEstado(int id);
void criarTransicao(AP* ap, Estado* inicio, int inicioId, char leitura, char desempilha, char empilha, int fimId, Estado* fim);
Estado* transicao(AP* ap, int inicioId, char leitura, char desempilha, char empilha, int fimId);
Estado* estadoExiste(AP* ap, int estadoId);
Estado* estadoFinal(AP* ap, int estadoId);
void resultado(AP* ap, Pilha* p, Estado* estado, char* fita, int i);
void desaloca_transicoes(Estado* estado);
void desaloca_AP(AP* ap);