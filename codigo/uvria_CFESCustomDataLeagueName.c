/* Modo Editar: digitar o nome da liga. */
#include "uvria_edicao.h"

typedef struct { uvria_CFEPanelScreen tela; } uvria_CFESCustomDataLeagueName;
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t tipo, int32_t total, float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, uvria_CFEComponent *componente, float x, float y, int32_t ancora, bool largura, bool altura);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb) extern uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este, bool mostra, const uvria_letra *dica, int32_t tipo, float largura, bool flag);
UVRIA_JOGO(_ZN11CFEKeyboard13HideTextFieldEv) extern void uvria_CFEKeyboard_HideTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard13ShowTextFieldEv) extern void uvria_CFEKeyboard_ShowTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard14SetMaxNumCharsEi) extern void uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboard *este, int32_t maximo);
UVRIA_JOGO(_ZN11CFEKeyboard18CheckMinimumLengthEv) extern bool uvria_CFEKeyboard_CheckMinimumLength(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard9GetStringEv) extern uvria_letra *uvria_CFEKeyboard_GetString(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard9SetStringEPKw) extern void uvria_CFEKeyboard_SetString(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta, void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN9CDataBase12UpdateLeagueEP17TCustomLeagueData) extern void uvria_CDataBase_UpdateLeague(uvria_TCustomLeagueData *liga);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool a, bool b);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_edicao *uvria_CContext_ms_pThis;
UVRIA_JOGO(g_tEditingLeague) extern uvria_TCustomLeagueData uvria_g_tEditingLeague;
UVRIA_JOGO(_ZTV24CFESCustomDataLeagueName) extern const void *const uvria_vt_CFESCustomDataLeagueName[];
UVRIA_JOGO(_ZN24CFESCustomDataLeagueName12ms_pKeyboardE) extern uvria_CFEKeyboard *uvria_CFESCustomDataLeagueName_ms_pKeyboard;

/* _ZN24CFESCustomDataLeagueName12BackCallbackEiPv @0027a5f0
*/
bool uvria_CFESCustomDataLeagueName_BackCallback(int32_t opcao, void *dados)
{
    (void)dados;
    if (opcao == 0) uvria_FE_BackToScreen(true, false, true);
    else uvria_CFEKeyboard_ShowTextField(uvria_CFESCustomDataLeagueName_ms_pKeyboard);
    return false;
}

/* _ZN24CFESCustomDataLeagueNameC2Ev @0027a63c */
uvria_CFESCustomDataLeagueName *uvria_CFESCustomDataLeagueName_cria(uvria_CFESCustomDataLeagueName *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataLeagueName + 2);
    return este;
}

static void apaga_teclado(void)
{
    if (uvria_CFESCustomDataLeagueName_ms_pKeyboard) {
        uvria_CFEComponent *teclado = &uvria_CFESCustomDataLeagueName_ms_pKeyboard->peca;
        teclado->vt->destroi_e_apaga(teclado);
        uvria_CFESCustomDataLeagueName_ms_pKeyboard = NULL;
    }
}

static void desmonta(uvria_CFESCustomDataLeagueName *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataLeagueName + 2);
    apaga_teclado();
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN24CFESCustomDataLeagueNameD1Ev @0027a668 */
uvria_CFESCustomDataLeagueName *uvria_CFESCustomDataLeagueName_destroi(uvria_CFESCustomDataLeagueName *este)
{
    desmonta(este);
    return este;
}

/* _ZN24CFESCustomDataLeagueNameD0Ev @0027a6d8 */
void uvria_CFESCustomDataLeagueName_destroi_e_apaga(uvria_CFESCustomDataLeagueName *este)
{
    desmonta(este);
    uvria_apaga(este);
}

/* _ZN24CFESCustomDataLeagueName12InitHelpTextEv @0027a750 */
void uvria_CFESCustomDataLeagueName_InitHelpText(uvria_CFESCustomDataLeagueName *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, uvria_FTSstring(0x34), -1);
    ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 0, uvria_FTSstring(0x37), -1);
}

/* _ZN24CFESCustomDataLeagueName4InitEPvS0_ @0027a79c
*/
void uvria_CFESCustomDataLeagueName_Init(uvria_CFESCustomDataLeagueName *este, void *a, void *b)
{
    (void)a; (void)b;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, 1.0f);
    uvria_CFEKeyboard *teclado = uvria_novo(sizeof *teclado, 0, 0);
    uvria_CFEKeyboard_cria(teclado, true, uvria_FTSstring(0x7b4), 0, -1.0f, false);
    uvria_CFESCustomDataLeagueName_ms_pKeyboard = teclado;
    uvria_CFEKeyboard_SetString(teclado, uvria_g_tEditingLeague.nome);
    uvria_CFEKeyboard_SetMaxNumChars(uvria_CFESCustomDataLeagueName_ms_pKeyboard, 31);
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x3b0, -1);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x7b4));
    painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEPanel_AddComponent(painel, &uvria_CFESCustomDataLeagueName_ms_pKeyboard->peca, uvria_CContext_s_fViewportWidth * 0.5f, 48.0f, 0, false, false);
}

/* _ZN24CFESCustomDataLeagueName4ExitEv @0027a8ec */
void uvria_CFESCustomDataLeagueName_Exit(uvria_CFESCustomDataLeagueName *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    apaga_teclado();
}

/* _ZN24CFESCustomDataLeagueName7ProcessEv @0027a940
*/
void uvria_CFESCustomDataLeagueName_Process(uvria_CFESCustomDataLeagueName *este)
{
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 0) {
        if (uvria_CFEKeyboard_CheckMinimumLength(uvria_CFESCustomDataLeagueName_ms_pKeyboard)) {
            memset(uvria_g_tEditingLeague.nome, 0, sizeof uvria_g_tEditingLeague.nome);
            uvria_xstrlcpy(uvria_g_tEditingLeague.nome, uvria_CFEKeyboard_GetString(uvria_CFESCustomDataLeagueName_ms_pKeyboard), 32);
            uvria_CDataBase_UpdateLeague(&uvria_g_tEditingLeague);
            uvria_FE_BackToScreen(true, false, true);
            return;
        }
    } else if (botao == 1) {
        uvria_CFEKeyboard_HideTextField(uvria_CFESCustomDataLeagueName_ms_pKeyboard);
        const uvria_letra *titulo = uvria_FTSstring(0x4cf);
        const uvria_letra *mensagem = uvria_FTSstring(0x3b7);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataLeagueName_BackCallback, NULL, 1, titulo, mensagem, 0, NULL, 0, 128, false);
    }
    uvria_CFEComponent *teclado = &uvria_CFESCustomDataLeagueName_ms_pKeyboard->peca;
    teclado->vt->Process(teclado);
}

/* _ZN24CFESCustomDataLeagueName6RenderEv @0027aa98 */
void uvria_CFESCustomDataLeagueName_Render(uvria_CFESCustomDataLeagueName *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    uvria_CFEComponent *teclado = &uvria_CFESCustomDataLeagueName_ms_pKeyboard->peca;
    teclado->vt->Render(teclado);
}

/* _ZN24CFESCustomDataLeagueName12IsFullscreenEv @0027aae8 */
bool uvria_CFESCustomDataLeagueName_IsFullscreen(const uvria_CFESCustomDataLeagueName *este)
{
    (void)este;
    return true;
}
