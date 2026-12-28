/* Modo Editar: colar o link de uma imagem, baixar e gravar no time, na liga ou nas placas, ou apagar a que existe. */
#include "uvria_CFESCustomDataImportImage_16.h"

UVRIA_JOGO(_ZTV25CFESCustomDataImportImage) extern const void *const uvria_vt_CFESCustomDataImportImage[];
UVRIA_JOGO(_ZN25CFESCustomDataImportImage12ms_pKeyboardE) extern uvria_CFEKeyboard *uvria_CFESCustomDataImportImage_ms_pKeyboard;
UVRIA_JOGO(_ZN25CFESCustomDataImportImage12ms_eProgressE) extern int32_t uvria_CFESCustomDataImportImage_ms_eProgress;
UVRIA_JOGO(_ZN25CFESCustomDataImportImage19ms_iDownloadingTeamE) extern int32_t uvria_CFESCustomDataImportImage_ms_iDownloadingTeam;
UVRIA_JOGO(_ZN25CFESCustomDataImportImage20ms_iDownloadDataSizeE) extern int32_t uvria_CFESCustomDataImportImage_ms_iDownloadDataSize;
UVRIA_JOGO(_ZN25CFESCustomDataImportImage28ms_iDownloadExpectedDataSizeE) extern int32_t uvria_CFESCustomDataImportImage_ms_iDownloadExpectedDataSize;
UVRIA_JOGO(_ZN25CFESCustomDataImportImage20ms_iCurrentTextureIDE) extern int32_t uvria_CFESCustomDataImportImage_ms_iCurrentTextureID;
UVRIA_JOGO(_ZN25CFESCustomDataImportImage15m_tCurrentImageE) extern uvria_Imagem_2d uvria_CFESCustomDataImportImage_m_tCurrentImage;
UVRIA_JOGO(_ZN25CFESCustomDataImportImage13ms_sURLBackupE) extern uvria_letra uvria_CFESCustomDataImportImage_ms_sURLBackup[512];
UVRIA_JOGO(_ZN25CFESCustomDataImportImage12ms_sImageURLE) extern uvria_letra uvria_CFESCustomDataImportImage_ms_sImageURL[512];
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t tipo, int32_t total, float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool a, bool b);
UVRIA_JOGO(_Z18FESU_GetLeagueName13ECustomLeaguebb) extern const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga, bool curto, bool usa_personalizado);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta, void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t time, int32_t tamanho, bool editado, int32_t a);
UVRIA_JOGO(_ZN9CDataBase17GetCustomTeamDataEi) extern uvria_TimeEditado_16 *uvria_CDataBase_GetCustomTeamData(int32_t id);
UVRIA_JOGO(_ZN9CDataBase10UpdateTeamEP15TCustomTeamDatabb) extern void uvria_CDataBase_UpdateTeam(uvria_TimeEditado_16 *time, bool recalcula, bool grava);
UVRIA_JOGO(_ZN9CDataBase12UpdateLeagueEP17TCustomLeagueData) extern void uvria_CDataBase_UpdateLeague(uvria_TCustomLeagueData *liga);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_ZN17CFESCustomDataHub14ms_bReloadKitsE) extern bool uvria_CFESCustomDataHub_ms_bReloadKits;
UVRIA_JOGO(_ZN17CFESCustomDataHub19ms_tKitTeamTexturesE) extern uvria_KitTexturas_2 uvria_CFESCustomDataHub_ms_tKitTeamTextures;
UVRIA_JOGO(_ZN17CFESCustomDataHub24ms_tAsyncTextureLoadInfoE) extern uvria_CargaDeTexturas_16 uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo;
UVRIA_JOGO(g_tEditingTeam) extern uvria_TimeEditado_16 uvria_g_tEditingTeam;
UVRIA_JOGO(g_tEditingLeague) extern uvria_TCustomLeagueData uvria_g_tEditingLeague;
UVRIA_JOGO(g_eCustomImageType) extern int32_t uvria_g_eCustomImageType;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_16 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a, const uvria_letra *b);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern uint32_t uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe);
UVRIA_JOGO(_ZN16CFELoadingDialog4InitE18ELoadingDialogTypePKwS2_b) extern void uvria_CFELoadingDialog_Init(uint32_t tipo, const uvria_letra *titulo, const uvria_letra *corpo, bool a);
UVRIA_JOGO(_ZN16CFELoadingDialog11SetBodyTextEPw) extern void uvria_CFELoadingDialog_SetBodyText(const uvria_letra *texto);
UVRIA_JOGO(_Z27FESU_GetImageDownloadStringPwiii19ECustomDownloadType) extern void uvria_FESU_GetImageDownloadString(uvria_letra *sai, int32_t id, int32_t feitos, int32_t total, int32_t tipo);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente,uint32_t fundo);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(uint16_t alinhamento);
UVRIA_JOGO(_ZN16CXGSTextureCache10EmptyCacheEv) extern void uvria_CXGSTextureCache_EmptyCache(void);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t argb, float fator);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP11CXGSTextureffffj) extern void uvria_FTS2D_DrawTexScaleCol(uvria_CXGSTexture *textura, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool a, int32_t b, int32_t c, int32_t d);
UVRIA_JOGO(_Z18FETU_GetLeagueLogoP6TImageiiPc) extern void uvria_FETU_GetLeagueLogo(uvria_Imagem_2d *imagem, int32_t liga, int32_t tamanho, char *arquivo);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_ZN11CGfxAdboard14GetTexturePathEv) extern const char *uvria_CGfxAdboard_GetTexturePath(void);
UVRIA_JOGO(_ZN8CGfxKits10GetTextureERiP21TBuildKitTeamTexturesi15EKitTextureTypePK18CXGSTexLoadOptions) extern void uvria_CGfxKits_GetTexture(int32_t *saida, uvria_KitTexturas_2 *kit, int32_t lado, int32_t tipo, const uvria_OpcoesTextura *opcoes);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas *gerente, int32_t indice, bool imediato);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN11CFEKeyboardC2EbPKw13EKeyboardTypefb) extern uvria_CFEKeyboard *uvria_CFEKeyboard_cria(uvria_CFEKeyboard *este, bool mostra, const uvria_letra *dica, int32_t tipo, float largura, bool flag);
UVRIA_JOGO(_ZN11CFEKeyboard14SetMaxNumCharsEi) extern void uvria_CFEKeyboard_SetMaxNumChars(uvria_CFEKeyboard *este, int32_t maximo);
UVRIA_JOGO(_ZN11CFEKeyboard9SetStringEPKw) extern void uvria_CFEKeyboard_SetString(uvria_CFEKeyboard *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN11CFEKeyboard9GetStringEv) extern uvria_letra *uvria_CFEKeyboard_GetString(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard15GetStringLengthEv) extern int32_t uvria_CFEKeyboard_GetStringLength(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard18CheckMinimumLengthEv) extern bool uvria_CFEKeyboard_CheckMinimumLength(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard13ShowTextFieldEv) extern void uvria_CFEKeyboard_ShowTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN11CFEKeyboard13HideTextFieldEv) extern void uvria_CFEKeyboard_HideTextField(uvria_CFEKeyboard *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto);
UVRIA_JOGO(_Z33XGSClipboard_GetTextFromClipboardPwi) extern int32_t uvria_XGSClipboard_GetTextFromClipboard(uvria_letra *texto, int32_t limite);
UVRIA_JOGO(_ZN9CDataBase14GetAdboardsURLEv) extern uvria_letra *uvria_CDataBase_GetAdboardsURL(void);
UVRIA_JOGO(_ZN9CDataBase20DeleteCustomAdBoardsEv) extern void uvria_CDataBase_DeleteCustomAdBoards(void);
UVRIA_JOGO(_ZN9CDataBase19DeleteCustomHomeKitEi) extern void uvria_CDataBase_DeleteCustomHomeKit(int32_t time);
UVRIA_JOGO(_ZN9CDataBase19DeleteCustomAwayKitEi) extern void uvria_CDataBase_DeleteCustomAwayKit(int32_t time);
UVRIA_JOGO(_ZN9CDataBase21DeleteCustomHomeGKKitEi) extern void uvria_CDataBase_DeleteCustomHomeGKKit(int32_t time);
UVRIA_JOGO(_ZN9CDataBase21DeleteCustomAwayGKKitEi) extern void uvria_CDataBase_DeleteCustomAwayGKKit(int32_t time);
UVRIA_JOGO(_ZN9CDataBase20DeleteCustomTeamLogoEi) extern void uvria_CDataBase_DeleteCustomTeamLogo(int32_t time);
UVRIA_JOGO(_ZN9CDataBase22DeleteCustomLeagueLogoE13ECustomLeague) extern void uvria_CDataBase_DeleteCustomLeagueLogo(int32_t liga);
UVRIA_JOGO(_ZN11CCustomData14CancelDownloadEv) extern void uvria_CCustomData_CancelDownload(void);
UVRIA_JOGO(_ZN11CCustomData15ProcessDownloadEv) extern void uvria_CCustomData_ProcessDownload(void);
UVRIA_JOGO(_ZN11CCustomData13StartDownloadEi19ECustomDownloadTypePwPFviiiEPFv16ESaveImageResultP16CXGSHttpDownloadPvEPFvS7_E) extern void uvria_CCustomData_StartDownload(int32_t id, int32_t tipo, uvria_letra *endereco, void (*ao_andar)(int32_t, int32_t, int32_t), void (*ao_terminar)(int32_t, uvria_CXGSHttpDownload *, void *), void (*ao_falhar)(void *));
UVRIA_JOGO(_ZN11CCustomData24GetImageMinMaxDimensionsE19ECustomDownloadTypeRiS1_S1_S1_) extern void uvria_CCustomData_GetImageMinMaxDimensions(int32_t tipo, int32_t *minimo_x, int32_t *minimo_y, int32_t *maximo_x, int32_t *maximo_y);
UVRIA_JOGO(_ZN16CFELoadingDialog15TriggerShutdownEv) extern void uvria_CFELoadingDialog_TriggerShutdown(void);
UVRIA_JOGO(_ZN16CFELoadingDialog17SetCancelCallbackEPFvvE) extern void uvria_CFELoadingDialog_SetCancelCallback(void (*cancela)(void));

