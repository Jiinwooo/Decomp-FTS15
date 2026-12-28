/* Tipos de CTransferHistory (FTS15). */
#ifndef UVRIA_CTRANSFERHISTORY_H
#define UVRIA_CTRANSFERHISTORY_H
#include "uvria_fts15_tipos.h"
#include "uvria_CXGSFile.h"

typedef struct {                /* TSeasonPlayerTransferInfo: 0x18 bytes gravados no save */
    uint32_t desconhecido_0[6];
} uvria_TSeasonPlayerTransferInfo;
UVRIA_TAMANHO_FIXO(uvria_TSeasonPlayerTransferInfo, 0x18);

typedef struct {
    int32_t total;
    uvria_TSeasonPlayerTransferInfo *transferencias;
} uvria_CTransferHistory;
UVRIA_LAYOUT32(uvria_CTransferHistory, transferencias, 4);
#endif
