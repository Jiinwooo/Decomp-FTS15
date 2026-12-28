/* Quadro a quadro da tela do torneio: troca de página pelo menu e a rolagem de cada uma. */
#include "uvria_CFESSeasonOptions_13.h"

UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t indice);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern void uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen17Scroller_SetStyleEjii7TPointFf) extern void uvria_CFEScreen_Scroller_SetStyle(uvria_CFEScreen *este,uint32_t qual,int32_t estilo,int32_t direcao,uvria_CXGSVector32x2 area,float velocidade);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason20SetDisplayTournIndexE16ETournamentIndex) extern void uvria_CSeason_SetDisplayTournIndex(int32_t indice);
UVRIA_JOGO(_ZN17CFESSeasonOptions16m_bPrevMatchTypeE) extern bool uvria_CFESSeasonOptions_tem_anterior;
UVRIA_JOGO(_ZN17CFESSeasonOptions14m_bHaveResultsE) extern bool uvria_CFESSeasonOptions_tem_resultados;
UVRIA_JOGO(_ZN17CFESSeasonOptions17m_ePrevTournIndexE) extern int32_t uvria_CFESSeasonOptions_torneio_anterior;
UVRIA_JOGO(_ZN17CFESSeasonOptions13m_eTournIndexE) extern int32_t uvria_CFESSeasonOptions_torneio;
UVRIA_JOGO(_ZTV16CFESeasonResults) extern const void *const uvria_vt_CFESeasonResults[];
UVRIA_JOGO(_ZN16CFESeasonResults4InitEP8CFEPanel) extern void uvria_CFESeasonResults_Init(uvria_CFESeasonResults *este,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN9CFEScreen13Scroller_InitEj) extern void uvria_CFEScreen_Scroller_Init(uvria_CFEScreen *este,uint32_t total);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEScreen26Scroller_SetScrollableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetScrollableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZN9CFEScreen25Scroller_SetTouchableAreaEjffff) extern void uvria_CFEScreen_Scroller_SetTouchableArea(uvria_CFEScreen *este,uint32_t qual,float x,float y,float largura,float altura);
UVRIA_JOGO(_ZTV17CFESeasonFixtures) extern const void *const uvria_vt_CFESeasonFixtures[];
UVRIA_JOGO(_ZN17CFESeasonFixtures4InitEP8CFEPanel) extern void uvria_CFESeasonFixtures_Init(uvria_CFESeasonFixtures *este,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZTV19CFESeasonViewTables) extern const void *const uvria_vt_CFESeasonViewTables[];
UVRIA_JOGO(_ZN19CFESeasonViewTables4InitEP8CFEPanel) extern void uvria_CFESeasonViewTables_Init(uvria_CFESeasonViewTables *este,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZTV20CFESeasonMyTeamStats) extern const void *const uvria_vt_CFESeasonMyTeamStats[];
UVRIA_JOGO(_ZN20CFESeasonMyTeamStats4InitEP8CFEPanelP9CFEScreen) extern void uvria_CFESeasonMyTeamStats_Init(uvria_CFESeasonMyTeamStats *este,uvria_CFEPanel *painel,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN8CFETable14GetTableHeightEv) extern float uvria_CFETable_GetTableHeight(uvria_CFETable *este);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(iSeasonMenuOptions) extern int32_t uvria_iSeasonMenuOptions[5];
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN9CFEScreen15Scroller_DeleteEv) extern void uvria_CFEScreen_Scroller_Delete(uvria_CFEScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel17NullAllComponentsEv) extern void uvria_CFEPanel_NullAllComponents(uvria_CFEPanel *este);
UVRIA_JOGO(_ZTV24CFESeasonTournamentStats) extern const void *const uvria_vt_CFESeasonTournamentStats[];
UVRIA_JOGO(_ZN24CFESeasonTournamentStats4InitEP8CFEPanel) extern void uvria_CFESeasonTournamentStats_Init(uvria_CFESeasonTournamentStats *este,uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN17CFESSeasonOptions19DeleteTournCallbackEiPv) extern bool uvria_CFESSeasonOptions_DeleteTournCallback(int32_t opcao,void *dados);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_ZN17CFESSeasonOptions7m_pMenuE) extern uvria_Menu_temporada_3 *uvria_CFESSeasonOptions_menu;

