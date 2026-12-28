/* Tabela que compara os atributos de um ou dois jogadores. */
#include "uvria_CFETable_15.h"

typedef struct { uint8_t desconhecido_0[0x57], pe, desconhecido_58[0x1c]; } uvria_Ficha_comparada_15;
UVRIA_TAMANHO_FIXO(uvria_Ficha_comparada_15, 0x74);
typedef struct { int32_t desconhecido_0[2]; uvria_Ficha_comparada_15 *ficha; int32_t desconhecido_c[2]; } uvria_Selecao_comparada_15;
UVRIA_TAMANHO32(uvria_Selecao_comparada_15, 0x14);
typedef struct { int32_t valor, rotulo; } uvria_Atributo_15;
typedef struct {
    uvria_CFETable_15 tabela;
    uint8_t desconhecido_110[8];
    void *time;
    int32_t *valores[2];
    bool um_so, goleiro;
    uvria_TPoint celula_posicao[2];
    int32_t pe[2], posicao[2];
    bool desconhecido_148;
} uvria_CFEPlayerStatsTable_15;
UVRIA_LAYOUT32(uvria_CFEPlayerStatsTable_15, valores, 0x11c);
UVRIA_LAYOUT32(uvria_CFEPlayerStatsTable_15, celula_posicao, 0x128);
UVRIA_LAYOUT32(uvria_CFEPlayerStatsTable_15, posicao, 0x140);
UVRIA_LAYOUT32(uvria_CFEPlayerStatsTable_15, desconhecido_148, 0x148);
enum { LINHAS_COMPLETA = 14, LINHA_NOTA = 0, LINHA_POSICAO_RESUMIDA = 5, LINHA_POSICAO = 12, LINHA_PE = 13 };
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, void *jogador, float largura);
UVRIA_JOGO(_ZN19CFEPlayerStatsTable20GetPlayerStatFromRowE15EPlayerStatsRowPK11TPlayerInfobbR15TPlayerStatInfo) extern void uvria_CFEPlayerStatsTable_GetPlayerStatFromRow(uvria_CFEPlayerStatsTable_15 *este, int32_t linha, const uvria_Ficha_comparada_15 *ficha, bool goleiro, bool completa, uvria_Atributo_15 *saida);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKcz) extern void uvria_CFETable_SetCellLabel_formato(void *este, int32_t coluna, int32_t linha, const char *fmt, ...);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(void *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_Z23PU_GetStatValueFromEnumPK11TPlayerInfo15EPlayerStatTypeRi) extern int uvria_PU_GetStatValueFromEnum(const void *j, int32_t qual, int32_t *nome);
UVRIA_JOGO(_ZN8CFETable15SetCellTextAttrEiiiifjjf) extern void uvria_CFETable_SetCellTextAttr(void *tab, int32_t c, int32_t l, int32_t fonte, int32_t alinhamento, float escala, uint32_t cor, uint32_t sombra, float margem);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN8CFETable12SetCellLabelEiiPKwbi) extern void uvria_CFETable_SetCellLabel(void *este, int32_t coluna, int32_t linha, const uvria_letra *texto, bool flag, int32_t opcoes);
UVRIA_JOGO(_Z23FESU_GetPlayerPosStringi) extern const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao);

/* nome do jogador no título da coluna, ou "-" */
static void titulo_da_coluna(uvria_CFEPlayerStatsTable_15 *este, int32_t coluna, uvria_Ficha_comparada_15 *ficha)
{
    if (!ficha) {
        if (!este->um_so) uvria_CFETable_SetCellLabel_formato(este, coluna, -1, "-");
        return;
    }
    uvria_letra nome[128], texto[256];
    uvria_CFETableCell_15 *celula = este->tabela.celulas ? este->tabela.celulas[uvria_CFETable_GetCellIndex(este, coluna, -1)] : NULL;
    uvria_xsnprintf(texto, 256, u"%s", uvria_FESU_GetPlayerName(nome, ficha, uvria_CFEComponent_GetDrawW((void *)celula) - 6.0f));
    uvria_CFETable_SetCellLabel_formato(este, coluna, -1, "%s", texto);
}