#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
enum { UVRIA_PARADO_16, UVRIA_BAIXANDO_16 };            /* ms_eProgress */
enum { UVRIA_IMAGEM_GRAVADA_16 = 4 };                   /* ESaveImageResult */

void uvria_CFESCustomDataImportImage_GetKitTexture(void);
bool uvria_CFESCustomDataImportImage_ImageDownloadedCallback(int32_t resposta, void *dado);

/* onde fica o link da imagem que está sendo trocada; as placas têm um só, guardado no banco */
static uvria_letra *uvria_link_em_edicao(int32_t tipo)
{
    switch (tipo) {
    case UVRIA_ESCUDO_16: return uvria_g_tEditingTeam.escudo;
    case UVRIA_CASA_16: return uvria_g_tEditingTeam.casa;
    case UVRIA_FORA_16: return uvria_g_tEditingTeam.fora;
    case UVRIA_GOLEIRO_CASA_16: return uvria_g_tEditingTeam.goleiro_casa;
    case UVRIA_GOLEIRO_FORA_16: return uvria_g_tEditingTeam.goleiro_fora;
    case UVRIA_ESCUDO_DA_LIGA_16: return uvria_g_tEditingLeague.endereco_escudo;
    default: return NULL;
    }
}

static void uvria_fecha_o_teclado(void)
{
    if (uvria_CFESCustomDataImportImage_ms_pKeyboard) {
        uvria_CFESCustomDataImportImage_ms_pKeyboard->peca.vt->destroi_e_apaga(&uvria_CFESCustomDataImportImage_ms_pKeyboard->peca);
        uvria_CFESCustomDataImportImage_ms_pKeyboard = NULL;
    }
}

