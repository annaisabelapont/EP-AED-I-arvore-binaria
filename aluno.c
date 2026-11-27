#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "estrutura.h"

/*
typedef struct jogador { // INFORMAÇÕES DE CADA JOGADOR
    char nome[TAM_NOME]; // 50
    int pontuacao;
} jogador_t;

typedef struct no_pontuacao { // NÓ DA ABB DE PONTUAÇÃO
    jogador_t *jogador;
    void *dados_auxiliares;
    struct no_pontuacao *esquerda;
    struct no_pontuacao *meio;
    struct no_pontuacao *direita;
} no_pontuacao_t;

typedef struct no_nome { // NÓ DA ÁRVORE DE NOMES
    jogador_t *jogador;
    void *dados_auxiliares;
    struct no_nome *esquerda;
    struct no_nome *direita;
} no_nome_t;


typedef struct ranking { // RANKING -> CONECTA ÁRVORE DE PONTUAÇÃO COM NOMES
    no_pontuacao_t *raiz_pontuacao;
    no_nome_t *raiz_nome;
    int total_jogadores;
} ranking_t;
*/

/*
 * Numero USP: 17878821
 *
 * ============================================================
 *  ESTE E O UNICO ARQUIVO QUE VOCE DEVE MODIFICAR E ENTREGAR.
 *
 *  Implemente aqui o ranking: uma ARVORE DE PONTUACAO (ABB com
 *  ponteiro "meio" para os empatados) e uma ARVORE DE NOMES (ABB
 *  para achar um jogador pelo nome).
 *
 *  Ao criar um no, inicialize seu campo dados_auxiliares com NULL. Esse
 *  campo e opcional e existe apenas para extensoes de bonus.
 * ============================================================
 */

/* ---------- funcoes auxiliares (escreva as que precisar aqui) ---------- */

static no_pontuacao_t* criar_no_pontuacao(jogador_t *jogador) {
    no_pontuacao_t* no = (no_pontuacao_t*) malloc(sizeof(no_pontuacao_t));

    no->jogador = jogador;
    no->dados_auxiliares = NULL;
    no->esquerda = NULL;
    no->direita = NULL;
    no->meio = NULL;

    return no;
}

static no_nome_t* criar_no_nome(jogador_t *jogador) {
    no_nome_t* no = (no_nome_t*) malloc(sizeof(no_nome_t));

    no->jogador = jogador;
    no->dados_auxiliares = NULL;
    no->esquerda = NULL;
    no->direita = NULL;

    return no;
}

static jogador_t* criar_jogador(char nome[50], int pontuacao) {
    jogador_t* jogador = (jogador_t*) malloc(sizeof(jogador_t));

    strcpy(jogador->nome, nome);
    jogador->pontuacao = pontuacao;

    return jogador;
}

static jogador_t *buscar_nome_jogador(no_nome_t *raiz, const char *nome) {
    if (!raiz || !raiz->jogador) return NULL;

    // 1o ve se a raiz atual é a procurada...
    int comp = strcomp(nome, raiz->jogador->nome);

    if (comp == 0) return raiz->jogador;

    // dps usa a busca binaria por ordem alfabetica (se trata de uma abb)
    return buscar_nome_jogador(comp < 0 ? raiz->esquerda : raiz->direita, nome);
}

static no_nome_t *inserir_no_nome(no_nome_t **raiz_p, jogador_t *jogador) {
    if (!raiz_p) return NULL;

    no_nome_t* raiz = *raiz_p;

    if (!raiz) {
        // inserir nome
        no_nome_t* inserido = criar_no_nome(jogador);
        *raiz_p = inserido;
        return inserido;
    }

    int comp = strcmp(jogador->nome, raiz->jogador->nome);

    if (comp < 0) {
        return inserir_no_nome(&raiz->esquerda, jogador);
    } else if (comp > 0) {
        return inserir_no_nome(&raiz->direita, jogador);
    }
    return NULL; // sem nomes repetidos!
}

