/* Dados do Modo Editar por inteiro: links das imagens, cores dos números, arquivos e downloads. */
#ifndef UVRIA_CCUSTOMDATA_16_H
#define UVRIA_CCUSTOMDATA_16_H
#include "uvria_CCustomData.h"
#include "uvria_CDataBase_16.h"
#include "uvria_CXGSTexture.h"
#include "uvria_CXGSClipboardData.h"

/* ECustomDownloadType: o que se baixa */
enum { UVRIA_ESCUDO_16, UVRIA_CASA_16, UVRIA_FORA_16, UVRIA_GOLEIRO_CASA_16, UVRIA_GOLEIRO_FORA_16, UVRIA_ESCUDO_DA_LIGA_16, UVRIA_PLACAS_16, UVRIA_DOWNLOADS_16 };
/* ECustomFileType: o que fica gravado; o escudo tem também a miniatura */
enum { UVRIA_ARQ_ESCUDO_16, UVRIA_ARQ_MINIATURA_16, UVRIA_ARQ_CASA_16, UVRIA_ARQ_FORA_16, UVRIA_ARQ_GOLEIRO_CASA_16, UVRIA_ARQ_GOLEIRO_FORA_16, UVRIA_ARQ_LIGA_16, UVRIA_ARQ_PLACAS_16, UVRIA_ARQUIVOS_16 };
enum { UVRIA_LIGAS_EDITAVEIS_16 = 44, UVRIA_BYTES_LINK_16 = 0x400 };

typedef uvria_letra uvria_Link_16[512];
typedef struct {
    int32_t id;
    uint32_t cores[4][2];               /* 4: casa, fora, goleiro em casa e fora; número e contorno */
    uvria_letra nome[33], sigla[4];     /* 0x24, 0x66 */
    uvria_Link_16 escudo, goleiro_casa, goleiro_fora, casa, fora;       /* 0x6e, 0x46e, 0x86e, 0xc6e, 0x106e */
} uvria_TimeEditado_16;                 /* TCustomTeamData */
UVRIA_LAYOUT_FIXO(uvria_TimeEditado_16, escudo, 0x6e);
UVRIA_TAMANHO_FIXO(uvria_TimeEditado_16, 0x1470);
typedef struct {
    int32_t versao, vaga;
    int32_t total_times, total_jogadores, total_ligas;
    uvria_TimeEditado_16 *times;        /* 0x14 */
    uvria_TCustomPlayerData *jogadores; /* em ordem de id */
    uvria_TCustomLeagueData *ligas;
    uvria_Link_16 placas;               /* 0x20 */
    bool carregado;
} uvria_Editados_16;                    /* CCustomData */
UVRIA_LAYOUT32(uvria_Editados_16, times, 0x14);
UVRIA_LAYOUT32(uvria_Editados_16, carregado, 0x420);
UVRIA_TAMANHO32(uvria_Editados_16, 0x424);

typedef struct {
    int32_t time, liga;                 /* -2 e o número da liga; -1 e -1 = placas */
    bool existe[UVRIA_ARQUIVOS_16], baixado, miniatura_baixada;
    uint8_t desconhecido_12[2];
} uvria_ArquivosDoTime_16;              /* ms_pFilesExists: times, 44 ligas e as placas */
UVRIA_TAMANHO_FIXO(uvria_ArquivosDoTime_16, 0x14);

typedef struct {
    uvria_Link_16 link;
    uvria_TimeEditado_16 time;          /* 0x400 */
    uvria_TCustomLeagueData liga;       /* 0x1870 */
    int32_t tipo;                       /* 0x1cb4 */
    bool desconhecido_1cb8;
} uvria_ItemParaBaixar_16;              /* TCustomDownloadData */
UVRIA_LAYOUT_FIXO(uvria_ItemParaBaixar_16, tipo, 0x1cb4);
UVRIA_TAMANHO_FIXO(uvria_ItemParaBaixar_16, 0x1cbc);
typedef struct { int32_t id, tipo; } uvria_EscolhaParaBaixar_16;        /* TCustomDownloadOverrideType */

