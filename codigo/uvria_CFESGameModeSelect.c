/* Seleção de modo: ciclo de vida e apresentação da tela. */
#include "uvria_CFESGameModeSelect.h"
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZTV18CFESGameModeSelect) extern const void *const uvria_vt_CFESGameModeSelect[];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
void uvria_CFESGameModeSelect_Exit(uvria_CFESGameModeSelect *este);
/* _ZN18CFESGameModeSelectC1Ev @0022a0ec */
uvria_CFESGameModeSelect *uvria_CFESGameModeSelect_cria(uvria_CFESGameModeSelect *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESGameModeSelect + 2);
    este->menu=NULL; este->reservado=NULL; este->quadros=NULL;
    return este;
}
static void uvria_desmonta_modos(uvria_CFESGameModeSelect *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESGameModeSelect + 2);
    uvria_CFESGameModeSelect_Exit(este);
    uvria_CFEPanelScreen_destroi(&este->tela);
}
/* _ZN18CFESGameModeSelectD2Ev @0022a128 */
uvria_CFESGameModeSelect *uvria_CFESGameModeSelect_destroi(uvria_CFESGameModeSelect *este)
{
    uvria_desmonta_modos(este); return este;
}
/* _ZN18CFESGameModeSelectD0Ev @0022a164 */
void uvria_CFESGameModeSelect_destroi_e_apaga(uvria_CFESGameModeSelect *este)
{
    uvria_desmonta_modos(este); uvria_apaga(este);
}
/* _ZN18CFESGameModeSelect12InitHelpTextEv @0022abe0 */
void uvria_CFESGameModeSelect_InitHelpText(uvria_CFESGameModeSelect *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    const uvria_letra *texto=uvria_FTSstring(0x34);
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,texto,-1);
}
/* _ZN18CFESGameModeSelect6RenderEv @0022b1d4 */
void uvria_CFESGameModeSelect_Render(uvria_CFESGameModeSelect *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    uvria_CFEComponent *menu=&este->menu->base.peca;
    menu->vt->Render(menu);
}
/* _ZN18CFESGameModeSelect12IsFullscreenEv @0022b348 */
bool uvria_CFESGameModeSelect_IsFullscreen(const uvria_CFESGameModeSelect *este)
{
    (void)este; return true;
}

UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN7CSeason10SaveExistsE9ESaveSlot) extern bool uvria_CSeason_SaveExists(int32_t slot);
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int32_t slot,bool partida);
UVRIA_JOGO(_ZN7CSeason7SetSlotE9ESaveSlot) extern void uvria_CSeason_SetSlot(int32_t slot);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativa);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);

