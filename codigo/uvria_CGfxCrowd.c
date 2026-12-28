/* Consultas, capacidade e envio das arquibancadas ao renderizador. */
#include "uvria_CGfxCrowd.h"
UVRIA_JOGO(_ZN9CGfxCrowd12ms_tAnimInfoE) extern uvria_AnimacoesTorcida uvria_CGfxCrowd_ms_tAnimInfo;
UVRIA_JOGO(_ZN9CGfxCrowd15ms_bInitialisedE) extern bool uvria_CGfxCrowd_ms_bInitialised;
UVRIA_JOGO(_ZN9CGfxCrowd14ms_iStandCountE) extern int uvria_CGfxCrowd_ms_iStandCount;
UVRIA_JOGO(_ZN9CGfxCrowd8m_pStandE) extern uvria_Arquibancadas uvria_CGfxCrowd_m_pStand;
UVRIA_JOGO(_ZN9CGfxCrowd12ms_iCapacityE) extern uint32_t uvria_CGfxCrowd_ms_iCapacity;
UVRIA_JOGO(_ZN14CGfxCrowdStand6RenderEv) extern void uvria_CGfxCrowdStand_Render(uvria_Arquibancada *);

/* _ZN9CGfxCrowd11GetAnimInfoEi @0015f460
*/
uvria_AnimacaoTorcida * uvria_CGfxCrowd_GetAnimInfo(int tipo)
{
    return &uvria_CGfxCrowd_ms_tAnimInfo.itens[tipo];
}

/* _ZN9CGfxCrowd6RenderEv @0015f564
*/
void uvria_CGfxCrowd_Render(void)
{
    if(uvria_CGfxCrowd_ms_bInitialised) for(int i=0;i<uvria_CGfxCrowd_ms_iStandCount;i++) if(uvria_CGfxCrowd_m_pStand.itens[i]) uvria_CGfxCrowdStand_Render(uvria_CGfxCrowd_m_pStand.itens[i]);
}

/* _ZN9CGfxCrowd19GetNumCrowdSectionsE15EStadiumSection @0015fa24
*/
int uvria_CGfxCrowd_GetNumCrowdSections(int setor)
{
    return uvria_CGfxCrowd_m_pStand.itens[setor]->secoes;
}

/* _ZN9CGfxCrowd22CalculateTotalCapacityEv @00161414
*/
void uvria_CGfxCrowd_CalculateTotalCapacity(void)
{
    uvria_CGfxCrowd_ms_iCapacity=0;
    for(int i=0;i<uvria_CGfxCrowd_ms_iStandCount;i++) uvria_CGfxCrowd_ms_iCapacity+=uvria_CGfxCrowd_m_pStand.itens[i]->capacidade;
}


