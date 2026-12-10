#ifndef BUSCA_H
#define BUSCA_H

#include "trie.h"
#include "abb.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

void buscarAND(NoABB* abb1, NoABB* abb2);
char* carregarDocumento(const char* caminho);
void carregarDocumentos(char* documentos[]);
void normalizarPalavra(char* palavra);
void buscarANDLinear(char* documentos[], char* palavra1, char* palavra2);
void benchmarkBuscaLinear(NoTrie* raiz, char* documentos[], char* palavra1, char* palavra2);

#endif