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

    char acao[20];

    while (1) {
        printf("\nDigite um comando (ou 'ajuda' / 'sair'): ");
        fgets(comando, sizeof(comando), stdin);

        acao[0] = '\0';
        palavra1[0] = '\0';
        palavra2[0] = '\0';

        sscanf(comando, "%19s %99s %99s", acao, palavra1, palavra2);

        normalizarPalavra(acao);
        normalizarPalavra(palavra1);
        normalizarPalavra(palavra2);

        if (strcmp(acao, "sair") == 0) {
            break;
        }
        else if (strcmp(acao, "ajuda") == 0) {
            printf("\nComandos disponiveis:\n");
            printf("  prefixo <texto>      - Sugere palavras que comecam com o prefixo\n");
            printf("  buscar <palavra>     - Lista os documentos onde a palavra aparece\n");
            printf("  raiox <palavra>      - Mostra qtd de documentos e altura da ABB\n");
            printf("  and <p1> <p2>        - Busca documentos com as duas palavras\n");
            printf("  benchmark <p1> <p2>  - Compara o tempo da Trie+ABB contra busca linear\n");
            printf("  sair                 - Encerra o programa\n");
        }
        else if (strcmp(acao, "prefixo") == 0 && palavra1[0] != '\0') {
            NoTrie *noPrefixo = buscarPrefixo(raiz, palavra1);

            if (noPrefixo != NULL) {
                char buffer[100];
                strcpy(buffer, palavra1);

                int contador = 0;
                int nivel = strlen(palavra1);

                printf("Sugestoes para '%s':\n", palavra1);
                sugerirAutocomplete(noPrefixo, buffer, nivel, &contador);
            } else {
                printf("Nenhuma palavra encontrada.\n");
            }
        }
        else if (strcmp(acao, "buscar") == 0 && palavra1[0] != '\0') {
            NoTrie *no = buscarPrefixo(raiz, palavra1);

            if (no != NULL && no->docs != NULL) {
                printf("Documentos que contem '%s':\n", palavra1);
                imprimirDocumentos(no->docs);
            } else {
                printf("Nenhum documento associado a essa palavra.\n");
            }
        }
        else if (strcmp(acao, "raiox") == 0 && palavra1[0] != '\0') {
            NoTrie *no = buscarPrefixo(raiz, palavra1);

            if (no != NULL && no->docs != NULL) {
                printf("A quantidade de documentos em que o jogador '%s' foi encontrada e de: %d documentos.\n", palavra1, contarNos(no->docs));
                printf("A altura atual da palavra '%s' e de %d\n", palavra1, alturaABB(no->docs));
            } else {
                printf("Nenhum documento associado a essa palavra.\n");
            }
        }
        else if (strcmp(acao, "and") == 0 && palavra1[0] != '\0' && palavra2[0] != '\0') {
            NoTrie *no = buscarPrefixo(raiz, palavra1);
            NoTrie *no2 = buscarPrefixo(raiz, palavra2);

            if (no != NULL && no->ehFimDePalavra &&
                no->docs != NULL &&
                no2 != NULL && no2->ehFimDePalavra &&
                no2->docs != NULL) {

                printf("\n=======BUSCA INDEXADA (TRIE + ABB)=====\n");
                buscarAND(no->docs, no2->docs);

                printf("\n=====BUSCA LINEAR (TEXTOS EM MEMORIA)======\n");
                buscarANDLinear(documentos, palavra1, palavra2);
            } else {
                printf("Nenhum documento associado a essas palavras.\n");
            }
        }
        else if (strcmp(acao, "benchmark") == 0 && palavra1[0] != '\0' && palavra2[0] != '\0') {
            benchmarkBuscaLinear(raiz, documentos, palavra1, palavra2);
        }
        else {
            printf("Comando invalido.\n");
        }
    }

    return 0;
}