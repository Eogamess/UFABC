#include "ocorrencias.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>

void inicializa_ocorrencias(ListaOcorrencias *lista) {
    if(lista == NULL){
        return;
    }
    lista->inicio = malloc_safe(sizeof(NoOcorrencia));
    lista->inicio->linha = NULL;
    lista->inicio->prox = NULL;
    lista->inicio->quantidade = NULL;
    lista->fim = lista->inicio;
    /* TODO (obrigatorio): inicializar lista vazia na representacao escolhida. */
}

void registra_ocorrencia(ListaOcorrencias *lista, int linha) {
    if(lista->fim->linha == linha){
        lista->fim->quantidade += 1;
    }else{
        lista->fim->prox = malloc_safe(sizeof(NoOcorrencia));
        lista->fim = lista->fim->prox;
        lista->fim->linha = linha;
        lista->fim->prox = NULL;
        lista->fim->quantidade = 1; 
    }
    /* TODO (obrigatorio): criar no, ou incrementar a quantidade se
     * a ultima ocorrencia registrada ja for desta linha. */
}

int remove_ocorrencia(ListaOcorrencias *lista, int linha) {
    if (lista->inicio == lista->fim){
        return 0;
    }
    int ocorrencia_apagada = 0;
    NoOcorrencia *atual = lista->inicio;
    NoOcorrencia *depois = atual->prox; 
    while(depois != lista->fim && depois->linha != linha){
        atual = depois;
        depois = depois->prox;

    }if(depois->linha == linha){
        ocorrencia_apagada = depois->quantidade;
        if(depois->prox == NULL){
            lista->fim = atual;
        }
        atual->prox = depois->prox;
        free(depois);

    }
    return ocorrencia_apagada;
}
    
    /* TODO (BONUS): remover no da linha, liberar memoria e retornar
     * a quantidade removida (ou zero, se a linha nao existir). */


NoOcorrencia *primeira_ocorrencia(ListaOcorrencias *lista) {
    if (lista == NULL){
        return NULL;
    }
    NoOcorrencia * atual = lista->inicio->prox;
    while(atual != lista->fim &&  atual->linha != NULL){
        atual = atual->prox;
    }
    return atual;
    /* TODO (obrigatorio): retornar o primeiro no real, ou NULL.
     * O retorno NULL permite que imprime_ocorrencias funcione
     * mesmo enquanto a lista ainda nao foi implementada. */
}

void libera_ocorrencias(ListaOcorrencias *lista) {
    if(lista == NULL){
        return;
    }if (lista->inicio->prox == NULL){
        free(lista->inicio);

        free(lista);
        return;
    }
    NoOcorrencia *antes = lista->inicio;
    NoOcorrencia *depois = antes->prox;
    while(depois != NULL){
        free(antes);
        antes = depois;
        depois = depois->prox;
    }
    free(antes);
    return;
    /* TODO (obrigatorio): liberar todos os nos alocados. */
}
/**/
/* FORNECIDA: nao modificar. */
void imprime_ocorrencias(ListaOcorrencias *lista) {
    NoOcorrencia *p = primeira_ocorrencia(lista);

    if (p != NULL) {
        printf("L:%d (x%d)", p->linha, p->quantidade);
        p = p->prox;
    }

    while (p != NULL) {
        printf(" -> L:%d (x%d)", p->linha, p->quantidade);
        p = p->prox;
    }

    printf("\n");
}
