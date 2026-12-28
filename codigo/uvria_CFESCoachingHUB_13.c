/* Central de técnicos: a tabela com o significado de cada ícone e o laço da tela (contratar, treinar, trocar de lista). */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CFETable_13.h"
#include "uvria_CMyProfile.h"

enum { TEXTO = 256, OPCAO = 128, TIPOS_DE_TECNICO = 6, MAXIMO_DE_TECNICOS = 5 };
enum { UVRIA_TECNICOS_MEUS, UVRIA_TECNICOS_A_VENDA };
typedef struct {
    uint16_t id;
    uvria_letra nome[128];              /* 2 */
    uint8_t desconhecido_102[10];
    uint16_t preco;                     /* 0x10c, em moedas */
    uint8_t nivel;
    bool ja_treinou;                    /* 0x10f */
} uvria_Tecnico_13;                                                     /* TCoachInfo */
UVRIA_LAYOUT_FIXO(uvria_Tecnico_13, preco, 0x10c);
UVRIA_LAYOUT_FIXO(uvria_Tecnico_13, ja_treinou, 0x10f);
typedef struct { uvria_CFEPanelScreen tela; uvria_CFEPanelMenu_13 *menu; } uvria_CFESCoachingHUB_13;
UVRIA_LAYOUT32(uvria_CFESCoachingHUB_13, menu, 0xec);

UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_13 *uvria_CFETable_cria(uvria_CFETable_13 *este,int32_t linhas,int32_t colunas,int32_t grupo,int32_t outro,uvria_CFEPanel *painel);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_13 *este,int32_t coluna,float largura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_13 *este,int32_t coluna,int32_t linha,const uvria_letra *texto,bool flag,int32_t opcoes);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CFETable20SetCellImageOverrideEiiiPKciffi) extern void uvria_CFETable_SetCellImageOverride(uvria_CFETable_13 *tab,int32_t coluna,int32_t linha,int32_t tipo,const char *nome,int32_t time,float largura,float altura,int32_t indice);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_ZN8CFETable15SetColTextAlignEi10EFontAlign) extern void uvria_CFETable_SetColTextAlign(uvria_CFETable_13 *este,int32_t coluna,int32_t alinhamento);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(_ZN15CFESCoachingHUB13ms_eCoachModeE) extern int32_t uvria_CFESCoachingHUB_modo;
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN12CCompCoaches22GetNumAvailableCoachesEv) extern int32_t uvria_CCompCoaches_GetNumAvailableCoaches(void *este);
UVRIA_JOGO(_ZN15CFESCoachingHUB11ms_pCoachesE) extern void *uvria_CFESCoachingHUB_tecnicos;
UVRIA_JOGO(_ZN12CCompCoaches20GetNumCurrentCoachesEv) extern int32_t uvria_CCompCoaches_GetNumCurrentCoaches(void *treinadores);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha,void *dados);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib) extern void *uvria_CFEEffects_InitRectTracerAnim(uvria_TRect *area,bool horizontal,bool inverter,float tempo,int32_t cor,bool repetir);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t passo);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN10CFEEffects28StopHorizontalPulseAnimationEP20THorizontalPulseAnim) extern void uvria_CFEEffects_StopHorizontalPulseAnimation(void *pulso);
UVRIA_JOGO(_ZN10CFEEffects23StopRectTracerAnimationEP19TRectangleTraceAnim) extern void uvria_CFEEffects_StopRectTracerAnimation(void *contorno);
UVRIA_JOGO(_ZN8CFETable21SetEffectsInitialisedEb) extern void uvria_CFETable_SetEffectsInitialised(uvria_CFETable_13 *este,bool iniciados);
UVRIA_JOGO(_ZN15CFESCoachingHUB17ms_pRectTraceAnimE) extern void *uvria_CFESCoachingHUB_contorno;
UVRIA_JOGO(_ZN15CFESCoachingHUB14ms_bSetupTableE) extern bool uvria_CFESCoachingHUB_recarrega;
UVRIA_JOGO(dado_0073792c) extern const char *uvria_imagens_cabecalhos_tecnicos[9];
UVRIA_JOGO(_ZN15CFESCoachingHUB16ms_pCoachesTableE) extern uvria_CFETable_13 *uvria_CFESCoachingHUB_tabela;
UVRIA_JOGO(_ZN15CFESCoachingHUB12ms_pKeyTableE) extern uvria_CFETable_13 *uvria_CFESCoachingHUB_legenda;
UVRIA_JOGO(_ZN15CFESCoachingHUB15SetupCoachTableEv) extern void uvria_CFESCoachingHUB_SetupCoachTable(uvria_CFESCoachingHUB_13 *este);
UVRIA_JOGO(_ZN15CFESCoachingHUB28TeamIndividualSelectCallbackEiPv) extern bool uvria_CFESCoachingHUB_TeamIndividualSelectCallback(int32_t escolha, void *dados);
UVRIA_JOGO(_ZN15CFESCoachingHUB17HireCoachCallbackEiPv) extern bool uvria_CFESCoachingHUB_HireCoachCallback(int32_t escolha, void *tecnico);
UVRIA_JOGO(_ZN12CCompCoaches21GetAvailableCoachInfoEi) extern uvria_Tecnico_13 *uvria_CCompCoaches_GetAvailableCoachInfo(void *este, int32_t indice);
UVRIA_JOGO(_ZN12CCompCoaches19GetCurrentCoachInfoEi) extern uvria_Tecnico_13 *uvria_CCompCoaches_GetCurrentCoachInfo(void *este, int32_t indice);
UVRIA_JOGO(_ZN12CCompCoaches16SetSelectedCoachEP10TCoachInfo) extern void uvria_CCompCoaches_SetSelectedCoach(void *este, uvria_Tecnico_13 *tecnico);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *este, int32_t botao, const uvria_letra *texto);

