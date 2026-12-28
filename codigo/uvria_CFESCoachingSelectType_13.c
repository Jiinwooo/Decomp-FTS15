/* Escolha do tipo de treino: notas do técnico em cada painel, confirmação e renovação do contrato dele. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CMyProfile.h"
#include "uvria_TPlayerInfo.h"

enum { TEXTO = 256, MENSAGEM = 512, TREINOS = 6 };
enum { UVRIA_TREINO_DE_UM_JOGADOR };                                    /* CPlayerDevelopment::ms_eMode; 1 = a equipe */
typedef struct {
    uint16_t id;
    uvria_letra nome[128];              /* 2 */
    uint8_t desconhecido_102[4];
    uint8_t notas[TREINOS];             /* 0x106, por treino; zero = não ensina */
    uint16_t preco;                     /* 0x10c */
    uint8_t desconhecido_10e;           /* diferente de zero: não oferece renovação */
    bool ja_treinou;
} uvria_TecnicoEscolhido_13;                                            /* TCoachInfo */
UVRIA_LAYOUT_FIXO(uvria_TecnicoEscolhido_13, notas, 0x106);
UVRIA_LAYOUT_FIXO(uvria_TecnicoEscolhido_13, desconhecido_10e, 0x10e);
typedef struct { uvria_CFEPanelScreen tela; uvria_CFEPanelMenu_13 *menu; } uvria_CFESCoachingSelectType_13;
UVRIA_LAYOUT32(uvria_CFESCoachingSelectType_13, menu, 0xec);

UVRIA_JOGO(_ZN18CPlayerDevelopment8ms_eModeE) extern int32_t uvria_CPlayerDevelopment_ms_eMode;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(g_iPlayerSimpleRatingStrings) extern const int32_t uvria_g_iPlayerSimpleRatingStrings[6];
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int32_t tipo,float largura,float altura,const uvria_letra *texto,...);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x,float y);
UVRIA_JOGO(_Z17FEBU_CoachStatBoxfffi) extern void uvria_FEBU_CoachStatBox(float x,float y,float lado,int32_t nivel);
UVRIA_JOGO(_ZN7CSeason10GetCoachesEv) extern void *uvria_CSeason_GetCoaches(void);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZN12CCompCoaches9FireCoachEP10TCoachInfo) extern void uvria_CCompCoaches_FireCoach(void *treinadores, void *treinador);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(FE_iFlowStep) extern int32_t uvria_FE_iFlowStep;
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN16CFESSelectPlayer12ms_iPlayerIDE) extern int32_t uvria_CFESSelectPlayer_ms_iPlayerID;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(g_iTrainingOptions) extern int32_t uvria_g_iTrainingOptions[6];
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_ZN22CFESCoachingSelectType22ms_bAskToRenewContractE) extern bool uvria_CFESCoachingSelectType_ms_bAskToRenewContract;
UVRIA_JOGO(_ZN22CFESCoachingSelectType15ms_bReturnToHubE) extern bool uvria_CFESCoachingSelectType_ms_bReturnToHub;
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN16CFESSelectPlayer14ms_pPlayerInfoE) extern const uvria_TPlayerInfo *uvria_CFESSelectPlayer_ms_pPlayerInfo;
UVRIA_JOGO(_ZN12CCompCoaches16GetSelectedCoachEv) extern uvria_TecnicoEscolhido_13 *uvria_CCompCoaches_GetSelectedCoach(void *este);
UVRIA_JOGO(_ZN12CCompCoaches27GetCoachRenewalPriceCreditsEP10TCoachInfo) extern int32_t uvria_CCompCoaches_GetCoachRenewalPriceCredits(uvria_TecnicoEscolhido_13 *tecnico);
UVRIA_JOGO(_ZN18CPlayerDevelopment15SetTrainingTypeE22EPlayerDevTrainingTypei) extern void uvria_CPlayerDevelopment_SetTrainingType(int32_t treino, int32_t jogador);
UVRIA_JOGO(_ZN18CPlayerDevelopment22TrainingSelectCallbackEiPv) extern bool uvria_CPlayerDevelopment_TrainingSelectCallback(int32_t escolha, void *dados);
UVRIA_JOGO(_ZN18CPlayerDevelopment21RenewContractCallbackEiPv) extern bool uvria_CPlayerDevelopment_RenewContractCallback(int32_t escolha, void *tecnico);