static int32_t trunca(float x)
{
    if (x != x) return 0;
    if (x >= 2147483648.0f) return INT32_MAX;
    if (x <= -2147483648.0f) return INT32_MIN;
    return (int32_t)x;
}
static void processa(uvria_CFEComponent *peca) { if (peca) peca->vt->Process(peca); }
static void apaga(uvria_CFEComponent *peca) { if (peca) peca->vt->destroi_e_apaga(peca); }
static void prende(uvria_CFEScreen *tela, uint32_t i, uvria_CFEComponent *peca)
{
    uvria_CFEComponent_SetScroller(peca, uvria_CFEScreen_Scroller_Get(tela, i), tela);
    uvria_CFEComponent_Scroller_Process_Component(peca);
    uvria_CFEScreen_Scroller_SetStyle(tela, i, 1, 0, (uvria_CXGSVector32x2){ uvria_CContext_s_fViewportWidth, uvria_CContext_s_fViewportHeight }, 3.0f);
}
static void *nova_pagina(uint32_t bytes, const void *const *tabela_virtual)
{
    uvria_CFEComponent *peca = uvria_novo(bytes, 0, 0);
    memset(peca, 0, bytes);
    uvria_CFEComponent_cria(peca);
    peca->vt = (const uvria_CFEComponent_vt *)(tabela_virtual + 2);
    return peca;
}

static void abre_resultados(uvria_CFESSeasonOptions_13 *este, uvria_CFEPanel *painel)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    uvria_CFEComponent *area = &painel->peca;
    uvria_CSeason_SetDisplayTournIndex(uvria_CFESSeasonOptions_tem_anterior && !uvria_CFESSeasonOptions_tem_resultados ? uvria_CFESSeasonOptions_torneio_anterior : uvria_CFESSeasonOptions_torneio);
    este->selecao = UVRIA_PAGINA_RESULTADOS;
    este->resultados = nova_pagina(sizeof *este->resultados, uvria_vt_CFESeasonResults);
    uvria_CFESeasonResults_Init(este->resultados, painel);
    uvria_CFEScreen_Scroller_Init(tela, (uint32_t)este->resultados->total);
    for (int32_t i = 0; i < este->resultados->total; ++i) {
        uvria_CFEComponent *tabela = &este->resultados->tabelas[i]->peca;
        int32_t altura = trunca(uvria_CFEComponent_GetDrawH(tabela) + 20.0f);
        if (altura <= trunca(uvria_CFEComponent_GetDrawH(area))) continue;
        float x = uvria_CFEComponent_GetDrawX(area), y = uvria_CFEComponent_GetDrawY(area), w = uvria_CFEComponent_GetDrawW(area);
        uvria_CFEScreen_Scroller_SetScrollableArea(tela, (uint32_t)i, x, y, w, (float)altura - 6.0f);
        x = uvria_CFEComponent_GetDrawX(area);
        y = uvria_CFEComponent_GetDrawY(area) + 2.0f;
        w = uvria_CFEComponent_GetDrawW(area);
        uvria_CFEScreen_Scroller_SetTouchableArea(tela, (uint32_t)i, x, y, w, uvria_CFEComponent_GetDrawH(area) - 4.0f);
        prende(tela, (uint32_t)i, tabela);
    }
}

static void abre_jogos(uvria_CFESSeasonOptions_13 *este, uvria_CFEPanel *painel)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    uvria_CSeason_SetDisplayTournIndex(uvria_CFESSeasonOptions_torneio);
    este->selecao = UVRIA_PAGINA_JOGOS;
    este->jogos = nova_pagina(sizeof *este->jogos, uvria_vt_CFESeasonFixtures);
    uvria_CFESeasonFixtures_Init(este->jogos, painel);
    uvria_CFEComponent *tabela = &este->jogos->tabelas[este->jogos->atual]->peca;
    int32_t altura = trunca(uvria_CFEComponent_GetDrawH(tabela) + 20.0f);
    if (altura <= trunca(uvria_CFEComponent_GetDrawH(&painel->peca))) return;
    uvria_CFEScreen_Scroller_Init(tela, 1);
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&painel->peca);
    uvria_CFEScreen_Scroller_SetScrollableArea(tela, 0, r.x, r.y, r.largura, (float)altura);
    uvria_CFEScreen_Scroller_SetTouchableArea(tela, 0, r.x, r.y + 2.0f, r.largura, r.altura - 4.0f);
    prende(tela, 0, tabela);
}

