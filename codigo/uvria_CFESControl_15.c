/* Tela de controles: descrição dos toques, abas, opções e o que vai para o serviço de estatísticas. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEControl.h"
#include "uvria_CFEPanelMenu_15.h"
#include "uvria_CFEMenu_15.h"
#include "uvria_CFETable_15.h"
#include "uvria_CFEStatsBox_15.h"
#include "uvria_CMyProfile_15.h"

enum { ABA_BOTOES, ABA_GESTOS, ABA_OPCOES, ABAS };
enum { ACAO_VOLTAR = 1, ACAO_AJUDA = 6, TELA_INICIAL_CONTROLES = 9 };
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_Controles_15 controles, antes;        /* 0xec; antes = como estavam ao abrir a tela */
    int32_t modo;                               /* 0xf8 */
    uvria_CFETable_15 *descricoes[2];           /* no lugar do desenho dos controles, no modo de toque */
    int32_t troca_automatica, opcao_3, opcao_4, opcao_2;
    bool em_partida;
    uvria_CFEControl *desenhos[2];              /* 0x118 */
    uvria_CFEMenu_15 *menu;
    int32_t aba;
    uvria_CFEPanelMenu_15 *abas;
} uvria_CFESControl_15;
UVRIA_LAYOUT32(uvria_CFESControl_15, modo, 0xf8);
UVRIA_LAYOUT32(uvria_CFESControl_15, troca_automatica, 0x104);
UVRIA_LAYOUT32(uvria_CFESControl_15, desenhos, 0x118);
UVRIA_LAYOUT32(uvria_CFESControl_15, abas, 0x128);
typedef struct { uint8_t desconhecido_0[0x8640 + UVRIA_PONTEIROS(74)]; uvria_Controles_15 *controles; } uvria_Jogo_dos_controles_15;
UVRIA_LAYOUT32(uvria_Jogo_dos_controles_15, controles, 0x8640);

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_15 uvria_MP_cMyProfile;
UVRIA_JOGO(tGame) extern uvria_Jogo_dos_controles_15 uvria_tGame;
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(sAutoSwitchOptionsEnglish) extern const uvria_letra *uvria_sAutoSwitchOptionsEnglish[3];
UVRIA_JOGO(sOnOffOpsStringEnglish) extern const uvria_letra *uvria_sOnOffOpsStringEnglish[2];
UVRIA_JOGO(sControlModeOptionsEnglish) extern const uvria_letra *uvria_sControlModeOptionsEnglish[2];
UVRIA_JOGO(dado_006c47fc) extern int32_t uvria_rotulos_painel_controle[ABAS];
UVRIA_JOGO(dado_006c4808) extern int32_t uvria_rotulos_menu_controle[5];
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(SYSIGM_iStartScreen) extern int32_t uvria_SYSIGM_iStartScreen;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern uvria_Item_texto_15 *uvria_CStat_cria_tipo(uvria_Item_texto_15 *este, int32_t tipo);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_15 *uvria_CFETable_cria(uvria_Tabela_simples_15 *este, int32_t linhas, int32_t colunas, int32_t grupo, int32_t outro, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_15 *este, int32_t coluna, int32_t linha, const uvria_letra *texto, bool copia, int32_t limite);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable_15 *este, int32_t coluna, int32_t linha, int32_t opcoes, const char *imagem, int32_t time, float largura, float altura, int32_t indice);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(uvria_CFETable_15 *este, int32_t coluna, int32_t linha, int32_t alinhamento, int32_t fonte, float escala, uint32_t cor, uint32_t opcoes, float largura);
UVRIA_JOGO(_ZN8CFETable11SetCellFlagEiii) extern void uvria_CFETable_SetCellFlag(uvria_CFETable_15 *este, int32_t coluna, int32_t linha, int32_t opcao);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_15 *este, int32_t linha, float altura);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_15 *este, int32_t coluna, float largura);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int evento, bool final, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(_ZN7CFEMenu13OptionChangedERii) extern bool uvria_CFEMenu_OptionChanged(void *este, int32_t *valor, int32_t indice);
UVRIA_JOGO(_ZN10CGameSetup21GetFixedPlayerControlEi) extern bool uvria_CGameSetup_GetFixedPlayerControl(int32_t lado);
UVRIA_JOGO(_ZN10CGameSetup13GetPlayerSideEi) extern int uvria_CGameSetup_GetPlayerSide(int jogador);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(void *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a, bool b, bool c);
UVRIA_JOGO(_Z11SYSIGM_Backv) extern void uvria_SYSIGM_Back(void);
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(void *este);
UVRIA_JOGO(_Z21IGM_MPPauseUpdateLinkv) extern bool uvria_IGM_MPPauseUpdateLink(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(void *este);
UVRIA_JOGO(_ZN9CFEScreen23Scroller_GetCurrentPageE23ePageNav_DirectionFlags) extern int32_t uvria_CFEScreen_Scroller_GetCurrentPage(void *este, uint32_t direcao);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(void *este, void *peca, float x, float y, int32_t ancora, bool a, bool b);

/* _ZN11CFESControl17GetControlOptionsEi @00228680 : quadro com o nome da aba e, na das opções, o de cada opção
*/
uvria_Item_texto_15 uvria_CFESControl_GetControlOptions(int32_t aba)
{
    uvria_Item_texto_15 quadro;
    uvria_CStat_cria_tipo(&quadro, 0);
    uvria_xsnprintf(quadro.textos[0], 512, u"%s", uvria_FTSstring(uvria_rotulos_painel_controle[aba]));
    if (aba == ABA_OPCOES) {
        for (int32_t i = 0; i < 4; ++i) uvria_xsnprintf(quadro.textos[1 + i], 512, u"%s", uvria_FTSstring(uvria_rotulos_menu_controle[i]));
        quadro.total = 5;
    } else {
        uvria_xsnprintf(quadro.textos[1], 512, u"%s", uvria_FTSstring(0x2d2));
        quadro.total = 2;
    }
    return quadro;
}

/* _ZN11CFESControl37LogFlurryEventsControlSettingsChangedEv @00228450
*/
void uvria_CFESControl_LogFlurryEventsControlSettingsChanged(uvria_CFESControl_15 *este)
{
    const uvria_Controles_15 *antes = &este->antes, agora = uvria_MP_cMyProfile.opcoes.controles;
    if (antes->troca_automatica != agora.troca_automatica)
        uvria_FootballAnalytics_LogEvent_valor(0x2e, 0, uvria_sAutoSwitchOptionsEnglish[agora.troca_automatica], uvria_aEvents[0x2e]);
    if (antes->opcao_4 != agora.opcao_4)
        uvria_FootballAnalytics_LogEvent_valor(0x2f, 0, uvria_sOnOffOpsStringEnglish[agora.opcao_4], uvria_aEvents[0x2f]);
    if (antes->opcao_2 != agora.opcao_2)
        uvria_FootballAnalytics_LogEvent_valor(0x30, 0, uvria_sOnOffOpsStringEnglish[agora.opcao_2], uvria_aEvents[0x30]);
    if (antes->opcao_3 != agora.opcao_3)
        uvria_FootballAnalytics_LogEvent_valor(0x31, 0, uvria_sAutoSwitchOptionsEnglish[agora.opcao_3], uvria_aEvents[0x31]);
    if (antes->modo != agora.modo)
        uvria_FootballAnalytics_LogEvent_valor(0x32, 0, uvria_sControlModeOptionsEnglish[agora.modo], uvria_aEvents[0x32]);
}

static void mostra_aba(uvria_CFESControl_15 *este)
{
    este->desenhos[0]->peca.desconhecido_1c[0] = 0;
    este->desenhos[1]->peca.desconhecido_1c[0] = 0;
    este->descricoes[0]->desconhecido_1c[0] = 0;
    este->descricoes[1]->desconhecido_1c[0] = 0;
    este->menu->peca.desconhecido_1c[0] = 0;
    if (este->aba == ABA_OPCOES) este->menu->peca.desconhecido_1c[0] = 1;
    else if (este->aba == ABA_GESTOS || este->aba == ABA_BOTOES) {
        if (este->modo) este->descricoes[este->aba]->desconhecido_1c[0] = 1;
        else este->desenhos[este->aba]->peca.desconhecido_1c[0] = 1;
    }
}

static void processa_opcoes(uvria_CFESControl_15 *este)
{
    uvria_Controles_15 *perfil = &uvria_MP_cMyProfile.opcoes.controles;
    int32_t valor;
    este->menu->peca.vt->Process(&este->menu->peca);
    if (uvria_CFEMenu_OptionChanged(este->menu, &valor, 0) == 1) perfil->modo = (uint8_t)este->modo;
    if (uvria_CFEMenu_OptionChanged(este->menu, &valor, 1) == 1) perfil->troca_automatica = (uint8_t)este->troca_automatica;
    if (uvria_CFEMenu_OptionChanged(este->menu, &valor, 2) == 1) perfil->opcao_2 = (uint8_t)este->opcao_2;
    if (uvria_CFEMenu_OptionChanged(este->menu, &valor, 3) == 1) perfil->opcao_3 = (uint8_t)este->opcao_3;
    if (uvria_CFEMenu_OptionChanged(este->menu, &valor, 4) == 1) perfil->opcao_4 = (uint8_t)este->opcao_4;
}

static void guarda_e_sai(uvria_CFESControl_15 *este)
{
    uvria_Ajustes_do_perfil_15 *opcoes = &uvria_MP_cMyProfile.opcoes;
    /* cada modo de controle tem a sua câmera; quem está com o jogador fixo não muda */
    if (!uvria_CGameSetup_GetFixedPlayerControl(uvria_CGameSetup_GetPlayerSide(0))) {
        if (este->controles.modo == 1 && este->modo == 0) {
            opcoes->camera = 0;
            opcoes->zoom = 5;
            uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        } else if (este->controles.modo == 0 && este->modo == 1) {
            opcoes->camera = 3;
            uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
        }
    }
    este->controles.modo = (uint8_t)este->modo;
    este->controles.troca_automatica = (uint8_t)este->troca_automatica;
    este->controles.opcao_3 = (uint8_t)este->opcao_3;
    este->controles.opcao_4 = (uint8_t)este->opcao_4;
    este->controles.opcao_2 = (uint8_t)este->opcao_2;
    opcoes->controles = este->controles;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    if (uvria_tGame.controles) *uvria_tGame.controles = opcoes->controles;
    uvria_CFESControl_LogFlurryEventsControlSettingsChanged(este);
    if (uvria_SYSIGM_iStartScreen != TELA_INICIAL_CONTROLES) {
        uvria_FE_BackToScreen(1, 0, 1);
        return;
    }
    uvria_SYSIGM_Back();
    uvria_SNDFE_Music_Pause();
}

/* _ZN11CFESControl7ProcessEv @00227fe8
*/
void uvria_CFESControl_Process(uvria_CFESControl_15 *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_XNET_bAreLinked && !uvria_IGM_MPPauseUpdateLink()) uvria_FE_BackToScreen(1, 0, 1);
    este->desenhos[0]->peca.vt->Process(&este->desenhos[0]->peca);
    este->desenhos[1]->peca.vt->Process(&este->desenhos[1]->peca);
    if (este->abas->peca.vt->Process(&este->abas->peca)) {
        este->aba = este->abas->apertada;
        mostra_aba(este);
    }
    if (este->aba == ABA_OPCOES) processa_opcoes(este);

    const int32_t acao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (acao == ACAO_VOLTAR) guarda_e_sai(este);
    else if (acao == ACAO_AJUDA) {
        const int32_t pagina = uvria_CFEScreen_Scroller_GetCurrentPage(&este->tela.tela, 2);
        if (pagina != 1 && pagina != 2) return;
        const uvria_letra *titulo = uvria_FTSstring(0x3d5);
        uvria_CMessageBoxHandler_NewMessageBox(0, 0, 0, titulo, uvria_FTSstring(pagina == 2 ? 0x307 : 0x306), 0, 0, 0, 128, 0);
    }
}

