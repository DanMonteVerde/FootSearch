#include "trie.h"
#include "abb.h"

void normalizarPalavra(char* palavra) {
    int j = 0;

    for (int i = 0; palavra[i] != '\0'; i++) {
        unsigned char c = (unsigned char)palavra[i];
        if (isalpha(c) && palavra[i] < 128) {
            palavra[j++] = tolower(c);
        }
    }

    palavra[j] = '\0';
}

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

    // inserirPalavra(raiz, "bola");
    // inserirPalavra(raiz, "bolacha");
    // inserirPalavra(raiz, "boliche");
    // inserirPalavra(raiz, "bolsonaro");
    // inserirPalavra(raiz, "bota");
    // inserirPalavra(raiz, "brasil");

    char prefixo[100];
    char comando[100];
    char palavra[100];

    while (1) {
        printf("\nDigite um comando (ou 'sair'): ");
        fgets(comando, sizeof(comando), stdin);
        if (strncmp(comando, "sair", 4) == 0) break;

    if (sscanf(comando, "prefixo %99s", prefixo) == 1)
    {
        normalizarPalavra(prefixo);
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
        normalizarPalavra(palavra);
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
        normalizarPalavra(palavra);
        NoTrie *no = buscarPrefixo(raiz, palavra);
        if (no != NULL && no->docs != NULL)
        {
            printf("A quantidade de documentos em que o jogador '%s' foi encontrada é de: %d documentos.\n", palavra, contarNos(no->docs));

            printf("A altura atual da palavra '%s' é de %d\n", palavra, alturaABB(no->docs));
        }
        
    }
    


    else{
        printf("Comando invalido. \n");
    }

    }

    return 0;
}