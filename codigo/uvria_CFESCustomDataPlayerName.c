/* Modo Editar: digitar os dois nomes de um jogador, um em cada etapa. */
#include "uvria_edicao.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t etapa;                      /* 0xec: 0 e 1 */
    int32_t total;                      /* 0xf0: jogadores do time */
    bool mudou;                         /* 0xf4: nenhum método desta tela liga, então a pergunta ao sair não aparece */
    int32_t atual;                      /* 0xf8: o jogador escolhido na tela anterior */
} uvria_CFESCustomDataPlayerName;
UVRIA_LAYOUT32(uvria_CFESCustomDataPlayerName, mudou, 0xf4);
UVRIA_LAYOUT32(uvria_CFESCustomDataPlayerName, atual, 0xf8);
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t tipo, int32_t total, float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, uvria_CFEComponent *componente, float x, float y, int32_t ancora, bool largura, bool altura);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb) extern uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este, bool mostra, const uvria_letra *dica, int32_t tipo, float largura, bool flag);
UVRIA_JOGO(_ZN11CFEKeyboard13ShowTextFieldEv) extern void uvria_CFEKeyboard_ShowTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard14SetMaxNumCharsEi) extern void uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboard *este, int32_t maximo);
UVRIA_JOGO(_ZN11CFEKeyboard18CheckMinimumLengthEv) extern bool uvria_CFEKeyboard_CheckMinimumLength(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard18SetPlaceHolderTextEPKw) extern void uvria_CFEKeyboard_SetPlaceHolderText(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN11CFEKeyboard9GetStringEv) extern uvria_letra *uvria_CFEKeyboard_GetString(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard9SetStringEPKw) extern void uvria_CFEKeyboard_SetString(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta, void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_ZN9CDataBase12UpdatePlayerEP17TCustomPlayerData) extern void uvria_CDataBase_UpdatePlayer(uvria_TCustomPlayerData *jogador);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool a, bool b);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_edicao *uvria_CContext_ms_pThis;
UVRIA_JOGO(g_bUpdatePlayerTable) extern bool uvria_g_bUpdatePlayerTable;
UVRIA_JOGO(g_tEditingPlayerData) extern uvria_TCustomPlayerData uvria_g_tEditingPlayerData[32];
UVRIA_JOGO(g_tEditingTeam) extern uvria_TCustomTeamData uvria_g_tEditingTeam;
UVRIA_JOGO(_ZN16CFESSelectPlayer12ms_iPlayerIDE) extern int32_t uvria_CFESSelectPlayer_ms_iPlayerID;
UVRIA_JOGO(_ZN17CFESCustomDataHub14ms_bReloadKitsE) extern bool uvria_CFESCustomDataHub_ms_bReloadKits;
UVRIA_JOGO(_ZTV24CFESCustomDataPlayerName) extern const void *const uvria_vt_CFESCustomDataPlayerName[];
UVRIA_JOGO(_ZN24CFESCustomDataPlayerName12ms_pKeyboardE) extern uvria_CFEKeyboard *uvria_CFESCustomDataPlayerName_ms_pKeyboard;

/* _ZN24CFESCustomDataPlayerNameC2Ev @0027aaf0 */
uvria_CFESCustomDataPlayerName *uvria_CFESCustomDataPlayerName_cria(uvria_CFESCustomDataPlayerName *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataPlayerName + 2);
    return este;
}

static void apaga_teclado(void)
{
    if (uvria_CFESCustomDataPlayerName_ms_pKeyboard) {
        uvria_CFEComponent *teclado = &uvria_CFESCustomDataPlayerName_ms_pKeyboard->peca;
        teclado->vt->destroi_e_apaga(teclado);
        uvria_CFESCustomDataPlayerName_ms_pKeyboard = NULL;
    }
}

