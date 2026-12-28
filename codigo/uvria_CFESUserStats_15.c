/* Estatísticas do usuário: as tabelas da tela e o resumo mostrado no perfil. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable_15.h"
#include "uvria_CMyProfile_15.h"
#include "uvria_CFEStatsBox_15.h"
#include "uvria_TPlayerInfo.h"

typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t opcao;
    uvria_CFEComponent *menu;
    uvria_CFETable_15 *geral, *carreira, *titulos, *financas;
} uvria_CFESUserStats_15;
UVRIA_LAYOUT32(uvria_CFESUserStats_15, geral, 0xf4);
UVRIA_LAYOUT32(uvria_CFESUserStats_15, financas, 0x100);
enum { ESTATISTICA_CARREIRA = 4 };

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_15 uvria_MP_cMyProfile;
UVRIA_JOGO(iUserStatsOptions) extern const int32_t uvria_iUserStatsOptions[4];
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern uvria_CFETable_15 *uvria_CFETable_cria(uvria_Tabela_simples_15 *este, int32_t linhas, int32_t colunas, int32_t grupo, int32_t outro, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(uvria_CFETable_15 *este, int32_t linha, float altura);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(uvria_CFETable_15 *este, int32_t coluna, float largura);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(uvria_CFETable_15 *este, int32_t coluna, int32_t linha, const uvria_letra *texto, bool copia, int32_t limite);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(uvria_CFETable_15 *este, int32_t coluna, int32_t linha, const char *formato, ...);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, void *peca, float x, float y, int32_t ancora, bool largura, bool altura);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN13CProfileStats16GetCombinedStatsEv) extern uvria_CUserStats uvria_CProfileStats_GetCombinedStats(uvria_Estatisticas_do_perfil_15 *este);
UVRIA_JOGO(_ZN13CProfileStats20GetStatsFromStatTypeE10EStatsType) extern uvria_CUserStats *uvria_CProfileStats_GetStatsFromStatType(uvria_Estatisticas_do_perfil_15 *este, int32_t tipo);
UVRIA_JOGO(_ZN10CMyProfile13GetCurXPLevelEv) extern int32_t uvria_CMyProfile_GetCurXPLevel(uvria_Perfil_15 *este);
UVRIA_JOGO(_ZN10CMyProfile12GetFavTeamIDEv) extern int32_t uvria_CMyProfile_GetFavTeamID(uvria_Perfil_15 *este);
UVRIA_JOGO(_ZN10CMyProfile16GetCreditsEarnedEv) extern int32_t uvria_CMyProfile_GetCreditsEarned(uvria_Perfil_15 *este);
UVRIA_JOGO(_ZN10CMyProfile15GetCreditsSpentEv) extern int32_t uvria_CMyProfile_GetCreditsSpent(uvria_Perfil_15 *este);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern uvria_Item_texto_15 *uvria_CStat_cria_tipo(uvria_Item_texto_15 *este, int32_t tipo);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(void *sai, int32_t jogador, int32_t time, bool completo, void *rom, int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, void *jogador, float largura);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t a, int32_t b, bool opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern void *uvria_CFEPanelScreen_GetPanel(void *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);

/* duas colunas do mesmo tamanho: rótulo e valor */
static uvria_CFETable_15 *cria_tabela(uvria_CFETable_15 **onde, uvria_CFEPanel *painel, int32_t linhas)
{
    const float w = uvria_CFEComponent_GetDrawW(&painel->peca), h = uvria_CFEComponent_GetDrawH(&painel->peca);
    uvria_CFETable_15 *tabela = uvria_CFETable_cria(uvria_novo(sizeof(uvria_Tabela_simples_15), 0, 0), linhas, 2, 0, 0, 0);
    *onde = tabela;
    uvria_CFETable_SetRowHeight(tabela, -2, (h - 20.0f) / (float)linhas);
    uvria_CFETable_SetColWidth(tabela, -2, w * 0.5f);
    tabela->interativa = false;
    return tabela;
}

static void rotulo(uvria_CFETable_15 *tabela, int32_t coluna, int32_t linha, int32_t id)
{
    uvria_CFETable_SetCellLabel(tabela, coluna, linha, uvria_FTSstring(id), 0, 0);
}

