#ifndef UVRIA_DISCO_H
#define UVRIA_DISCO_H
#include "uvria_CXGSFile.h"

typedef struct { uint32_t inicio, quantos, passo; } uvria_PonteirosNoBloco;
#define UVRIA_PONTEIRO(tipo, campo) { offsetof(tipo, campo), 1, 0 }
#define UVRIA_LISTA_PONTEIROS(tipo, campo, quantos, passo) { offsetof(tipo, campo), quantos, passo }
/* confere que nenhum ponteiro ficou de fora: bytes no arquivo e quantos ponteiros o bloco tem */
#define UVRIA_CONFERE_DISCO(tipo, bytes, ponteiros) _Static_assert(sizeof(tipo) == (bytes) + UVRIA_PONTEIROS(ponteiros), #tipo " no disco")

#if UINTPTR_MAX == UINT32_MAX
#define uvria_grava_bloco(arquivo, dados, mapa) ((void)(mapa), (arquivo)->vt->Write(arquivo, dados, sizeof *(dados)))
#define uvria_le_bloco(arquivo, dados, mapa) ((void)(mapa), (arquivo)->vt->Read(arquivo, dados, sizeof *(dados)))
#else
#define uvria_grava_bloco(arquivo, dados, mapa) uvria_grava_disco(arquivo, dados, sizeof *(dados), mapa, sizeof (mapa) / sizeof *(mapa))
#define uvria_le_bloco(arquivo, dados, mapa) uvria_le_disco(arquivo, dados, sizeof *(dados), mapa, sizeof (mapa) / sizeof *(mapa))

static bool uvria_tem_ponteiro(const uvria_PonteirosNoBloco *mapa, uint32_t total, uint32_t onde)
{
    for (uint32_t i = 0; i < total; i++) {
        uint32_t d = onde - mapa[i].inicio;
        if (d == 0 || (onde > mapa[i].inicio && mapa[i].passo && d % mapa[i].passo == 0 && d / mapa[i].passo < mapa[i].quantos)) return true;
    }
    return false;
}
/* devolvem o tamanho em memória se tudo passou, e 0 se não: quem chama compara com sizeof */
static inline int64_t uvria_grava_disco(uvria_CXGSFile *arquivo, const void *dados, uint32_t bytes, const uvria_PonteirosNoBloco *mapa, uint32_t total)
{
    const uint8_t *b = dados;
    uint32_t de = 0, o = 0;
    bool certo = true;
    while (o < bytes) {
        if (!uvria_tem_ponteiro(mapa, total, o)) { o += 4; continue; }
        void *p;
        memcpy(&p, b + o, sizeof p);
        const uint32_t existe = p != NULL;
        if (o > de) certo &= arquivo->vt->Write(arquivo, b + de, o - de) == o - de;
        certo &= arquivo->vt->Write(arquivo, &existe, 4) == 4;
        de = o += sizeof p;
    }
    if (bytes > de) certo &= arquivo->vt->Write(arquivo, b + de, bytes - de) == bytes - de;
    return certo ? bytes : 0;
}
static inline int64_t uvria_le_disco(uvria_CXGSFile *arquivo, void *dados, uint32_t bytes, const uvria_PonteirosNoBloco *mapa, uint32_t total)
{
    uint8_t *b = dados;
    uint32_t de = 0, o = 0;
    bool certo = true;
    while (o < bytes) {
        if (!uvria_tem_ponteiro(mapa, total, o)) { o += 4; continue; }
        uint32_t existe = 0;
        if (o > de) certo &= arquivo->vt->Read(arquivo, b + de, o - de) == o - de;
        certo &= arquivo->vt->Read(arquivo, &existe, 4) == 4;
        void *p = (void *)(uintptr_t)(existe != 0);
        memcpy(b + o, &p, sizeof p);
        de = o += sizeof p;
    }
    if (bytes > de) certo &= arquivo->vt->Read(arquivo, b + de, bytes - de) == bytes - de;
    return certo ? bytes : 0;
}
#endif
#endif
