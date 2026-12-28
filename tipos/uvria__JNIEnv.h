/* Tabela JNI: posições dos métodos usados na fila, na ordem da especificação. */
#ifndef UVRIA_JNIENV_H
#define UVRIA_JNIENV_H
#include "uvria_fts15_tipos.h"
#include <stdarg.h>
typedef struct uvria_JNIEnv uvria_JNIEnv;
typedef struct {
    void *antes_de_excluir[23]; void (*DeleteLocalRef)(uvria_JNIEnv *,void *);
    void *antes_dos_estaticos[89]; void *(*GetStaticMethodID)(uvria_JNIEnv *,void *,const char *,const char *);
    void *reservado_114[1];
    void * (*CallStaticObjectMethodV)(uvria_JNIEnv *,void *,void *,va_list);
    void *reservado_116[2];
    uint8_t (*CallStaticBooleanMethodV)(uvria_JNIEnv *,void *,void *,va_list);
    void *reservado_119[11];
    int32_t (*CallStaticIntMethodV)(uvria_JNIEnv *,void *,void *,va_list);
    void *reservado_131[2];
    int64_t (*CallStaticLongMethodV)(uvria_JNIEnv *,void *,void *,va_list);
    void *reservado_134[2];
    float (*CallStaticFloatMethodV)(uvria_JNIEnv *,void *,void *,va_list);
    void *reservado_137[5];
    void (*CallStaticVoidMethodV)(uvria_JNIEnv *,void *,void *,va_list);
} uvria_JNI_vt;
struct uvria_JNIEnv { const uvria_JNI_vt *vt; };
UVRIA_LAYOUT32(uvria_JNI_vt,GetStaticMethodID,0x1c4);
#endif