/* _ZN15CFESCoachingHUB13SetupKeyTableEv @002668d4
*/
void uvria_CFESCoachingHUB_SetupKeyTable(uvria_CFESCoachingHUB_13 *este)
{
    static const int32_t nomes[TIPOS_DE_TECNICO] = { 0x706, 0x1a1, 0x705, 0x95, 0x24d, 0x2f };
    static const int32_t habilidades[TIPOS_DE_TECNICO][3] = { {0x9c8, 0, 0}, {0x18, 0x22, 0x1d}, {0x2a, 0x1a, 0x8eb}, {0x19, 0x1e, 0x1b}, {0x1f, 0x1c, 0x1b}, {0x8e8, 0x8e9, 0x8ea} };
    uvria_CFETable_13 **tabela = &uvria_CFESCoachingHUB_legenda;
    *tabela = uvria_CFETable_cria(uvria_novo(sizeof **tabela, 0, 0), TIPOS_DE_TECNICO, 3, 0, 0, NULL);
    (*tabela)->interativa = false;
    uvria_CFETable_SetColWidth(*tabela, 0, 10.0f);
    uvria_CFETable_SetColWidth(*tabela, 1, 50.0f);
    uvria_CFETable_SetColWidth(*tabela, 2, 90.0f);
    uvria_CFETable_SetCellLabel(*tabela, 1, -1, uvria_FTSstring(0x229), false, 0);
    uvria_CFETable_SetCellLabel(*tabela, 2, -1, uvria_FTSstring(0x19a), false, 0);
    for (int32_t i = 0; i < TIPOS_DE_TECNICO; ++i) {
        uvria_letra texto[TEXTO];
        uvria_CFETable_SetCellImageOverride(*tabela, 0, i, 0, uvria_imagens_cabecalhos_tecnicos[i + 2], -1, -1.0f, -1.0f, -1);
        uvria_CFETable_SetCellLabel(*tabela, 1, i, uvria_FTSstring(nomes[i]), false, 0);
        const uvria_letra *primeira = uvria_FTSstring(habilidades[i][0]);
        if (i == 0) uvria_xsprintf_c(texto, "%s", primeira);            /* o de equipe treina tudo */
        else {
            const uvria_letra *segunda = uvria_FTSstring(habilidades[i][1]);
            uvria_xsnprintf(texto, TEXTO, u"%s, %s, %s", primeira, segunda, uvria_FTSstring(habilidades[i][2]));
        }
        uvria_CFETable_SetCellLabel(*tabela, 2, i, texto, false, 0);
        uvria_CFETable_SetColTextAlign(*tabela, 1, 0);
        uvria_CFETable_SetColTextAlign(*tabela, 2, 1);
    }
    uvria_CFEPanel_AddComponent(uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 1), &(*tabela)->peca, 0.0f, 0.0f, 0, true, true);
}

