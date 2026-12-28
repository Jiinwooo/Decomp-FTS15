/* Escolha da temporada salva: um quadro para cada vaga, com os dados do clube, e o menu por cima. */
#include "uvria_CFESSeasonManager.h"
#include "uvria_CFEPanelMenu_13.h"
#include "uvria_CFEStatsBox.h"
#include "uvria_CStat_13.h"

enum { VAGAS = 8, TITULO = 64, LINHA = 512, UVRIA_STAT_TEMPORADA = 5 };
typedef struct { uvria_CFEStatsBox *caixa; } uvria_PonteiroCaixa_13;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_ResumoTemporada salvas[VAGAS];
    int32_t total;                      /* 0x18c */
    int32_t primeira_livre;
    uvria_PonteiroCaixa_13 *caixas;     /* 0x194: vetor de VAGAS */
    uvria_CFEPanelMenu_13 *menu;
} uvria_CFESSeasonManager_13;
UVRIA_LAYOUT32(uvria_CFESSeasonManager_13, caixas, 0x194);
UVRIA_LAYOUT32(uvria_CFESSeasonManager_13, menu, 0x198);
typedef struct {                        /* CStat de uma temporada salva */
    uint8_t desconhecido_0[0x200];
    int32_t temporada, torneio, time, desconhecido_20c;
    uint8_t desconhecido_210[0x7c04 - 0x210];
    float altura, largura;
    int32_t tipo;
} uvria_CStat_temporada_13;
UVRIA_LAYOUT_FIXO(uvria_CStat_temporada_13, temporada, 0x200);
UVRIA_TAMANHO32(uvria_CStat_temporada_13, 0x7c10);
typedef struct { uint8_t desconhecido_0[0x14]; int32_t torneios[12][14]; uint8_t desconhecido_2b4[0x2e4 - 0x2b4]; } uvria_TemporadaGerente_13;
typedef struct uvria_VirtualTela_13 {
    void (*destroi)(uvria_CFESSeasonManager_13 *);
    void (*destroi_e_apaga)(uvria_CFESSeasonManager_13 *);
    void (*Init)(uvria_CFESSeasonManager_13 *, void *, void *);
    void (*metodos[7])(uvria_CFESSeasonManager_13 *);
    void (*Exit)(uvria_CFESSeasonManager_13 *);                          /* 0x28 */
} uvria_VirtualTela_13;
UVRIA_LAYOUT32(uvria_VirtualTela_13, Exit, 0x28);

UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN7CSeason4LoadE9ESaveSlotb) extern bool uvria_CSeason_Load(int slot,bool nova);
UVRIA_JOGO(_ZN7CSeason9SetActiveEb) extern void uvria_CSeason_SetActive(bool ativa);
UVRIA_JOGO(_Z14FE_SetFlowStepi) extern void uvria_FE_SetFlowStep(int32_t passo);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN7CSeason7SetSlotE9ESaveSlot) extern void uvria_CSeason_SetSlot(int32_t slot);
UVRIA_JOGO(_Z12FE_ResetFlowv) extern void uvria_FE_ResetFlow(void);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este,uvria_TRect area,bool margem);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca,float x,float y,int32_t ancora,bool a,bool b);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN17CFESSeasonManager13ms_bInitStatsE) extern bool uvria_CFESSeasonManager_ms_bInitStats;
UVRIA_JOGO(_ZN17CFESSeasonManager6m_iSelE) extern int32_t uvria_CFESSeasonManager_m_iSel;
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_TemporadaGerente_13 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern void uvria_CStat_cria_tipo(void *este, int32_t tipo);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este, int32_t tipo, int32_t total, void *fichas, int32_t direcao);

/* _ZN17CFESSeasonManager4ExitEv @0025235c
*/
void uvria_CFESSeasonManager_Exit(uvria_CFESSeasonManager_13 *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->menu) {
        este->menu->peca.vt->destroi_e_apaga(&este->menu->peca);
        este->menu = NULL;
    }
    if (este->caixas) {
        for (int32_t i = 0; i < VAGAS; ++i) {
            uvria_CFEStatsBox *caixa = este->caixas[i].caixa;
            if (!caixa) continue;
            caixa->peca.vt->destroi_e_apaga(&caixa->peca);
            este->caixas[i].caixa = NULL;
        }
        if (este->caixas) uvria_apaga_vetor(este->caixas);
    }
    este->caixas = NULL;
}

