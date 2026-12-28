/* Modo Editar: escolher na paleta a cor do número e do contorno de cada uniforme, vendo no boneco. */
#include "uvria_CFESCustomDataNumberColours_16.h"

UVRIA_JOGO(_ZTV27CFESCustomDataNumberColours) extern const void *const uvria_vt_CFESCustomDataNumberColours[];
UVRIA_JOGO(_ZN27CFESCustomDataNumberColours12ms_p3DPlayerE) extern uvria_CFE3DPlayer_2 *uvria_CFESCustomDataNumberColours_ms_p3DPlayer;
UVRIA_JOGO(_ZN27CFESCustomDataNumberColours11ms_iColoursE) extern uvria_CoresDosNumeros_16 uvria_CFESCustomDataNumberColours_ms_iColours;
UVRIA_JOGO(_ZN27CFESCustomDataNumberColours15m_bReInitTracerE) extern bool uvria_CFESCustomDataNumberColours_m_bReInitTracer;
UVRIA_JOGO(dado_0073a3e4) extern float uvria_brilho_do_quadro;          /* em radianos, anda 0.15 por quadro */
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este, int32_t tipo, int32_t total, float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este, const uvria_letra *texto);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este, int32_t id, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t opcao);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool animar, bool a, bool b);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN16CFELoadingDialog9GetActiveEv) extern bool uvria_CFELoadingDialog_GetActive(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(uvria_Resposta_caixa resposta, void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, int32_t selecao, uvria_letra *entrada, int32_t limite, int32_t largura, bool sobre3d);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_Time_16 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CDataBase10UpdateTeamEP15TCustomTeamDatabb) extern void uvria_CDataBase_UpdateTeam(uvria_TimeEditado_16 *time, bool recalcula, bool grava);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t indice);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN17CFESCustomDataHub19ms_tKitTeamTexturesE) extern uvria_KitTexturas_2 uvria_CFESCustomDataHub_ms_tKitTeamTextures;
UVRIA_JOGO(_ZN17CFESCustomDataHub24ms_tAsyncTextureLoadInfoE) extern uvria_CargaDeTexturas_16 uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo;
UVRIA_JOGO(g_tEditingTeam) extern uvria_TimeEditado_16 uvria_g_tEditingTeam;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_16 *uvria_CContext_ms_pThis;
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(void);
UVRIA_JOGO(_ZN11CFE3DPlayerC1Ev) extern uvria_CFE3DPlayer_2 *uvria_CFE3DPlayer_cria(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayerD2Ev) extern uvria_CFE3DPlayer_2 *uvria_CFE3DPlayer_destroi(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayer4InitEiiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesb) extern void uvria_CFE3DPlayer_Init(uvria_CFE3DPlayer_2 *este, int32_t time, int32_t lado, uvria_Ficha_16 *jogador, int32_t uniforme, uvria_KitTexturas_2 *kit, bool a);
UVRIA_JOGO(_ZN11CFE3DPlayer17UpdatePlayerAtlasEP11TPlayerInfo) extern void uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFE3DPlayer_2 *este, uvria_Ficha_16 *jogador);
UVRIA_JOGO(_ZN11CFE3DPlayer16SetPlayerKitTypeE12EPlayerKitID) extern void uvria_CFE3DPlayer_SetPlayerKitType(uvria_CFE3DPlayer_2 *este, uint32_t tipo);
UVRIA_JOGO(_ZN11CFE3DPlayer6SetPosEffff) extern void uvria_CFE3DPlayer_SetPos(uvria_CFE3DPlayer_2 *este, float x, float y, float altura, float largura);
UVRIA_JOGO(_ZN11CFE3DPlayer8SetScaleEf) extern void uvria_CFE3DPlayer_SetScale(uvria_CFE3DPlayer_2 *este, float escala);
UVRIA_JOGO(_ZN11CFE3DPlayer7ProcessEv) extern void uvria_CFE3DPlayer_Process(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayer6RenderEb) extern void uvria_CFE3DPlayer_Render(uvria_CFE3DPlayer_2 *este, bool retrato);
UVRIA_JOGO(_ZN11CFE3DPlayer13Render3DPropsEv) extern void uvria_CFE3DPlayer_Render3DProps(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *este, int32_t grupo, bool final);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente,uint32_t fundo);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(uint16_t alinhamento);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t argb, float fator);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN10CFEEffects17StopAllAnimationsEv) extern void uvria_CFEEffects_StopAllAnimations(void);
UVRIA_JOGO(_ZN17CFESCustomDataHub12Set3DPlayersEb) extern void uvria_CFESCustomDataHub_Set3DPlayers(bool refaz);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, uvria_SeletorDeCor_16 *peca, float x, float y, int32_t ancora, bool a, bool b);
UVRIA_JOGO(_ZN17CFEColourSelectorC2Eff16ESwatchAlignment) extern uvria_SeletorDeCor_16 *uvria_CFEColourSelector_cria(uvria_SeletorDeCor_16 *este, float largura, float altura, int32_t lado);
UVRIA_JOGO(_ZN8CGfxKits9GetColourEii11ETeamColourbbi) extern uint32_t uvria_CGfxKits_GetColour(int32_t time, int32_t uniforme, uint32_t cor, bool goleiro, bool editado, int32_t lado);
UVRIA_JOGO(_ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib) extern void *uvria_CFEEffects_InitRectTracerAnim(const uvria_TRect *retangulo, bool horizontal, bool inverter, float duracao, int32_t cor, bool repetir);
UVRIA_JOGO(_ZN11CFE3DPlayer14SetFaceForwardEv) extern void uvria_CFE3DPlayer_SetFaceForward(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN11CFE3DPlayer15SetFaceBackwardEv) extern void uvria_CFE3DPlayer_SetFaceBackward(uvria_CFE3DPlayer_2 *este);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x, float *y);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_Z14FEBU_Highlightffffi) extern void uvria_FEBU_Highlight(float x, float y, float w, float h, int32_t cor);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(sinf) extern float uvria_sinf(float x);

