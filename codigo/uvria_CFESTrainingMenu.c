/* Menu com as seis modalidades de treino. */
#include "uvria_CFESTrainingMenu.h"
UVRIA_JOGO(_ZN9CFEScreenD2Ev) extern uvria_CFEScreen *uvria_CFEScreen_destroi(uvria_CFEScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
/* _ZN16CFESTrainingMenu12InitHelpTextEv @0024611c */
void uvria_CFESTrainingMenu_InitHelpText(uvria_CFESTrainingMenu *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(52),-1);
}
/* _ZN16CFESTrainingMenu6RenderEv @002462b0
*/
void uvria_CFESTrainingMenu_Render(uvria_CFESTrainingMenu *este)
{
    uvria_CFEComponent *componente=&este->menu->peca;
    componente->vt->Render(componente);
}
/* _ZN16CFESTrainingMenu4ExitEv @002462c0
*/
void uvria_CFESTrainingMenu_Exit(uvria_CFESTrainingMenu *este)
{
    if(este->menu){
        uvria_CFEComponent *componente=&este->menu->peca;
        componente->vt->destroi_e_apaga(componente);este->menu=NULL;
    }
}
/* _ZN16CFESTrainingMenuD0Ev @002462ec */
void uvria_CFESTrainingMenu_destroi_e_apaga(uvria_CFESTrainingMenu *este){uvria_CFEScreen_destroi(&este->tela);uvria_apaga(este);}
/* _ZN16CFESTrainingMenu12IsFullscreenEv @002462fc */
bool uvria_CFESTrainingMenu_IsFullscreen(const uvria_CFESTrainingMenu *este){(void)este;return true;}

typedef struct {uint8_t ate_estado[0x84 + UVRIA_PONTEIROS(16)];int32_t estado_tela;} uvria_Contexto_treino;
UVRIA_LAYOUT32(uvria_Contexto_treino,estado_tela,0x84);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_treino *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
/* Seis IDs consecutivos na tabela imutável do jogo. */
UVRIA_JOGO(dado_00608904) extern const int32_t uvria_rotulos_treino[6];
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_CFEMenu *uvria_CFEMenu_cria(uvria_CFEMenu *este,int32_t total,const int32_t *itens,int32_t coluna,int32_t linha,int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_CFEMenu *este,int32_t indice,int32_t botao,bool trava,const int32_t *textos,int32_t inicio,int32_t total,int32_t *valor,float escala,uvria_letra **nomes,int32_t extra);
/* _ZN16CFESTrainingMenu4InitEPvS0_ @00246038
*/
void uvria_CFESTrainingMenu_Init(uvria_CFESTrainingMenu *este,void *a,void *b)
{
    (void)a;(void)b;
    if(uvria_CContext_ms_pThis->estado_tela==2)return;
    uvria_CFETitle_Setup_id(este->tela.titulo,933,-1);
    este->menu=uvria_CFEMenu_cria(uvria_novo(sizeof *este->menu,0,0),6,uvria_rotulos_treino,2,0,0);
    for(int32_t i=0;i<este->menu->total;++i)uvria_CFEMenu_SetOption(este->menu,i,0,false,NULL,0,0,NULL,1.0f,NULL,0);
}
