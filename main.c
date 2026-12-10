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

    char prefixo[100];
    char palavra[100];
    char palavra1[100];
    char palavra2[100];

    while (1) {
        printf("\nDigite um comando (ou 'ajuda' / 'sair'): ");
        fgets(comando, sizeof(comando), stdin);
        comando[strcspn(comando, "\r\n")] = '\0';

        if (strcmp(comando, "sair") == 0) {
            break;
        }
        else if (strcmp(comando, "ajuda") == 0) {
            printf("\nComandos disponiveis:\n");
            printf("  prefixo <texto>      - Sugere palavras que comecam com o prefixo\n");
            printf("  buscar <palavra>     - Lista os documentos onde a palavra aparece\n");
            printf("  raiox <palavra>      - Mostra qtd de documentos e altura da ABB\n");
            printf("  and <p1> <p2>        - Busca documentos com as duas palavras\n");
            printf("  benchmark <p1> <p2>  - Compara o tempo da Trie+ABB contra busca linear\n");
            printf("  sair                 - Encerra o programa\n");
        }
        else if (sscanf(comando, "prefixo %99s", prefixo) == 1) {
            normalizarPalavra(prefixo);
            NoTrie *noPrefixo = buscarPrefixo(raiz, prefixo);

            if (prefixo[0] != '\0' && noPrefixo != NULL) {
                char buffer[100];
                strcpy(buffer, prefixo);
                int contador = 0;
                int nivel = strlen(prefixo);

                printf("Sugestoes para '%s':\n", prefixo);
                sugerirAutocomplete(noPrefixo, buffer, nivel, &contador);
            } else {
                printf("Nenhuma palavra encontrada.\n");
            }
        }
        else if (sscanf(comando, "buscar %99s", palavra) == 1) {
            normalizarPalavra(palavra);
            NoTrie *no = buscarPrefixo(raiz, palavra);

            if (no != NULL && no->ehFimDePalavra && no->docs != NULL) {
                printf("Documentos com '%s':\n", palavra);
                imprimirDocumentos(no->docs);
            } else {
                printf("Nenhum documento associado a essa palavra.\n");
            }
        }
        else if (sscanf(comando, "raiox %99s", palavra) == 1) {
            normalizarPalavra(palavra);
            NoTrie *no = buscarPrefixo(raiz, palavra);

            if (no != NULL && no->ehFimDePalavra && no->docs != NULL) {
                printf("Quantidade de documentos: %d\n", contarNos(no->docs));
                printf("Altura da ABB: %d\n", alturaABB(no->docs));
            } else {
                printf("Nenhum documento associado a essa palavra.\n");
            }
        }
        else if (sscanf(comando, "and %99s %99s", palavra1, palavra2) == 2) {
            normalizarPalavra(palavra1);
            normalizarPalavra(palavra2);

            NoTrie *no1 = buscarPrefixo(raiz, palavra1);
            NoTrie *no2 = buscarPrefixo(raiz, palavra2);

            if (no1 != NULL && no1->ehFimDePalavra && no1->docs != NULL &&
                no2 != NULL && no2->ehFimDePalavra && no2->docs != NULL) {
                buscarAND(no1->docs, no2->docs);
            } else {
                printf("Nenhum documento em comum encontrado.\n");
            }

            buscarANDLinear(documentos, palavra1, palavra2);
        }
        else if (sscanf(comando, "benchmark %99s %99s", palavra1, palavra2) == 2) {
            normalizarPalavra(palavra1);
            normalizarPalavra(palavra2);

            benchmarkBuscaLinear(raiz, documentos, palavra1, palavra2);
        }
        else {
            printf("Comando invalido! Digite 'ajuda' para ver as opcoes.\n");
        }
    }

    }

    return 0;
}