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

    no_pontuacao_t* raiz = *raiz_p;

    if (!raiz) { // inserir o no
        no_pontuacao_t* inserido = criar_no_pontuacao(jogador);
        *raiz_p = inserido;
        return inserido;
    };
    
    // inserir na 1a posicao da lista dos nos de pontuacao igual a da raiz
    if (jogador->pontuacao == raiz->jogador->pontuacao) {
        no_pontuacao_t* inserido = criar_no_pontuacao(jogador);

        inserido->meio = raiz->meio;
        raiz->meio = inserido;

        return inserido;
    }
    
    // inserir na sub esq
    else if (jogador->pontuacao < raiz->jogador->pontuacao)
        return inserir_no_pontuacao(&raiz->esquerda, jogador);
    
    // inserir na sub dir
    return inserir_no_pontuacao(&raiz->direita, jogador);
}

// retorna o no e atribui o valor do ponteiro de seu pai
// se o no estiver no meio de irmãos, retorna o irmao da esquerda
static no_pontuacao_t* busca_pontuacao_com_pai_ou_irmao (no_pontuacao_t *raiz, no_pontuacao_t** pai, jogador_t *jogador) {
    if (!pai) return NULL;

    if (!raiz || !jogador || !raiz->jogador) {
        *pai = NULL;
        return NULL;
    }
    
    if (jogador->pontuacao == raiz->jogador->pontuacao) {
        int nome_comp = strcmp(jogador->nome, raiz->jogador->nome);

        // achou o nó da pontuação do jogador
        if (nome_comp == 0)  return raiz;

        // se a pontuacao atual nao e do jogador, procura-lo nos irmãos
        *pai = raiz; // neste caso o nome + apropriado seria "irmao que vem antes na lista" = raiz
        return busca_pontuacao_com_pai_ou_irmao(&raiz->meio, pai, jogador);

    } else if (jogador->pontuacao < raiz->jogador->pontuacao) {
        *pai = raiz;
        return busca_pontuacao_com_pai_ou_irmao(&raiz->esquerda, pai, jogador);
    }
    
    *pai = raiz;
    return busca_pontuacao_com_pai_ou_irmao(&raiz->direita, pai, jogador);
}

static no_pontuacao_t* busca_no_pontuacao (no_pontuacao_t *raiz, jogador_t *jogador) {
    if (!raiz || !jogador || !raiz->jogador)  return NULL;
    
    
    if (jogador->pontuacao == raiz->jogador->pontuacao){
        int nome_comp = strcmp(jogador->nome, raiz->jogador->nome);
        return nome_comp == 0 ? raiz : busca_no_pontuacao(&raiz->meio, jogador);
    }

    else if (jogador->pontuacao < raiz->jogador->pontuacao) 
        return busca_no_pontuacao(&raiz->esquerda, jogador);
    
    return busca_no_pontuacao(&raiz->direita, jogador);
}

// n = nenhum ; e = esquerda ; d = direita ; m = meio (irmaos)
static char pontuacao_eh_filha_de_que_direcao (no_pontuacao_t* pai_ou_irmao, no_pontuacao_t* filho) {
    if (!pai_ou_irmao) return 'n';

    if (pai_ou_irmao->esquerda == filho) return 'e';
    if (pai_ou_irmao->direita == filho) return 'd';
    if (pai_ou_irmao->meio == filho) return 'm';

    return 'n';
}

static void atribuir_filhos_ao_pai_do_excluido (no_pontuacao_t** raiz_arvore, no_pontuacao_t* pai, no_pontuacao_t* novo_filho, char direcao) {
    if(pai) {
        if (direcao == 'e') pai->esquerda = novo_filho;
        else if (direcao == 'd') pai->direita = novo_filho;
    }
    else *raiz_arvore = novo_filho;
}