static void abre_tabela(uvria_CFESSeasonOptions_13 *este, uvria_CFEPanel *painel)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    int32_t torneio = 0;
    if (uvria_CSeason_GetSeasonID() != 8) torneio = uvria_CFESSeasonOptions_tem_anterior ? uvria_CFESSeasonOptions_torneio_anterior : uvria_CFESSeasonOptions_torneio;
    uvria_CSeason_SetDisplayTournIndex(torneio);
    este->selecao = UVRIA_PAGINA_TABELA;
    este->tabelas = nova_pagina(sizeof *este->tabelas, uvria_vt_CFESeasonViewTables);
    uvria_CFESeasonViewTables_Init(este->tabelas, painel);
    if (este->tabelas->total != 1) return;
    uvria_CFEScreen_Scroller_Init(tela, 1);
    uvria_CFEComponent *tabela = &este->tabelas->tabelas[0]->peca;
    int32_t altura = trunca(uvria_CFEComponent_GetDrawH(tabela) + 20.0f);
    if (altura <= trunca(uvria_CFEComponent_GetDrawH(&painel->peca))) return;
    float x = uvria_CFEComponent_GetDrawX(tabela), y = uvria_CFEComponent_GetDrawY(tabela), w = uvria_CFEComponent_GetDrawW(tabela);
    uvria_CFEScreen_Scroller_SetScrollableArea(tela, 0, x, y, w, (float)altura);
    x = uvria_CFEComponent_GetDrawX(tabela);
    y = uvria_CFEComponent_GetDrawY(tabela) + 2.0f;
    w = uvria_CFEComponent_GetDrawW(tabela);
    uvria_CFEScreen_Scroller_SetTouchableArea(tela, 0, x, y, w, uvria_CFEComponent_GetDrawH(&painel->peca) - 4.0f);
    prende(tela, 0, tabela);
}

static void abre_time(uvria_CFESSeasonOptions_13 *este, uvria_CFEPanel *painel)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    uvria_CSeason_SetDisplayTournIndex(uvria_CFESSeasonOptions_torneio);
    este->selecao = UVRIA_PAGINA_TIME;
    este->time = nova_pagina(sizeof *este->time, uvria_vt_CFESeasonMyTeamStats);
    uvria_CFESeasonMyTeamStats_Init(este->time, painel, tela);
    int32_t altura = trunca(uvria_CFEComponent_GetDrawH(&painel->peca) + 20.0f);
    if (altura <= trunca(uvria_CFEComponent_GetDrawH(&painel->peca))) return;
    uvria_CFEScreen_Scroller_Init(tela, 1);
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&painel->peca);
    uvria_CFETable *tabela = este->time->tabela;
    float y = uvria_CFEComponent_GetDrawY(&tabela->peca);
    uvria_CFEScreen_Scroller_SetScrollableArea(tela, 0, r.x, y, r.largura, uvria_CFETable_GetTableHeight(tabela));
    uvria_CFEScreen_Scroller_SetTouchableArea(tela, 0, r.x, r.y + 2.0f, r.largura, r.altura - 4.0f);
    prende(tela, 0, &tabela->peca);
}

static void fecha_pagina(uvria_CFESSeasonOptions_13 *este)
{
    switch (este->selecao) {
    case UVRIA_PAGINA_RESULTADOS: apaga(&este->resultados->peca); este->resultados = NULL; break;
    case UVRIA_PAGINA_JOGOS: apaga(&este->jogos->peca); este->jogos = NULL; break;
    case UVRIA_PAGINA_TABELA: apaga(&este->tabelas->peca); este->tabelas = NULL; break;
    case UVRIA_PAGINA_TIME: apaga(&este->time->peca); este->time = NULL; break;
    case UVRIA_PAGINA_DESTAQUES: apaga(&este->destaques->peca); este->destaques = NULL; break;
    }
}