/* O que aparece no painel de um treino que não dá para fazer. */
static void explica_trava(const uvria_CFEPanel *painel, int32_t treino)
{
    uvria_CFEComponent *area = (uvria_CFEComponent *)(uintptr_t)painel;
    uvria_letra texto[TEXTO];
    if (uvria_CPlayerDevelopment_ms_eMode == UVRIA_TREINO_DE_UM_JOGADOR) {
        const uvria_letra *formato = uvria_FTSstring(treino ? 0x711 : 0x712), *nome = uvria_CFESSelectPlayer_ms_pPlayerInfo->nomes[1];
        if (treino) uvria_xsnprintf(texto, TEXTO, formato, nome, uvria_FTSstring(uvria_g_iPlayerSimpleRatingStrings[treino]));
        else uvria_xsnprintf(texto, TEXTO, formato, nome);
    } else if (treino) {
        const uvria_letra *formato = uvria_FTSstring(0x9e9);
        uvria_xsnprintf(texto, TEXTO, formato, uvria_FTSstring(uvria_g_iPlayerSimpleRatingStrings[treino]));
    } else uvria_xsnprintf(texto, TEXTO, u"%s", uvria_FTSstring(0x9ea));
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetColour(UINT32_MAX, 0);
    float x = uvria_CFEComponent_GetDrawX(area);
    x += uvria_CFEComponent_GetDrawW(area) * 0.5f;
    float y = uvria_CFEComponent_GetDrawY(area);
    y += uvria_CFEComponent_GetDrawH(area) * 0.5f;
    y -= 20.0f;
    float largura = uvria_CFEComponent_GetDrawW(area);
    uvria_XGSFont_PrintWrapfUnicode(x, y, 2, largura, uvria_CFEComponent_GetDrawH(area), u"%s", texto);
}

static void mostra_nota(uvria_CFEPanel *painel, int32_t nota)
{
    uvria_CFEComponent *area = (uvria_CFEComponent *)painel;
    uvria_FESU_SetFont(3);
    uvria_FESU_SetFontScale(1.5f, -1.0f);
    float x = uvria_CFEComponent_GetDrawX(area);
    x += (uvria_CFEComponent_GetDrawW(area) - 32.0f) * 0.5f;
    float y = uvria_CFEComponent_GetDrawY(area);
    y += (uvria_CFEComponent_GetDrawH(area) - 20.0f - 32.0f) * 0.5f;
    uvria_FEBU_CoachStatBox(x, y, 32.0f, nota);
}

/* _ZN22CFESCoachingSelectType11RenderStatsEv @00269000

 * ret(uvria_FTSstring)@0x711=texto:%s~%s ret(uvria_FTSstring)@0x712,0x9e9=texto:%s */
void uvria_CFESCoachingSelectType_RenderStats(uvria_CFESCoachingSelectType_13 *este)
{
    const uvria_TecnicoEscolhido_13 *tecnico = uvria_CCompCoaches_GetSelectedCoach(uvria_CSeason_GetCoaches());
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(3);
    uvria_FESU_SetFontScale(1.5f, -1.0f);
    uvria_XGSFont_SetColour(UINT32_MAX, 0);
    for (int32_t i = 0; i < TREINOS; ++i) {
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, i < 3 ? 0 : 2, i % 3);
        if (este->menu->opcoes[i].desconhecido_8[1]) explica_trava(painel, i);
        else mostra_nota(painel, tecnico->notas[i]);
    }
}

/* _ZN22CFESCoachingSelectType6RenderEv @00268fb0
*/
void uvria_CFESCoachingSelectType_Render(uvria_CFESCoachingSelectType_13 *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    if (este->menu) este->menu->peca.vt->Render(&este->menu->peca);
    uvria_CFESCoachingSelectType_RenderStats(este);
}

static void dispensa_tecnico(void *tecnicos, uvria_TecnicoEscolhido_13 *tecnico)
{
    uvria_CCompCoaches_FireCoach(tecnicos, tecnico);
    uvria_FE_eMode = 3;
    uvria_FE_iFlowStep = 3;
    uvria_FE_FlowForward();
}