static bool remover_no_pontuacao(no_pontuacao_t **raiz_p, jogador_t *jogador) {
    if (!raiz_p || !(*raiz_p)) return false;

    no_pontuacao_t* raiz = *raiz_p;

    no_pontuacao_t* paiOuIrmao = NULL;
    no_pontuacao_t* no_exc = busca_pontuacao_com_pai_ou_irmao(raiz, &paiOuIrmao, jogador);

    if (!no_exc) return false;

    char direcaoFilhoEmRelacaoAoPai = pontuacao_eh_filha_de_que_direcao(paiOuIrmao, no_exc);

    // no a ser excluido esta no meio de uma lista dos ponteiros *meio
    if (direcaoFilhoEmRelacaoAoPai == 'm') {
        paiOuIrmao->meio = no_exc->meio;
        free(no_exc);
        return true;
    }

    // no a ser excluido tem uma cadeia de empatados a ele
    if (no_exc->meio) {
        no_pontuacao_t* primeiro_no_meio = no_exc->meio;
        primeiro_no_meio->esquerda = no_exc->esquerda;
        primeiro_no_meio->direita = no_exc->direita;

        atribuir_filhos_ao_pai_do_excluido(raiz_p, paiOuIrmao, primeiro_no_meio, direcaoFilhoEmRelacaoAoPai);

        free(no_exc);
        return true;
    }

    // verificar se é o caso de exclusao de 1 filho
    if (no_exc->esquerda && !no_exc->direita) {
        no_pontuacao_t* filho_esq = no_exc->esquerda;
        atribuir_filhos_ao_pai_do_excluido(raiz_p, paiOuIrmao, filho_esq, direcaoFilhoEmRelacaoAoPai);

    } else if (!no_exc->esquerda && no_exc->direita) {
        no_pontuacao_t* filho_dir = no_exc->direita;
        atribuir_filhos_ao_pai_do_excluido(raiz_p, paiOuIrmao, filho_dir, direcaoFilhoEmRelacaoAoPai);
    }    
    // caso de 2 filhos: achar substituto (o mais a esquerda da sub-dir)
    else if (no_exc->esquerda && no_exc->direita) {
        // 1.1. achar o filho mais a esquerda da sub dir
        no_pontuacao_t* p = no_exc->direita;
        no_pontuacao_t* pai_p = no_exc;

        while (p->esquerda) {
            pai_p = p;
            p = p->esquerda;
        }

        if (p->direita && pai_p) pai_p->esquerda = p->direita;

        p->esquerda = no_exc->esquerda;
        p->direita = no_exc->direita;
    
        atribuir_filhos_ao_pai_do_excluido(raiz_p, paiOuIrmao, p, direcaoFilhoEmRelacaoAoPai);
    }
    // no removido nao tem filhos
    else
        atribuir_filhos_ao_pai_do_excluido(raiz_p, paiOuIrmao, NULL, direcaoFilhoEmRelacaoAoPai);

    free(no_exc);
    return true;
}

void imprimir_posicao (int posicao, no_pontuacao_t* p) {
    if (p) {
        printf("%d) %s - %d\n", posicao, p->jogador->nome, p->jogador->pontuacao);
    }
}

void imprimir_em_ordem (no_pontuacao_t* raiz, int k, int* count) {
    if (!raiz || !count || *count >= k) return;

    /* imprimir em-ordem:
        1. subarvore direita
        2. raiz => imprimir posição; count++
        3. subarvore esquerda */

    imprimir_em_ordem(raiz->direita, k, count);
    
    if (*count + 1 <= k) { 
        (*count) += 1;
        imprimir_posicao(*count, raiz);
        
        // imprimir pontuacoes empatadas
        no_pontuacao_t* no_empatado = raiz;
        while (no_empatado->meio) {
            no_empatado = no_empatado->meio;
            imprimir_posicao(*count, no_empatado);
        }
    }
    
    if (*count < k)
        imprimir_em_ordem(raiz->esquerda, k, count);
}

int count_nos (no_pontuacao_t* raiz) {
    if (!raiz) return 0;

    int esquerda = count_nos(raiz->esquerda);
    int direita = count_nos(raiz->direita);

    return 1 + esquerda + direita;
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
    if (!ranking || !ranking->raiz_nome || !ranking->raiz_pontuacao) return;

    // buscar jogador na arvore de nomes
    jogador_t* jogador = buscar_nome_jogador(ranking->raiz_nome, nome);
    
    // se nao existir, criar jogador, cadastrar na arvore de nomes e cadastrar a pontuacao
    if (!jogador) {
        jogador_t* jogador_inserido = criar_jogador(nome, pontos);

        no_nome_t* nome_inserido = inserir_no_nome(&ranking->raiz_nome, jogador_inserido);

        no_pontuacao_t* pontuacao_inserida = inserir_no_pontuacao(&ranking->raiz_pontuacao, jogador_inserido);
    } 
    // se existir, remover a pontuacao atual e registrar a nova
    else {
        bool removeu = remover_no_pontuacao(&ranking->raiz_pontuacao, jogador);

        if (removeu) {
            no_pontuacao_t* inserido = inserir_no_pontuacao(&ranking->raiz_pontuacao, jogador);
        }
    }
}

void listar_top_k(ranking_t *ranking, int k) {
    if (!ranking || !ranking->raiz_pontuacao || k <= 0) return;

    int zero = 0; int *count = &zero;

    imprimir_em_ordem(ranking->raiz_pontuacao, k, count);
}

int consultar_posicao_jogador(ranking_t *ranking, const char *nome) {
    if (!ranking || !ranking->raiz_nome || !ranking->raiz_pontuacao) return -1;

    // buscar o nó de nome para obter os dados do jogador
    jogador_t* jogador = buscar_nome_jogador(ranking->raiz_nome, nome);
    
    if (!jogador) return -1;

    // usar a struct de jogador para achar o no de pontuacao do jogador
    no_pontuacao_t* no_pontuacao = busca_no_pontuacao(ranking->raiz_pontuacao, jogador);

    if (!no_pontuacao) return -1;

    // retornar quantos nos tem na subarvore da direita (de nos de pontuacao maior a do jogador)
    return count_nos(no_pontuacao->direita);
}
