/* Cadência de renderização e limite de quadros descartados. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(GFXRENDER_iTargetTime) extern int32_t uvria_GFXRENDER_iTargetTime;
UVRIA_JOGO(GFXRENDER_iFrameSkipCount) extern int32_t uvria_GFXRENDER_iFrameSkipCount;
UVRIA_JOGO(GFXRENDER_bForceRender) extern bool uvria_GFXRENDER_bForceRender;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern int32_t uvria_SYSCORE_GetTick(void);
UVRIA_JOGO(usleep) extern int uvria_usleep(uint32_t);
/* _Z26GFXRENDER_ProcessFrameTimev @0036c8d8
 * Ensaios de fronteira com alvo zero: tick=100, contador=1, ligado=1
 * e tick=364, contador=0, sem forçar: rejeitam mutantes dos limites
 * 1->2 e 331->332. Alterar atraso<=0 para <=1 é equivalente porque
 * 1 também renderiza sem espera na janela seguinte.
*/
bool uvria_GFXRENDER_ProcessFrameTime(void){
    int32_t agora=uvria_SYSCORE_GetTick();
    uvria_GFXRENDER_iTargetTime=(int32_t)((uint32_t)uvria_GFXRENDER_iTargetTime+33u);
    int32_t atraso=(int32_t)((uint32_t)agora-(uint32_t)uvria_GFXRENDER_iTargetTime);
    bool render=true;
    if(atraso<=0&&atraso>=-500){
        if(atraso< -8)uvria_usleep((uint32_t)(-8-atraso)*1000u);
    }else if(atraso>0&&atraso<34){
        /* Dentro de uma janela de quadro. */
    }else if(atraso>=34&&atraso<331&&uvria_GFXRENDER_iFrameSkipCount<(uvria_XNET_bAreLinked?1:10)){
        render=false;
    }else uvria_GFXRENDER_iTargetTime=agora;
    if(uvria_GFXRENDER_bForceRender){
        uvria_GFXRENDER_iFrameSkipCount=0;
        uvria_GFXRENDER_bForceRender=false;
        return true;
    }
    if(render)uvria_GFXRENDER_iFrameSkipCount=0;
    else uvria_GFXRENDER_iFrameSkipCount=(int32_t)((uint32_t)uvria_GFXRENDER_iFrameSkipCount+1u);
    return render;
}
