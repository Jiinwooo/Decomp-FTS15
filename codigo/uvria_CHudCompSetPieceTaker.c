/* Seleção do cobrador de bola parada. */
#include "uvria_CHudCompSetPieceTaker.h"

UVRIA_JOGO(_ZTV21CHudCompSetPieceTaker) extern const void *const uvria_vt_CHudCompSetPieceTaker[];
UVRIA_JOGO(_ZN13CHudComponentC2Ev) extern uvria_CHudComponent *uvria_CHudComponent_cria(uvria_CHudComponent *este);
UVRIA_JOGO(_ZN13CHudComponentD1Ev) extern uvria_CHudComponent *uvria_CHudComponent_destroi(uvria_CHudComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN21CHudCompSetPieceTaker19m_iSelectPlayerTimeE) extern int32_t uvria_CHudCompSetPieceTaker_m_iSelectPlayerTime;
UVRIA_JOGO(_ZN21CHudCompSetPieceTaker18ms_bSelectingTakerE) extern bool uvria_CHudCompSetPieceTaker_ms_bSelectingTaker;

/* _ZN21CHudCompSetPieceTakerC2Ev @002863d0 */
uvria_CHudCompSetPieceTaker *uvria_CHudCompSetPieceTaker_cria(uvria_CHudCompSetPieceTaker *este)
{
    uvria_CHudComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CHudComponent_vt *)(uvria_vt_CHudCompSetPieceTaker + 2);
    return este;
}

/* _ZN21CHudCompSetPieceTakerD1Ev @002863fc */
uvria_CHudCompSetPieceTaker *uvria_CHudCompSetPieceTaker_destroi(uvria_CHudCompSetPieceTaker *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    return este;
}

/* _ZN21CHudCompSetPieceTakerD0Ev @00286400 */
void uvria_CHudCompSetPieceTaker_destroi_e_apaga(uvria_CHudCompSetPieceTaker *este)
{
    uvria_CHudComponent_destroi(&este->peca);
    uvria_apaga(este);
}

/* _ZN21CHudCompSetPieceTaker4InitEi @00286410 */
void uvria_CHudCompSetPieceTaker_Init(uvria_CHudCompSetPieceTaker *este, int32_t jogador)
{
    (void)jogador;
    este->x = 4;
    este->y = 26;
    uvria_CHudCompSetPieceTaker_m_iSelectPlayerTime = 0;
    uvria_CHudCompSetPieceTaker_ms_bSelectingTaker = false;
}
