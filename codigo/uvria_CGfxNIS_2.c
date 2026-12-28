/* Desenho dos dois objetos das cenas não interativas. Prova nativa ASan complementar com arrays de dois objetos rejeitou a terceira iteração. */
#include "uvria_pontos.h"
typedef struct uvria_PropNIS_2 uvria_PropNIS_2;
typedef struct {
    void (*destroi)(uvria_PropNIS_2 *),(*apaga)(uvria_PropNIS_2 *);
    void (*Render)(uvria_PropNIS_2 *,bool);
} uvria_PropVTNIS_2;
struct uvria_PropNIS_2 { const uvria_PropVTNIS_2 *vt;void *modelo;uint32_t desconhecido_08;uvria_CXGSMatrix32 matriz; };
UVRIA_JOGO(tGame) extern uint32_t uvria_tGame;
UVRIA_JOGO(_ZN7CGfxNIS10ms_bActiveE) extern bool uvria_CGfxNIS_ms_bActive[2];
UVRIA_JOGO(_ZN7CGfxNIS18ms_bUseWorldMatrixE) extern bool uvria_CGfxNIS_ms_bUseWorldMatrix[2];
UVRIA_JOGO(_ZN7CGfxNIS8ms_pPropE) extern uvria_PropNIS_2 *uvria_CGfxNIS_ms_pProp[2];
UVRIA_JOGO(_Z22NIS_GetLastFrameActivev) extern int32_t uvria_NIS_GetLastFrameActive(void);
/* _ZN7CGfxNIS6RenderEv @00186b0c
*/
void uvria_CGfxNIS_Render(void){
    uint32_t frame=uvria_tGame==0;
    if((int32_t)(frame-(uint32_t)uvria_NIS_GetLastFrameActive())>=2)return;
    for(int i=0;i<2;i++){
        if(uvria_CGfxNIS_ms_bActive[i]&&uvria_CGfxNIS_ms_pProp[i]){
            uvria_PropNIS_2 *p=uvria_CGfxNIS_ms_pProp[i];
            p->vt->Render(p,uvria_CGfxNIS_ms_bUseWorldMatrix[i]);
        }
    }
}
