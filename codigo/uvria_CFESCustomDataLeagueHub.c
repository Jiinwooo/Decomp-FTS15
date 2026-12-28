/* Modo Editar: a liga escolhida, com nome e escudo para mudar e o botão de apagar as mudanças. */
#include "uvria_edicao.h"

typedef struct { uvria_CFEPanelScreen tela; } uvria_CFESCustomDataLeagueHub;
typedef struct { uvria_CFEPanel *itens[2]; } uvria_Paineis_liga;
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t tipo, int32_t total, float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_Menu_da_tela *uvria_CFEPanelMenu_cria(uvria_Menu_da_tela *este, uvria_CFEPanel **paineis, int32_t *textos, int32_t total, int32_t tamanho, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta, void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN9CDataBase18DeleteCustomLeagueEP17TCustomLeagueData) extern void uvria_CDataBase_DeleteCustomLeague(uvria_TCustomLeagueData *liga);
UVRIA_JOGO(_Z18FETU_GetLeagueLogoP6TImageiiPc) extern void uvria_FETU_GetLeagueLogo(uvria_Imagem_2d *imagem, int32_t liga, int32_t tamanho, char *arquivo);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z18FESU_GetLeagueName13ECustomLeaguebb) extern const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga, bool curto, bool usa_personalizado);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool a, bool b);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela, bool animar, void *a, void *b);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(uint16_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente, uint32_t fundo);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t argb, float fator);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_edicao *uvria_CContext_ms_pThis;
UVRIA_JOGO(g_bUpdateTables) extern bool uvria_g_bUpdateTables;
UVRIA_JOGO(g_eCustomImageType) extern int32_t uvria_g_eCustomImageType;
UVRIA_JOGO(g_tEditingLeague) extern uvria_TCustomLeagueData uvria_g_tEditingLeague;
UVRIA_JOGO(_ZTV23CFESCustomDataLeagueHub) extern const void *const uvria_vt_CFESCustomDataLeagueHub[];
UVRIA_JOGO(_ZN23CFESCustomDataLeagueHub7m_pMenuE) extern uvria_Menu_da_tela *uvria_CFESCustomDataLeagueHub_m_pMenu;
UVRIA_JOGO(iEditLeagueHubMenuItems) extern int32_t uvria_iEditLeagueHubMenuItems[2];

/* _ZN23CFESCustomDataLeagueHubC1Ev @0027a098 */
uvria_CFESCustomDataLeagueHub *uvria_CFESCustomDataLeagueHub_cria(uvria_CFESCustomDataLeagueHub *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataLeagueHub + 2);
    return este;
}

/* _ZN23CFESCustomDataLeagueHubD2Ev @0027a0c4 */
uvria_CFESCustomDataLeagueHub *uvria_CFESCustomDataLeagueHub_destroi(uvria_CFESCustomDataLeagueHub *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN23CFESCustomDataLeagueHubD0Ev @0027a0c8 */
void uvria_CFESCustomDataLeagueHub_destroi_e_apaga(uvria_CFESCustomDataLeagueHub *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN23CFESCustomDataLeagueHub12InitHelpTextEv @0027a0d8 */
void uvria_CFESCustomDataLeagueHub_InitHelpText(uvria_CFESCustomDataLeagueHub *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, uvria_FTSstring(0x34), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 5, NULL, -1);
}

/* _ZN23CFESCustomDataLeagueHub4InitEPvS0_ @0027a118
*/
void uvria_CFESCustomDataLeagueHub_Init(uvria_CFESCustomDataLeagueHub *este, void *a, void *b)
{
    (void)a; (void)b;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x3b0, -1);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 1, 2, 1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 14, 1, 1.0f);
    uvria_Paineis_liga *paineis = uvria_novo_vetor(sizeof *paineis, 0, 0);
    *paineis = (uvria_Paineis_liga){0};
    paineis->itens[0] = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    paineis->itens[1] = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 1);
    if (!uvria_CFESCustomDataLeagueHub_m_pMenu) {
        uvria_Menu_da_tela *menu = uvria_novo(sizeof *menu, 0, 0);
        uvria_CFESCustomDataLeagueHub_m_pMenu = uvria_CFEPanelMenu_cria(menu, paineis->itens, uvria_iEditLeagueHubMenuItems, 2, 90, false, -1);
    }
}