enum { UVRIA_NENHUM_QUADRO_16 = -1 };
void uvria_CFESCustomDataNumberColours_RenderColours(uvria_TelaDeCores_16 *este);

/* _ZN27CFESCustomDataNumberColours12IsFullscreenEv @0027d09c */
bool uvria_CFESCustomDataNumberColours_IsFullscreen(void)
{
    return true;
}

/* _ZN27CFESCustomDataNumberColoursC1Ev @0027bcc0 */
uvria_TelaDeCores_16 *uvria_CFESCustomDataNumberColours_cria(uvria_TelaDeCores_16 *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESCustomDataNumberColours + 2);
    return este;
}

/* _ZN27CFESCustomDataNumberColoursD2Ev @0027bcec */
uvria_TelaDeCores_16 *uvria_CFESCustomDataNumberColours_destroi(uvria_TelaDeCores_16 *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    return este;
}

/* _ZN27CFESCustomDataNumberColoursD0Ev @0027bcf0 */
void uvria_CFESCustomDataNumberColours_destroi_e_apaga(uvria_TelaDeCores_16 *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN27CFESCustomDataNumberColours12InitHelpTextEv @0027c3f0 */
void uvria_CFESCustomDataNumberColours_InitHelpText(uvria_TelaDeCores_16 *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, uvria_FTSstring(0x34), -1);
    ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 0, uvria_FTSstring(0x37), -1);
}

/* a cor de agora do número (2) ou do contorno (6) de um dos quadros */
static void uvria_le_a_cor(int32_t quadro)
{
    uvria_g_tEditingTeam.cores[quadro / 2][quadro % 2] =
        uvria_CGfxKits_GetColour(uvria_g_tEditingTeam.id, quadro / 2 % 2, quadro % 2 ? 6 : 2, quadro >= 4, true, -1);
}

static uvria_CoresDosNumeros_16 *uvria_cores_em_edicao(void)
{
    return (uvria_CoresDosNumeros_16 *)uvria_g_tEditingTeam.cores;
}