typedef struct uvria_BaixandoAgora_16 uvria_BaixandoAgora_16;
struct uvria_BaixandoAgora_16 {
    bool ativo, falhou;
    int32_t id, tipo;
    uvria_Link_16 link;                 /* 0x0c */
    void (*ao_terminar)(int32_t resultado, uvria_CXGSHttpDownload *baixado, const uvria_BaixandoAgora_16 *qual);    /* 0x40c */
    void (*ao_falhar)(uvria_BaixandoAgora_16 *qual);
    void (*ao_andar)(int32_t id, int32_t bytes, int32_t bytes_total);
};                                      /* ms_tCurrentDownload */
UVRIA_LAYOUT32(uvria_BaixandoAgora_16, ao_terminar, 0x40c);
UVRIA_TAMANHO32(uvria_BaixandoAgora_16, 0x418);
typedef struct {
    int32_t baixando, bytes_total, bytes, id;
    int32_t total, feitos, falhas, tipo;        /* 0x10 */
    uvria_ItemParaBaixar_16 *itens;     /* 0x20: baixados do fim para o começo */
    int32_t faltam;
} uvria_FilaParaBaixar_16;              /* ms_tRefreshPasteInfo */
UVRIA_TAMANHO32(uvria_FilaParaBaixar_16, 0x28);

typedef struct { int32_t assinatura, versao, times, jogadores, ligas, desconhecido_14[5]; } uvria_CabecaDaImagem_16;
UVRIA_TAMANHO_FIXO(uvria_CabecaDaImagem_16, 0x28);      /* depois vêm os times, os jogadores, as ligas e o link das placas */
typedef struct {
    uvria_CabecaDaImagem_16 cabeca;
    uvria_TimeEditado_16 times[2];
    uvria_TCustomPlayerData jogadores[2];
    uvria_TCustomLeagueData ligas[2];
    uvria_Link_16 placas;
} uvria_ImagemColada_16;                /* uma imagem com dois de cada, para os testes */
typedef struct { int32_t desconhecido_0, versao; } uvria_EscudoBaixado_16;

/* o sistema de arquivos com a cópia, que os outros tipos ainda não têm */
typedef struct uvria_Pasta_16 uvria_Pasta_16;
typedef struct {
    void *destrutores[2], *desconhecido_8[2];
    int32_t (*Delete)(uvria_Pasta_16 *, const char *nome);      /* 0 deu certo, 0x12 não existe */
    void *desconhecido_14;
    int32_t (*Copy)(uvria_Pasta_16 *, const char *de, const char *para, int32_t opcoes);
} uvria_Pasta_16_vt;
UVRIA_LAYOUT32(uvria_Pasta_16_vt, Copy, 0x18);
struct uvria_Pasta_16 { const uvria_Pasta_16_vt *vt; };

typedef struct { int32_t desconhecido_0; uvria_OpcoesTextura padrao; } uvria_OpcoesGlobais_16;
typedef struct uvria_Trava_16 { uint8_t desconhecido_0[36 + UVRIA_PONTEIROS(9)]; } uvria_Trava_16;
typedef struct { void *entradas; int32_t total, capacidade, desconhecido_c; uvria_Trava_16 trava; } uvria_GestorDeTexturas_16;
UVRIA_LAYOUT32(uvria_GestorDeTexturas_16, trava, 0x10);

typedef struct uvria_Java_16 uvria_Java_16;
typedef struct {
    void *desconhecido_0[23];
    void (*DeleteLocalRef)(uvria_Java_16 *, void *objeto);
    void *desconhecido_60[89];
    void *(*GetStaticMethodID)(uvria_Java_16 *, void *classe, const char *nome, const char *assinatura);
    void *desconhecido_1c8[53];
    void *(*NewStringUTF)(uvria_Java_16 *, const char *texto);
} uvria_Java_16_vt;
UVRIA_LAYOUT32(uvria_Java_16_vt, DeleteLocalRef, 0x5c);
UVRIA_LAYOUT32(uvria_Java_16_vt, GetStaticMethodID, 0x1c4);
UVRIA_LAYOUT32(uvria_Java_16_vt, NewStringUTF, 0x29c);
struct uvria_Java_16 { const uvria_Java_16_vt *vt; };
#endif
