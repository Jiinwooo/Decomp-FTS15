/* Arquivo do motor: só a tabela virtual, que é o que as outras classes usam. */
#ifndef UVRIA_CXGSFILE_H
#define UVRIA_CXGSFILE_H
#include "uvria_fts15_tipos.h"

typedef struct uvria_CXGSFile uvria_CXGSFile;
typedef struct uvria_FilaArquivo uvria_FilaArquivo;
typedef struct { int64_t tamanho,instante; } uvria_AtributosArquivo;
typedef struct {
    void *destrutores[2];
    bool (*ler)(uvria_FilaArquivo *, uvria_CXGSFile *, void *, int64_t, int64_t, void *, void *);
    bool (*escrever)(uvria_FilaArquivo *, uvria_CXGSFile *, const void *, int64_t, int64_t, void *, void *);
} uvria_FilaArquivo_vt;
struct uvria_FilaArquivo { const uvria_FilaArquivo_vt *vt; };

typedef struct {
    uvria_CXGSFile *(*destroi)(uvria_CXGSFile *); void (*destroi_e_apaga)(uvria_CXGSFile *);
    int64_t (*Read)(uvria_CXGSFile *, void *destino, int64_t bytes);
    int64_t (*Write)(uvria_CXGSFile *, const void *origem, int64_t bytes);
    int64_t (*posicao)(uvria_CXGSFile *); int64_t (*buscar)(uvria_CXGSFile *,int64_t,int);
    const uvria_AtributosArquivo *(*atributos)(uvria_CXGSFile *); bool (*fechar)(uvria_CXGSFile *);
    bool (*aberto)(uvria_CXGSFile *);
    bool (*leitura_assincrona)(uvria_CXGSFile *, void *destino, int64_t posicao, int64_t bytes, void *usuario, void *evento);
    void *escrita_assincrona;
    uvria_FilaArquivo *(*fila)(uvria_CXGSFile *);
    int (*modo)(uvria_CXGSFile *); void *posicao_mapeada;
} uvria_CXGSFile_vt;
UVRIA_LAYOUT32(uvria_CXGSFile_vt, aberto, 0x20);
UVRIA_LAYOUT32(uvria_CXGSFile_vt, fila, 0x2c);
struct uvria_CXGSFile {
    const uvria_CXGSFile_vt *vt;
};
#endif
