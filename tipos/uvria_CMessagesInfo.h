/* Tipos de CMessagesInfo (FTS15): os avisos que passam no canto do menu principal. */
#ifndef UVRIA_CMESSAGESINFO_H
#define UVRIA_CMESSAGESINFO_H
#include "uvria_fts15_tipos.h"

typedef struct {
    char *texto;
    float x, y, largura, altura;
    bool endereco;                      /* é um http:// que abre ao tocar */
} uvria_ParteDaMensagem;
typedef struct { uvria_ParteDaMensagem partes[3]; } uvria_Mensagem;    /* antes do endereço, o endereço, depois dele */
UVRIA_TAMANHO32(uvria_Mensagem, 0x48);
typedef struct { uvria_Mensagem *mensagem; } uvria_VagaDeMensagem;
typedef struct { uvria_VagaDeMensagem *mensagens; int32_t total, atual, tempo; } uvria_CMessagesInfo;       /* tempo em quadros */
#endif
