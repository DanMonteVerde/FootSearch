#include "busca.h"

void normalizarPalavra(char* palavra) {
    const char *acentos[] = {"á","à","ã","â","Á","À","Ã","Â",
                             "é","ê","É","Ê",
                             "í","Í",
                             "ó","õ","ô","Ó","Õ","Ô",
                             "ú","Ú",
                             "ç","Ç"};
    const char semAcento[] = {'a','a','a','a','a','a','a','a',
                              'e','e','e','e',
                              'i','i',
                              'o','o','o','o','o','o',
                              'u','u',
                              'c','c'};

    int j = 0;

    for (int i = 0; palavra[i] != '\0'; i++) {
        unsigned char c = (unsigned char)palavra[i];

        if (c < 128) {
            if (isalpha(c)) {
                palavra[j++] = tolower(c);
            }
        } else {
            for (int k = 0; k < 24; k++) {
                if (strncmp(&palavra[i], acentos[k], 2) == 0) {
                    palavra[j++] = semAcento[k];
                    i++;
                    break;
                }
            }
        }
    }

    palavra[j] = '\0';
}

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

void carregarDocumentos(char * documentos[]) {
    char caminho[100];

    for (int i = 0; i < 100; i++)
    {
        sprintf(caminho, "dataset/doc%d.txt", i+1);
        documentos[i] = carregarDocumento(caminho);

        if (documentos[i] == NULL)
        {
            printf("Erro ao carregar %s\n", caminho);
        }
        
    }
    
}

int contarOcorrencias(char * texto, char * palavra){
    int contador = 0;
    char *copia = malloc(strlen(texto) + 1);

    if (copia == NULL) {
        return 0;
    }

    strcpy(copia, texto);

    char *pedaco = strtok(copia, " \n\t.,;:!?()[]{}\"");

    while (pedaco != NULL)
    {
        normalizarPalavra(pedaco);

        if (strcmp(pedaco, palavra) == 0)
        {
            contador++;
        }
        pedaco = strtok(NULL, " \n\t.,;:!?()[]{}\"");
    }

    free(copia);
    return contador;
}

void buscarANDLinear(char* documentos[], char* palavra1, char* palavra2) {
    for (int i = 0; i < 100; i++) {

        if (documentos[i] == NULL) {
            continue;
        }

        int freq1 = contarOcorrencias(documentos[i], palavra1);
        int freq2 = contarOcorrencias(documentos[i], palavra2);

        if (freq1 > 0 && freq2 > 0) {
            printf("Documento %d: %d ocorrencias no total\n",
                   i + 1, freq1 + freq2);
        }
    }
}