/* só o nome do atributo da linha. Na tabela resumida as linhas do meio não o trocam, e vale o que GetPlayerStatFromRow deixou */
static void rotulo_da_linha(int32_t linha, int32_t total, bool goleiro, uvria_Atributo_15 *atributo)
{
    static const int32_t do_goleiro[] = { 11, 12, 13, 2, 3, 1, 4, 5, 7, 9, 0 };
    const bool completa = total == LINHAS_COMPLETA;
    atributo->valor = 0;
    if (linha == LINHA_NOTA) atributo->rotulo = 0x31;
    else if (linha == (completa ? LINHA_POSICAO : LINHA_POSICAO_RESUMIDA)) atributo->rotulo = 0x19b;
    else if (completa && linha == LINHA_PE) atributo->rotulo = 0x21;
    else if (completa) {
        const uint32_t i = (uint32_t)linha - 1;
        const int32_t qual = i >= 11 ? -1 : goleiro ? do_goleiro[i] : (int32_t)i;
        atributo->valor = uvria_PU_GetStatValueFromEnum(NULL, qual, &atributo->rotulo);
    }
}

/* _ZN19CFEPlayerStatsTable9FillTableEP5CTeamP21TPlayerTableSelection @00201300
*/
void uvria_CFEPlayerStatsTable_FillTable(uvria_CFEPlayerStatsTable_15 *este, void *time, uvria_Selecao_comparada_15 *selecao)
{
    (void)time;
    titulo_da_coluna(este, 1, selecao[0].ficha);
    titulo_da_coluna(este, 3, selecao[1].ficha);
    uvria_CFETable_SetCellTextAttr(este, -2, -1, 2, 0, 0.45f, 0xff000000, 0, -1.0f);

    uvria_Atributo_15 atributo;
    const int32_t total = este->tabela.linhas;
    for (int32_t linha = 0; linha < este->tabela.linhas; ++linha) {
        uvria_letra texto[256];
        rotulo_da_linha(linha, total, este->goleiro, &atributo);
        uvria_FESU_Capitalize(texto, uvria_FTSstring(atributo.rotulo), 256);
        uvria_CFETable_SetCellLabel(este, este->um_so ? 1 : 2, linha, texto, 0, 0);
        for (int32_t i = 0; i < 2; ++i) {
            const int32_t coluna = este->um_so ? 2 : i ? 3 : 1;
            uvria_Ficha_comparada_15 *ficha = selecao[i].ficha;
            if (este->tabela.celulas) uvria_CFETable_GetCellIndex(este, coluna, linha);
            if (ficha) {
                uvria_CFEPlayerStatsTable_GetPlayerStatFromRow(este, linha, ficha, este->goleiro, total == LINHAS_COMPLETA, &atributo);
                este->valores[i][linha] = atributo.valor;
                if (linha == LINHA_PE) {
                    const int32_t pe = este->valores[i][LINHA_PE];
                    uvria_CFETable_SetCellLabel(este, coluna, LINHA_PE, uvria_FTSstring(pe == 1 ? 0x2ee : pe ? 0x665 : 0x2ed), 0, 0);
                } else if (linha == LINHA_POSICAO) {
                    uvria_CFETable_SetCellLabel(este, coluna, LINHA_POSICAO, uvria_FESU_GetPlayerPosString(atributo.valor), 0, 0);
                    este->desconhecido_148 = false;
                    este->celula_posicao[i] = (uvria_TPoint){ coluna, LINHA_POSICAO };
                    este->pe[i] = ficha->pe;
                    este->posicao[i] = este->valores[i][LINHA_POSICAO];
                } else uvria_CFETable_SetCellLabel_formato(este, coluna, linha, "%i", este->valores[i][linha]);
            } else if (!este->um_so) {
                este->valores[i][linha] = -1;
                uvria_CFETable_SetCellLabel_formato(este, coluna, linha, "-");
                este->celula_posicao[i] = (uvria_TPoint){ -1, -1 };
                este->pe[i] = este->posicao[i] = -1;
            }
        }
    }
}