static void desmonta(uvria_CFESCustomDataPlayerName *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataPlayerName + 2);
    apaga_teclado();
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN24CFESCustomDataPlayerNameD1Ev @0027ab1c */
uvria_CFESCustomDataPlayerName *uvria_CFESCustomDataPlayerName_destroi(uvria_CFESCustomDataPlayerName *este)
{
    desmonta(este);
    return este;
}

/* _ZN24CFESCustomDataPlayerNameD0Ev @0027ab8c */
void uvria_CFESCustomDataPlayerName_destroi_e_apaga(uvria_CFESCustomDataPlayerName *este)
{
    desmonta(este);
    uvria_apaga(este);
}

/* _ZN24CFESCustomDataPlayerName12InitHelpTextEv @0027ac04 */
void uvria_CFESCustomDataPlayerName_InitHelpText(uvria_CFESCustomDataPlayerName *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, uvria_FTSstring(0x34), -1);
    ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 0, uvria_FTSstring(0x37), -1);
}

static void copia_jogadores(uvria_CFESCustomDataPlayerName *este, const uvria_CTeam *time)
{
    este->total = time->total_jogadores;
    for (int32_t i = 0; i < este->total; ++i) {
        const uvria_TPlayerInfo *jogador = &time->jogadores[i];
        uvria_TCustomPlayerData *editado = &uvria_g_tEditingPlayerData[i];
        if (jogador->id == uvria_CFESSelectPlayer_ms_iPlayerID) este->atual = i;
        editado->id = jogador->id;
        editado->desconhecido_4 = jogador->desconhecido_71;
        uvria_xstrlcpy(editado->nomes[1], jogador->nomes[1], 17);
        uvria_xstrlcpy(editado->nomes[0], jogador->nomes[0], 17);
    }
}

/* _ZN24CFESCustomDataPlayerName4InitEPvS0_ @0027ac50
*/
void uvria_CFESCustomDataPlayerName_Init(uvria_CFESCustomDataPlayerName *este, const uvria_CTeam *time, void *b)
{
    (void)b;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    copia_jogadores(este, time);
    uvria_CFEKeyboard *teclado = uvria_novo(sizeof *teclado, 0, 0);
    uvria_CFEKeyboard_cria(teclado, false, uvria_FTSstring(0x3b3), 0, -1.0f, false);
    uvria_CFESCustomDataPlayerName_ms_pKeyboard = teclado;
    uvria_CFEKeyboard_SetMaxNumChars(teclado, 16);
    este->etapa = 0;
    uvria_xstrcpy(uvria_g_tEditingTeam.sigla, uvria_CDataBase_GetTeamName(uvria_g_tEditingTeam.id, 0, true, -1));
    uvria_xstrcpy(uvria_g_tEditingTeam.nome, uvria_CDataBase_GetTeamName(uvria_g_tEditingTeam.id, 2, true, -1));
    uvria_CFEKeyboard_SetString(uvria_CFESCustomDataPlayerName_ms_pKeyboard, uvria_g_tEditingPlayerData[este->atual].nomes[0]);
    este->mudou = false;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, 1.0f);
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x3b3, -1);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x236));
    painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEPanel_AddComponent(painel, &uvria_CFESCustomDataPlayerName_ms_pKeyboard->peca, uvria_CContext_s_fViewportWidth * 0.5f, 48.0f, 0, false, false);
}

/* _ZN24CFESCustomDataPlayerName4ExitEv @0027aed4 */
void uvria_CFESCustomDataPlayerName_Exit(uvria_CFESCustomDataPlayerName *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    apaga_teclado();
}

/* _ZN24CFESCustomDataPlayerName12BackCallbackEiPv @0027af28
*/
bool uvria_CFESCustomDataPlayerName_BackCallback(int32_t opcao, void *dados)
{
    (void)dados;
    if (opcao == 0) uvria_FE_BackToScreen(true, false, true);
    else uvria_CFEKeyboard_ShowTextField(uvria_CFESCustomDataPlayerName_ms_pKeyboard);
    return false;
}