static void rotulo_composto(uvria_CFETable_15 *tabela, int32_t linha, int32_t formato, int32_t id)
{
    uvria_letra texto[256];
    const uvria_letra *f = uvria_FTSstring(formato);
    uvria_xsnprintf(texto, 256, f, uvria_FTSstring(id));
    uvria_CFETable_SetCellLabel(tabela, 0, linha, texto, 0, 0);
}

static void placar(uvria_CFETable_15 *tabela, int32_t linha, const uvria_TMatchInfo *jogo)
{
    const uvria_letra *casa = uvria_CDataBase_GetTeamName(jogo->time_casa, 0, 1, -1), *fora = uvria_CDataBase_GetTeamName(jogo->time_fora, 0, 1, -1);
    uvria_CFETable_SetCellLabel_formato(tabela, 1, linha, "%i-%i %s v %s", jogo->casa, jogo->fora, casa, fora);
}

static void recorde_de_jogador(uvria_CFETable_15 *tabela, int32_t linha, const uvria_Recorde_de_jogador_15 *recorde)
{
    uvria_TPlayerInfo info;
    uvria_letra nome[128];
    if (!recorde->vezes) rotulo(tabela, 1, linha, 0x717);
    else if (uvria_CDataBase_GetPlayerInfo(&info, recorde->jogador, -2, 1, 0, -1) == 1) {
        uvria_FESU_GetPlayerName(nome, &info, 256.0f);
        uvria_CFETable_SetCellLabel_formato(tabela, 1, linha, "%s - %i", nome, recorde->vezes);
    }
}

static const uvria_letra *dinheiro_ou_nada(int32_t valor)
{
    return valor ? uvria_FESU_GetMoneyString(valor, -1, -1, uvria_CMyProfile_GetFavTeamID(&uvria_MP_cMyProfile), 1) : uvria_FTSstring(0x717);
}

/* _ZN13CFESUserStats40SetupAndFillManagerModeFinanceStatsTableEv @002474b8
*/
void uvria_CFESUserStats_SetupAndFillManagerModeFinanceStatsTable(uvria_CFESUserStats_15 *este)
{
    const uvria_Estatisticas_do_perfil_15 *dados = &uvria_MP_cMyProfile.estatisticas;
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    cria_tabela(&este->financas, painel, 7);
    rotulo_composto(este->financas, 0, 0x94b, 0x94f);
    rotulo_composto(este->financas, 1, 0x94b, 0x951);
    rotulo_composto(este->financas, 2, 0x94b, 0x950);
    rotulo(este->financas, 0, 3, 0x94c);
    rotulo(este->financas, 0, 4, 0x6c0);
    rotulo(este->financas, 0, 5, 0x8fb);
    rotulo(este->financas, 0, 6, 0x952);

    if (dados->compra.valor) uvria_CFETable_SetCellLabel_formato(este->financas, 1, 0, "%s - %s", dados->compra.nome, dinheiro_ou_nada(dados->compra.valor));
    else rotulo(este->financas, 1, 0, 0x717);
    if (dados->gols.valor) uvria_CFETable_SetCellLabel_formato(este->financas, 1, 1, "%s - %i", dados->gols.nome, dados->gols.valor);
    else rotulo(este->financas, 1, 1, 0x717);
    if (dados->passes.valor) uvria_CFETable_SetCellLabel_formato(este->financas, 1, 2, "%s - %i", dados->passes.nome, dados->passes.valor);
    else rotulo(este->financas, 1, 2, 0x717);
    uvria_CFETable_SetCellLabel(este->financas, 1, 3, dinheiro_ou_nada(dados->premio), 0, 0);
    uvria_CFETable_SetCellLabel_formato(este->financas, 1, 4, "%i", dados->desconhecido_11a8);
    uvria_CFETable_SetCellLabel_formato(este->financas, 1, 5, "%i", uvria_CMyProfile_GetCreditsEarned(&uvria_MP_cMyProfile));
    uvria_CFETable_SetCellLabel_formato(este->financas, 1, 6, "%i", uvria_CMyProfile_GetCreditsSpent(&uvria_MP_cMyProfile));
    uvria_CFEPanel_AddComponent(painel, este->financas, 0.0f, 20.0f, 0, 0, 0);
}