static void uvria_apagou_a_imagem(bool uniformes)
{
    uvria_CFEKeyboard_SetString(uvria_CFESCustomDataImportImage_ms_pKeyboard, u"");
    if (uniformes) uvria_CFESCustomDataHub_ms_bReloadKits = true;
    uvria_FE_BackToScreen(true, false, true);
}

/* _ZN25CFESCustomDataImportImage12IsFullscreenEv @0027a090 */
bool uvria_CFESCustomDataImportImage_IsFullscreen(void)
{
    return true;
}

/* _ZN25CFESCustomDataImportImageC2Ev @00278884 */
uvria_TelaDeImagem_16 *uvria_CFESCustomDataImportImage_cria(uvria_TelaDeImagem_16 *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataImportImage + 2);
    uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, 1.0f);
    return este;
}

/* _ZN25CFESCustomDataImportImageD1Ev @002788cc */
uvria_TelaDeImagem_16 *uvria_CFESCustomDataImportImage_destroi(uvria_TelaDeImagem_16 *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataImportImage + 2);
    uvria_fecha_o_teclado();
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN25CFESCustomDataImportImageD0Ev @0027893c */
void uvria_CFESCustomDataImportImage_destroi_e_apaga(uvria_TelaDeImagem_16 *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataImportImage + 2);
    uvria_fecha_o_teclado();
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN25CFESCustomDataImportImage12InitHelpTextEv @002789b4
*/
void uvria_CFESCustomDataImportImage_InitHelpText(uvria_TelaDeImagem_16 *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, uvria_FTSstring(0x34), -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
    int32_t letras = uvria_CFEKeyboard_GetStringLength(uvria_CFESCustomDataImportImage_ms_pKeyboard);
    ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 0, uvria_FTSstring(letras > 0 ? 0x15c : 0x37), -1);
}