/* guarda o primeiro nome e pede o segundo */
static void vai_para_o_segundo(uvria_CFESCustomDataPlayerName *este)
{
    este->etapa = 1;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x3b2, -1);
    uvria_xstrcpy(uvria_g_tEditingPlayerData[este->atual].nomes[0], uvria_CFEKeyboard_GetString(uvria_CFESCustomDataPlayerName_ms_pKeyboard));
    uvria_CFEKeyboard_SetString(uvria_CFESCustomDataPlayerName_ms_pKeyboard, uvria_g_tEditingPlayerData[este->atual].nomes[1]);
    uvria_CFEKeyboard *teclado = uvria_CFESCustomDataPlayerName_ms_pKeyboard;
    uvria_CFEKeyboard_SetPlaceHolderText(teclado, uvria_FTSstring(0x3b2));
    uvria_CFEKeyboard_SetMaxNumChars(uvria_CFESCustomDataPlayerName_ms_pKeyboard, 16);
}

static void volta_para_o_primeiro(uvria_CFESCustomDataPlayerName *este)
{
    este->etapa -= 1;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x3b3, -1);
    uvria_CFEKeyboard *teclado = uvria_CFESCustomDataPlayerName_ms_pKeyboard;
    uvria_CFEKeyboard_SetPlaceHolderText(teclado, uvria_FTSstring(0x3b3));
    uvria_CFEKeyboard_SetString(uvria_CFESCustomDataPlayerName_ms_pKeyboard, uvria_g_tEditingPlayerData[este->atual].nomes[0]);
    uvria_CFEKeyboard_SetMaxNumChars(uvria_CFESCustomDataPlayerName_ms_pKeyboard, 16);
}

static void grava(uvria_CFESCustomDataPlayerName *este)
{
    este->etapa += 1;
    uvria_xstrcpy(uvria_g_tEditingPlayerData[este->atual].nomes[1], uvria_CFEKeyboard_GetString(uvria_CFESCustomDataPlayerName_ms_pKeyboard));
    uvria_CDataBase_UpdatePlayer(&uvria_g_tEditingPlayerData[este->atual]);
    uvria_g_bUpdatePlayerTable = true;
    uvria_CFESCustomDataHub_ms_bReloadKits = true;
}

/* _ZN24CFESCustomDataPlayerName7ProcessEv @0027af74
*/
void uvria_CFESCustomDataPlayerName_Process(uvria_CFESCustomDataPlayerName *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    int32_t botao = uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda);
    if (botao == 0) {
        if (este->etapa == 0) {
            vai_para_o_segundo(este);
        } else if (este->etapa == 1 && uvria_CFEKeyboard_CheckMinimumLength(uvria_CFESCustomDataPlayerName_ms_pKeyboard)) {
            grava(este);
            uvria_FE_BackToScreen(true, false, true);
            return;
        }
    } else if (botao == 1) {
        if (este->etapa != 0) {
            volta_para_o_primeiro(este);
        } else if (este->mudou) {
            const uvria_letra *titulo = uvria_FTSstring(0x3b3);
            const uvria_letra *mensagem = uvria_FTSstring(0x3b7);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataPlayerName_BackCallback, NULL, 1, titulo, mensagem, 0, NULL, 0, 128, false);
        } else {
            uvria_FE_BackToScreen(true, false, true);
            return;
        }
    }
    uvria_CFEComponent *teclado = &uvria_CFESCustomDataPlayerName_ms_pKeyboard->peca;
    teclado->vt->Process(teclado);
}

/* _ZN24CFESCustomDataPlayerName6RenderEv @0027b208 */
void uvria_CFESCustomDataPlayerName_Render(uvria_CFESCustomDataPlayerName *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
}

/* _ZN24CFESCustomDataPlayerName12IsFullscreenEv @0027b230 */
bool uvria_CFESCustomDataPlayerName_IsFullscreen(const uvria_CFESCustomDataPlayerName *este)
{
    (void)este;
    return true;
}
