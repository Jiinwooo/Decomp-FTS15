/* Sistema de arquivos do motor ("DOCS:", "APP:"...): só a parte da tabela virtual que usamos. */
#ifndef UVRIA_CXGSFILESYSTEM_H
#define UVRIA_CXGSFILESYSTEM_H
#include "uvria_fts15_tipos.h"

typedef struct uvria_CXGSFileSystem uvria_CXGSFileSystem;
typedef struct {
    void *destrutores[2], *GetAbsoluteFilename, *desconhecido_c;
    int32_t (*Delete)(uvria_CXGSFileSystem *, const char *nome);    /* 0 deu certo, 0x12 não existe */
    int32_t (*Rename)(uvria_CXGSFileSystem *, const char *de, const char *para, int32_t opcoes);     /* 0x14 */
    int32_t (*Copy)(uvria_CXGSFileSystem *, const char *de, const char *para, int32_t opcoes);
} uvria_CXGSFileSystem_vt;
struct uvria_CXGSFileSystem { const uvria_CXGSFileSystem_vt *vt; };
#endif
