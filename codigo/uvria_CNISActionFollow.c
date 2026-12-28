/* Segue uma posição do roteiro até o instante definido para o jogador. */
#include "uvria_CNISActionFollow.h"
#include "uvria_CPlayer.h"
struct uvria_CNISPlayerSeq {
    uvria_CPlayer *jogador;
    uint8_t desconhecido_4[4];
    uvria_CNISAction *acao, *acao_atual;
    void *cabeca, *cabeca_atual;
    uvria_CNISScene *cena;
};
UVRIA_LAYOUT32(uvria_CNISPlayerSeq, cena, 0x18);

UVRIA_JOGO(_ZTV16CNISActionFollow) extern const void *const uvria_vt_CNISActionFollow[];
UVRIA_JOGO(_ZN15CNISRelVariableD2Ev) extern uvria_CNISRelVariable *uvria_CNISRelVariable_destroi(uvria_CNISRelVariable *valor);
UVRIA_JOGO(_ZN10CNISActionD2Ev) extern uvria_CNISAction *uvria_CNISAction_destroi(uvria_CNISAction *acao);
UVRIA_JOGO(_ZN10CNISAction4InitEPS_P13CNISPlayerSeq) extern void uvria_CNISAction_Init(uvria_CNISAction *acao, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq);
UVRIA_JOGO(_ZN10CNISAction7ProcessEi) extern int uvria_CNISAction_Process(uvria_CNISAction *acao, int delta);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZNK15CNISRelVariable3GetEPK9CNISScene) extern uvria_TPoint uvria_CNISRelVariable_Get(const uvria_CNISRelVariable *valor, const uvria_CNISScene *cena);
UVRIA_JOGO(_ZN7CPlayer14SetUrgencyTimeEib) extern void uvria_CPlayer_SetUrgencyTime(uvria_CPlayer *jogador, int tempo, bool forca);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(uvria_CPlayer *jogador, uvria_TPoint ponto);

static uvria_CNISAction *limpa_seguir(uvria_CNISActionFollow *este)
{
    este->acao.vt = (const uvria_CNISAction_vt *)(uvria_vt_CNISActionFollow + 2);
    uvria_CNISRelVariable_destroi(&este->alvo);
    return uvria_CNISAction_destroi(&este->acao);
}
/* _ZN16CNISActionFollowD1Ev @002e44fc */
uvria_CNISActionFollow *uvria_CNISActionFollow_destroi(uvria_CNISActionFollow *este)
{
    return (uvria_CNISActionFollow *)limpa_seguir(este);
}
/* _ZN16CNISActionFollowD0Ev @002e4538 */
void uvria_CNISActionFollow_destroi_e_apaga(uvria_CNISActionFollow *este)
{
    limpa_seguir(este);
    uvria_apaga(este);
}
/* _ZN16CNISActionFollow4InitEP10CNISActionP13CNISPlayerSeq @002e457c */
void uvria_CNISActionFollow_Init(uvria_CNISActionFollow *este, uvria_CNISAction *anterior, uvria_CNISPlayerSeq *seq)
{
    uvria_CNISAction_Init(&este->acao, anterior, seq);
    if (este->acao.atualiza_ao_iniciar)
        este->destino = uvria_CNISRelVariable_Get(&este->alvo, seq->cena);
}
/* _ZN16CNISActionFollow7ProcessEi @002e45d0 : o ramo 0x2e4630 só seria alcançável se o temporário local de Get ocupasse o mesmo endereço de um membro do objeto externo.
*/
int uvria_CNISActionFollow_Process(uvria_CNISActionFollow *este, int delta)
{
    uvria_CPlayer *jogador = este->acao.sequencia->jogador;
    uvria_CPlayer_SetUrgencyTime(jogador, este->urgencia, false);
    este->destino = uvria_CNISRelVariable_Get(&este->alvo, este->acao.sequencia->cena);
    uvria_CPlayer_SetMoveDest_ponto(jogador, este->destino);
    if ((int16_t)este->acao.tempo < este->urgencia)
        return uvria_CNISAction_Process(&este->acao, delta);
    return 1;
}
