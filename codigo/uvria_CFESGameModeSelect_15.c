/* Escolha do modo de jogo: os quadros de cada modo e o toque no menu. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_15.h"
#include "uvria_CFEStatsBox_15.h"
#include "uvria_CMyProfile_15.h"

enum { MODO_AMISTOSO, MODO_COPA, MODO_TORNEIO, MODO_TREINO, MODOS, PASSE_VIP = 0, ACAO_VOLTAR = 1 };
enum { Q_AMISTOSO, Q_VAZIO, Q_TORNEIO, Q_TREINO, QUADROS, QUADRO_NO_PAINEL = 7, FICHA_DE_TEXTO = 0, FICHA_DE_RESULTADO = 2, VENCEU_NOS_PENALTIS = 2 };
typedef struct { uvria_CFEStatsBox *itens[QUADROS]; } uvria_Quadros_dos_modos_15;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEPanelMenu_15 *menu;
    void *desconhecido_f0;
    uvria_Quadros_dos_modos_15 *quadros;
} uvria_CFESGameModeSelect_15;
UVRIA_LAYOUT32(uvria_CFESGameModeSelect_15, menu, 0xec);
UVRIA_LAYOUT32(uvria_CFESGameModeSelect_15, quadros, 0xf4);

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_15 uvria_MP_cMyProfile;
UVRIA_JOGO(UNLOCKABLES_eVIPUnlockTrigger) extern int32_t uvria_UNLOCKABLES_eVIPUnlockTrigger;
UVRIA_JOGO(_ZN18CFESGameModeSelect6m_eSelE) extern int32_t uvria_CFESGameModeSelect_selecao;
UVRIA_JOGO(_ZN18CFESGameModeSelect14s_bProcessMenuE) extern bool uvria_CFESGameModeSelect_s_bProcessMenu;
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern void *uvria_CStat_cria_tipo(void *este, int32_t tipo);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este, uvria_TRect area, bool margem);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este, int32_t tipo, int32_t total, const void *itens, int32_t direcao);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(uvria_CFEStatsBox *este, const void *item);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(void *este);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(void *este, void *peca, float x, float y, int32_t ancora, bool a, bool b);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_ZN9CDataBase4InitE9ESaveSlotb) extern void uvria_CDataBase_Init(int32_t vaga, bool a);
UVRIA_JOGO(_ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger) extern bool uvria_CMyProfile_IsVIPAreaUnlocked(void *este, uint32_t area);
UVRIA_JOGO(_ZN10CMyProfile14IsItemUnlockedE11EUnlockable) extern bool uvria_CMyProfile_IsItemUnlocked(void *este, int32_t item);
UVRIA_JOGO(_ZN18CFESGameModeSelect17MenuOptionProcessEv) extern void uvria_CFESGameModeSelect_MenuOptionProcess(void);
UVRIA_JOGO(_ZN8CContext22PurchaseVIPPassMessageEPKw) extern void uvria_CContext_PurchaseVIPPassMessage(const uvria_letra *);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(void *este);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativa);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(void *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a, bool b, bool c);

/* as fichas ficam juntas: a de texto do torneio é preenchida depois de o quadro existir */
typedef struct {
    uvria_Item_texto_15 amistoso, torneio, treino;
    uvria_Item_resultado_15 ultimo_amistoso, ultimo_torneio;
} uvria_Fichas_dos_modos_15;

static void preenche(uvria_Item_texto_15 *ficha, int32_t titulo, int32_t texto)
{
    uvria_xsnprintf(ficha->textos[0], 512, u"%s", uvria_FTSstring(titulo));
    uvria_xsnprintf(ficha->textos[1], 512, u"%s", uvria_FTSstring(texto));
    ficha->total = 2;
}

static uvria_CFEStatsBox *cria_quadro(uvria_CFESGameModeSelect_15 *este, uvria_CFEPanel *painel, int32_t qual)
{
    uvria_CFEStatsBox *quadro = uvria_novo(sizeof *quadro, 0, 0);
    uvria_CFEStatsBox_cria(quadro, uvria_CFEComponent_GetDrawRect(&painel->peca), 1);
    este->quadros->itens[qual] = quadro;
    uvria_CFEStatsBox_Setup(quadro, 1, 0, 0, 0);
    return quadro;
}

static void prende_quadro(uvria_CFEPanel *painel, uvria_CFEStatsBox *quadro)
{
    uvria_CFEPanel_AddComponent(painel, &quadro->peca, 0.0f, -40.0f, QUADRO_NO_PAINEL, 0, 0);
}

/* placar da última partida do modo */
static void ultima_partida(uvria_Item_resultado_15 *ficha, const uvria_TMatchInfo *ultimo)
{
    ficha->mandante = ultimo->time_casa;
    ficha->visitante = ultimo->time_fora;
    ficha->gols_mandante = ultimo->casa;
    ficha->gols_visitante = ultimo->fora;
    ficha->marca_mandante = ultimo->penaltis_casa > ultimo->penaltis_fora ? VENCEU_NOS_PENALTIS : 0;
    ficha->marca_visitante = ultimo->penaltis_fora > ultimo->penaltis_casa ? VENCEU_NOS_PENALTIS : 0;
}