/* _ZN25CFESCustomDataImportImage4InitEPvS0_ @00278a44
*/
void uvria_CFESCustomDataImportImage_Init(uvria_TelaDeImagem_16 *este, void *a, void *b)
{
    (void)a; (void)b;
    if (uvria_CContext_ms_pThis->sentido == 2) return;
    uvria_CFESCustomDataImportImage_ms_iCurrentTextureID = -1;
    uvria_CFESCustomDataImportImage_GetKitTexture();
    int32_t tipo = uvria_g_eCustomImageType, titulo_do_painel = -1;
    este->titulo = -1;
    uvria_letra *link = uvria_link_em_edicao(tipo);
    switch (tipo) {
    case UVRIA_ESCUDO_16:
        este->titulo = 0x934;
        titulo_do_painel = 0x525;
        break;
    case UVRIA_CASA_16:
        este->titulo = 0x5f8;
        titulo_do_painel = 0x5f7;
        break;
    case UVRIA_FORA_16:
        este->titulo = 0x5f9;
        titulo_do_painel = 0x5f7;
        break;
    case UVRIA_GOLEIRO_CASA_16:
        este->titulo = 0x65d;
        titulo_do_painel = 0x5f7;
        break;
    case UVRIA_GOLEIRO_FORA_16:
        este->titulo = 0x65e;
        titulo_do_painel = 0x5f7;
        break;
    case UVRIA_ESCUDO_DA_LIGA_16:
        este->titulo = 0x934;
        titulo_do_painel = 0x848;
        break;
    case UVRIA_PLACAS_16:
        link = uvria_CDataBase_GetAdboardsURL();
        este->titulo = 0x934;
        titulo_do_painel = 0x846;
        break;
    }
    uvria_xstrcpy(uvria_CFESCustomDataImportImage_ms_sURLBackup, link);
    uvria_CFESCustomDataImportImage_GetKitTexture();
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(titulo_do_painel));
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, este->titulo, -1);
    uvria_CFESCustomDataImportImage_ms_eProgress = UVRIA_PARADO_16;
    uvria_CFEKeyboard *teclado = uvria_CFEKeyboard_cria(uvria_novo(sizeof(uvria_CFEKeyboard), 0, 0), false, NULL, 1, -1.0f, false);
    uvria_CFESCustomDataImportImage_ms_pKeyboard = teclado;
    uvria_CFEKeyboard_SetMaxNumChars(uvria_CFESCustomDataImportImage_ms_pKeyboard, 512);
    uvria_CFEKeyboard_SetString(uvria_CFESCustomDataImportImage_ms_pKeyboard, link);
    uvria_CFEComponent_SetPosition(&uvria_CFESCustomDataImportImage_ms_pKeyboard->peca, uvria_CContext_s_fViewportWidth * 0.5f, 72.0f, 0, NULL);
    este->letras_copiadas = uvria_XGSClipboard_GetTextFromClipboard(este->copiado, 512);
}

/* _ZN25CFESCustomDataImportImage4ExitEv @00278e58 */
void uvria_CFESCustomDataImportImage_Exit(uvria_TelaDeImagem_16 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    uvria_fecha_o_teclado();
}

/* _ZN25CFESCustomDataImportImage13GetKitTextureEv @00278cf8 : a textura do uniforme que está sendo trocado
*/
void uvria_CFESCustomDataImportImage_GetKitTexture(void)
{
    if (uvria_CFESCustomDataImportImage_ms_iCurrentTextureID != -1)
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex, uvria_CFESCustomDataImportImage_ms_iCurrentTextureID, true);
    uvria_CFESCustomDataImportImage_ms_iCurrentTextureID = -1;
    int32_t tipo = uvria_g_eCustomImageType;
    if (tipo < UVRIA_CASA_16 || tipo > UVRIA_GOLEIRO_FORA_16) return;
    bool fora = tipo == UVRIA_FORA_16 || tipo == UVRIA_GOLEIRO_FORA_16, goleiro = tipo >= UVRIA_GOLEIRO_CASA_16;
    uvria_CGfxKits_GetTexture(&uvria_CFESCustomDataImportImage_ms_iCurrentTextureID, &uvria_CFESCustomDataHub_ms_tKitTeamTextures, fora, goleiro, NULL);
}