/* _ZN27CFESCustomDataNumberColours4InitEPvS0_ @0027bd00
*/
void uvria_CFESCustomDataNumberColours_Init(uvria_TelaDeCores_16 *este, void *a, void *b)
{
    (void)a; (void)b;
    static const int16_t titulos[4][2] = {{0x8cd, 0x8d0}, {0x8cc, 0x8d1}, {0x8cf, 0x8d2}, {0x8ce, 0x8d3}};
    static const uint8_t ordem[UVRIA_CORES_DE_NUMERO_16] = {1, 0, 3, 2, 4, 5, 6, 7};
    if (uvria_CContext_ms_pThis->sentido == 2) return;
    uvria_CFEPanelScreen *tela = &este->tela;
    uvria_CFESCustomDataNumberColours_m_bReInitTracer = false;
    uvria_CFEPanelScreen_AddPanel(tela, 1, 1, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 2, 4, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 4, 4, 1.0f);
    uvria_CFEPanelScreen_AddPanel(tela, 8, 1, 1.0f);
    uvria_CFETitle_Setup_id(tela->tela.titulo, 0x653, -1);
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(tela, 0, 0)->peca);
    este->seletor = uvria_CFEColourSelector_cria(uvria_novo(sizeof(uvria_SeletorDeCor_16), 0, 0), r.largura, r.altura, 1);
    uvria_CFEPanel_AddComponent(uvria_CFEPanelScreen_GetPanel(tela, 0, 0), este->seletor, 0.0f, 0.0f, 0, false, false);
    este->time = uvria_CDataBase_GetTeamByID(uvria_g_tEditingTeam.id);
    for (int32_t linha = 0; linha < 4; linha++) {
        for (int32_t coluna = 0; coluna < 2; coluna++) {
            uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela, coluna + 1, linha);
            uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(titulos[linha][coluna]));
        }
    }
    uvria_CDataBase_GetTeamByID(uvria_g_tEditingTeam.id);
    for (int32_t i = 0; i < UVRIA_CORES_DE_NUMERO_16; i++) {
        este->quadros[i] = uvria_CFEPanelScreen_GetPanel(tela, i / 4 + 1, i % 4);
        este->cores_dos_quadros[i] = uvria_CGfxKits_GetColour(uvria_g_tEditingTeam.id, i / 2 % 2, i % 2 ? 4 : 0, i >= 4, true, -1);
    }
    este->escolhido = este->apertado = UVRIA_NENHUM_QUADRO_16;
    for (int32_t i = 0; i < UVRIA_CORES_DE_NUMERO_16; i++) uvria_le_a_cor(ordem[i]);
    uvria_CFESCustomDataNumberColours_ms_iColours = *uvria_cores_em_edicao();
    if (uvria_CFESCustomDataNumberColours_ms_p3DPlayer) uvria_apaga(uvria_CFE3DPlayer_destroi(uvria_CFESCustomDataNumberColours_ms_p3DPlayer));
    uvria_CFESCustomDataNumberColours_ms_p3DPlayer = uvria_CFE3DPlayer_cria(uvria_novo(sizeof(uvria_CFE3DPlayer_2), 0, 0));
    uvria_Ficha_16 *jogador = &este->jogador;
    /* o capitão; se ele é goleiro, o próximo da lista de funções */
    if (uvria_CDataBase_GetPlayerInfo(jogador, este->time->papeis[0], este->time->id, true, NULL, -1) && jogador->posicao == 0)
        uvria_CDataBase_GetPlayerInfo(jogador, este->time->papeis[1], este->time->id, true, NULL, -1);
    uvria_CFE3DPlayer_Init(uvria_CFESCustomDataNumberColours_ms_p3DPlayer, uvria_g_tEditingTeam.id, 0, jogador, UVRIA_VESTE_CASA_16, &uvria_CFESCustomDataHub_ms_tKitTeamTextures, true);
    este->em_casa = true;
    este->goleiro = false;
    este->mudou = false;
}

/* _ZN27CFESCustomDataNumberColours4ExitEv @0027c43c */
void uvria_CFESCustomDataNumberColours_Exit(uvria_TelaDeCores_16 *este)
{
    if (uvria_CFESCustomDataNumberColours_ms_p3DPlayer) {
        uvria_apaga(uvria_CFE3DPlayer_destroi(uvria_CFESCustomDataNumberColours_ms_p3DPlayer));
        uvria_CFESCustomDataNumberColours_ms_p3DPlayer = NULL;
    }
    if (este->seletor) {
        este->seletor->vt->destroi_e_apaga(este->seletor);
        este->seletor = NULL;
    }
    uvria_CFEPanelScreen_Exit(&este->tela);
}

/* _ZN27CFESCustomDataNumberColours20BackoutLostChangesCBEiPv @0027c4b4 : sair sem gravar devolve as cores de antes
*/
bool uvria_CFESCustomDataNumberColours_BackoutLostChangesCB(int32_t resposta, void *dado)
{
    (void)dado;
    if (resposta == 0) {
        *uvria_cores_em_edicao() = uvria_CFESCustomDataNumberColours_ms_iColours;
        uvria_CDataBase_UpdateTeam(&uvria_g_tEditingTeam, true, true);
        uvria_CFESCustomDataHub_Set3DPlayers(true);
        uvria_FE_BackToScreen(true, false, true);
    }
    return true;
}

