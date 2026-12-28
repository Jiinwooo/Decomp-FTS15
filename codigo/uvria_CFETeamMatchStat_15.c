/* Placar da partida com a lista de quem marcou, minuto a minuto, dos dois lados. */
#include "uvria_CFEComponent.h"
#include "uvria_pontos.h"

typedef struct {
    uvria_CFEComponent peca; void *mandante, *visitante;
    float largura_time, x, altura, y;
    int32_t primeiro[2];        /* de que gol a lista de cada lado começa */
    int32_t quadros[2];         /* quadros desde a última rolagem de cada lado */
} uvria_CFETeamMatchStat_15;
UVRIA_LAYOUT32(uvria_CFETeamMatchStat_15, quadros, 0xc4);
typedef struct { uint16_t id; uint8_t desconhecido_2[0x72]; } uvria_Goleador_15;
UVRIA_TAMANHO_FIXO(uvria_Goleador_15, 0x74);
typedef struct { uint8_t inicio_do_item[0x108]; uint8_t total, desconhecido_1[0xfe3]; uvria_Goleador_15 *jogadores; uint8_t desconhecido_fe8[0x8 + UVRIA_PONTEIROS(2)]; } uvria_Elenco_do_placar_15;
UVRIA_TAMANHO32(uvria_Elenco_do_placar_15, 0x10f8);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_Elenco_do_placar_15 elencos[2];
    uint8_t desconhecido_4a30[0x407b + UVRIA_PONTEIROS(52)], lado; bool acabou; uint8_t desconhecido_8aad[0x11]; bool comecou;
    uint8_t desconhecido_8abf[0x735 + UVRIA_PONTEIROS(12)]; char relogio[16];
} uvria_Jogo_do_placar_15;
UVRIA_LAYOUT32(uvria_Jogo_do_placar_15, lado, 0x8aab);
UVRIA_LAYOUT32(uvria_Jogo_do_placar_15, comecou, 0x8abe);
UVRIA_LAYOUT32(uvria_Jogo_do_placar_15, relogio, 0x91f4);
typedef struct { uint8_t desconhecido_0[12]; int32_t tipo; } uvria_Partida_do_placar_15;
typedef struct { int32_t minuto; uint8_t contra, penalti; } uvria_Gol_15;
typedef struct { int32_t jogador, total; uvria_Gol_15 gols[64]; } uvria_Marcador_15;
UVRIA_TAMANHO_FIXO(uvria_Marcador_15, 0x208);
enum { LETRAS = 128, MARCADORES = 32, QUADROS_POR_ROLAGEM = 60, PARTIDA_TREINO = 7, PARTIDA_PENALTIS = 10 };

UVRIA_JOGO(tGame) extern uvria_Jogo_do_placar_15 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Partida_do_placar_15 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z23STAT_GetScoreBoardEntryii) extern uvria_Marcador_15 *uvria_STAT_GetScoreBoardEntry(int32_t time, int32_t posicao);
UVRIA_JOGO(_Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int32_t tipo, float largura, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz) extern void uvria_XGSFont_PrintWrapfUnicode(float x, float y, int modo, float largura, float altura, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, void *jogador, float largura);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_ZN16CFETeamMatchStat11RenderScoreEf) extern void uvria_CFETeamMatchStat_RenderScore(void *este, float y);
UVRIA_JOGO(_ZN16CFETeamMatchStat15RenderMatchTypeEf) extern void uvria_CFETeamMatchStat_RenderMatchType(void *este, float y);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern uvria_letra *uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *texto, int limite);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float x, float y, const uvria_letra *texto);

/* onde a próxima linha entra na coluna de um lado */
typedef struct { int32_t x, y, base; float limite, altura; } uvria_Coluna_do_placar_15;

/* escreve com fundo preto e anda; quem não cabe na largura toma a linha inteira */
static void escreve(uvria_Coluna_do_placar_15 *coluna, float largura, float largura_direta, const uvria_letra *texto)
{
    const uvria_CXGSVector32x2 area = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(4, largura, texto);
    const int32_t x = coluna->x + coluna->base;
    uvria_FTS2D_DrawRectCol((float)(x - 2), (float)coluna->y, area.x + 4.0f, area.y, 0xff000000);
    uvria_XGSFont_PrintWrapfUnicode((float)x, (float)coluna->y, 4, largura, coluna->altura, u"%s", texto);
    if (largura_direta > largura) {
        coluna->x = 0;
        coluna->y = (int32_t)((float)coluna->y + (area.y + 2.0f));
    } else coluna->x = (int32_t)((float)coluna->x + (area.x + 8.0f));
}