/* tabela de uma aba: a bolinha e, ao lado, o que o toque faz */
static void cria_descricao(uvria_CFETable_15 **tabela, uvria_CFEPanel *painel, int32_t linhas, const int32_t *textos)
{
    uvria_letra texto[256];
    *tabela = uvria_CFETable_cria(uvria_novo(sizeof(uvria_Tabela_simples_15), 0, 0), linhas, 2, 0, 0, 0);
    uvria_CFETable_SetColWidth(*tabela, 0, 30.0f);
    uvria_CFETable_SetColWidth(*tabela, 1, uvria_CContext_s_fViewportWidth * 3.0f * 0.25f - 30.0f);
    uvria_CFETable_SetRowHeight(*tabela, -2, uvria_CFEComponent_GetDrawH(&painel->peca) / (float)linhas);
    uvria_CFETable_SetCellTextAttr(*tabela, 1, -2, 0, 2, 1.0f, 0xffffffff, 0, -1.0f);
    for (int32_t i = 0; i < linhas; ++i) {
        const float largura = uvria_CFEComponent_GetDrawH(&painel->peca) / 18.0f;
        uvria_CFETable_SetCellImageOverride(*tabela, 0, i, 0x400, "fe_circle.png", -1, largura, uvria_CFEComponent_GetDrawH(&painel->peca) / 18.0f, -1);
    }
    if (linhas == 5) uvria_xsnprintf(texto, 256, u"•");      /* sobra: o primeiro texto cobre */
    for (int32_t i = 0; i < linhas; ++i) {
        uvria_xsnprintf(texto, 256, u"%s", uvria_FTSstring(textos[i]));
        uvria_CFETable_SetCellLabel(*tabela, 1, i, texto, 0, 0);
    }
    uvria_CFETable_SetCellFlag(*tabela, -2, -2, 0x600);
}

static void centraliza(uvria_CFEPanel *painel, uvria_CFETable_15 *tabela)
{
    const float x = uvria_CFEComponent_GetDrawW(&painel->peca) * 0.5f;
    const float x_tabela = x - uvria_CFEComponent_GetDrawW(tabela) * 0.5f;
    const float y = uvria_CFEComponent_GetDrawH(&painel->peca) * 0.5f;
    uvria_CFEPanel_AddComponent(painel, tabela, x_tabela, y - uvria_CFEComponent_GetDrawH(tabela) * 0.5f, 0, 0, 0);
}

/* _ZN11CFESControl22SetupOnTouchDescTablesEv @00227704
*/
void uvria_CFESControl_SetupOnTouchDescTables(uvria_CFESControl_15 *este)
{
    static const int32_t botoes[5] = { 0xa1c, 0xa1d, 0xa1e, 0xa1f, 0xa20 }, gestos[4] = { 0xa1c, 0xa21, 0xa22, 0xa23 };
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    cria_descricao(&este->descricoes[0], painel, 5, botoes);
    cria_descricao(&este->descricoes[1], painel, 4, gestos);
    centraliza(painel, este->descricoes[0]);
    centraliza(painel, este->descricoes[1]);
}