/* _ZN18CFESGameModeSelect18StartNewTournamentEv @0022a02c
*/
void uvria_CFESGameModeSelect_StartNewTournament(void)
{
    int32_t slot=2;
    while (uvria_CSeason_SaveExists(slot)) ++slot;
    if (slot>=10) {
        const uvria_letra *titulo=uvria_FTSstring(0x93b);
        const uvria_letra *mensagem=uvria_FTSstring(0x63a);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,mensagem,0,NULL,0,128,false);
        return;
    }
    uvria_FE_eMode=5;
    uvria_CDataBase_Init(slot,false);
    uvria_CSeason_SetSlot(slot);
    uvria_CSeason_SetActive(true);
    uvria_FE_ResetFlow();
    uvria_FE_FlowForward();
}
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_modos;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_modos *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t indice);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t tamanho,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t tamanho,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEPanelMenuC2EPP8CFEPanelPiPPKciibi) extern uvria_Menu_modos *uvria_CFEPanelMenu_cria_imagens(uvria_Menu_modos *este,uvria_CFEPanel **paineis,int32_t *textos,const char **imagens,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
UVRIA_JOGO(iGameModeSelectTextIDs) extern int32_t uvria_iGameModeSelectTextIDs[4];
UVRIA_JOGO(sGameModeSelectImages) extern const char *uvria_sGameModeSelectImages[4];
UVRIA_JOGO(MP_cMyProfile) extern uint8_t uvria_MP_cMyProfile[1];
UVRIA_JOGO(_ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger) extern bool uvria_CMyProfile_IsVIPAreaUnlocked(void *perfil,int32_t area);
UVRIA_JOGO(_ZN8CFEPanel6SetVipEv) extern void uvria_CFEPanel_SetVip(uvria_CFEPanel *este);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN18CFESGameModeSelect9InitStatsEv) extern void uvria_CFESGameModeSelect_InitStats(uvria_CFESGameModeSelect *este);
UVRIA_JOGO(_ZN18CFESGameModeSelect19InitTournamentStatsEv) extern void uvria_CFESGameModeSelect_InitTournamentStats(uvria_CFESGameModeSelect *este);
/* _ZN18CFESGameModeSelect4InitEPvS0_ @0022a1a8
*/
void uvria_CFESGameModeSelect_Init(uvria_CFESGameModeSelect *este,void *a,void *b)
{
    (void)a; (void)b;
    uvria_CSeason_SetActive(false);
    if (uvria_CContext_ms_pThis->direcao!=2) {
        for (int32_t i=0; i<4; ++i) uvria_CFEPanelScreen_AddPanel(&este->tela,1<<i,1,1.0f);
        uvria_Paineis_modos *lista=uvria_novo_vetor(sizeof *lista,0,0);
        /* A lista só sai desta função depois de os quatro painéis substituírem estes zeros. */
        memset(lista,0,sizeof *lista);
        for (int32_t i=0; i<4; ++i) lista->itens[i]=uvria_CFEPanelScreen_GetPanel(&este->tela,i,0);
        uvria_Menu_modos *menu=uvria_novo(sizeof *menu,0,0);
        este->menu=uvria_CFEPanelMenu_cria_imagens(menu,lista->itens,uvria_iGameModeSelectTextIDs,uvria_sGameModeSelectImages,4,90,false,-1);
        for (int32_t i=0; i<3; ++i) {
            if (!uvria_CMyProfile_IsVIPAreaUnlocked(uvria_MP_cMyProfile,i))
                uvria_CFEPanel_SetVip(uvria_CFEPanelScreen_GetPanel(&este->tela,i,0));
        }
        uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x137,-1);
        uvria_CFESGameModeSelect_InitStats(este);
    }
    uvria_CFESGameModeSelect_InitTournamentStats(este);
}
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
/* _ZN18CFESGameModeSelect4ExitEv @0022ac08
*/
void uvria_CFESGameModeSelect_Exit(uvria_CFESGameModeSelect *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->menu) {
        uvria_CFEComponent *p=&este->menu->base.peca;
        p->vt->destroi_e_apaga(p); este->menu=NULL;
    }
    if (!este->quadros) return;
    for (int32_t i=0; i<4; ++i) {
        if (este->quadros[i]) {
            uvria_CFEComponent *p=&este->quadros[i]->peca;
            p->vt->destroi_e_apaga(p); este->quadros[i]=NULL;
        }
    }
    if (este->quadros) uvria_apaga_vetor(este->quadros);
    este->quadros=NULL;
}
typedef struct { int32_t torneios[14]; } uvria_Ano_modos;
typedef struct { uint8_t cabecalho[0x14]; uvria_Ano_modos anos[12]; uint8_t resto[0x2e4-0x14-12*0x38]; } uvria_Temporada_modos;
typedef struct { uvria_letra texto[256]; int32_t temporada,torneio,time,extra; } uvria_Resumo_modos;
UVRIA_LAYOUT_FIXO(uvria_Resumo_modos,temporada,0x200);
UVRIA_TAMANHO_FIXO(uvria_Temporada_modos,0x2e4);
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_Temporada_modos uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_ZN7CSeason16LoadFileInfoOnlyE9ESaveSlot) extern void uvria_CSeason_LoadFileInfoOnly(int32_t slot);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN7CSeason17GetCycleYearIndexEv) extern int32_t uvria_CSeason_GetCycleYearIndex(void);
UVRIA_JOGO(_ZN7CSeason25GetTeamManTournamentIndexEv) extern int32_t uvria_CSeason_GetTeamManTournamentIndex(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino,const uvria_letra *texto,int32_t limite);
/* _ZN18CFESGameModeSelect11GetSaveStatE9ESaveSlotR5CStati @0022b284
*/
bool uvria_CFESGameModeSelect_GetSaveStat(uvria_CFESGameModeSelect *este,int32_t slot,uvria_Resumo_modos *saida,int32_t numero)
{
    (void)este;
    if (!uvria_CSeason_SaveExists(slot)) return false;
    uvria_CSeason_LoadFileInfoOnly(slot);
    int32_t temporada=uvria_CSeason_GetSeasonID();
    int32_t ano=uvria_CSeason_GetCycleYearIndex();
    int32_t indice=uvria_CSeason_GetTeamManTournamentIndex();
    int32_t torneio=uvria_MC_tSeasonInfo[temporada].anos[ano].torneios[indice];
    const uvria_letra *titulo=uvria_FTSstring(0x263);
    uvria_xsprintf_c(saida->texto,"%s %i",titulo,numero);
    uvria_FESU_Capitalize(saida->texto,saida->texto,256);
    saida->temporada=temporada; saida->torneio=torneio;
    saida->time=uvria_CSeason_GetUserTeamID(); saida->extra=0;
    return true;
}
