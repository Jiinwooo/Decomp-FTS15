/* Montagem dos grupos da copa: sorteio, troca de dois times e troca de um time por outro de fora. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable_15.h"

enum { GRUPOS = 8, POR_GRUPO = 4, VAGAS = GRUPOS * POR_GRUPO, VAGA_ABERTA = -2, TORNEIO_MODELO = 47 };
enum { ACAO_AVANCAR = 0, ACAO_VOLTAR = 1, ACAO_TROCAR = 2, ACAO_ESCOLHER = 4, ACAO_AJUDA = 6, ACAO_SORTEAR = 20 };
enum { TOCOU_LINHA = 2, SOLTOU_LINHA = 4 };
static const uint32_t COR_PRIMEIRA = 0xff2171bb, COR_SEGUNDA = 0xb4e6293b;
typedef struct { int32_t grupo, linha; } uvria_Vaga_da_copa_15;         /* -1 = nenhuma */
typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t mais_nova;                  /* 0xec: qual das duas marcas é a mais recente */
    uvria_Vaga_da_copa_15 marcas[2];
    int32_t marcadas;                   /* 0x100 */
} uvria_CFESGroupSelect_15;
UVRIA_LAYOUT32(uvria_CFESGroupSelect_15, marcas, 0xf0);
UVRIA_LAYOUT32(uvria_CFESGroupSelect_15, marcadas, 0x100);
typedef struct { uint8_t desconhecido_0[0x10]; uint16_t cabecas[48]; uint8_t desconhecido_70[0x100 - 0x70]; uint16_t outros[24]; } uvria_Torneio_gerado_15;
UVRIA_TAMANHO_FIXO(uvria_Torneio_gerado_15, 0x130);