/* quem marcou; gol contra procura no elenco do outro lado. Sem achar, fica o último da lista */
static uvria_Goleador_15 *acha_jogador(const uvria_Marcador_15 *marcador, int32_t time)
{
    int32_t lado = uvria_tGame.lado ^ time;
    if (marcador->gols[0].contra) lado = (lado & 1) ^ marcador->gols[0].contra;
    const uvria_Elenco_do_placar_15 *elenco = &uvria_tGame.elencos[lado];
    if (!elenco->total) return NULL;
    uvria_Goleador_15 *jogador = elenco->jogadores;
    for (int32_t i = 1; jogador->id != marcador->jogador && i < elenco->total; ++i) ++jogador;
    return jogador;
}

/* onde começa a linha para o texto do visitante terminar encostado à direita */
static int32_t recuo_da_direita(const uvria_letra (*linhas)[LETRAS], int32_t i, int32_t total, float largura)
{
    int32_t usado = 0;
    const bool vazia = !linhas[i][0];           /* a original só olha a primeira linha, mesmo quando mede as outras */
    for (; i < total && !vazia; ++i) {
        const float w = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(4, largura, linhas[i]).x;
        if ((float)usado + w > largura) break;
        usado = (int32_t)((float)usado + (w + 8.0f));
    }
    return (int32_t)(0.0f + (largura - (float)usado));
}

/* _ZN16CFETeamMatchStat13RenderScorersEf @002201f0

 * ret(uvria_STAT_GetScoreBoardEntry.jogador)=0,1,2,3,4,-1 ret(uvria_STAT_GetScoreBoardEntry.total)=0..3 ret(uvria_STAT_GetScoreBoardEntry.gols.contra)=0,0,1 ret(uvria_STAT_GetScoreBoardEntry.gols.penalti)=0,0,1
 * uvria_FESU_GetPlayerName.saida=texto:Ana|Rui ret(uvria_XGSFont_GetUnicodeTextDimensionsWrapf.x)=5..100 ret(uvria_XGSFont_GetUnicodeTextDimensionsWrapf.y)=5..30 ret(uvria_CFEComponent_GetDrawW)=100..500 */