/* _ZN13CFESUserStats29SetupAndFillOverallStatsTableEv @00246420
*/
void uvria_CFESUserStats_SetupAndFillOverallStatsTable(uvria_CFESUserStats_15 *este)
{
    static const int32_t rotulos[12] = { 0x8f1, 0x26f, 0x26a, 0x26b, 0x26c, 0x275, 0x26d, 0x26e, 0x39e, 0x39d, 0x270, 0x52d };
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    cria_tabela(&este->geral, painel, 12);
    uvria_CFETable_SetCellLabel_formato(este->geral, 0, -1, "");
    for (int32_t i = 0; i < 12; ++i) rotulo(este->geral, 0, i, rotulos[i]);

    const uvria_CUserStats soma = uvria_CProfileStats_GetCombinedStats(&uvria_MP_cMyProfile.estatisticas);
    uvria_letra nivel[256];
    const uvria_letra *formato = uvria_FTSstring(0x8f2);
    uvria_xsnprintf(nivel, 256, formato, uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile) + 1, uvria_MP_cMyProfile.xp);
    uvria_CFETable_SetCellLabel(este->geral, 1, 0, nivel, 0, 0);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 1, "%i", soma.jogos);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 2, "%i", soma.vitorias);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 3, "%i", soma.empates);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 4, "%i", soma.derrotas);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 5, "%i", soma.sem_sofrer);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 6, "%i", soma.gols_pro);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 7, "%i", soma.gols_contra);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 8, "%i", soma.desconhecido_28);
    uvria_CFETable_SetCellLabel_formato(este->geral, 1, 9, "%i", soma.desconhecido_24);
    if (soma.vitorias && (soma.maior_vitoria.casa || soma.maior_vitoria.fora)) placar(este->geral, 10, &soma.maior_vitoria);
    else rotulo(este->geral, 1, 10, 0x717);
    if (soma.derrotas && (soma.maior_derrota.casa || soma.maior_derrota.fora)) placar(este->geral, 11, &soma.maior_derrota);
    else rotulo(este->geral, 1, 11, 0x717);
    uvria_CFEPanel_AddComponent(painel, este->geral, 0.0f, 20.0f, 0, 0, 0);
}

/* _ZN13CFESUserStats33SetupAndFillManagerModeStatsTableEv @002469f0
*/
void uvria_CFESUserStats_SetupAndFillManagerModeStatsTable(uvria_CFESUserStats_15 *este)
{
    static const int32_t rotulos[11] = { 0x26f, 0x26a, 0x26b, 0x26c, 0x26d, 0x26e, 0x275, 0x270, 0x52d, 0x6bb, 0x949 };
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    cria_tabela(&este->carreira, painel, 13);
    uvria_CFETable_SetCellLabel_formato(este->carreira, 0, -1, "");
    for (int32_t i = 0; i < 11; ++i) rotulo(este->carreira, 0, i, rotulos[i]);
    rotulo_composto(este->carreira, 11, 0x6c4, 0x242);
    rotulo_composto(este->carreira, 12, 0x6c4, 0x243);

    uvria_Estatisticas_do_perfil_15 *dados = &uvria_MP_cMyProfile.estatisticas;
    const uvria_CUserStats *soma = uvria_CProfileStats_GetStatsFromStatType(dados, ESTATISTICA_CARREIRA);
    uvria_CFETable_SetCellLabel_formato(este->carreira, 1, 0, "%i", soma->jogos);
    uvria_CFETable_SetCellLabel_formato(este->carreira, 1, 1, "%i", soma->vitorias);
    uvria_CFETable_SetCellLabel_formato(este->carreira, 1, 2, "%i", soma->empates);
    uvria_CFETable_SetCellLabel_formato(este->carreira, 1, 3, "%i", soma->derrotas);
    uvria_CFETable_SetCellLabel_formato(este->carreira, 1, 4, "%i", soma->gols_pro);
    uvria_CFETable_SetCellLabel_formato(este->carreira, 1, 5, "%i", soma->gols_contra);
    uvria_CFETable_SetCellLabel_formato(este->carreira, 1, 6, "%i", soma->sem_sofrer);
    if (soma->vitorias) placar(este->carreira, 7, &soma->maior_vitoria);
    else rotulo(este->carreira, 1, 7, 0x717);
    if (soma->derrotas) placar(este->carreira, 8, &soma->maior_derrota);
    else rotulo(este->carreira, 1, 8, 0x717);
    recorde_de_jogador(este->carreira, 9, &dados->artilheiro);
    recorde_de_jogador(este->carreira, 10, &dados->garcom);
    recorde_de_jogador(este->carreira, 11, &dados->desconhecido_1094);
    recorde_de_jogador(este->carreira, 12, &dados->desconhecido_10ac);
    uvria_CFEPanel_AddComponent(painel, este->carreira, 0.0f, 20.0f, 0, 0, 0);
}

