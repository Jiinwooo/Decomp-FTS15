/* Inicialização da tela de configurações de toque e outros controles. */
#include "uvria_CFESControl_3.h"
UVRIA_JOGO(tGame) extern uvria_TGame_controle_3 uvria_tGame;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_controle_3 *uvria_CContext_ms_pThis;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_controle_3 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t coluna,int32_t tamanho,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(dado_006c47fc) extern int32_t uvria_rotulos_painel_controle[3];
UVRIA_JOGO(dado_006c4808) extern int32_t uvria_rotulos_menu_controle[5];
UVRIA_JOGO(dado_006c47e0) extern int32_t uvria_opcoes_controle[7];
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_Menu_painel_controle_3 *uvria_CFEPanelMenu_cria(uvria_Menu_painel_controle_3 *este,uvria_CFEPanel **paineis,int32_t *textos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN10CMyProfile4LoadEv) extern void uvria_CMyProfile_Load(uvria_Perfil_controle_3 *este);
UVRIA_JOGO(_ZN11CFESControl22SetupOnTouchDescTablesEv) extern void uvria_CFESControl_SetupOnTouchDescTables(uvria_CFESControl_3 *este);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_Menu_contrato_3 *uvria_CFEMenu_cria(uvria_Menu_contrato_3 *este,int32_t total,int32_t *itens,int32_t a,int32_t b,int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_Menu_contrato_3 *este,int32_t indice,int32_t botao,bool trava,const int32_t *textos,int32_t inicio,int32_t total,const int32_t *valor,float escala,uvria_letra **nomes,int32_t extra);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este,float x,float y,int32_t ancora,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN10CFEControlC1E14EFEControlMode) extern uvria_CFEControl *uvria_CFEControl_cria(uvria_CFEControl *este,int32_t modo);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);

static void cria_paineis(uvria_CFESControl_3 *este)
{
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,3,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,14,1,1.0f);
    if(este->em_partida)uvria_CFEPanelScreen_GetPanel(&este->tela,1,0)->opcoes=1;
    uvria_Paineis_controle_3 *p=uvria_novo_vetor(sizeof *p,0,0);
    for(int32_t i=0;i<3;i++)p->itens[i]=NULL;
    for(int32_t i=0;i<3;i++)p->itens[i]=uvria_CFEPanelScreen_GetPanel(&este->tela,0,i);
    uvria_Menu_painel_controle_3 *m=uvria_novo(sizeof *m,0,0);
    este->menu_painel=uvria_CFEPanelMenu_cria(m,p->itens,uvria_rotulos_painel_controle,3,90,true,-1);
    uvria_CFETitle *titulo=este->tela.tela.titulo;
    const uvria_letra *texto=uvria_FTSstring(0x97);
    uvria_CFETitle_Setup_texto(titulo,texto,-1);
}
static void prepara_menu_controle(uvria_CFESControl_3 *este)
{
    if(!uvria_tGame.em_partida)uvria_CMyProfile_Load(&uvria_MP_cMyProfile);
    memcpy(este->anteriores,uvria_MP_cMyProfile.ajustes,5);
    memcpy(este->ajustes,este->anteriores,5);
    este->modo_controle=este->ajustes[0];
    uvria_CFESControl_SetupOnTouchDescTables(este);
    este->selecoes[0]=este->ajustes[1];
    este->selecoes[3]=este->ajustes[4];
    este->selecoes[1]=este->ajustes[3];
    este->selecoes[2]=este->ajustes[2];
    uvria_Menu_contrato_3 *menu=uvria_novo(sizeof *menu,0,0);
    este->menu=uvria_CFEMenu_cria(menu,5,uvria_rotulos_menu_controle,1,4,1);
    uvria_CFEMenu_SetOption(este->menu,0,1,false,uvria_opcoes_controle,0,2,&este->modo_controle,1.0f,NULL,0);
    uvria_CFEMenu_SetOption(este->menu,1,1,false,uvria_opcoes_controle+4,0,3,&este->selecoes[0],1.0f,NULL,0);
    uvria_CFEMenu_SetOption(este->menu,2,1,false,uvria_opcoes_controle+2,0,2,&este->selecoes[3],1.0f,NULL,0);
    uvria_CFEMenu_SetOption(este->menu,3,1,false,uvria_opcoes_controle+4,0,3,&este->selecoes[1],1.0f,NULL,0);
    uvria_CFEMenu_SetOption(este->menu,4,1,false,uvria_opcoes_controle+2,0,2,&este->selecoes[2],1.0f,NULL,0);
    uvria_CFEComponent *p=&este->menu->peca;
    float x=uvria_CFEComponent_GetDrawX(p);
    float altura=uvria_CContext_s_fViewportHeight+uvria_CContext_s_fViewportHeight;
    float y=uvria_CFEComponent_GetDrawY(&este->menu->peca);
    uvria_CFEComponent_SetPosition(p,x,altura+y,0,NULL);
}
static void centraliza(uvria_CFEPanel *p,uvria_CFEComponent *c)
{
    float w=uvria_CFEComponent_GetDrawW(&p->peca);
    float cw=uvria_CFEComponent_GetDrawW(c);
    float h=uvria_CFEComponent_GetDrawH(&p->peca);
    float ch=uvria_CFEComponent_GetDrawH(c);
    uvria_CFEPanel_AddComponent(p,c,w*0.5f-cw*0.5f,h*0.5f-ch*0.5f,0,false,false);
}
static void cria_controles(uvria_CFESControl_3 *este)
{
    uvria_CFEControl *c=uvria_novo(sizeof *c,0,0);
    este->controles[1]=uvria_CFEControl_cria(c,1);
    c=uvria_novo(sizeof *c,0,0);
    este->controles[0]=uvria_CFEControl_cria(c,0);
    uvria_CFEPanel *p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    centraliza(p,&este->controles[0]->peca);
    centraliza(p,&este->controles[1]->peca);
    p=uvria_CFEPanelScreen_GetPanel(&este->tela,1,0);
    centraliza(p,&este->menu->peca);
    este->aba=0;
    este->controles[0]->peca.desconhecido_1c[0]=0;
    este->controles[1]->peca.desconhecido_1c[0]=0;
    este->descricao[0]->peca.desconhecido_1c[0]=0;
    este->descricao[1]->peca.desconhecido_1c[0]=0;
    este->menu->peca.desconhecido_1c[0]=0;
    if(este->aba==2)este->menu->peca.desconhecido_1c[0]=1;
    else if(este->aba==0||este->aba==1) {
        if(este->modo_controle==0)este->controles[este->aba]->peca.desconhecido_1c[0]=1;
        else este->descricao[este->aba]->peca.desconhecido_1c[0]=1;
    }
}
/* _ZN11CFESControl4InitEPvS0_ @00227060
*/
void uvria_CFESControl_Init(uvria_CFESControl_3 *este,void *a,void *b)
{
    (void)a;(void)b;
    este->em_partida=uvria_tGame.em_partida;
    if(uvria_CContext_ms_pThis->direcao==2)return;
    cria_paineis(este);
    prepara_menu_controle(este);
    cria_controles(este);
}
