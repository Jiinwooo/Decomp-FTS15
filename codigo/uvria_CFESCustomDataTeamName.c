/* Modo Editar: digitar o nome do time e depois a sigla de três letras. */
#include "uvria_edicao.h"

typedef struct { uvria_CFEPanelScreen tela; } uvria_CFESCustomDataTeamName;
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t tipo, int32_t total, float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, uvria_CFEComponent *componente, float x, float y, int32_t ancora, bool largura, bool altura);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb) extern uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este, bool mostra, const uvria_letra *dica, int32_t tipo, float largura, bool flag);
UVRIA_JOGO(_ZN11CFEKeyboard13HideTextFieldEv) extern void uvria_CFEKeyboard_HideTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard13ShowTextFieldEv) extern void uvria_CFEKeyboard_ShowTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard14SetMaxNumCharsEi) extern void uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboard *este, int32_t maximo);
UVRIA_JOGO(_ZN11CFEKeyboard18CheckMinimumLengthEv) extern bool uvria_CFEKeyboard_CheckMinimumLength(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard18SetPlaceHolderTextEPKw) extern void uvria_CFEKeyboard_SetPlaceHolderText(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN11CFEKeyboard4ShowEv) extern void uvria_CFEKeyboard_Show(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard9GetStringEv) extern uvria_letra *uvria_CFEKeyboard_GetString(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard9SetStringEPKw) extern void uvria_CFEKeyboard_SetString(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta, void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN9CDataBase10UpdateTeamEP15TCustomTeamDatabb) extern void uvria_CDataBase_UpdateTeam(uvria_TCustomTeamData *time, bool recalcula, bool grava);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool a, bool b);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a, const uvria_letra *b);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_edicao *uvria_CContext_ms_pThis;
UVRIA_JOGO(g_tEditingTeam) extern uvria_TCustomTeamData uvria_g_tEditingTeam;
UVRIA_JOGO(_ZTV22CFESCustomDataTeamName) extern const void *const uvria_vt_CFESCustomDataTeamName[];
UVRIA_JOGO(_ZN22CFESCustomDataTeamName12ms_pKeyboardE) extern uvria_CFEKeyboard *uvria_CFESCustomDataTeamName_ms_pKeyboard;
UVRIA_JOGO(_ZN22CFESCustomDataTeamName12ms_tTeamNameE) extern uvria_TCustomTeamData uvria_CFESCustomDataTeamName_ms_tTeamName;   /* os nomes de antes da edição */
UVRIA_JOGO(_ZN22CFESCustomDataTeamName9ms_iStageE) extern int32_t uvria_CFESCustomDataTeamName_ms_iStage;    /* 0 nome, 1 sigla, 2 pronto */

static void apaga_teclado(void)
{
    if (uvria_CFESCustomDataTeamName_ms_pKeyboard) {
        uvria_CFEComponent *teclado = &uvria_CFESCustomDataTeamName_ms_pKeyboard->peca;
        teclado->vt->destroi_e_apaga(teclado);
        uvria_CFESCustomDataTeamName_ms_pKeyboard = NULL;
    }
}

static void desmonta(uvria_CFESCustomDataTeamName *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataTeamName + 2);
    apaga_teclado();
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN22CFESCustomDataTeamNameD1Ev @0027b238 */
uvria_CFESCustomDataTeamName *uvria_CFESCustomDataTeamName_destroi(uvria_CFESCustomDataTeamName *este)
{
    desmonta(este);
    return este;
}

/* _ZN22CFESCustomDataTeamNameD0Ev @0027b2a8 */
void uvria_CFESCustomDataTeamName_destroi_e_apaga(uvria_CFESCustomDataTeamName *este)
{
    desmonta(este);
    uvria_apaga(este);
}

/* _ZN22CFESCustomDataTeamName12InitHelpTextEv @0027b320 */
void uvria_CFESCustomDataTeamName_InitHelpText(uvria_CFESCustomDataTeamName *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, uvria_FTSstring(0x34), -1);
    ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 0, uvria_FTSstring(0x37), -1);
}

