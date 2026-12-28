/* Painéis e uniformes da tela de carregamento. */
#include "uvria_CFEPanel.h"

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0x50 + UVRIA_PONTEIROS(3)];
    int32_t uniformes[2];
} uvria_CFEKitSelector_carga;
UVRIA_LAYOUT32(uvria_CFEKitSelector_carga, uniformes, 0xf4);

typedef struct {
    uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)];
    bool em_partida;
} uvria_TGame_carga;
UVRIA_LAYOUT32(uvria_TGame_carga, em_partida, 0x8abe);
typedef struct { bool ativo; } uvria_CMatchSetup_carga;

UVRIA_JOGO(tGame) extern uvria_TGame_carga uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_CMatchSetup_carga uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_pKitSelectorE) extern uvria_CFEKitSelector_carga *uvria_CLoadingScreen_ms_pKitSelector;
UVRIA_JOGO(_ZN14CLoadingScreen9ms_pPanelE) extern uvria_CFEPanel *uvria_CLoadingScreen_ms_pPanel[7];
UVRIA_JOGO(_ZN14CLoadingScreen8m_pTableE) extern uvria_CFEComponent *uvria_CLoadingScreen_m_pTable;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_bSetupTablesE) extern bool uvria_CLoadingScreen_atualiza_tabelas;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_fLoadPercentE) extern float uvria_CLoadingScreen_ms_fLoadPercent;
UVRIA_JOGO(_ZN14CLoadingScreen16m_bSimulatePanelE) extern bool uvria_CLoadingScreen_m_bSimulatePanel;
UVRIA_JOGO(_ZN14CLoadingScreen18m_bStarPlayerPanelE) extern bool uvria_CLoadingScreen_m_bStarPlayerPanel;
UVRIA_JOGO(_ZN14CLoadingScreen11SetupTablesEv) extern void uvria_CLoadingScreen_SetupTables(void);
UVRIA_JOGO(_ZN14CLoadingScreen13SetPanelSizesEv) extern void uvria_CLoadingScreen_SetPanelSizes(void);
UVRIA_JOGO(_Z14GFXSCENE_Applyb) extern void uvria_GFXSCENE_Apply(bool limpar);
UVRIA_JOGO(_ZN14CFEKitSelector8Render3DEv) extern void uvria_CFEKitSelector_Render3D(uvria_CFEKitSelector_carga *seletor);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este, uvria_CFEComponent_painel *item);
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint32_t uvria_SYSCORE_GetTick(void);

static void retira_tabela(void)
{
    uvria_CFEPanel_NullComponent(uvria_CLoadingScreen_ms_pPanel[2], (uvria_CFEComponent_painel *)uvria_CLoadingScreen_m_pTable);
}

/* _ZN14CLoadingScreen8Render3DEv @001a1cd0 */
void uvria_CLoadingScreen_Render3D(void)
{
    if (uvria_CLoadingScreen_ms_pKitSelector) {
        uvria_GFXSCENE_Apply(false);
        uvria_CFEKitSelector_Render3D(uvria_CLoadingScreen_ms_pKitSelector);
    }
}

/* _ZN14CLoadingScreen8GetPanelEi @001a5200
*/
uvria_CFEPanel *uvria_CLoadingScreen_GetPanel(int32_t indice)
{
    return uvria_CLoadingScreen_ms_pPanel[indice];
}

/* _ZN14CLoadingScreen15RemoveMatchInfoEv @001a5220 */
void uvria_CLoadingScreen_RemoveMatchInfo(void)
{
    retira_tabela();
}

/* _ZN14CLoadingScreen13GetKitForSideEi @001a5250
*/
int32_t uvria_CLoadingScreen_GetKitForSide(int32_t lado)
{
    return uvria_CLoadingScreen_ms_pKitSelector ? uvria_CLoadingScreen_ms_pKitSelector->uniformes[lado != 0] : -1;
}

/* _ZN14CLoadingScreen13SetKitForSideEii @001a5294
*/
void uvria_CLoadingScreen_SetKitForSide(int32_t lado, int32_t uniforme)
{
    if (uvria_CLoadingScreen_ms_pKitSelector) uvria_CLoadingScreen_ms_pKitSelector->uniformes[lado != 0] = uniforme;
}

/* _ZN14CLoadingScreen7ProcessEf @001a52cc
*/
bool uvria_CLoadingScreen_Process(float tempo)
{
    (void)tempo;
    if (uvria_CLoadingScreen_atualiza_tabelas) {
        uvria_CLoadingScreen_SetupTables();
        uvria_CLoadingScreen_atualiza_tabelas = false;
    } else if (uvria_CLoadingScreen_ms_pKitSelector) {
        uvria_CFEComponent *peca = &uvria_CLoadingScreen_ms_pKitSelector->peca;
        peca->vt->Process(peca);
    }
    return true;
}

/* _ZN14CLoadingScreen10SetPercentEf @001a5350 */
void uvria_CLoadingScreen_SetPercent(float percentual)
{
    uvria_CLoadingScreen_ms_fLoadPercent = percentual;
}

/* _ZN14CLoadingScreen6UpdateEv @001a5370 */
void uvria_CLoadingScreen_Update(void)
{
    if (!uvria_tGame.em_partida || uvria_CMatchSetup_ms_tInfo.ativo)
        uvria_SYSCORE_GetTick();
}

/* _ZN14CLoadingScreen17RemoveExtraPanelsEv @001a53b4
*/
void uvria_CLoadingScreen_RemoveExtraPanels(void)
{
    for (int i = 5; i < 7; ++i) {
        uvria_CFEPanel *painel = uvria_CLoadingScreen_ms_pPanel[i];
        if (painel) {
            painel->peca.vt->destroi_e_apaga(&painel->peca);
            uvria_CLoadingScreen_ms_pPanel[i] = NULL;
        }
    }
    uvria_CLoadingScreen_m_bSimulatePanel = false;
    uvria_CLoadingScreen_m_bStarPlayerPanel = false;
    uvria_CLoadingScreen_SetPanelSizes();
}

/* _ZN14CLoadingScreen20DeleteMatchInfoTableEv @001a5478 : defeito da original: mantém o ponteiro global após apagar a tabela.
*/
void uvria_CLoadingScreen_DeleteMatchInfoTable(void)
{
    uvria_CFEComponent *tabela = uvria_CLoadingScreen_m_pTable;
    if (tabela) tabela->vt->destroi_e_apaga(tabela);
    retira_tabela();
}
