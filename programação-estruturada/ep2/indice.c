#include "indice.h"
#include "ocorrencias.h"
#include "utils.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void inicializa_indice(Indice *indice) {
    indice->entradas = NULL;
    indice->n = 0;
    indice->capacidade = 0;
    /* TODO (obrigatorio): inicializar os campos de um indice vazio. */
}

int busca_palavra(Indice *indice, char *palavra) {
    for(int i = 0; i < indice->n; i++){
        if (!(strcmp(palavra, indice->entradas[i].palavra))){
            return i;
        }
    }
    /* TODO (obrigatorio): buscar com strcmp e devolver posicao ou -1. */
    return -1; /* Stub: nenhuma palavra e encontrada por enquanto. */
}

void insere_palavra(Indice *indice, char *palavra, int linha) {
    if(indice == NULL){
        inicializa_indice(indice);
    }
    if( indice->n == indice->capacidade){
            indice->entradas = realloc_safe(indice->entradas, 2 * sizeof(indice->entradas));
            indice->capacidade = 2 * indice->capacidade;   
        }
    int i = busca_palavra(indice, palavra );
    if (i >= 0){
    indice->entradas[i].frequencia += 1;
    registra_ocorrencia(indice->entradas[i].ocorrencias.inicio, linha);
        
    }else{
        if(indice->entradas == NULL){
        indice->capacidade = 5;
        indice->n = 1;
        indice->entradas = malloc_safe(sizeof(Entrada));
        indice->entradas[0].frequencia = 1;
        indice->entradas[0].palavra = palavra;
        inicializa_ocorrencias(indice->entradas->ocorrencias.inicio);
        registra_ocorrencia(indice->entradas[0].ocorrencias.inicio, linha);
        }else {
            indice->entradas[indice->n].frequencia = 1;
            indice->entradas[indice->n].palavra = palavra;
            inicializa_ocorrencias(indice->entradas[indice->n].ocorrencias.inicio);
            registra_ocorrencia(indice->entradas[indice->n].ocorrencias.inicio, linha);
            indice->n += 1;            

        }
       
    }
    /* TODO (obrigatorio): inserir/atualizar a palavra e sua frequencia.
     * Redimensionar o vetor de entradas quando necessario.
     * Depois, integrar com inicializa_ocorrencias/registra_ocorrencia.
     * A palavra deve ser copiada para memoria pertencente ao indice. */
}

/* FORNECIDA: nao modificar. */
void imprime_indice(Indice *indice) {
    for (int i = 0; i < indice->n; i++) {
        Entrada *ent = &indice->entradas[i];
        printf("[%s]: %d ocorrencias \n", ent->palavra, ent->frequencia);
        printf("\t");
        imprime_ocorrencias(&ent->ocorrencias);
    }
}

void libera_indice(Indice *indice) {
    /* TODO (obrigatorio): liberar cada palavra, cada lista e o vetor. */
    (void)indice;
}

void remove_linha(Indice *indice, int linha) {
    /* TODO (BONUS): remover a linha de todas as listas; atualizar as
     * frequencias e eliminar entradas com frequencia zero.
     * Cuidado ao percorrer o vetor enquanto remove elementos dele. */
    (void)indice;
    (void)linha;
}