static bool uvria_dentro(const uvria_TRect *r, float x, float y)
{
    return x >= r->x && x <= r->x + r->largura && y >= r->y && y <= r->y + r->altura;
}

static uvria_TRect uvria_area_do_quadro(const uvria_TelaDeCores_16 *este, int32_t quadro)
{
    return uvria_CFEComponent_GetDrawRect(&este->quadros[quadro]->peca);
}

static void uvria_para_o_tracado(void)
{
    uvria_CFEEffects_StopAllAnimations();
    uvria_CFESCustomDataNumberColours_m_bReInitTracer = true;
}

/* o boneco mostra as costas para o número e a frente para o contorno, com o uniforme do quadro */
static void uvria_escolhe_o_quadro(uvria_TelaDeCores_16 *este, const uvria_TRect *r)
{
    uvria_CFE3DPlayer_2 *boneco = uvria_CFESCustomDataNumberColours_ms_p3DPlayer;
    bool em_casa = este->em_casa, goleiro = este->goleiro;
    este->escolhido = este->apertado;
    uvria_CFEEffects_StopAllAnimations();
    uvria_CFEEffects_InitRectTracerAnim(r, true, false, 8.0f, 0x60, false);
    if (este->escolhido >= 0 && este->escolhido < UVRIA_CORES_DE_NUMERO_16) {
        if (este->escolhido % 2) uvria_CFE3DPlayer_SetFaceForward(boneco);
        else uvria_CFE3DPlayer_SetFaceBackward(boneco);
        este->em_casa = este->escolhido / 2 % 2 == 0;
        este->goleiro = este->escolhido >= 4;
    }
    if (este->em_casa != em_casa || este->goleiro != goleiro) {
        uvria_CFE3DPlayer_SetPlayerKitType(boneco, (este->goleiro ? UVRIA_VESTE_GOLEIRO_CASA_16 : UVRIA_VESTE_CASA_16) + !este->em_casa);
        uvria_CFE3DPlayer_UpdatePlayerAtlas(boneco, &este->jogador);
    }
}

/* _ZN27CFESCustomDataNumberColours7ProcessEv @0027c52c : o trecho morto trata quadro fora de 0 a 7, que o próprio teste de antes já barrou

 * ret(vt.Process)=0,1,1 x=10,20,60 y=10,20,60 trecho_morto=0x27c684..0x27c688 */
void uvria_CFESCustomDataNumberColours_Process(uvria_TelaDeCores_16 *este)
{
    float x, y;
    uvria_CFEPanelScreen_Process(&este->tela);
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x, &y);
    if (uvria_CFETouchPointer_PressDown()) {
        for (int32_t i = 0; i < UVRIA_CORES_DE_NUMERO_16; i++) {
            uvria_TRect r = uvria_area_do_quadro(este, i);
            if (uvria_dentro(&r, x, y)) este->apertado = i;
        }
    }
    if (uvria_CFETouchPointer_Released() && este->apertado >= 0 && este->apertado < UVRIA_CORES_DE_NUMERO_16) {
        uvria_TRect r = uvria_area_do_quadro(este, este->apertado);
        if (uvria_dentro(&r, x, y)) uvria_escolhe_o_quadro(este, &r);
        este->apertado = UVRIA_NENHUM_QUADRO_16;
    } else if (este->escolhido == UVRIA_NENHUM_QUADRO_16) {
        uvria_CFEEffects_StopAllAnimations();
    } else if (uvria_CFESCustomDataNumberColours_m_bReInitTracer) {
        uvria_TRect r = uvria_area_do_quadro(este, este->escolhido);
        uvria_CFEEffects_InitRectTracerAnim(&r, true, false, 8.0f, 0x60, false);
        uvria_CFESCustomDataNumberColours_m_bReInitTracer = false;
    }
    uvria_CFE3DPlayer_Process(uvria_CFESCustomDataNumberColours_ms_p3DPlayer);
    if (este->seletor->vt->Process(este->seletor)) {
        if (este->escolhido >= 0 && este->escolhido < UVRIA_CORES_DE_NUMERO_16)
            uvria_g_tEditingTeam.cores[este->escolhido / 2][este->escolhido % 2] = este->seletor->cor;
        este->mudou = true;
        uvria_CDataBase_UpdateTeam(&uvria_g_tEditingTeam, true, false);
        uvria_CFE3DPlayer_UpdatePlayerAtlas(uvria_CFESCustomDataNumberColours_ms_p3DPlayer, &este->jogador);
    }
    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case 0:
        if (este->mudou) uvria_CDataBase_UpdateTeam(&uvria_g_tEditingTeam, true, true);
        break;
    case 1:
        if (este->mudou) {
            const uvria_letra *titulo = uvria_FTSstring(0x93b);
            const uvria_letra *mensagem = uvria_FTSstring(0x3b7);
            uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCustomDataNumberColours_BackoutLostChangesCB, NULL, 1, titulo, mensagem, 0, NULL, 0, 128, false);
            uvria_para_o_tracado();
            return;
        }
        break;
    case 11: case 12: case 16:
        uvria_para_o_tracado();
        return;
    default:
        return;
    }
    uvria_CFESCustomDataHub_Set3DPlayers(true);
    uvria_FE_BackToScreen(true, false, true);
}