static void avisa(int32_t titulo, int32_t texto)
{
    const uvria_letra *t = uvria_FTSstring(titulo);
    uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, t, uvria_FTSstring(texto), 0, NULL, 0, 128, false);
}

static void refaz_tabela(uvria_CFESCoachingHUB_13 *este)
{
    uvria_CFETable_13 **tabela = &uvria_CFESCoachingHUB_tabela;
    if (*tabela) {
        (*tabela)->peca.vt->destroi_e_apaga(&(*tabela)->peca);
        uvria_CFEPanel_NullComponent(uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0), &(*tabela)->peca);
        *tabela = NULL;
    }
    uvria_CFESCoachingHUB_SetupCoachTable(este);
    if (uvria_CFESCoachingHUB_modo == UVRIA_TECNICOS_MEUS || uvria_CFESCoachingHUB_modo == UVRIA_TECNICOS_A_VENDA) {
        uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
        uvria_CFEHelpTextManager_UpdateText(ajuda, 0, uvria_FTSstring(uvria_CFESCoachingHUB_modo == UVRIA_TECNICOS_MEUS ? 0x880 : 0x882));
    }
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, 0, false);
    uvria_CFESCoachingHUB_recarrega = false;
}

/* Liga ou desliga o botão de confirmar conforme a linha escolhida. */
static void processa_tabela(uvria_CFEHelpTextManager *const *ajuda)
{
    if (uvria_CFESCoachingHUB_tabela) {
        bool a_venda = uvria_CFESCoachingHUB_modo == UVRIA_TECNICOS_A_VENDA;
        int32_t total = a_venda ? uvria_CCompCoaches_GetNumAvailableCoaches(uvria_CFESCoachingHUB_tecnicos) : uvria_CCompCoaches_GetNumCurrentCoaches(uvria_CFESCoachingHUB_tecnicos);
        if (total == 0) uvria_CFEHelpTextManager_SetActive(*ajuda, 0, false);
        int32_t linha = uvria_CFESCoachingHUB_tabela->selecao.y;
        uvria_CFEHelpTextManager_SetActive(*ajuda, 0, linha >= 0 && linha < total);
        if (!uvria_CFESCoachingHUB_tabela->peca.vt->Process(&uvria_CFESCoachingHUB_tabela->peca)) return;
        total = uvria_CCompCoaches_GetNumCurrentCoaches(uvria_CFESCoachingHUB_tecnicos);
        if (uvria_CFESCoachingHUB_modo == UVRIA_TECNICOS_A_VENDA ? total != MAXIMO_DE_TECNICOS : uvria_CFESCoachingHUB_tabela->selecao.y <= total - 1) return;
    }
    uvria_CFEHelpTextManager_SetActive(*ajuda, 0, false);
}

/* Devolve falso quando só avisa que não dá. */
static bool contrata(void)
{
    if (uvria_CCompCoaches_GetNumCurrentCoaches(uvria_CFESCoachingHUB_tecnicos) >= MAXIMO_DE_TECNICOS) {
        avisa(0x93b, 0x9f6);
        return false;
    }
    if (uvria_CFESCoachingHUB_tabela->selecao.y < 0) return true;
    uvria_Tecnico_13 *tecnico = uvria_CCompCoaches_GetAvailableCoachInfo(uvria_CFESCoachingHUB_tecnicos, uvria_CFESCoachingHUB_tabela->selecao.y);
    if (uvria_CMyProfile_GetCredits(&uvria_MP_cMyProfile) < tecnico->preco) {
        uvria_CREDITS_ePurchaseTrigger = 2;
        const uvria_letra *titulo = uvria_FTSstring(0x5d);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback, NULL, 4, titulo, uvria_FTSstring(0x63d), 0, NULL, 0, 128, false);
        return true;
    }
    uvria_letra texto[TEXTO];
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x883), tecnico->nome, tecnico->preco);
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCoachingHUB_HireCoachCallback, tecnico, 1, uvria_FTSstring(0x882), texto, 0, NULL, 0, 128, false);
    return true;
}