/* _ZN25CFESCustomDataImportImage12HelpCallbackEiPv @00278eac */
bool uvria_CFESCustomDataImportImage_HelpCallback(int32_t resposta, void *dado)
{
    (void)resposta; (void)dado;
    uvria_CFEKeyboard_ShowTextField(uvria_CFESCustomDataImportImage_ms_pKeyboard);
    return false;
}

/* _ZN25CFESCustomDataImportImage12BackCallbackEiPv @00278f18 : sair sem baixar o link novo
*/
bool uvria_CFESCustomDataImportImage_BackCallback(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) uvria_FE_BackToScreen(true, false, true);
    else uvria_CFEKeyboard_ShowTextField(uvria_CFESCustomDataImportImage_ms_pKeyboard);
    return false;
}

/* _ZN25CFESCustomDataImportImage25CustomLogoDownloadProcessEiii @00278ff8 */
void uvria_CFESCustomDataImportImage_CustomLogoDownloadProcess(int32_t time, int32_t baixados, int32_t esperados)
{
    uvria_CFESCustomDataImportImage_ms_iDownloadingTeam = time;
    uvria_CFESCustomDataImportImage_ms_iDownloadDataSize = baixados;
    uvria_CFESCustomDataImportImage_ms_iDownloadExpectedDataSize = esperados;
    uvria_CFESCustomDataImportImage_ms_eProgress = UVRIA_BAIXANDO_16;
}

/* _ZN25CFESCustomDataImportImage26CustomLogoDownloadCompleteE16ESaveImageResultP16CXGSHttpDownloadPv @00279050
*/
void uvria_CFESCustomDataImportImage_CustomLogoDownloadComplete(int32_t resultado, uvria_CXGSHttpDownload *baixado, void *dado)
{
    (void)baixado; (void)dado;
    uvria_CFELoadingDialog_TriggerShutdown();
    uvria_CXGSTextureCache_EmptyCache();
    uvria_CFESCustomDataImportImage_ms_eProgress = UVRIA_PARADO_16;
    if (resultado == UVRIA_IMAGEM_GRAVADA_16) {
        uvria_CFESCustomDataImportImage_GetKitTexture();
        const uvria_letra *titulo = uvria_FTSstring(0xa0b);
        const uvria_letra *mensagem = uvria_FTSstring(0x506);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataImportImage_ImageDownloadedCallback, NULL, 0, titulo, mensagem, 0, NULL, 0, 128, false);
    }
}

/* _ZN25CFESCustomDataImportImage22CustomLogoDownloadFailEPv @002790f0 */
void uvria_CFESCustomDataImportImage_CustomLogoDownloadFail(void *dado)
{
    (void)dado;
    uvria_CFELoadingDialog_TriggerShutdown();
    const uvria_letra *titulo = uvria_FTSstring(0x93b);
    const uvria_letra *mensagem = uvria_FTSstring(0x507);
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, mensagem, 0, NULL, 0, 128, false);
    uvria_CFESCustomDataImportImage_ms_eProgress = UVRIA_PARADO_16;
}

/* _ZN25CFESCustomDataImportImage23ImageDownloadedCallbackEiPv @00279164 */
bool uvria_CFESCustomDataImportImage_ImageDownloadedCallback(int32_t resposta, void *dado)
{
    (void)resposta; (void)dado;
    uvria_CFESCustomDataHub_ms_bReloadKits = true;
    uvria_FE_BackToScreen(true, false, true);
    return true;
}

/* _ZN25CFESCustomDataImportImage16DeleteTeamLogoCBEiPv @002791a0
*/
bool uvria_CFESCustomDataImportImage_DeleteTeamLogoCB(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        uvria_TimeEditado_16 *time = uvria_CDataBase_GetCustomTeamData(uvria_g_tEditingTeam.id);
        uvria_xstrlcpy(time->escudo, u"", UVRIA_CABEM(time->escudo));
        uvria_CDataBase_UpdateTeam(time, true, true);
        uvria_CDataBase_DeleteCustomTeamLogo(uvria_g_tEditingTeam.id);
        uvria_apagou_a_imagem(true);
    }
    return true;
}