/* _ZN22CFESCustomDataTeamName4InitEPvS0_ @0027b36c
*/
void uvria_CFESCustomDataTeamName_Init(uvria_CFESCustomDataTeamName *este, void *a, void *b)
{
    (void)a; (void)b;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, 1.0f);
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x4ce, -1);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x3aa));
    uvria_xstrcpy(uvria_CFESCustomDataTeamName_ms_tTeamName.sigla, uvria_CDataBase_GetTeamName(uvria_g_tEditingTeam.id, 0, true, -1));
    uvria_xstrcpy(uvria_CFESCustomDataTeamName_ms_tTeamName.nome, uvria_CDataBase_GetTeamName(uvria_g_tEditingTeam.id, 2, true, -1));
    uvria_CFEKeyboard *teclado = uvria_novo(sizeof *teclado, 0, 0);
    uvria_CFEKeyboard_cria(teclado, true, uvria_FTSstring(0x3aa), 0, -1.0f, false);
    uvria_CFESCustomDataTeamName_ms_pKeyboard = teclado;
    uvria_CFEKeyboard_SetString(teclado, uvria_CFESCustomDataTeamName_ms_tTeamName.nome);
    uvria_CFEKeyboard_SetMaxNumChars(uvria_CFESCustomDataTeamName_ms_pKeyboard, 32);
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0)->peca);
    painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEPanel_AddComponent(painel, &uvria_CFESCustomDataTeamName_ms_pKeyboard->peca, r.largura * 0.5f, 48.0f, 0, false, false);
    uvria_CFESCustomDataTeamName_ms_iStage = 0;
}

/* _ZN22CFESCustomDataTeamName23TooFewManyCharsCallbackEiPv @0027b52c
*/
bool uvria_CFESCustomDataTeamName_TooFewManyCharsCallback(int32_t opcao, void *dados)
{
    (void)opcao; (void)dados;
    const uvria_TCustomTeamData *antes = &uvria_CFESCustomDataTeamName_ms_tTeamName;
    uvria_CFEKeyboard_SetString(uvria_CFESCustomDataTeamName_ms_pKeyboard, uvria_CFESCustomDataTeamName_ms_iStage == 0 ? antes->nome : antes->sigla);
    uvria_CFEKeyboard_ShowTextField(uvria_CFESCustomDataTeamName_ms_pKeyboard);
    return false;
}

/* _ZN22CFESCustomDataTeamName4ExitEv @0027b784 */
void uvria_CFESCustomDataTeamName_Exit(uvria_CFESCustomDataTeamName *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    apaga_teclado();
}

/* _ZN22CFESCustomDataTeamName15BackOutCallbackEiPv @0027b848
*/
bool uvria_CFESCustomDataTeamName_BackOutCallback(int32_t opcao, void *dados)
{
    (void)dados;
    if (opcao == 0) uvria_FE_BackToScreen(true, false, true);
    else uvria_CFEKeyboard_ShowTextField(uvria_CFESCustomDataTeamName_ms_pKeyboard);
    return false;
}

static void troca_rotulo(uvria_CFESCustomDataTeamName *este, int32_t texto)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(texto));
    uvria_CFEKeyboard *teclado = uvria_CFESCustomDataTeamName_ms_pKeyboard;
    uvria_CFEKeyboard_SetPlaceHolderText(teclado, uvria_FTSstring(texto));
}

static void avanca(uvria_CFESCustomDataTeamName *este)
{
    int32_t etapa = ++uvria_CFESCustomDataTeamName_ms_iStage;
    if (etapa == 1) {
        troca_rotulo(este, 0x3ab);
        uvria_xstrcpy(uvria_g_tEditingTeam.nome, uvria_CFEKeyboard_GetString(uvria_CFESCustomDataTeamName_ms_pKeyboard));
        uvria_g_tEditingTeam.nome[32] = 0;
        uvria_CFEKeyboard_Show(uvria_CFESCustomDataTeamName_ms_pKeyboard);
        uvria_CFEKeyboard_SetString(uvria_CFESCustomDataTeamName_ms_pKeyboard, uvria_CFESCustomDataTeamName_ms_tTeamName.sigla);
        uvria_CFEKeyboard_SetMaxNumChars(uvria_CFESCustomDataTeamName_ms_pKeyboard, 3);
    } else if (etapa == 2) {
        uvria_xstrlcpy(uvria_g_tEditingTeam.sigla, uvria_CFEKeyboard_GetString(uvria_CFESCustomDataTeamName_ms_pKeyboard), 4);
        uvria_g_tEditingTeam.sigla[3] = 0;
        uvria_CDataBase_UpdateTeam(&uvria_g_tEditingTeam, true, true);
        uvria_FE_BackToScreen(true, false, true);
    }
}

