/* Caixa de mensagens da carreira. */
#ifndef UVRIA_CCOMPEMAILS_H
#define UVRIA_CCOMPEMAILS_H
#include "uvria_CSeasonSchedule.h"

/* O que vem junto da mensagem. O tamanho gravado depende do tipo dela; só os campos lidos aqui têm nome. */
typedef struct {
    int32_t primeiro;               /* jogador que voltou (tipo 11), time (tipo 10) ou quantos itens (tipos 7 e 8) */
    int32_t segundo;                /* jogador da oferta (tipo 5) ou time de quem manda (remetente 20) */
    uint32_t desconhecido_8[(0x200 - 8) / 4];
    uvria_letra titulo[256];        /* 0x200: nome de quem manda, nas de serviço (tipo 13) */
    uint32_t desconhecido_400[(0x1300 - 0x400) / 4];
} uvria_AnexoEmail_11;
UVRIA_LAYOUT_FIXO(uvria_AnexoEmail_11, titulo, 0x200);
UVRIA_TAMANHO_FIXO(uvria_AnexoEmail_11, 0x1300);

typedef struct {
    int32_t id, tipo, prioridade;
    bool lido;
    uvria_CDateInfo data;           /* 0x10 */
    uvria_letra *remetente, *assunto, *texto;
    uvria_AnexoEmail_11 *anexo;     /* 0x2c */
} uvria_TEmailInfo;
UVRIA_LAYOUT32(uvria_TEmailInfo, data, 0x10);
UVRIA_LAYOUT32(uvria_TEmailInfo, anexo, 0x2c);
UVRIA_TAMANHO32(uvria_TEmailInfo, 0x30);

typedef struct { uint32_t tamanho_do_item, quantos; uvria_TEmailInfo itens[]; } uvria_ListaDeEmails;

typedef struct { uint32_t desconhecido_0; int32_t quantidade; uvria_TEmailInfo *emails; } uvria_CCompEmails;
UVRIA_LAYOUT32(uvria_CCompEmails, emails, 8);
#endif