/* _ZN25CFESCustomDataImportImage18DeleteLeagueLogoCBEiPv @00279248
*/
bool uvria_CFESCustomDataImportImage_DeleteLeagueLogoCB(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        uvria_xstrlcpy(uvria_g_tEditingLeague.endereco_escudo, u"", UVRIA_CABEM(uvria_g_tEditingLeague.endereco_escudo));
        uvria_CDataBase_DeleteCustomLeagueLogo(uvria_g_tEditingLeague.id);
        uvria_CDataBase_UpdateLeague(&uvria_g_tEditingLeague);
        uvria_apagou_a_imagem(false);
    }
    return true;
}

/* _ZN25CFESCustomDataImportImage16DeleteAdBoardsCBEiPv @002792c8
*/
bool uvria_CFESCustomDataImportImage_DeleteAdBoardsCB(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        uvria_CDataBase_DeleteCustomAdBoards();
        uvria_apagou_a_imagem(false);
    }
    return true;
}

/* _ZN25CFESCustomDataImportImage15DeleteHomeKitCBEiPv @0027931c
*/
bool uvria_CFESCustomDataImportImage_DeleteHomeKitCB(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        uvria_CDataBase_DeleteCustomHomeKit(uvria_g_tEditingTeam.id);
        uvria_apagou_a_imagem(true);
    }
    return true;
}

/* _ZN25CFESCustomDataImportImage15DeleteAwayKitCBEiPv @00279394
*/
bool uvria_CFESCustomDataImportImage_DeleteAwayKitCB(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        uvria_CDataBase_DeleteCustomAwayKit(uvria_g_tEditingTeam.id);
        uvria_apagou_a_imagem(true);
    }
    return true;
}

/* _ZN25CFESCustomDataImportImage17DeleteHomeGKKitCBEiPv @0027940c
*/
bool uvria_CFESCustomDataImportImage_DeleteHomeGKKitCB(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        uvria_CDataBase_DeleteCustomHomeGKKit(uvria_g_tEditingTeam.id);
        uvria_apagou_a_imagem(true);
    }
    return true;
}

/* _ZN25CFESCustomDataImportImage17DeleteAwayGKKitCBEiPv @00279484
*/
bool uvria_CFESCustomDataImportImage_DeleteAwayGKKitCB(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        uvria_CDataBase_DeleteCustomAwayGKKit(uvria_g_tEditingTeam.id);
        uvria_apagou_a_imagem(true);
    }
    return true;
}

/* _ZN25CFESCustomDataImportImage22CancelCustomDownloadCBEv @002794fc
*/
void uvria_CFESCustomDataImportImage_CancelCustomDownloadCB(void)
{
    uvria_CCustomData_CancelDownload();
    uvria_CFESCustomDataImportImage_ms_eProgress = UVRIA_PARADO_16;
    if (uvria_g_eCustomImageType == UVRIA_ESCUDO_DA_LIGA_16) {
        uvria_xstrlcpy(uvria_g_tEditingLeague.endereco_escudo, u"", UVRIA_CABEM(uvria_g_tEditingLeague.endereco_escudo));
        uvria_CDataBase_UpdateLeague(&uvria_g_tEditingLeague);
    }
}

static void uvria_pergunta(uvria_Resposta_caixa resposta, int32_t titulo, int32_t mensagem)
{
    const uvria_letra *cabeca = uvria_FTSstring(titulo);
    const uvria_letra *corpo = uvria_FTSstring(mensagem);
    uvria_CMessageBoxHandler_NewMessageBox(resposta, NULL, 1, cabeca, corpo, 0, NULL, 0, 128, false);
}