static void pergunta_se_sai(void)
{
    const uvria_TCustomTeamData *antes = &uvria_CFESCustomDataTeamName_ms_tTeamName;
    uvria_CFEKeyboard_HideTextField(uvria_CFESCustomDataTeamName_ms_pKeyboard);
    if (uvria_xstrcmp(antes->nome, uvria_g_tEditingTeam.nome) == 0 && uvria_xstrcmp(antes->sigla, uvria_g_tEditingTeam.sigla) == 0) {
        uvria_FE_BackToScreen(true, false, true);
        return;
    }
    const uvria_letra *titulo = uvria_FTSstring(0x3aa);
    const uvria_letra *mensagem = uvria_FTSstring(0x3b7);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataTeamName_BackOutCallback, NULL, 1, titulo, mensagem, 0, NULL, 0, 128, false);
}

static void volta(uvria_CFESCustomDataTeamName *este)
{
    int32_t etapa = uvria_CFESCustomDataTeamName_ms_iStage;
    if (etapa == 0) {
        pergunta_se_sai();
        return;
    }
    uvria_CFESCustomDataTeamName_ms_iStage = etapa - 1;
    if (etapa == 2) {
        uvria_CFEKeyboard_SetString(uvria_CFESCustomDataTeamName_ms_pKeyboard, uvria_g_tEditingTeam.sigla);
        uvria_CFEKeyboard_SetMaxNumChars(uvria_CFESCustomDataTeamName_ms_pKeyboard, 3);
    } else if (etapa == 1) {
        troca_rotulo(este, 0x3aa);
        uvria_CFEKeyboard_Show(uvria_CFESCustomDataTeamName_ms_pKeyboard);
        uvria_CFEKeyboard_SetString(uvria_CFESCustomDataTeamName_ms_pKeyboard, uvria_g_tEditingTeam.nome);
        uvria_CFEKeyboard_SetMaxNumChars(uvria_CFESCustomDataTeamName_ms_pKeyboard, 32);
    }
}

/* _ZN22CFESCustomDataTeamName7ProcessEv @0027b894
*/
void uvria_CFESCustomDataTeamName_Process(uvria_CFESCustomDataTeamName *este)
{
    uvria_CFEComponent *teclado = &uvria_CFESCustomDataTeamName_ms_pKeyboard->peca;
    teclado->vt->Process(teclado);
    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case -1:
        uvria_CFEKeyboard_ShowTextField(uvria_CFESCustomDataTeamName_ms_pKeyboard);
        break;
    case 0:
        if (!uvria_CFEKeyboard_CheckMinimumLength(uvria_CFESCustomDataTeamName_ms_pKeyboard)) {
            uvria_CFEKeyboard_HideTextField(uvria_CFESCustomDataTeamName_ms_pKeyboard);
            return;
        }
        avanca(este);
        break;
    case 1:
        volta(este);
        break;
    case 11:
        uvria_CFEKeyboard_HideTextField(uvria_CFESCustomDataTeamName_ms_pKeyboard);
        break;
    }
    if (uvria_CMessageBoxHandler_GetActive()) uvria_CFEKeyboard_HideTextField(uvria_CFESCustomDataTeamName_ms_pKeyboard);
    else uvria_CFEKeyboard_ShowTextField(uvria_CFESCustomDataTeamName_ms_pKeyboard);
}

/* _ZN22CFESCustomDataTeamName6RenderEv @0027bc90 */
void uvria_CFESCustomDataTeamName_Render(uvria_CFESCustomDataTeamName *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
}

/* _ZN22CFESCustomDataTeamName12IsFullscreenEv @0027bcb8 */
bool uvria_CFESCustomDataTeamName_IsFullscreen(const uvria_CFESCustomDataTeamName *este)
{
    (void)este;
    return true;
}