/* _ZN18CFESGameModeSelect9InitStatsEv @0022a6f8 : o quadro do torneio não dá título ao último resultado
*/
void uvria_CFESGameModeSelect_InitStats(uvria_CFESGameModeSelect_15 *este)
{
    uvria_Fichas_dos_modos_15 fichas;
    const uvria_CUserStats *partidas = uvria_MP_cMyProfile.estatisticas.total;
    este->quadros = uvria_novo_vetor(sizeof *este->quadros, 0, 0);
    for (int32_t i = 0; i < QUADROS; ++i) este->quadros->itens[i] = 0;

    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
    uvria_CFEStatsBox *quadro = cria_quadro(este, painel, Q_AMISTOSO);
    uvria_CStat_cria_tipo(&fichas.amistoso, FICHA_DE_TEXTO);
    preenche(&fichas.amistoso, 0x530, 0x8d6);
    uvria_CFEStatsBox_AddStat(quadro, &fichas.amistoso);
    if (partidas[1].jogos >= 1) {
        uvria_CStat_cria_tipo(&fichas.ultimo_amistoso, FICHA_DE_RESULTADO);
        uvria_xsprintf_c(fichas.ultimo_amistoso.titulo, "%s", uvria_FTSstring(0x8e1));
        ultima_partida(&fichas.ultimo_amistoso, &partidas[1].ultimo);
        uvria_CFEStatsBox_AddStat(quadro, &fichas.ultimo_amistoso);
    }
    prende_quadro(painel, quadro);

    uvria_CStat_cria_tipo(&fichas.torneio, FICHA_DE_TEXTO);
    painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 2, 0);
    quadro = cria_quadro(este, painel, Q_TORNEIO);
    preenche(&fichas.torneio, 0x533, 0x8d7);
    uvria_CFEStatsBox_AddStat(quadro, &fichas.torneio);
    if (partidas[2].jogos >= 1) {
        uvria_CStat_cria_tipo(&fichas.ultimo_torneio, FICHA_DE_RESULTADO);
        ultima_partida(&fichas.ultimo_torneio, &partidas[2].ultimo);
        uvria_CFEStatsBox_AddStat(quadro, &fichas.ultimo_torneio);
    }
    prende_quadro(painel, quadro);

    uvria_CStat_cria_tipo(&fichas.treino, FICHA_DE_TEXTO);
    preenche(&fichas.treino, 0x939, 0x925);
    painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 3, 0);
    quadro = cria_quadro(este, painel, Q_TREINO);
    uvria_CFEStatsBox_AddStat(quadro, &fichas.treino);
    prende_quadro(painel, quadro);
}

/* amistoso, copa e torneio precisam da área VIP; fechada, convida a comprar o passe */
static void escolhe_modo(int32_t modo)
{
    static const int32_t convites[] = { 0x8d6, 0x8da, 0x8d7 };
    uvria_letra texto[1024];
    uvria_CFESGameModeSelect_selecao = modo;
    if (modo < 0 || modo >= MODOS) return;
    if (modo != MODO_COPA) uvria_CDataBase_Init(0, 0);
    if (modo == MODO_TREINO || uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile, modo) || uvria_CMyProfile_IsItemUnlocked(&uvria_MP_cMyProfile, PASSE_VIP) == 1) {
        uvria_CFESGameModeSelect_MenuOptionProcess();
        return;
    }
    const uvria_letra *convite = uvria_FTSstring(convites[modo]);
    uvria_xsprintf_c(texto, "%s\n\n%s", convite, uvria_FTSstring(0x994));
    uvria_UNLOCKABLES_eVIPUnlockTrigger = modo;
    uvria_CContext_PurchaseVIPPassMessage(texto);
}

/* _ZN18CFESGameModeSelect7ProcessEv @0022ad08
*/
void uvria_CFESGameModeSelect_Process(uvria_CFESGameModeSelect_15 *este)
{
    if (uvria_CFESGameModeSelect_s_bProcessMenu) {
        uvria_CFESGameModeSelect_s_bProcessMenu = false;
        uvria_CFESGameModeSelect_MenuOptionProcess();
        return;
    }
    uvria_CFEPanelScreen_Process(&este->tela);
    if (este->menu->peca.vt->Process(&este->menu->peca)) {
        uvria_CSeason_SetActive(0);
        uvria_FE_ResetFlow();
        escolhe_modo(este->menu->apertada);
    }
    for (int32_t i = 0; i < QUADROS; ++i) if (este->quadros->itens[i]) este->quadros->itens[i]->peca.vt->Process(&este->quadros->itens[i]->peca);
    if (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda) == ACAO_VOLTAR) uvria_FE_BackToScreen(1, 0, 1);
}