void uvria_CFETeamMatchStat_RenderScorers(uvria_CFETeamMatchStat_15 *este, float y)
{
    uvria_letra linhas[2 * MARCADORES][LETRAS], texto[LETRAS];
    int32_t total = 0;
    const float x = este->x, w = uvria_CFEComponent_GetDrawW(&este->peca), largura = este->largura_time;
    uvria_FESU_SetFont(1);
    const int32_t da_peca = (int32_t)(este->altura - 40.0f), da_tela = (int32_t)(uvria_CContext_s_fViewportHeight / 7.0f);
    const int32_t altura = da_peca < da_tela ? da_peca : da_tela;
    const float escala = (float)(altura / 3) * 0.072f;
    uvria_FESU_SetFontScale(escala < 1.0f ? escala : 1.0f, -1.0f);
    uvria_XGSFont_SetColour(0xffffffff, 0);

    uvria_Coluna_do_placar_15 coluna = { 0, (int32_t)y, (int32_t)(x + 4.0f), (float)altura + y, (float)altura };
    for (int32_t time = 0; time < 2; ++time) {
        for (int32_t i = este->primeiro[time]; i < MARCADORES; ++i) {
            memset(texto, 0, sizeof texto);
            const uvria_Marcador_15 *marcador = uvria_STAT_GetScoreBoardEntry(time, i);
            if (marcador->jogador == -1) break;
            uvria_Goleador_15 *jogador = acha_jogador(marcador, time);
            for (int32_t g = 0; g < marcador->total; ++g) {
                const uvria_Gol_15 *gol = &marcador->gols[g];
                if (texto[0]) uvria_xsnprintf(texto, LETRAS, u"%s,%i'", texto, gol->minuto);
                else {
                    uvria_FESU_GetPlayerName(texto, jogador, largura);
                    uvria_xsnprintf(texto, LETRAS, u"%s (%i'", texto, gol->minuto);
                }
                if (gol->penalti) uvria_xsnprintf(texto, LETRAS, u"%s%s", texto, uvria_FTSstring(0x390));
                else if (gol->contra) uvria_xsnprintf(texto, LETRAS, u"%s%s", texto, uvria_FTSstring(0x364));
                if (g != marcador->total - 1 || !texto[0]) continue;
                uvria_xsnprintf(texto, LETRAS, u"%s)", texto);
                if (time) {                             /* o visitante é escrito depois, da direita para a esquerda */
                    uvria_xsnprintf(linhas[total++], LETRAS, u"%s", texto);
                    continue;
                }
                uvria_XGSFont_SetAlign(0);
                const uvria_CXGSVector32x2 direta = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(0, largura, texto);
                const uvria_CXGSVector32x2 quebrada = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(4, largura, texto);
                if ((float)coluna.x + quebrada.x > largura) {
                    coluna.x = 0;
                    coluna.y = (int32_t)((float)coluna.y + (direta.y + 2.0f));
                }
                if ((float)coluna.y < coluna.limite - quebrada.y) escreve(&coluna, largura, direta.x, texto);
                else if (este->quadros[0] >= QUADROS_POR_ROLAGEM) {
                    este->primeiro[0] = i;
                    este->quadros[0] = 0;
                }
            }
        }
    }

    coluna.x = 0;
    coluna.y = (int32_t)y;
    coluna.base = (int32_t)(x + w * 0.5f + 13.0f);
    for (int32_t i = 0; i < total; ++i) {
        uvria_XGSFont_SetAlign(0);
        const uvria_CXGSVector32x2 cabe = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(0, largura, linhas[i]);
        const bool quebra = (float)coluna.x + cabe.x > largura;
        if (quebra) coluna.y = (int32_t)((float)coluna.y + (cabe.y + 2.0f));
        if (quebra || !coluna.x) coluna.x = recuo_da_direita(linhas, i, total, largura);
        const uvria_CXGSVector32x2 direta = uvria_XGSFont_GetUnicodeTextDimensionsWrapf(0, largura, linhas[i]);
        if ((float)coluna.y < coluna.limite - direta.y) escreve(&coluna, largura, direta.x, linhas[i]);
        else if (este->quadros[1] >= QUADROS_POR_ROLAGEM) {
            este->primeiro[1] = i;
            este->quadros[1] = 0;
        }
    }
    for (int32_t time = 0; time < 2; ++time) {
        if (este->quadros[time] >= QUADROS_POR_ROLAGEM) este->quadros[time] = este->primeiro[time] = 0;     /* chegou ao fim: volta ao começo */
        ++este->quadros[time];
    }
}

/* _ZN16CFETeamMatchStat21RenderScoreAndScorersEf @0021f994
*/
void uvria_CFETeamMatchStat_RenderScoreAndScorers(uvria_CFETeamMatchStat_15 *este, float y)
{
    if (uvria_CMatchSetup_ms_tInfo.tipo == PARTIDA_TREINO) return;
    uvria_CFETeamMatchStat_RenderScore(este, y + 12.0f);
    uvria_CFETeamMatchStat_RenderMatchType(este, y - 15.0f);
    uvria_CFETeamMatchStat_RenderScorers(este, y + 40.0f + 1.0f);
    uvria_FESU_SetFont(0);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General), 0);
    uvria_XGSFont_SetAlign(2);
    uvria_letra texto[64];
    if (uvria_tGame.comecou && uvria_CMatchSetup_ms_tInfo.tipo != PARTIDA_PENALTIS && !uvria_tGame.acabou) uvria_xsprintf_c(texto, uvria_tGame.relogio);
    else {
        if (uvria_tGame.comecou) uvria_xsprintf_c(texto, "%s", uvria_FTSstring(0x11));
        else {
            const uvria_letra *inicio = uvria_FTSstring(0xd9);
            uvria_xsnprintf(texto, 64, u"%s %s", inicio, uvria_FTSstring(0x1f4));
        }
        uvria_FESU_Capitalize(texto, texto, 64);
    }
    uvria_FESU_SetFont(2);
    const float x = uvria_CFEComponent_GetDrawX(&este->peca);
    uvria_XGSFont_PrintUnicode(x + uvria_CFEComponent_GetDrawW(&este->peca) * 0.5f, y, texto);
}