UVRIA_JOGO(MC_iWorldTrophyTeamIDs) extern int32_t uvria_MC_iWorldTrophyTeamIDs[VAGAS];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_Torneio_gerado_15 uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(_ZN15CFESGroupSelect10ms_pTablesE) extern uvria_Tabela_simples_15 *uvria_CFESGroupSelect_ms_pTables[GRUPOS];
UVRIA_JOGO(_ZN15CFESGroupSelect18ms_iTeamSelectTeamE) extern int32_t uvria_CFESGroupSelect_ms_iTeamSelectTeam;
UVRIA_JOGO(_ZN15CFESGroupSelect19ms_iTeamSelectGroupE) extern int32_t uvria_CFESGroupSelect_ms_iTeamSelectGroup;
UVRIA_JOGO(_ZN15CFESGroupSelect18ms_iReplacedTeamIDE) extern int32_t uvria_CFESGroupSelect_ms_iReplacedTeamID;
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable_15 *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int n);
UVRIA_JOGO(_ZN15CFESGroupSelect9FillTableEv) extern void uvria_CFESGroupSelect_FillTable(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(void *este, int32_t id, bool ativo);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int indice);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int uvria_CTournament_GetNumStartingTeams(void *este);
UVRIA_JOGO(_ZN11CTournament16SetStartingTeamsEPthibP19TTournamentTeamStathb) extern void uvria_CTournament_SetStartingTeams(void *torneio, uint16_t *times, uint8_t total, int32_t time, bool flag, void *estatisticas, uint8_t n, bool b);
UVRIA_JOGO(_Z14FE_FlowForwardv) extern void uvria_FE_FlowForward(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(void *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(void *este);
UVRIA_JOGO(_Z11FE_FlowBackv) extern void uvria_FE_FlowBack(void);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);

static bool ja_sorteado(int32_t time)
{
    for (int32_t i = 0; i < VAGAS; ++i) if (uvria_MC_iWorldTrophyTeamIDs[i] == time) return true;
    return false;
}

/* _ZN15CFESGroupSelect12ShuffleTeamsEv @002730c8 : sorteia 32 dos 72 candidatos e garante o time da pessoa
*/
void uvria_CFESGroupSelect_ShuffleTeams(void)
{
    int32_t candidatos[72];
    const uvria_Torneio_gerado_15 *modelo = &uvria_MC_tTournamentGeneratedInfo[TORNEIO_MODELO];
    const int32_t meu = uvria_CSeason_GetUserTeamID();
    for (int32_t i = 0; i < VAGAS; ++i) uvria_MC_iWorldTrophyTeamIDs[i] = VAGA_ABERTA;
    for (int32_t i = 0; i < 48; ++i) candidatos[i] = modelo->cabecas[i];
    for (int32_t i = 0; i < 24; ++i) candidatos[48 + i] = modelo->outros[i];
    for (int32_t i = 0; i < VAGAS; ++i) {
        int32_t time;
        do time = candidatos[uvria_XSYS_Random(72)]; while (ja_sorteado(time));
        uvria_MC_iWorldTrophyTeamIDs[i] = time;
    }
    if (!ja_sorteado(meu)) uvria_MC_iWorldTrophyTeamIDs[uvria_XSYS_Random(VAGAS)] = meu;
    uvria_CFESGroupSelect_FillTable();
}

static bool tem_selecao(int32_t grupo)
{
    const uvria_TPoint *selecao = &uvria_CFESGroupSelect_ms_pTables[grupo]->base.selecao;
    return selecao->x >= 0 && selecao->y >= 0;
}

static int32_t *time_da_vaga(const uvria_Vaga_da_copa_15 *vaga) { return &uvria_MC_iWorldTrophyTeamIDs[vaga->linha + vaga->grupo * POR_GRUPO]; }

static void desmarca(uvria_Vaga_da_copa_15 *vaga) { vaga->grupo = vaga->linha = -1; }

static bool falta_time(void)
{
    for (int32_t i = 0; i < VAGAS; ++i) if (uvria_MC_iWorldTrophyTeamIDs[i] == VAGA_ABERTA) return true;
    return false;
}

/* avançar sem marca, trocar com duas, escolher outro time com uma (menos o da pessoa) */
static void atualiza_botoes(uvria_CFESGroupSelect_15 *este)
{
    uvria_CFEHelpTextManager **ajuda = &este->tela.tela.ajuda;
    if (este->marcadas == 0) {
        if (!falta_time()) uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_AVANCAR, 1);
        uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_TROCAR, 0);
        uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_ESCOLHER, 0);
    } else if (este->marcadas == 1) {
        uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_AVANCAR, 0);
        uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_TROCAR, 0);
        int32_t time = VAGA_ABERTA;
        for (int32_t i = 0; i < GRUPOS; ++i) if (tem_selecao(i)) time = uvria_MC_iWorldTrophyTeamIDs[i * POR_GRUPO + uvria_CFESGroupSelect_ms_pTables[i]->base.selecao.y];
        uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_ESCOLHER, time != uvria_CSeason_GetUserTeamID());
    } else if (este->marcadas == 2) {
        uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_AVANCAR, 0);
        uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_TROCAR, 1);
        uvria_CFEHelpTextManager_SetActive(*ajuda, ACAO_ESCOLHER, 0);
    }
}

static void comeca_copa(void)
{
    uint16_t times[48];
    void *copa = uvria_CSeason_GetSpecificTournament(1);
    const int32_t total = uvria_CTournament_GetNumStartingTeams(copa);
    for (int32_t i = 0; i < total; ++i) times[i] = (uint16_t)uvria_MC_iWorldTrophyTeamIDs[i];
    uvria_CTournament_SetStartingTeams(copa, times, (uint8_t)total, uvria_CSeason_GetUserTeamID(), 1, 0, (uint8_t)total, 1);
    uvria_FE_FlowForward();
}

static void abre_vaga(uvria_CFESGroupSelect_15 *este)
{
    uvria_Vaga_da_copa_15 *vaga = &este->marcas[este->marcas[0].grupo == -1];
    if (vaga->grupo != -1) {
        uvria_CFESGroupSelect_ms_iTeamSelectTeam = vaga->linha;
        uvria_CFESGroupSelect_ms_iTeamSelectGroup = vaga->grupo;
        uvria_CFESGroupSelect_ms_iReplacedTeamID = *time_da_vaga(vaga);
        *time_da_vaga(vaga) = VAGA_ABERTA;
        desmarca(vaga);
    }
    uvria_CFESGroupSelect_FillTable();
    uvria_CFETable_SetSelection(&uvria_CFESGroupSelect_ms_pTables[uvria_CFESGroupSelect_ms_iTeamSelectGroup]->base, -1, -1);
}

