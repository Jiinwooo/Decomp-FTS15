/* Tipos de CCustomData (FTS15): o que o jogador mudou no Modo Editar. */
#ifndef UVRIA_CCUSTOMDATA_H
#define UVRIA_CCUSTOMDATA_H
#include "uvria_CXGSHttpDownload.h"

typedef struct {
    int32_t id;                         /* ECustomLeague */
    uvria_letra nome[32];
    uvria_letra endereco_escudo[512];   /* 0x44 */
} uvria_TCustomLeagueData;
UVRIA_TAMANHO_FIXO(uvria_TCustomLeagueData, 0x444);
typedef struct {
    int32_t id;
    uint8_t desconhecido_4[0x24 - 4];
    uvria_letra nome[33];               /* 0x24 */
    uvria_letra sigla[4];               /* 0x66: três letras */
    uint8_t desconhecido_6e[0x1470 - 0x6e];
} uvria_TCustomTeamData;
UVRIA_TAMANHO_FIXO(uvria_TCustomTeamData, 0x1470);
UVRIA_LAYOUT_FIXO(uvria_TCustomTeamData, sigla, 0x66);
typedef struct {
    int32_t id;
    uint8_t desconhecido_4;             /* o mesmo de uvria_TPlayerInfo.desconhecido_71 */
    uvria_letra nomes[2][17];           /* 6: na ordem em que a tela de edição pede */
    uint8_t desconhecido_4a[2];
} uvria_TCustomPlayerData;
UVRIA_LAYOUT_FIXO(uvria_TCustomPlayerData, nomes, 6);
UVRIA_TAMANHO_FIXO(uvria_TCustomPlayerData, 0x4c);
typedef struct uvria_TCustomDownloadData uvria_TCustomDownloadData;
typedef struct uvria_TCustomDownloadOverrideType uvria_TCustomDownloadOverrideType;

typedef struct {
    int32_t versao, desconhecido_4;
    int32_t total_times, total_jogadores, total_ligas;      /* 8 */
    uvria_TCustomTeamData *times;       /* 0x14 */
    uvria_TCustomPlayerData *jogadores; /* em ordem de id */
    uvria_TCustomLeagueData *ligas;
    uvria_letra endereco_placas[512];   /* 0x20: link das placas de publicidade */
    bool desconhecido_420;
} uvria_CCustomData;
UVRIA_LAYOUT32(uvria_CCustomData, times, 0x14);
UVRIA_LAYOUT32(uvria_CCustomData, endereco_placas, 0x20);
UVRIA_LAYOUT32(uvria_CCustomData, desconhecido_420, 0x420);

/* o que está sendo baixado agora; ms_tCurrentDownload */
typedef struct {
    bool ativo;
    int32_t id, tipo;                   /* ECustomDownloadType: 0 é escudo de time */
    uvria_letra endereco[512];
    void (*ao_terminar)(int32_t resultado, uvria_CXGSHttpDownload *baixado, void *dado);    /* 0x40c */
    void (*ao_falhar)(void *dado);
    void (*ao_andar)(int32_t a, int32_t b, int32_t c);
} uvria_TCustomDownload;
UVRIA_LAYOUT32(uvria_TCustomDownload, ao_terminar, 0x40c);
UVRIA_TAMANHO32(uvria_TCustomDownload, 0x418);

/* refazer os downloads depois de colar dados: ms_tRefreshPasteInfo */
typedef struct {
    int32_t baixando, bytes_total, bytes;
    int32_t id;                         /* 0xc */
    int32_t total, feitos, falhas;
    int32_t desconhecido_1c; intptr_t desconhecido_20; int32_t faltam;
} uvria_TRefreshPasteInfo;
UVRIA_TAMANHO32(uvria_TRefreshPasteInfo, 0x28);
#endif
