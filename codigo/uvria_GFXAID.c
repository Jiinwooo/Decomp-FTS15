/* Indicadores gráficos de direção, movimento e linha de impedimento. */
#include "uvria_GFXAID.h"
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcaoTexIndicador *uvria_CXGSTexLoadOptions_cria(uvria_OpcaoTexIndicador *);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_CXGSVertexList *uvria_CXGSVertexList_cria(uvria_CXGSVertexList *,const uvria_ConfigListaIndicador *);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_CXGSVertexList *);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEv) extern void uvria_CXGSVertexList_Unlock_todos(uvria_CXGSVertexList *);
UVRIA_JOGO(GFXAID_pAnalogueDirectionIndicator) extern uvria_CXGSVertexList *uvria_GFXAID_pAnalogueDirectionIndicator[2];
UVRIA_JOGO(GFXAID_pBounceIndicator) extern uvria_CXGSVertexList *uvria_GFXAID_pBounceIndicator;
UVRIA_JOGO(GFXAID_pMoveIndicator) extern uvria_CXGSVertexList *uvria_GFXAID_pMoveIndicator;
UVRIA_JOGO(GFXAID_pOffsideLine1) extern uvria_CXGSVertexList *uvria_GFXAID_pOffsideLine1;
UVRIA_JOGO(GFXAID_pOffsideLine2) extern uvria_CXGSVertexList *uvria_GFXAID_pOffsideLine2;
UVRIA_JOGO(GFXAID_pOffsideBox) extern uvria_CXGSVertexList *uvria_GFXAID_pOffsideBox;
static void elimina(uvria_CXGSVertexList **lista){if(*lista){(*lista)->vt->destroi_e_apaga(*lista);*lista=NULL;}}
static void configura(uvria_ConfigListaIndicador *c,uvria_MaterialIndicador *m,bool direcao)
{
    c->primitiva=5;c->formato=3;c->cor=direcao?0:4;c->normal=0;c->modo_uv=2;c->opcoes=0;c->modo_buffer=direcao?0:3;
    c->mistura=0;c->escala=1.0f;c->capacidade=direcao?4:8;c->tipos=0;c->material=NULL;
    for(unsigned i=0;i<4;i++) c->parametros[i]=0;
    c->parametros[4]=0; c->parametros[5]=0;
    uvria_CXGSTexLoadOptions_cria(&c->tex);c->id_material=-1;c->total_auxiliares=0;
    *m=(uvria_MaterialIndicador){.total_texturas=1};
    if(direcao){__builtin_memcpy(m->caminho,"PKG:/Data/HUD/InGame_Direction.png",sizeof "PKG:/Data/HUD/InGame_Direction.png");__builtin_memcpy(m->shader,"basic_alpha",sizeof "basic_alpha");}
    else{__builtin_memcpy(m->caminho,"PKG:/data/fx/dash0.png",sizeof "PKG:/data/fx/dash0.png");__builtin_memcpy(m->shader,"basic_alpha_col",sizeof "basic_alpha_col");}
    c->material=m;
}
static uvria_CXGSVertexList *cria(const uvria_ConfigListaIndicador *c)
{
    uvria_CXGSVertexList *lista=uvria_novo(sizeof *lista,0,0);return uvria_CXGSVertexList_cria(lista,c);
}

/* _Z32GFXAID_PlayerDirectionMarkerKillv @003684a0 */
void uvria_GFXAID_PlayerDirectionMarkerKill(void)
{
    elimina(&uvria_GFXAID_pAnalogueDirectionIndicator[0]);elimina(&uvria_GFXAID_pAnalogueDirectionIndicator[1]);
}

/* _Z26GFXAID_BounceIndicatorKillv @00368a18 */
void uvria_GFXAID_BounceIndicatorKill(void){elimina(&uvria_GFXAID_pBounceIndicator);}

/* _Z24GFXAID_MoveIndicatorKillv @00368ecc */
void uvria_GFXAID_MoveIndicatorKill(void){elimina(&uvria_GFXAID_pMoveIndicator);}

/* _Z22GFXAID_OffsideLineFreev @00367e30 */
void uvria_GFXAID_OffsideLineFree(void)
{
    elimina(&uvria_GFXAID_pOffsideLine1);elimina(&uvria_GFXAID_pOffsideLine2);elimina(&uvria_GFXAID_pOffsideBox);
}

/* _Z32GFXAID_PlayerDirectionMarkerInitv @00367f10
 * A única instrução sem execução é a falha do protetor de pilha.
*/
void uvria_GFXAID_PlayerDirectionMarkerInit(void)
{
    uvria_ConfigListaIndicador config;uvria_MaterialIndicador material;
    configura(&config,&material,true);
    for(unsigned i=0;i<2;i++){
        uvria_GFXAID_pAnalogueDirectionIndicator[i]=cria(&config);
        uvria_CXGSVertexList_Lock(uvria_GFXAID_pAnalogueDirectionIndicator[i]);
        uvria_CXGSVertexList *lista=uvria_GFXAID_pAnalogueDirectionIndicator[i];
        uvria_VerticeIndicador *v=lista->vt->ReserveVertex(lista,4);
        const float x=0x1.9998p-1f,y=0.001f,z=i?-2*x:-x,uv=i?-2.0f:-1.0f;
        v[0]=(uvria_VerticeIndicador){-x,y,0,0,0};v[1]=(uvria_VerticeIndicador){x,y,0,1,0};
        v[2]=(uvria_VerticeIndicador){-x,y,z,0,uv};v[3]=(uvria_VerticeIndicador){x,y,z,1,uv};
        uvria_CXGSVertexList_Unlock_todos(uvria_GFXAID_pAnalogueDirectionIndicator[i]);
    }
}

/* _Z24GFXAID_MoveIndicatorInitv @00368a68
*/
void uvria_GFXAID_MoveIndicatorInit(void)
{
    uvria_ConfigListaIndicador config;uvria_MaterialIndicador material;
    configura(&config,&material,false);uvria_GFXAID_pMoveIndicator=cria(&config);
}