/* _ZN17CFESSeasonOptions7ProcessEv @00254ed0

 * novo=uvria_CFESeasonResults|uvria_CFESeasonFixtures|uvria_CFESeasonViewTables|uvria_CFESeasonMyTeamStats|uvria_CFESeasonTournamentStats
 * uvria_CFESeasonResults_Init.este.total=0..3 uvria_CFESeasonResults_Init.este.tabelas=! uvria_CFESeasonFixtures_Init.este.atual=0..11 uvria_CFESeasonFixtures_Init.este.tabelas=!
 * uvria_CFESeasonViewTables_Init.este.total=0,1,1 uvria_CFESeasonViewTables_Init.este.tabelas=! uvria_CFESeasonMyTeamStats_Init.este.tabela=! atual=0..11 tabelas=! tabela=!
 * ret(uvria_CSeason_GetSeasonID)=0,7,8 ret(uvria_CFEComponent_GetDrawH)=0.0..200.0 ret(uvria_CFEHelpTextManager_Process)=0,1,5 */
void uvria_CFESSeasonOptions_Process(uvria_CFESSeasonOptions_13 *este)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    uvria_CFETitle_Setup_texto(tela->titulo, uvria_FTSstring(uvria_iSeasonMenuOptions[este->selecao]), -1);
    uvria_CFEPanelScreen_Process(&este->tela);
    switch (este->selecao) {
    case UVRIA_PAGINA_RESULTADOS: uvria_CFEComponent_Scroller_Process_Component(&este->resultados->tabelas[este->resultados->atual]->peca); break;
    case UVRIA_PAGINA_JOGOS: uvria_CFEComponent_Scroller_Process_Component(&este->jogos->tabelas[este->jogos->atual]->peca); break;
    case UVRIA_PAGINA_TABELA: uvria_CFEComponent_Scroller_Process_Component(&este->tabelas->tabelas[este->tabelas->atual]->peca); break;
    case UVRIA_PAGINA_TIME: uvria_CFEComponent_Scroller_Process_Component(&este->time->tabela->peca); break;
    }
    processa(&este->destaques->peca);
    processa(&este->jogos->peca);
    processa(&este->time->peca);
    processa(&este->resultados->peca);
    processa(&este->tabelas->peca);
    if (uvria_CFESSeasonOptions_menu->vt->Process(uvria_CFESSeasonOptions_menu) && uvria_CFESSeasonOptions_menu->selecao != este->selecao) {
        uvria_CFEScreen_Scroller_Delete(tela);
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
        fecha_pagina(este);
        uvria_CFEPanel_NullAllComponents(painel);
        switch (uvria_CFESSeasonOptions_menu->selecao) {
        case UVRIA_PAGINA_RESULTADOS: abre_resultados(este, painel); break;
        case UVRIA_PAGINA_JOGOS: abre_jogos(este, painel); break;
        case UVRIA_PAGINA_TABELA: abre_tabela(este, painel); break;
        case UVRIA_PAGINA_TIME: abre_time(este, painel); break;
        case UVRIA_PAGINA_DESTAQUES:
            uvria_CSeason_SetDisplayTournIndex(uvria_CFESSeasonOptions_torneio);
            este->selecao = UVRIA_PAGINA_DESTAQUES;
            este->destaques = nova_pagina(sizeof *este->destaques, uvria_vt_CFESeasonTournamentStats);
            uvria_CFESeasonTournamentStats_Init(este->destaques, painel);
            break;
        }
    }
    int32_t botao = uvria_CFEHelpTextManager_Process(tela->ajuda);
    if (botao == 5) {
        const uvria_letra *titulo = uvria_FTSstring(0x893);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESSeasonOptions_DeleteTournCallback, NULL, 1, titulo, uvria_FTSstring(0x894), 0, NULL, 0, 128, false);
    } else if (botao == 1) uvria_FE_BackToScreen(true, false, true);
}