/* _ZN17CFESSeasonManager7ProcessEv @00252058
*/
void uvria_CFESSeasonManager_Process(uvria_CFESSeasonManager_13 *este)
{
    if (uvria_CFESSeasonManager_ms_bInitStats) {
        const uvria_VirtualTela_13 *vt = (const uvria_VirtualTela_13 *)(const void *)este->tela.tela.vt;
        vt->Exit(este);
        ((const uvria_VirtualTela_13 *)(const void *)este->tela.tela.vt)->Init(este, NULL, NULL);
        uvria_CFESSeasonManager_ms_bInitStats = false;
    }
    for (int32_t i = 0; i < VAGAS && este->caixas; ++i) {
        uvria_CFEStatsBox *caixa = este->caixas[i].caixa;
        if (caixa) caixa->peca.vt->Process(&caixa->peca);
    }
    if (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda) == 1) uvria_FE_BackToScreen(true, false, true);
    if (!este->menu || !este->menu->peca.vt->Process(&este->menu->peca)) return;
    int32_t escolha = este->menu->selecao;
    uvria_CFESSeasonManager_m_iSel = escolha;
    uvria_FE_eMode = 5;
    if (escolha < este->total) {
        uvria_CSeason_Load(este->salvas[escolha].vaga, false);
        uvria_CSeason_SetActive(true);
        uvria_FE_SetFlowStep(5);
        uvria_FE_FlowForward();
    } else if (escolha == este->total && este->primeira_livre != -1) {  /* a vaga de começar outra */
        uvria_CSeason_SetSlot(este->primeira_livre);
        uvria_CSeason_SetActive(true);
        uvria_FE_ResetFlow();
        uvria_FE_FlowForward();
    }
}

static uvria_CFEPanel *cria_caixa(uvria_CFESSeasonManager_13 *este, int32_t vaga)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, vaga % 4, vaga > 3);
    uvria_CFEStatsBox *caixa = uvria_novo(sizeof *caixa, 0, 0);
    uvria_CFEStatsBox_cria(caixa, uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)painel), false);
    este->caixas[vaga].caixa = caixa;
    return painel;
}

static void mostra_caixa(uvria_CFESSeasonManager_13 *este, uvria_CFEPanel *painel, int32_t vaga, void *ficha)
{
    uvria_CFEStatsBox_Setup(este->caixas[vaga].caixa, 0, 1, ficha, -1);
    uvria_CFEPanel_AddComponent(painel, &este->caixas[vaga].caixa->peca, 1.0f, 1.0f, 0, false, false);
}

static void mostra_salva(uvria_CFESSeasonManager_13 *este, int32_t vaga)
{
    uvria_CFEPanel *painel = cria_caixa(este, vaga);
    const uvria_ResumoTemporada *salva = &este->salvas[vaga];
    uvria_CStat_temporada_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEMPORADA);
    memset(ficha.desconhecido_0, 0, sizeof ficha.desconhecido_0);
    ficha.temporada = salva->temporada;
    ficha.torneio = uvria_MC_tSeasonInfo[salva->temporada].torneios[salva->ano][salva->torneio];
    ficha.time = salva->time;
    ficha.desconhecido_20c = 0;
    mostra_caixa(este, painel, vaga, &ficha);
    uvria_letra titulo[TITULO];
    uvria_xsnprintf(titulo, TITULO, u"%s %i", uvria_FTSstring(0x263), vaga + 1);
    uvria_CFEPanel_SetTitle(painel, titulo);
}

static void mostra_livre(uvria_CFESSeasonManager_13 *este, int32_t vaga)
{
    uvria_CFEPanel *painel = cria_caixa(este, vaga);
    uvria_CStat_13 ficha;
    uvria_CStat_cria_tipo(&ficha, UVRIA_STAT_TEXTOS);
    memset(&ficha, 0, offsetof(uvria_CStat_13, altura));
    if (vaga == este->total) {
        uvria_xsnprintf(ficha.linhas[0], LINHA, u"%s", uvria_FTSstring(0x27f));
        uvria_xsnprintf(ficha.linhas[1], LINHA, u"%s", uvria_FTSstring(0x8d5));
        ficha.total = 2;
        uvria_CFEPanel_SetTitle(painel, uvria_FTSstring(0x27f));
    } else {
        uvria_xsnprintf(ficha.linhas[0], LINHA, u"%s", uvria_FTSstring(0x250));
        ficha.total = 1;
    }
    mostra_caixa(este, painel, vaga, &ficha);
}

/* _ZN17CFESSeasonManager9InitStatsEv @00251ccc
*/
void uvria_CFESSeasonManager_InitStats(uvria_CFESSeasonManager_13 *este)
{
    este->caixas = uvria_novo_vetor(VAGAS * sizeof *este->caixas, 0, 0);
    memset(este->caixas, 0, VAGAS * sizeof *este->caixas);
    int32_t vaga = 0;
    for (; vaga < este->total && vaga < VAGAS; ++vaga) mostra_salva(este, vaga);
    for (; vaga < VAGAS; ++vaga) mostra_livre(este, vaga);
}