static void oferece_renovacao(uvria_TecnicoEscolhido_13 *tecnico)
{
    uvria_letra texto[MENSAGEM];
    const uvria_letra *formato = uvria_FTSstring(0x899);
    int32_t preco = uvria_CCompCoaches_GetCoachRenewalPriceCredits(tecnico);
    uvria_xsnprintf(texto, MENSAGEM, formato, tecnico->nome, preco, uvria_CConfig_GetVar(0x9b));
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CPlayerDevelopment_RenewContractCallback, tecnico, 1, uvria_FTSstring(0x7dd), texto, 0, NULL, 0, 128, false);
}

static void confirma_treino(const uvria_CFESCoachingSelectType_13 *este)
{
    uvria_letra texto[MENSAGEM], jogador[MENSAGEM];
    bool de_um = uvria_CPlayerDevelopment_ms_eMode == UVRIA_TREINO_DE_UM_JOGADOR;
    uvria_CPlayerDevelopment_SetTrainingType(este->menu->selecao, de_um ? uvria_CFESSelectPlayer_ms_iPlayerID : -1);
    const uvria_TecnicoEscolhido_13 *tecnico = uvria_CCompCoaches_GetSelectedCoach(uvria_CSeason_GetCoaches());
    int32_t treino = este->menu->selecao;
    if (!tecnico->notas[treino]) {
        uvria_xsnprintf(texto, MENSAGEM, uvria_FTSstring(0x898), tecnico->nome);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, uvria_FTSstring(0x8bd), texto, 0, NULL, 0, 128, false);
        return;
    }
    int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma;
    bool inverte = idioma == 1 || idioma == 5;                          /* nestes idiomas o treino muda de lugar na frase */
    texto[0] = 0;                       /* a original mostra o que estava na pilha se não achar o jogador */
    if (!de_um) {
        const uvria_letra *formato = uvria_FTSstring(treino ? 0x709 : 0x70a), *nome = uvria_FTSstring(uvria_g_iTrainingOptions[treino]);
        uvria_xsnprintf(texto, MENSAGEM, formato, inverte ? nome : tecnico->nome, inverte ? tecnico->nome : nome);
    } else {
        uvria_TPlayerInfo ficha;
        if (uvria_CDataBase_GetPlayerInfo(&ficha, uvria_CFESSelectPlayer_ms_iPlayerID, -2, true, NULL, -1)) {
            uvria_FESU_GetPlayerName(jogador, &ficha, 512.0f);
            const uvria_letra *formato = uvria_FTSstring(treino ? 0x70c : 0x70d), *nome = uvria_FTSstring(uvria_g_iTrainingOptions[treino]);
            uvria_xsnprintf(texto, MENSAGEM, formato, tecnico->nome, inverte ? jogador : nome, inverte ? nome : jogador);
        }
    }
    uvria_CMessageBoxHandler_NewMessageBox(uvria_CPlayerDevelopment_TrainingSelectCallback, NULL, 1, uvria_FTSstring(0x8bd), texto, 0, NULL, 0, 128, false);
}

/* _ZN22CFESCoachingSelectType7ProcessEv @00268a88
 * Se o banco não achar o jogador, a original abre a mensagem com o que estava na pilha; a nossa abre com o texto vazio. Por isso o teste só usa
 * jogador encontrado.

 * ret(uvria_FTSstring)@0x899=texto:%s~%d~%d ret(uvria_FTSstring)@0x898=texto:%s ret(uvria_FTSstring)@0x709,0x70a=texto:%s~%s ret(uvria_FTSstring)@0x70c,0x70d=texto:%s~%s~%s */
void uvria_CFESCoachingSelectType_Process(uvria_CFESCoachingSelectType_13 *este)
{
    if (uvria_CFESCoachingSelectType_ms_bAskToRenewContract) {
        void *tecnicos = uvria_CSeason_GetCoaches();
        uvria_TecnicoEscolhido_13 *tecnico = uvria_CCompCoaches_GetSelectedCoach(tecnicos);
        if (tecnico->desconhecido_10e) dispensa_tecnico(tecnicos, tecnico);
        else oferece_renovacao(tecnico);
        uvria_CFESCoachingSelectType_ms_bAskToRenewContract = false;
    } else if (uvria_CFESCoachingSelectType_ms_bReturnToHub) {
        void *tecnicos = uvria_CSeason_GetCoaches();
        dispensa_tecnico(tecnicos, uvria_CCompCoaches_GetSelectedCoach(tecnicos));
        return;
    }
    if (este->menu->peca.vt->Process(&este->menu->peca)) confirma_treino(este);
    if (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda) == 1) uvria_FE_BackToScreen(true, false, true);
}