static void uvria_pergunta_se_apaga(int32_t tipo)
{
    switch (tipo) {
    case UVRIA_ESCUDO_16: uvria_pergunta(uvria_CFESCustomDataImportImage_DeleteTeamLogoCB, 0x934, 0xa41); break;
    case UVRIA_CASA_16: uvria_pergunta(uvria_CFESCustomDataImportImage_DeleteHomeKitCB, 0x934, 0xa4b); break;
    case UVRIA_FORA_16: uvria_pergunta(uvria_CFESCustomDataImportImage_DeleteAwayKitCB, 0x934, 0xa4b); break;
    case UVRIA_GOLEIRO_CASA_16: uvria_pergunta(uvria_CFESCustomDataImportImage_DeleteHomeGKKitCB, 0x934, 0xa4b); break;
    case UVRIA_GOLEIRO_FORA_16: uvria_pergunta(uvria_CFESCustomDataImportImage_DeleteAwayGKKitCB, 0x934, 0xa4b); break;
    case UVRIA_ESCUDO_DA_LIGA_16: uvria_pergunta(uvria_CFESCustomDataImportImage_DeleteLeagueLogoCB, 0x934, 0xa49); break;
    case UVRIA_PLACAS_16: uvria_pergunta(uvria_CFESCustomDataImportImage_DeleteAdBoardsCB, 0x934, 0xa4a); break;
    }
}

static void uvria_baixa_a_imagem(void)
{
    uvria_letra *endereco = uvria_CFESCustomDataImportImage_ms_sImageURL;
    uvria_xstrcpy(endereco, uvria_CFEKeyboard_GetString(uvria_CFESCustomDataImportImage_ms_pKeyboard));
    int32_t tipo = uvria_g_eCustomImageType, id = uvria_g_tEditingTeam.id;
    uvria_letra *link = uvria_link_em_edicao(tipo);
    if (tipo == UVRIA_ESCUDO_DA_LIGA_16) id = uvria_g_tEditingLeague.id;
    if (link) {
        uvria_xstrcpy(link, endereco);
        if (tipo == UVRIA_ESCUDO_DA_LIGA_16) uvria_CDataBase_UpdateLeague(&uvria_g_tEditingLeague);
        else uvria_CDataBase_UpdateTeam(&uvria_g_tEditingTeam, true, true);
    }
    uvria_CFELoadingDialog_Init(4, uvria_FTSstring(0x935), NULL, false);
    uvria_letra texto[512];
    uvria_FESU_GetImageDownloadString(texto, id, -1, -1, uvria_g_eCustomImageType);
    uvria_CFELoadingDialog_SetBodyText(texto);
    uvria_CFELoadingDialog_SetCancelCallback(uvria_CFESCustomDataImportImage_CancelCustomDownloadCB);
    uvria_CCustomData_StartDownload(id, uvria_g_eCustomImageType, endereco, uvria_CFESCustomDataImportImage_CustomLogoDownloadProcess,
                                    uvria_CFESCustomDataImportImage_CustomLogoDownloadComplete, uvria_CFESCustomDataImportImage_CustomLogoDownloadFail);
}

/* _ZN25CFESCustomDataImportImage7ProcessEv @00279578 : link igual ao gravado oferece apagar; link novo, baixar

 * ret(uvria_CFEKeyboard_GetString)=texto:|a|a|b ret(uvria_xstrcmp)=0,0,1 ret(uvria_xstrlen)=0,1,5 ret(uvria_FTSstring)=texto:De~%d~a~%d */
void uvria_CFESCustomDataImportImage_Process(uvria_TelaDeImagem_16 *este)
{
    uvria_CFEKeyboard **teclado = &uvria_CFESCustomDataImportImage_ms_pKeyboard;
    const uvria_letra *gravado = uvria_CFESCustomDataImportImage_ms_sURLBackup;
    bool ja_gravado = uvria_xstrlen(uvria_CFEKeyboard_GetString(*teclado)) != 0 && uvria_xstrcmp(uvria_CFEKeyboard_GetString(*teclado), gravado) == 0;
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_UpdateText(ajuda, 0, uvria_FTSstring(ja_gravado ? 0x15c : 0x37));
    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case 0:
        if (uvria_CFESCustomDataImportImage_ms_eProgress != UVRIA_PARADO_16 || !uvria_CFEKeyboard_CheckMinimumLength(*teclado)) break;
        if (!ja_gravado) {
            uvria_baixa_a_imagem();
            return;
        }
        uvria_pergunta_se_apaga(uvria_g_eCustomImageType);
        break;
    case 1:
        uvria_CFEKeyboard_HideTextField(*teclado);
        if (uvria_xstrcmp(uvria_CFEKeyboard_GetString(*teclado), gravado) == 0) uvria_FE_BackToScreen(true, false, true);
        else uvria_pergunta(uvria_CFESCustomDataImportImage_BackCallback, este->titulo, 0x3b7);
        break;
    case 6: {
        int32_t minimo_x, minimo_y, maximo_x, maximo_y;
        uvria_letra texto[512];
        uvria_CCustomData_GetImageMinMaxDimensions(uvria_g_eCustomImageType, &minimo_x, &minimo_y, &maximo_x, &maximo_y);
        uvria_xsprintf(texto, uvria_FTSstring(0x8c6), maximo_x, maximo_y);
        uvria_CFEKeyboard_HideTextField(*teclado);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataImportImage_HelpCallback, NULL, 0, uvria_FTSstring(0x934), texto, 0, NULL, 0, 128, false);
        break;
    }
    case 11:
        uvria_CFEKeyboard_HideTextField(*teclado);
        break;
    }
    uvria_CCustomData_ProcessDownload();
    if (uvria_CFESCustomDataImportImage_ms_eProgress == UVRIA_PARADO_16) (*teclado)->peca.vt->Process(&(*teclado)->peca);
}