static bool treina(void)
{
    if (uvria_CFESCoachingHUB_tabela->selecao.y < 0) return true;
    uvria_letra texto[TEXTO], opcoes[3][OPCAO];
    uvria_Tecnico_13 *tecnico = uvria_CCompCoaches_GetCurrentCoachInfo(uvria_CFESCoachingHUB_tecnicos, uvria_CFESCoachingHUB_tabela->selecao.y);
    if (tecnico->ja_treinou) {
        uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x897), tecnico->nome);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(0x8bd), texto, 0, NULL, 0, 128, false);
        return false;
    }
    uvria_CCompCoaches_SetSelectedCoach(uvria_CFESCoachingHUB_tecnicos, tecnico);
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x886), tecnico->nome);
    static const int32_t nomes[3] = { 0xe7, 0x887, 0x888 };             /* cancelar, equipe, um jogador */
    for (int32_t i = 0; i < 3; ++i) uvria_xsnprintf(opcoes[i], OPCAO, u"%s", uvria_FTSstring(nomes[i]));
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESCoachingHUB_TeamIndividualSelectCallback, NULL, 2, uvria_FTSstring(0x8bd), texto, 1, opcoes[0], 3, 128, false);
    return true;
}

/* _ZN15CFESCoachingHUB7ProcessEv @00266f8c

 * ret(uvria_FTSstring)@0x883=texto:%s~%d ret(uvria_FTSstring)@0x897,0x886=texto:%s */
void uvria_CFESCoachingHUB_Process(uvria_CFESCoachingHUB_13 *este)
{
    uvria_CFEHelpTextManager **ajuda = &este->tela.tela.ajuda;
    if (uvria_CFESCoachingHUB_recarrega) refaz_tabela(este);
    if (este->menu->peca.vt->Process(&este->menu->peca) && uvria_CFESCoachingHUB_modo != este->menu->selecao) {
        uvria_CFESCoachingHUB_modo = este->menu->selecao;
        uvria_CFESCoachingHUB_recarrega = true;
        uvria_TRect area = uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0));
        uvria_CFESCoachingHUB_contorno = uvria_CFEEffects_InitRectTracerAnim(&area, true, false, 8.0f, 96, false);
    }
    processa_tabela(ajuda);
    int32_t botao = uvria_CFEHelpTextManager_Process(*ajuda);
    if (botao == 6) avisa(0x8bd, 0x708);
    else if (botao == 1) {
        uvria_FE_eMode = 3;
        uvria_FE_SetFlowStep(9);
        uvria_FE_BackToScreen(true, false, true);
    } else if (botao == 0) {
        if (uvria_CFESCoachingHUB_modo == UVRIA_TECNICOS_A_VENDA && !contrata()) return;
        if (uvria_CFESCoachingHUB_modo == UVRIA_TECNICOS_MEUS && !treina()) return;
    }
    if (!uvria_CMessageBoxHandler_GetActive()) return;
    uvria_CFEEffects_StopHorizontalPulseAnimation(uvria_CFESCoachingHUB_tabela->pulso);
    uvria_CFEEffects_StopHorizontalPulseAnimation(uvria_CFESCoachingHUB_legenda->pulso);
    uvria_CFEEffects_StopRectTracerAnimation(uvria_CFESCoachingHUB_contorno);
    uvria_CFETable_SetEffectsInitialised(uvria_CFESCoachingHUB_tabela, false);
    uvria_CFETable_SetEffectsInitialised(uvria_CFESCoachingHUB_legenda, false);
}
