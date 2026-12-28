/* Partida do Dia: o que o jogo guarda do fmad.dat, do dia de hoje para trás. */
#ifndef UVRIA_CDAILYMATCHFILEINFO_H
#define UVRIA_CDAILYMATCHFILEINFO_H
#include "uvria_CDownloadFileInfo.h"
enum { UVRIA_DESAFIOS = 16, UVRIA_SEGUNDOS_DO_DIA = 86400 };
enum { UVRIA_TEMPO_BOM, UVRIA_CHUVA, UVRIA_NEVE, UVRIA_TEMPO_QUALQUER };
typedef struct {
    int32_t casa, fora;
    uint8_t lado, desconhecido_09[7];   /* lado: 0 = a pessoa joga em casa, 1 = fora */
    int64_t instante;                   /* meia-noite do dia */
    int32_t ano, mes, dia, hora, minuto, desconhecido_2c, clima, desconhecido_34;
} uvria_DesafioDoDia;
typedef struct {
    int32_t versao, total, hoje, desconhecido_0c;
    uvria_DesafioDoDia dias[UVRIA_DESAFIOS];
} uvria_TDailyMatchChallengeInfo;
UVRIA_TAMANHO_FIXO(uvria_DesafioDoDia, 0x38);
UVRIA_TAMANHO_FIXO(uvria_TDailyMatchChallengeInfo, 0x390);
#endif
