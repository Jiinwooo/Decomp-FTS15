/* Permissão de execução de movimentos do jogador pelo estado da animação. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t desc_0[0x30]; int estado;uint8_t desc_34[8];int quadro;uint8_t desc_40[0xf0 + UVRIA_PONTEIROS(1)];int8_t trava; } uvria_Estado_ply;
typedef struct { uint16_t indicadores; } uvria_Indicacao_ply;
typedef struct { uint8_t desc[0x14 + UVRIA_PONTEIROS(2)];int inicio; } uvria_Animacao_ply;
UVRIA_JOGO(_ZN12CAnimManager12StateInfoGetEi) extern const uvria_Indicacao_ply *uvria_CAnimManager_StateInfoGet(int estado);
UVRIA_JOGO(_ZN7CPlayer11GetAnimDataEv) extern const uvria_Animacao_ply *uvria_CPlayer_GetAnimData(uvria_Estado_ply *jogador);
/* _Z10PLY_RUN_OKP7CPlayer @002f4ed4 */
bool uvria_PLY_RUN_OK(uvria_Estado_ply *jogador)
{
    return (uvria_CAnimManager_StateInfoGet(jogador->estado)->indicadores&1u)!=0;
}
/* _Z10PLY_ACT_OKP7CPlayer @002f4eec */
bool uvria_PLY_ACT_OK(uvria_Estado_ply *jogador)
{
    int quadro=jogador->quadro;const uvria_Animacao_ply *animacao=uvria_CPlayer_GetAnimData(jogador);return quadro>=animacao->inicio && jogador->trava<=0;
}
