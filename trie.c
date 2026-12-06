#include "trie.h"

NoTrie* criarNoTrie(){
    NoTrie *novo = malloc(sizeof(NoTrie));

    if (novo == NULL) {
        return NULL;
    }

    for (int i = 0; i < 26; i++)
    {
        novo->filhos[i] = NULL;
    }

    novo->docs = NULL;
    novo->ehFimDePalavra = 0;
    
    return novo;
}

void inserirPalavra(NoTrie* raiz, const char* palavra){
    NoTrie *atual = raiz;
    int i = 0;

    while (palavra[i] != '\0')
    {
        int indice = palavra[i] - 'a';
        if (atual -> filhos[indice] == NULL)
        {
            atual->filhos[indice] = criarNoTrie();
        }
        atual = atual->filhos[indice];
        i++;
        
    }
    atual->ehFimDePalavra = 1;
    
}

NoTrie* buscarPrefixo(NoTrie* raiz, const char* prefixo){
    NoTrie *atual = raiz;
    int i = 0;

    while (prefixo[i] != '\0')
    {
        int indice = prefixo[i] - 'a';

        if (atual->filhos[indice] == NULL)
        {
            return NULL;
        }

        atual = atual->filhos[indice];
        i++;
        
    }
    return atual;
    
}

void sugerirAutocomplete(NoTrie* noPrefixo, char* buffer, int nivel, int* contador){
    if (*contador >= 10)
    {
        return;
    }

    if (noPrefixo->ehFimDePalavra == 1)
    {
        buffer[nivel]= '\0';
        printf("%s\n", buffer);
        (*contador)++;
    }

    for (int i = 0; i < 26 && *contador < 10; i++)
    {
        if (noPrefixo->filhos[i] != NULL)
        {
            buffer[nivel] = 'a' + i;
            sugerirAutocomplete(noPrefixo->filhos[i], buffer, nivel + 1, contador);
        }
        
    }
    
    
    
}