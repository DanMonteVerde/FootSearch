#include "trie.h"
#include "abb.h"
#include "busca.h"


void carregarData(NoTrie* raiz){
    char nomeArquivo[50];
    char caminho[100];

    for (int i = 1; i <= 100; i++)
    {
        sprintf(nomeArquivo, "doc%d.txt", i);
        sprintf(caminho, "dataset/%s", nomeArquivo);

        FILE *arquivo = fopen(caminho, "r");

        if (arquivo == NULL)
        {
            printf("[ERRO] ao abrir %s\n", caminho);
            continue;
        }

        char palavra[100];
        while (fscanf(arquivo, "%99s", palavra) == 1)
        {
            normalizarPalavra(palavra);
            if (palavra[0] == '\0') continue;
            inserirPalavra(raiz, palavra);
            NoTrie *no = buscarPrefixo(raiz, palavra);

            if (no != NULL && no->ehFimDePalavra)
            {
                no->docs = inserirDocumento(no->docs, i);
            }
        }
        
        
        fclose(arquivo);
    }
    
}

int main(){

    NoTrie *raiz = criarNoTrie();
    carregarData(raiz);
    char* documentos[100] = {NULL};
    carregarDocumentos(documentos);

    char prefixo[100];
    char comando[100];
    char palavra[100];
    char palavra1[100];
    char palavra2[100];

    while (1) {
        printf("\nDigite um comando (ou 'sair'): ");
        fgets(comando, sizeof(comando), stdin);
        if (strncmp(comando, "sair", 4) == 0) break;

    if (sscanf(comando, "prefixo %99s", prefixo) == 1)
    {
        NoTrie *noPrefixo = buscarPrefixo(raiz, prefixo);

        if (prefixo[0] != '\0' && noPrefixo != NULL)
        {
            
            char buffer[100];
            strcpy(buffer, prefixo);

            int contador = 0;
            int nivel = strlen(prefixo);

            printf("Sugestoes para '%s':\n", prefixo);

            sugerirAutocomplete(noPrefixo, buffer, nivel, &contador);

        }
        else
        {
            printf("Nenhuma palavra encontrada.\n");
        }
    } 
    
    else if (sscanf(comando, "buscar %99s", palavra) == 1){
        NoTrie *no = buscarPrefixo(raiz, palavra);

        if (no != NULL && no->docs != NULL)
        {
            printf("Documentos que contem '%s':\n", palavra);
            imprimirDocumentos(no->docs);
        }
        else {
            printf("Nenhum documento associado a essa palavra. \n");
        }
    }

    else if (sscanf(comando, "raiox %99s", palavra) == 1)
    {
        NoTrie *no = buscarPrefixo(raiz, palavra);
        if (no != NULL && no->docs != NULL)
        {
            printf("A quantidade de documentos em que o jogador '%s' foi encontrada é de: %d documentos.\n", palavra, contarNos(no->docs));

            printf("A altura atual da palavra '%s' é de %d\n", palavra, alturaABB(no->docs));
        }
        
    }

    else if (sscanf(comando, "and %99s %99s", palavra1, palavra2) == 2) {

        normalizarPalavra(palavra1);
        normalizarPalavra(palavra2);

        NoTrie *no = buscarPrefixo(raiz, palavra1);
        NoTrie *no2 = buscarPrefixo(raiz, palavra2);

        if (no != NULL && no->ehFimDePalavra &&
            no->docs != NULL &&
            no2 != NULL && no2->ehFimDePalavra &&
            no2->docs != NULL) {

            printf("\n=======BUSCA IDEXADA (TRIE + ABB)=====\n");
            buscarAND(no->docs, no2->docs);

            printf("\n=====BUSCA LINEAR (TEXTOS EM MEMORIA)======\n");
            buscarANDLinear(documentos, palavra1, palavra2);

        } else {
            printf("Nenhum documento associado a essas palavras.\n");
        }
    }


    else{
        printf("Comando invalido. \n");
    }

    }

    return 0;
}