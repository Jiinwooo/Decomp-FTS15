/* Sistema Android: base comum, opções da montagem e caminho raiz. */
#ifndef UVRIA_CXGSFILESYSTEM_ANDROID_H
#define UVRIA_CXGSFILESYSTEM_ANDROID_H
#include "uvria_CXGSFile.h"
typedef struct uvria_FSAndroid uvria_FSAndroid;
typedef struct {
    void *(*destroi)(uvria_FSAndroid *); void (*apaga)(uvria_FSAndroid *);
    bool (*absoluto)(uvria_FSAndroid *,const char *,char *,unsigned);
    uvria_CXGSFile *(*abrir)(uvria_FSAndroid *,const char *,unsigned,int);
    int (*excluir)(uvria_FSAndroid *,const char *); int (*renomear)(uvria_FSAndroid *,const char *,const char *,void *);
    int (*copiar)(uvria_FSAndroid *,const char *,const char *,bool); int (*diretorio)(uvria_FSAndroid *,const char *,void **);
    bool (*existe)(uvria_FSAndroid *,const char *); int (*atributos)(uvria_FSAndroid *,const char *,void *);
} uvria_FSAndroid_vt;
typedef struct { const uvria_FSAndroid_vt *vt; void (*aviso)(void); } uvria_FSAndroid_base;
struct uvria_FSAndroid { uvria_FSAndroid_base base; uint8_t externo,expansao,desconhecido_0a[2]; char *raiz; };
UVRIA_LAYOUT32(uvria_FSAndroid,raiz,12);
UVRIA_TAMANHO32(uvria_FSAndroid,16);
typedef struct uvria_FilaFSAndroid uvria_FilaFSAndroid;
typedef struct { void (*destroi)(uvria_FilaFSAndroid *); void (*apaga)(uvria_FilaFSAndroid *); } uvria_FilaFSAndroid_vt;
struct uvria_FilaFSAndroid { const uvria_FilaFSAndroid_vt *vt; };
#endif