/* _ZN23CFESCustomDataLeagueHub4ExitEv @0027a240 */
void uvria_CFESCustomDataLeagueHub_Exit(uvria_CFESCustomDataLeagueHub *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESCustomDataLeagueHub_m_pMenu) {
        uvria_CFESCustomDataLeagueHub_m_pMenu->vt->destroi_e_apaga(uvria_CFESCustomDataLeagueHub_m_pMenu);
        uvria_CFESCustomDataLeagueHub_m_pMenu = NULL;
    }
}

/* _ZN23CFESCustomDataLeagueHub20DeleteLeagueCallbackEiPv @0027a294
*/
bool uvria_CFESCustomDataLeagueHub_DeleteLeagueCallback(int32_t opcao, void *liga)
{
    if (opcao == 0) {
        uvria_CDataBase_DeleteCustomLeague(liga);
        uvria_xsprintf(uvria_g_tEditingLeague.nome, uvria_FESU_GetLeagueName(uvria_g_tEditingLeague.id, false, true));
        uvria_xstrlcpy(uvria_g_tEditingLeague.endereco_escudo, u"", 512);
    }
    return false;
}

/* _ZN23CFESCustomDataLeagueHub7ProcessEv @0027a300
*/
void uvria_CFESCustomDataLeagueHub_Process(uvria_CFESCustomDataLeagueHub *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_CFESCustomDataLeagueHub_m_pMenu->vt->Process(uvria_CFESCustomDataLeagueHub_m_pMenu)) {
        int32_t opcao = uvria_CFESCustomDataLeagueHub_m_pMenu->selecao;
        uvria_g_bUpdateTables = true;
        if (opcao == 1) {
            uvria_g_eCustomImageType = 5;
            uvria_FE_ForwardToScreen(0x42, true, NULL, NULL);
        } else if (opcao == 0) {
            uvria_FE_ForwardToScreen(0x40, true, NULL, NULL);
        }
    }
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 1) {
        uvria_FE_BackToScreen(true, false, true);
    } else if (botao == 5) {
        const uvria_letra *titulo = uvria_FTSstring(0x93b);
        const uvria_letra *mensagem = uvria_FTSstring(0x996);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataLeagueHub_DeleteLeagueCallback, &uvria_g_tEditingLeague, 1, titulo, mensagem, 0, NULL, 0, 128, false);
        uvria_g_bUpdateTables = true;
    }
}

/* _ZN23CFESCustomDataLeagueHub6RenderEv @0027a464
*/
void uvria_CFESCustomDataLeagueHub_Render(uvria_CFESCustomDataLeagueHub *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    uint32_t branco = uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General);
    uint32_t escuro = uvria_XGSColour_AddPercentileAlpha(0xff242424, uvria_CFEComponent_s_fAlpha_General);
    uvria_CFESCustomDataLeagueHub_m_pMenu->vt->Render(uvria_CFESCustomDataLeagueHub_m_pMenu);
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0)->peca);
    uvria_Imagem_2d escudo;
    uvria_FETU_GetLeagueLogo(&escudo, uvria_g_tEditingLeague.id, 3, NULL);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, r.x + r.largura * 0.5f + -36.0f, r.y + r.altura * 0.5f + -72.0f, 72.0f, 72.0f, branco);
    uvria_FESU_SetFont(3);
    uvria_XGSFont_SetColour(escuro, 0);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_PrintfUnicode(r.x + r.largura * 0.5f, r.y + r.altura * 0.5f, uvria_FESU_GetLeagueName(uvria_g_tEditingLeague.id, false, true));
}

/* _ZN23CFESCustomDataLeagueHub12IsFullscreenEv @0027a5e8 */
bool uvria_CFESCustomDataLeagueHub_IsFullscreen(const uvria_CFESCustomDataLeagueHub *este)
{
    (void)este;
    return true;
}
