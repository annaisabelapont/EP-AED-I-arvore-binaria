#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

typedef struct no {
    int chave;
    struct no* esq;
    struct no* dir;
} No;

No* criarNo (int chave) {
    No* no = (No*) malloc(sizeof(No));
    no->chave = chave;
    no->esq = NULL;
    no->dir = NULL;
    return no;
}

// retorna o endereço do nó inserido
No* inserir (No** raiz, int chave) {
    if (*raiz == NULL) {
        *raiz = criarNo(chave);
        return *raiz;
    }

    // inserir na subarvore da esquerda
    if (chave < (*raiz)->chave)
        return inserir (&(*raiz)->esq, chave);
    
    // inserir na subarvore da direita
    else if (chave > (*raiz)->chave) 
        return inserir (&(*raiz)->dir, chave);

    return NULL; // nao add chaves repetidas 
}

No* buscar (No* raiz, int chave) {
    if (raiz == NULL) return NULL;

    if (chave < raiz->chave) {
        return buscar(raiz->esq, chave);
    }

    if (chave > raiz->chave) {
        return buscar(raiz->dir, chave);
    }

    return raiz;
}

No* buscarNoEPai (No* raiz, int chave, No** pai) {
    No* p = raiz;
    *pai = NULL;

    while (p != NULL) {
        if (p->chave == chave) return p;
        *pai = p;
        p = chave < p->chave ? p->esq : p->dir;
    }

    return NULL;
}

void atribuirFilhosAoAvo (No** raiz, No** pai, No* excluir, No* substituto) {
    if (*pai) {
        if ((*pai)->esq == excluir) (*pai)->esq = substituto;
        else (*pai)->dir = substituto;
    }
    else *raiz = substituto;
}

// se nao tiver filhos: so liberar direto
// se tiver 1 filho: substituir pelo filho
// se tiver 2 filhos: substituir pelo no mais a direita da sub-esq
bool excluir (No** raiz, int chave) {
    No* pai = NULL;
    No* noExcluir = buscarNoEPai(*raiz, chave, &pai);

    if (!noExcluir) return false;
    
    // tem 2 filhos
    if (noExcluir->esq && noExcluir->dir) {
        No* substituto = noExcluir->esq;
        No* paiSubstituto = noExcluir;

        while (substituto->dir != NULL) {
            paiSubstituto = substituto;
            substituto = substituto->dir;
        }

        if (paiSubstituto != noExcluir) paiSubstituto->dir = substituto->esq;

        if (substituto != noExcluir->esq) substituto->esq = noExcluir->esq;
        substituto->dir = noExcluir->dir;
        
        atribuirFilhosAoAvo(raiz, &pai, noExcluir, substituto);

    // tem so filho da esquerda
    } else if (noExcluir->esq) {
        atribuirFilhosAoAvo(raiz, &pai, noExcluir, noExcluir->esq);
    
    // tem so filho da direita
    } else if (noExcluir->dir) {
        atribuirFilhosAoAvo(raiz, &pai, noExcluir, noExcluir->dir);
    } else {
        atribuirFilhosAoAvo(raiz, &pai, noExcluir, NULL);
    }

    free(noExcluir);
    return true;
}

void imprimir (No* raiz) {
    if (raiz == NULL) return;

    printf("%d", raiz->chave); 
    printf("(");
    imprimir(raiz->esq);
    imprimir(raiz->dir);
    printf(")");
}

int main () {
    No* raiz = NULL; // arvore vazia

    inserir(&raiz, 50);    
    imprimir(raiz);
    printf("\n");
    
    inserir(&raiz, 50);
    imprimir(raiz);
    printf("\n");
    
    inserir(&raiz, 40);
    imprimir(raiz);
    printf("\n");
    
    inserir(&raiz, 60);
    imprimir(raiz);
    printf("\n");
    
    inserir(&raiz, 20);
    imprimir(raiz);
    printf("\n");

    inserir(&raiz, 30);
    imprimir(raiz);
    printf("\n");

    inserir(&raiz, 35);
    imprimir(raiz);
    printf("\n");

    inserir(&raiz, 19);
    imprimir(raiz);
    printf("\n");

    excluir(&raiz, 20);
    imprimir(raiz);
    printf("\n");

    excluir(&raiz, 50);
    imprimir(raiz);
    printf("\n");
}