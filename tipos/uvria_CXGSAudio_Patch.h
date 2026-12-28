/* Cabeçalho de formato no arquivo e os dados de reprodução mantidos pelo patch. */
#ifndef UVRIA_CXGSAUDIO_PATCH_H
#define UVRIA_CXGSAUDIO_PATCH_H
#include "uvria_fts15_tipos.h"
typedef struct {
    uint16_t codec, canais;
    uint32_t frequencia, bytes_segundo;
    uint16_t alinhamento, bits;
} uvria_CAudioFormat_patch;
UVRIA_TAMANHO_FIXO(uvria_CAudioFormat_patch, 16);
typedef struct {
    uvria_CAudioFormat_patch formato;
    uint8_t inicio, reservado;
    uint16_t amostras_bloco, n_coeficientes;
} uvria_BufferPatch;
typedef struct { int16_t primeiro, segundo; } uvria_ParCoefPatch;
typedef struct {
    uint32_t canais, bytes_bloco, amostras_bloco, n_coeficientes;
    uvria_ParCoefPatch coef[256];
} uvria_PreditoresPatch;
typedef struct uvria_Arquivo_patch uvria_Arquivo_patch;
typedef struct {
    void *destrutores[2];
    int64_t (*Read)(uvria_Arquivo_patch *, void *, int64_t);
    void *Write;
    int64_t (*Tell)(uvria_Arquivo_patch *);
} uvria_Arquivo_patch_vt;
struct uvria_Arquivo_patch { const uvria_Arquivo_patch_vt *vt; };
typedef struct { uint32_t desconhecido_0, tamanho; } uvria_InfoBanco_patch;
typedef struct {
    uint32_t tipo;
    uint8_t canais, reservado[3];
    uint32_t frequencia;
    void *amostras;
    uint32_t bytes, bytes_bloco;
} uvria_Metadados_patch;
typedef struct {
    uvria_Arquivo_patch *arquivo;
    uintptr_t desconhecido_04;
    uvria_Metadados_patch meta;
    uint16_t bytes_extra, amostras_bloco, n_coeficientes;
    uvria_ParCoefPatch coef[8];
    int64_t posicao;
    uint32_t bytes_restantes, desconhecido_54;
    const uvria_InfoBanco_patch *info;
    uvria_BufferPatch *buffer;
} uvria_CXGSAudio_Patch;
UVRIA_LAYOUT32(uvria_CXGSAudio_Patch, meta, 8);
UVRIA_LAYOUT32(uvria_CXGSAudio_Patch, bytes_extra, 0x20);
UVRIA_LAYOUT32(uvria_CXGSAudio_Patch, coef, 0x26);
UVRIA_LAYOUT32(uvria_CXGSAudio_Patch, posicao, 0x48);
UVRIA_LAYOUT32(uvria_CXGSAudio_Patch, buffer, 0x5c);
#endif