static no_pontuacao_t *inserir_no_pontuacao(no_pontuacao_t **raiz_p, jogador_t *jogador) {
    if (!raiz_p) return NULL;

    int* raiz = *raiz_p;

    if (!raiz) {
        // inserir o no
        no_pontuacao_t* inserido = criar_no_pontuacao(jogador);
        *raiz_p = inserido;
        return inserido;
    };

    if (pontos == raiz->jogador->pontuacao) {
        // inserir no meio da raiz
        return inserir_no_pontuacao(&raiz->meio, jogador);
    }
    else if (pontos < raiz->jogador->pontuacao) {
        // inserir na sub esq
        return inserir_no_pontuacao(&raiz->esquerda, jogador);
    }

    // inserir na sub dir
    return inserir_no_pontuacao(&raiz->direita, jogador);
}

static bool *remover_no_pontuacao(no_pontuacao_t **raiz_p, jogador_t *jogador) {
    if (!raiz_p || !(*raiz_p)) return false;

    no_pontuacao_t* raiz = *raiz_p;

    int nome_comp = strcmp(jogador->nome, raiz->jogador->nome);

    if (jogador->pontuacao == raiz->jogador->pontuacao) {
        // remover a pontuacao do jogador
        if (nome_comp == 0) {
            // anterior->meio = raiz->meio
            // ou atribuir o valor de raiz->meio a raiz... ver se isso eh viavel

            free(raiz);

            return true;
        } 
            
        //se a pontuacao atual nao e do jogador, procura-lo p remover a pontuacao dele
        return remover_no_pontuacao(&raiz->meio, jogador);
    }
    else if (jogador->pontuacao < raiz->jogador->pontuacao) {
        return remover_no_pontuacao(&raiz->esquerda, jogador);
    }
    
    return remover_no_pontuacao(&raiz->direita, jogador);
}

/* ---------- funcoes da interface (obrigatorias) ---------- */

ranking_t *criar_ranking(void) {
    ranking_t* rank = (ranking_t*) malloc (sizeof(ranking_t));

    if (rank) {
        rank->raiz_pontuacao = NULL;
        rank->raiz_nome = NULL;
        rank->total_jogadores = 0;
    }

    return rank;
}

void inserir_pontuacao(ranking_t *ranking, const char *nome, int pontos) {
    /*
     * TODO:
     *  1. Procure o jogador na arvore de nomes.
     *  2. Se existir: remova-o da arvore de pontuacao usando a pontuacao
     *     antiga, substitua-a por 'pontos' e reinsira-o. A arvore de nomes
     *     nao muda; o jogador fica no inicio do grupo da nova pontuacao.
     *  3. Se nao existir: crie UM jogador_t e insira-o nas duas arvores
     *     (os nos das duas arvores apontam para o mesmo jogador_t).
     *
     * Ao remover um no com dois filhos, use o sucessor em ordem: o no mais
     * a esquerda da subarvore direita.
     */

    if (!ranking || !ranking->raiz_nome || !ranking->raiz_pontuacao) return;

    // buscar na arvore de nomes:
    jogador_t* jogador = buscar_nome_jogador(ranking->raiz_nome, nome);
    
    // se nao existir, criar jogador, cadastrar na arvore de nomes e cadastrar a pontuacao
    if (!jogador) {
        jogador_t* jogador_inserido = criar_jogador(nome, pontos);

        no_nome_t* nome_inserido = inserir_no_nome(&ranking->raiz_nome, jogador_inserido);

        no_pontuacao_t* pontuacao_inserida = inserir_no_pontuacao(&raiz->raiz_pontuacao, jogador_inserido);
    } 

    // se existir, remover a pontuacao atual e registrar a nova
    else {
        no_pontuacao_t* removido = remover_no_pontuacao(raiz->raiz_pontuacao, jogador);

        no_pontuacao_t* inserido = inserir_no_pontuacao(raiz->raiz_pontuacao, jogador);
    }
}

void listar_top_k(ranking_t *ranking, int k) {
    /*
     * TODO: percorra os grupos da maior para a menor pontuacao e imprima
     * todos os jogadores que ocupam as posicoes de 1 a k, incluindo todos
     * os empatados na ultima posicao. k e numero de posicoes, nao de nomes.
     * Use o formato
     *   "<posicao>) <nome> - <pontuacao>"
     * Lembre que jogadores empatados (cadeia "meio") tem a mesma posicao.
     */
}

int consultar_posicao_jogador(ranking_t *ranking, const char *nome) {
    /*
     * TODO: use a arvore de nomes para achar o jogador e depois
     * determine a posicao dele (1 + grupos com pontuacao distinta e
     * estritamente maior). Retorne -1 se o jogador nao existir.
     */
    return -1;
}
