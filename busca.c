#include "busca.h"

void percorrerAND(NoABB* atual, NoABB* maior, int *encontrados){
    if (atual == NULL)
    {
        return;
    }

    NoABB* encontrado = buscarDocumento(maior, atual->doc_id);

    if (encontrado != NULL)
    {
        int soma = atual->frequencia + encontrado->frequencia;
        printf("Documento %d: %d ocorrencias no total\n", atual->doc_id, soma);
        (*encontrados)++;
    }
    
    percorrerAND(atual->esq, maior, encontrados);
    percorrerAND(atual->dir, maior, encontrados);
    
}

void buscarAND(NoABB* abb1, NoABB* abb2){
    NoABB *menor;
    NoABB *maior;
    if (contarNos(abb1) < contarNos(abb2))
    {
        menor = abb1;
        maior = abb2;
    }
    else{
        menor = abb2;
        maior = abb1;
    }

    int encontrados = 0;

    percorrerAND(menor, maior, &encontrados);

    if (encontrados == 0)
    {
        printf("Não existe nenhum documento que contenha essas duas palavras simultaneamente");
    }
    
    
}

