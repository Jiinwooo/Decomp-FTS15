/* Controle da troca de faixa: a contagem inicia após o sinal de mudança. */
#include "uvria_CFEComponent.h"
typedef struct { uvria_CFEComponent peca; int32_t reservado,contador; } uvria_CFEMusicPlayer;
UVRIA_LAYOUT32(uvria_CFEMusicPlayer,contador,0xa8);
UVRIA_JOGO(_ZN14CFEMusicPlayer14m_bChangeTrackE) extern bool uvria_CFEMusicPlayer_trocar;
UVRIA_JOGO(_ZTV14CFEMusicPlayer) extern const void *const uvria_vt_CFEMusicPlayer[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern uvria_CFEComponent *uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN14CFEMusicPlayerC1Ev @001f5bdc */
uvria_CFEMusicPlayer *uvria_CFEMusicPlayer_cria(uvria_CFEMusicPlayer *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFEMusicPlayer+2);
    este->contador=-1;uvria_CFEMusicPlayer_trocar=false;return este;
}
/* _ZN14CFEMusicPlayer7ProcessEv @001f5c24
*/
bool uvria_CFEMusicPlayer_Process(uvria_CFEMusicPlayer *este)
{
    if(uvria_CFEMusicPlayer_trocar){este->contador=0;uvria_CFEMusicPlayer_trocar=false;}
    if(este->contador>=0)este->contador=(int32_t)((uint32_t)este->contador+1u);
    return false;
}
/* _ZN14CFEMusicPlayerD0Ev @001f5f68 */
void uvria_CFEMusicPlayer_destroi_e_apaga(uvria_CFEMusicPlayer *este)
{uvria_apaga(uvria_CFEComponent_destroi(&este->peca));}