static void marca_linha(uvria_CFESGroupSelect_15 *este, int32_t grupo)
{
    uvria_Vaga_da_copa_15 *marcas = este->marcas;
    uvria_Tabela_simples_15 **tabelas = uvria_CFESGroupSelect_ms_pTables;
    const int32_t linha = tabelas[grupo]->base.selecao.y;
    if (marcas[0].grupo == -1 || marcas[0].grupo == grupo) {
        marcas[0] = (uvria_Vaga_da_copa_15){ grupo, linha };
        if (marcas[1].grupo == -1) {
            este->mais_nova = 0;
            tabelas[grupo]->cor_selecao = COR_PRIMEIRA;
        } else tabelas[grupo]->cor_selecao = tabelas[marcas[1].grupo]->cor_selecao == COR_PRIMEIRA ? COR_SEGUNDA : COR_PRIMEIRA;
    } else if (marcas[1].grupo == -1 || marcas[1].grupo == grupo) {
        marcas[1] = (uvria_Vaga_da_copa_15){ grupo, linha };
        tabelas[grupo]->cor_selecao = tabelas[marcas[0].grupo]->cor_selecao == COR_PRIMEIRA ? COR_SEGUNDA : COR_PRIMEIRA;
    } else {
        /* já há duas: a nova toma o lugar da mais antiga, com a cor dela */
        uvria_Vaga_da_copa_15 *antiga = &marcas[1 - este->mais_nova];
        const uint32_t cor = tabelas[antiga->grupo]->cor_selecao;
        uvria_CFETable_SetSelection(&tabelas[antiga->grupo]->base, -1, -1);
        *antiga = (uvria_Vaga_da_copa_15){ grupo, linha };
        tabelas[grupo]->cor_selecao = cor == COR_PRIMEIRA ? COR_PRIMEIRA : COR_SEGUNDA;
    }
    if (marcas[1].linha == -1) este->mais_nova = 0;
}

/* _ZN15CFESGroupSelect7ProcessEv @002725c8 : trocar sem as duas marcas sairia do começo da lista; o botão só aparece com as duas.
 * trecho morto: depois de marcar uma linha a primeira marca nunca está vazia
*/
void uvria_CFESGroupSelect_Process(uvria_CFESGroupSelect_15 *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    for (int32_t i = 0; i < 2; ++i) if (este->marcas[i].grupo >= 0 && !tem_selecao(este->marcas[i].grupo)) desmarca(&este->marcas[i]);
    este->marcadas = 0;
    for (int32_t i = 0; i < GRUPOS; ++i) if (tem_selecao(i)) ++este->marcadas;
    atualiza_botoes(este);

    switch (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)) {
    case ACAO_AVANCAR: comeca_copa(); return;
    case ACAO_VOLTAR: uvria_FE_FlowBack(); return;
    case ACAO_SORTEAR: uvria_CFESGroupSelect_ShuffleTeams(); return;
    case ACAO_TROCAR: {
        int32_t *um = time_da_vaga(&este->marcas[0]), *outro = time_da_vaga(&este->marcas[1]);
        const int32_t time = *um;
        *um = *outro;
        *outro = time;
        uvria_CFESGroupSelect_FillTable();
        break;
    }
    case ACAO_ESCOLHER: abre_vaga(este); break;
    case ACAO_AJUDA: {
        const uvria_letra *titulo = uvria_FTSstring(0xa5e);
        uvria_CMessageBoxHandler_NewMessageBox(0, 0, 0, titulo, uvria_FTSstring(0xa5d), 0, 0, 0, 128, 0);
        break;
    }
    }
    for (int32_t i = 0; i < GRUPOS; ++i) {
        uvria_CFETable_15 *tabela = &uvria_CFESGroupSelect_ms_pTables[i]->base;
        const int32_t toque = tabela->vt->Process(tabela);
        if (toque == TOCOU_LINHA) marca_linha(este, i);
        else if (toque == SOLTOU_LINHA) {
            if (este->marcas[0].grupo == i) desmarca(&este->marcas[0]);
            else if (este->marcas[1].grupo == i) desmarca(&este->marcas[1]);
        }
    }
}