/* _ZN25CFESCustomDataImportImage6RenderEv @00279bd0 : a imagem de agora, com o nome em cima

 * ret(uvria_FTSstring)=texto:Imagem~de~%s|%s ret(uvria_FTSstring)@0x84f=texto:Placas ret(uvria_CDataBase_GetTeamName)=texto:Time|A ret(uvria_FESU_GetLeagueName)=texto:Liga|B */
void uvria_CFESCustomDataImportImage_Render(uvria_TelaDeImagem_16 *este)
{
    uvria_Imagem_2d *imagem = &uvria_CFESCustomDataImportImage_m_tCurrentImage;
    uvria_letra texto[256];
    float topo = 0.0f, altura = 100.0f;
    int32_t lado = 100, tipo = uvria_g_eCustomImageType;
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0)->peca);
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    if (tipo >= UVRIA_ESCUDO_16 && tipo <= UVRIA_GOLEIRO_FORA_16) {
        const uvria_letra *formato = uvria_FTSstring(tipo + 0x84a);
        uvria_xsprintf(texto, formato, uvria_CDataBase_GetTeamName(uvria_g_tEditingTeam.id, 2, true, -1));
        if (tipo == UVRIA_ESCUDO_16) uvria_FETU_GetTeamLogo(imagem, uvria_g_tEditingTeam.id, false, -1, -2, 3);
        topo = r.y + 96.0f;
    } else if (tipo == UVRIA_ESCUDO_DA_LIGA_16) {
        const uvria_letra *formato = uvria_FTSstring(0x850);
        uvria_xsprintf(texto, formato, uvria_FESU_GetLeagueName(uvria_g_tEditingLeague.id, false, true));
        uvria_FETU_GetLeagueLogo(imagem, uvria_g_tEditingLeague.id, 3, NULL);
        topo = r.y + 96.0f;
    } else if (tipo == UVRIA_PLACAS_16) {
        uvria_FETU_GetImage(imagem, uvria_CGfxAdboard_GetTexturePath(), false, -1, false, false);
        uvria_xsprintf(texto, uvria_FTSstring(0x84f));
        topo = r.y + 112.0f;
        lado = 256;
        altura = 32.0f;
    }
    uvria_FESU_SetFont(3);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General), 0);
    uvria_XGSFont_SetAlign(2);
    float meio = r.x + r.largura * 0.5f;
    uvria_XGSFont_PrintfUnicode(meio, r.y + 24.0f, texto);
    if (uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo.estado != UVRIA_TEXTURAS_PRONTAS_16) return;
    int32_t id = uvria_CFESCustomDataImportImage_ms_iCurrentTextureID;
    float x = meio - (float)(lado / 2);
    if (id == -1) {
        uint32_t cor = uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General);
        uvria_FTS2D_DrawTexScaleCol_imagem(imagem, x, topo, (float)lado, altura, cor);
    } else {
        uvria_CXGSTexture *textura = id >= 0 && id < uvria_XGS_pTex->capacidade ? uvria_XGS_pTex->entradas[id].textura : NULL;
        uint32_t cor = uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General);
        uvria_FTS2D_DrawTexScaleCol(textura, x, topo, (float)lado, altura, cor);
    }
    uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General);
    if (uvria_CFESCustomDataImportImage_ms_pKeyboard)
        uvria_CFESCustomDataImportImage_ms_pKeyboard->peca.vt->Render(&uvria_CFESCustomDataImportImage_ms_pKeyboard->peca);
}
