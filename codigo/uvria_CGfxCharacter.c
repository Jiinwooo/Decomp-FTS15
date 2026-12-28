/* Configuração, recursos globais e sombra de personagem. */
#include "uvria_CGfxCharacter.h"
UVRIA_JOGO(_ZN13CGfxCharacter10s_pAnimLibE) extern void *uvria_CGfxCharacter_biblioteca_animacao;
UVRIA_JOGO(_ZN13CGfxCharacter10s_pMegaRTTE) extern void *uvria_CGfxCharacter_textura_global;
UVRIA_JOGO(_ZN8CAnimLibD2Ev) extern void *uvria_CAnimLib_destroi(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture) extern void uvria_CResourceManager_DeleteRenderToTexture(void *);
UVRIA_JOGO(_ZN13CGfxCharacter19DeleteDefaultModelsEv) extern void uvria_CGfxCharacter_DeleteDefaultModels(void);
UVRIA_JOGO(_ZN10CGfxShadow21RenderModelFakeShadowEP9CXGSModelfP12CXGSMatrix32S3_) extern void uvria_CGfxShadow_RenderModelFakeShadow(uvria_CXGSModel *,float,uvria_CXGSMatrix32 *,uvria_CXGSMatrix32 *);

/* _ZN13CGfxCharacter9SetTeamIDEi @0017ce8c */
void uvria_CGfxCharacter_SetTeamID(uvria_CGfxCharacter *este,int equipe)
{
    este->equipe=equipe;
}

/* _ZN13CGfxCharacter8ShutdownEv @0017e17c */
void uvria_CGfxCharacter_Shutdown(void)
{
    if(uvria_CGfxCharacter_biblioteca_animacao){
        uvria_apaga(uvria_CAnimLib_destroi(uvria_CGfxCharacter_biblioteca_animacao));
        uvria_CGfxCharacter_biblioteca_animacao=NULL;
    }
    if(uvria_CGfxCharacter_textura_global){
        uvria_CResourceManager_DeleteRenderToTexture(uvria_CGfxCharacter_textura_global);
        uvria_CGfxCharacter_textura_global=NULL;
    }
    uvria_CGfxCharacter_DeleteDefaultModels();
}

/* _ZN13CGfxCharacter6SetLODEii @0017e7dc */
void uvria_CGfxCharacter_SetLOD(uvria_CGfxCharacter *este,int detalhe,int nivel)
{
    este->detalhe=detalhe; este->detalhe_atual=nivel; este->detalhe_destino=nivel;
}

/* _ZN13CGfxCharacter6SetKitEi @0017edcc */
void uvria_CGfxCharacter_SetKit(uvria_CGfxCharacter *este,int kit)
{
    este->uniforme=kit;
}

/* _ZN13CGfxCharacter12RenderShadowEP12CXGSMatrix32 @0018118c
*/
void uvria_CGfxCharacter_RenderShadow(uvria_CGfxCharacter *este,uvria_CXGSMatrix32 *projecao)
{
    uvria_CXGSModel *m=este->modelo;
    uvria_CXGSMatrix32 *anterior=*m->matriz_externa;
    *m->matriz_externa=&este->transformacao;
    float instante=este->fase*m->escala_animacao;
    float fim=(float)(int32_t)((uint32_t)m->quadros-1u);
    m->quadro=instante>fim?fim:instante;
    uvria_CGfxShadow_RenderModelFakeShadow(m,este->fase,projecao,&este->transformacao);
    *este->modelo->matriz_externa=anterior;
}

/* _ZN13CGfxCharacter17SetPlayerIsKeeperEb @00181a28 */
void uvria_CGfxCharacter_SetPlayerIsKeeper(uvria_CGfxCharacter *este,bool goleiro)
{
    este->goleiro=goleiro;
}

