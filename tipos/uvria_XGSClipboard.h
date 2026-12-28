/* Visões do objeto da área de transferência e dos métodos Java que usa. */
#ifndef UVRIA_CLIPBOARD_H
#define UVRIA_CLIPBOARD_H
#include "uvria_fts15_tipos.h"
typedef struct uvria_JNIArea uvria_JNIArea;
typedef struct {
    void *antes_metodo[113];
    void *(*GetStaticMethodID)(uvria_JNIArea *,void *,const char *,const char *);
    void *antes_utf[55];
    const char *(*GetStringUTFChars)(uvria_JNIArea *,void *,uint8_t *);
} uvria_VTArea;
struct uvria_JNIArea {const uvria_VTArea *vt;};
UVRIA_LAYOUT32(uvria_VTArea,GetStaticMethodID,0x1c4);
UVRIA_LAYOUT32(uvria_VTArea,GetStringUTFChars,0x2a4);
typedef struct {
    void *vt;char *dados;uint32_t tamanho;uint8_t externo;
} uvria_AreaPng;
UVRIA_LAYOUT32(uvria_AreaPng,dados,4);
UVRIA_LAYOUT32(uvria_AreaPng,externo,12);
typedef struct {int passo;char parcial;uint8_t reservado[3];} uvria_EstadoBase64;
#endif
