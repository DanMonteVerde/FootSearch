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

NoABB* buscarDocumento(NoABB* raiz, int doc_id){
    if (raiz == NULL)
    {
        return NULL;
    }
    if (doc_id < raiz->doc_id)
    {
        raiz = buscarDocumento(raiz->esq, doc_id);
    } else if(doc_id > raiz->doc_id){
        raiz = buscarDocumento(raiz->dir, doc_id);
    }
    
    return raiz;
    
}

void imprimirDocumentos(NoABB* raiz){
    if (raiz != NULL)
    {
        imprimirDocumentos(raiz->esq);
        printf("Documento %d: %d ocorrencia(s)\n", raiz->doc_id, raiz->frequencia);
        imprimirDocumentos(raiz->dir);
    }
    
}

int alturaABB(NoABB* raiz){
    if (raiz == NULL)
    {
        return -1;
    }

    int esq = alturaABB(raiz->esq);
    int dir = alturaABB(raiz->dir);

    if (esq > dir)
    {
        return 1 + esq;
    }
    else{
        return 1 + dir;
    }
    
    
}

int contarNos(NoABB* raiz){
    if (raiz == NULL)
    {
        return 0;
    }
    return 1 + contarNos(raiz->esq) + contarNos(raiz->dir);
}