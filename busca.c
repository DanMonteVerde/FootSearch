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

char* carregarDocumento(const char* caminho) {
    FILE *arquivo = fopen(caminho, "r");

    if (arquivo == NULL) {
        return NULL;
    }

    fseek(arquivo, 0, SEEK_END);
    long tamanho = ftell(arquivo);
    rewind(arquivo);

    char *texto = malloc(tamanho + 1);

    if (texto == NULL) {
        fclose(arquivo);
        return NULL;
    }

    fread(texto, 1, tamanho, arquivo);
    texto[tamanho] = '\0';

    fclose(arquivo);

    return texto;
}

