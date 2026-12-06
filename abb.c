#include "trie.h"
#include "abb.h"

NoABB* inserirDocumento(NoABB* raiz, int doc_id){

    if (raiz == NULL)
    {
        raiz = malloc(sizeof(NoABB));

        if (raiz == NULL)
        {
            return 0;
        }

        raiz->esq = NULL;
        raiz->dir = NULL;
        raiz->frequencia = 1;
        raiz->doc_id = doc_id;

        return raiz;
    }

    if (doc_id < raiz->doc_id)
    {
        raiz->esq = inserirDocumento((raiz)->esq, doc_id);
    }else if (doc_id > raiz->doc_id){
        raiz->dir = inserirDocumento((raiz)->dir, doc_id); 
    }
    else{
        raiz->frequencia ++;
    }

    return raiz;
}