/* Grade de seleção por time, liga e torneio. */
#include "uvria_CFETeamSelectGrid.h"

typedef struct {
    uint8_t desconhecido_0[5];
    int8_t liga;
} uvria_TTeamROM_grade;
UVRIA_LAYOUT32(uvria_TTeamROM_grade, liga, 5);

typedef struct {
    uint32_t tamanho_item, quantidade;
} uvria_Cabecalho_grade;
UVRIA_TAMANHO_FIXO(uvria_Cabecalho_grade, 8);

UVRIA_JOGO(_ZTV17CFETeamSelectGrid) extern const void *const uvria_vt_CFETeamSelectGrid[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern const uvria_TTeamROM_grade *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN17CFETeamSelectGrid9SetupGridE10eTableModei) extern void uvria_CFETeamSelectGrid_SetupGrid(uvria_CFETeamSelectGrid *este, int32_t modo, int32_t liga);

static void encerra_grade(uvria_CFETeamSelectGrid *este)
{
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFETeamSelectGrid + 2);
    if (este->itens) {
        /* SetupGrid grava um cabeçalho de vetor imediatamente antes dos itens. */
        uvria_Cabecalho_grade *fim_cabecalho = (uvria_Cabecalho_grade *)este->itens;
        uvria_apaga_vetor(&fim_cabecalho[-1]);
        este->itens = NULL;
    }
    uvria_CFEComponent_destroi(&este->peca);
}

/* _ZN17CFETeamSelectGridC2Ev @0021cce8 */
uvria_CFETeamSelectGrid *uvria_CFETeamSelectGrid_cria(uvria_CFETeamSelectGrid *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFETeamSelectGrid + 2);
    este->itens = NULL;
    este->opcoes = 0;
    return este;
}

/* _ZN17CFETeamSelectGridD1Ev @0021cd20 */
uvria_CFETeamSelectGrid *uvria_CFETeamSelectGrid_destroi(uvria_CFETeamSelectGrid *este)
{
    encerra_grade(este);
    return este;
}

/* _ZN17CFETeamSelectGridD0Ev @0021cd70 */
void uvria_CFETeamSelectGrid_destroi_e_apaga(uvria_CFETeamSelectGrid *este)
{
    encerra_grade(este);
    uvria_apaga(este);
}

/* _ZN17CFETeamSelectGrid4InitEibb @0021cdc8
*/
void uvria_CFETeamSelectGrid_Init(uvria_CFETeamSelectGrid *este, int32_t time, bool selecionar, bool mostrar_ligas)
{
    este->time = time;
    const uvria_TTeamROM_grade *equipe = uvria_CDataBase_GetTeamByID(time);
    este->liga = equipe && este->time >= 0 ? equipe->liga : -1;
    este->torneio = 0;
    este->selecionar = selecionar;
    este->arrastando = false;
    este->toque_x = -1.0f;
    este->toque_y = -1.0f;
    este->total = 0;
    memset(&este->dados, 0, sizeof este->dados);
    uvria_CFEComponent_GetDrawY(&este->peca);
    uvria_CFETeamSelectGrid_SetupGrid(este, este->liga >= 0 && !mostrar_ligas, este->liga);
}

/* _ZN17CFETeamSelectGrid9GetTeamIDEv @0021f310 */
int32_t uvria_CFETeamSelectGrid_GetTeamID(uvria_CFETeamSelectGrid *este)
{
    return este->time;
}

/* _ZN17CFETeamSelectGrid11GetLeagueIDEv @0021f318 */
int32_t uvria_CFETeamSelectGrid_GetLeagueID(uvria_CFETeamSelectGrid *este)
{
    return este->liga;
}

/* _ZN17CFETeamSelectGrid10GetTournIDEv @0021f320 */
int32_t uvria_CFETeamSelectGrid_GetTournID(uvria_CFETeamSelectGrid *este)
{
    return este->torneio;
}

/* _ZN17CFETeamSelectGrid14GetLeagueIndexEv @0021f358
*/
int32_t uvria_CFETeamSelectGrid_GetLeagueIndex(uvria_CFETeamSelectGrid *este)
{
    for (int i = 0; i < 33; ++i) {
        if (este->dados.ligas[i] == este->liga &&
            (este->torneio == -1 || este->dados.torneios[i] == este->torneio))
            return i;
    }
    return 0;
}

/* _ZN17CFETeamSelectGrid24GetSeasonIDFromSelectionEv @0021f3a8
*/
int32_t uvria_CFETeamSelectGrid_GetSeasonIDFromSelection(uvria_CFETeamSelectGrid *este)
{
    switch (este->liga) {
    case 2: return 1;
    case 3: return 2;
    case 5: return 3;
    case 4: return 4;
    case 24: return 5;
    case 7: return 6;
    case 6: return 7;
    case 8: return 8;
    default: return 0;
    }
}

/* _ZN17CFETeamSelectGrid8GetFlagsEv @0021f438 */
int32_t uvria_CFETeamSelectGrid_GetFlags(uvria_CFETeamSelectGrid *este)
{
    return este->opcoes;
}

/* _ZN17CFETeamSelectGrid8SetFlagsEi @0021f440 */
void uvria_CFETeamSelectGrid_SetFlags(uvria_CFETeamSelectGrid *este, int32_t opcoes)
{
    este->opcoes = opcoes;
}