static void valor_com_rotulo(uvria_letra *texto, int32_t id, int32_t valor)
{
    uvria_xsprintf_c(texto, "%s: %i", uvria_FTSstring(id), valor);
}

static void recorde_com_nome(uvria_letra *texto, int32_t id, int32_t valor)
{
    const uvria_letra *formato = uvria_FTSstring(0x94b);
    uvria_xsnprintf(texto, 512, formato, uvria_FTSstring(id));
    if (valor) uvria_xsprintf_c(texto, "%s: %i %s", texto, valor, uvria_FTSstring(0x758));
    else uvria_xsprintf_c(texto, "%s: %s", texto, uvria_FTSstring(0x717));
}

/* _ZN13CFESUserStats12GetUserStatsEi @00247e74 : quadro com o resumo de uma das quatro opções
*/
uvria_Item_texto_15 uvria_CFESUserStats_GetUserStats(int32_t opcao)
{
    uvria_Estatisticas_do_perfil_15 *dados = &uvria_MP_cMyProfile.estatisticas;
    uvria_Item_texto_15 quadro;
    uvria_CStat_cria_tipo(&quadro, 0);
    if (opcao == 2) {
        const uvria_letra *titulos = uvria_FTSstring(0x4ed);
        uvria_xsprintf_c(quadro.textos[0], "%s - %s", titulos, uvria_FTSstring(0x794));
        int32_t total = 0;
        for (int32_t i = 0; i < UVRIA_VALORES_ESTATISTICA; ++i) total += dados->valores[i];
        valor_com_rotulo(quadro.textos[1], 0x4ed, total);
        quadro.total = 2;
        return quadro;
    }
    uvria_xsnprintf(quadro.textos[0], 512, u"%s", uvria_FTSstring(uvria_iUserStatsOptions[opcao]));
    if (opcao == 3) {
        const uvria_letra *formato = uvria_FTSstring(0x94b);
        uvria_xsnprintf(quadro.textos[1], 512, formato, uvria_FTSstring(0x94f));
        uvria_xsprintf_c(quadro.textos[1], "%s: %s", quadro.textos[1], dinheiro_ou_nada(dados->compra.valor));
        recorde_com_nome(quadro.textos[2], 0x951, dados->gols.valor);
        recorde_com_nome(quadro.textos[3], 0x950, dados->passes.valor);
        quadro.total = 4;
    } else if (opcao == 1) {
        const uvria_CUserStats *soma = uvria_CProfileStats_GetStatsFromStatType(dados, ESTATISTICA_CARREIRA);
        valor_com_rotulo(quadro.textos[1], 0x26f, soma->jogos);
        valor_com_rotulo(quadro.textos[2], 0x26a, soma->vitorias);
        valor_com_rotulo(quadro.textos[3], 0x26b, soma->empates);
        valor_com_rotulo(quadro.textos[4], 0x26c, soma->derrotas);
        quadro.total = 5;
    } else if (opcao == 0) {
        const uvria_CUserStats soma = uvria_CProfileStats_GetCombinedStats(dados);
        const uvria_letra *formato = uvria_FTSstring(0x8f2);
        uvria_xsnprintf(quadro.textos[1], 512, formato, uvria_CMyProfile_GetCurXPLevel(&uvria_MP_cMyProfile) + 1, uvria_MP_cMyProfile.xp);
        valor_com_rotulo(quadro.textos[2], 0x26f, soma.jogos);
        valor_com_rotulo(quadro.textos[3], 0x26a, soma.vitorias);
        valor_com_rotulo(quadro.textos[4], 0x26b, soma.empates);
        valor_com_rotulo(quadro.textos[5], 0x26c, soma.derrotas);
        quadro.total = 6;
    }
    return quadro;
}