/* _ZN27CFESCustomDataNumberColours8Render3DEv @0027cbd4
*/
void uvria_CFESCustomDataNumberColours_Render3D(uvria_TelaDeCores_16 *este)
{
    uvria_CFEScreen_SetupDefaultOrthoCamera();
    if (uvria_CMessageBoxHandler_GetActive() || uvria_CFELoadingDialog_GetActive()) return;
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(&este->tela, 3, 0)->peca);
    const int32_t *carga = &uvria_CFESCustomDataHub_ms_tAsyncTextureLoadInfo.estado;
    if (uvria_CFESCustomDataNumberColours_ms_p3DPlayer && *carga == UVRIA_TEXTURAS_PRONTAS_16) {
        uvria_CFE3DPlayer_SetScale(uvria_CFESCustomDataNumberColours_ms_p3DPlayer, 1.0f);
        uvria_CFE3DPlayer_SetPos(uvria_CFESCustomDataNumberColours_ms_p3DPlayer, r.x + r.largura * 0.5f, r.y + r.altura / 5.0f * 4.0f, r.altura, -1.0f);
        uvria_CFE3DPlayer_Render(uvria_CFESCustomDataNumberColours_ms_p3DPlayer, false);
    }
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch, -1, true);
    if (uvria_CFESCustomDataNumberColours_ms_p3DPlayer && *carga == UVRIA_TEXTURAS_PRONTAS_16)
        uvria_CFE3DPlayer_Render3DProps(uvria_CFESCustomDataNumberColours_ms_p3DPlayer);
}

/* _ZN27CFESCustomDataNumberColours6RenderEv @0027cd30 */
void uvria_CFESCustomDataNumberColours_Render(uvria_TelaDeCores_16 *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    uvria_CFESCustomDataNumberColours_RenderColours(este);
}

/* _ZN27CFESCustomDataNumberColours13RenderColoursEv @0027cd68 : um 11 de amostra em cada quadro; o escolhido pisca
*/
void uvria_CFESCustomDataNumberColours_RenderColours(uvria_TelaDeCores_16 *este)
{
    const float cabecalho = 20.0f;
    for (int32_t i = 0; i < UVRIA_CORES_DE_NUMERO_16; i++) {
        uvria_TRect r = uvria_area_do_quadro(este, i);
        uint32_t fundo = este->cores_dos_quadros[i], numero = uvria_g_tEditingTeam.cores[i / 2][i % 2];
        bool pisca = i == este->escolhido && !uvria_CMessageBoxHandler_GetActive();
        numero = uvria_XGSColour_AddPercentileAlpha(numero, uvria_CFEComponent_s_fAlpha_General);
        uvria_FTS2D_DrawRectCol(r.x, r.y + cabecalho, r.largura, r.altura - cabecalho, fundo);
        int32_t brilho = (int32_t)(uvria_sinf(uvria_brilho_do_quadro) * 32.0f);
        if (brilho > 255) brilho = 255;
        if (brilho < 0) brilho = 0;
        if (pisca) {
            uvria_FTS2D_SetBlendAdditive();
            uvria_FEBU_Highlight(r.x, r.y, r.largura, r.altura, (int32_t)(0xff000000u | (uint32_t)brilho * 0x10101u));
            uvria_FTS2D_SetBlendModulate();
        }
        uvria_FESU_SetFont(3);
        uvria_FESU_SetFontScale(2.5f, -1.0f);
        uvria_XGSFont_SetAlign(2);
        uvria_XGSFont_SetColour(numero, 0);
        uvria_XGSFont_PrintfUnicode(r.x + r.largura * 0.5f, r.y + cabecalho + (r.altura - cabecalho) * 0.5f - 24.0f, u"%i", 11);
    }
    uvria_brilho_do_quadro += 0.15f;
}
