/* Lista para escolher quem bate a falta, o escanteio ou o pênalti. */
#include "uvria_CHudCompSetPieceTaker.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CMatchSetup.h"
#include "uvria_pontos.h"

enum { UVRIA_ONZE = 11, UVRIA_LARGURA = 100, UVRIA_ALTURA = 18, UVRIA_BRANCO = 0xffffffff, UVRIA_ESCURO = 0xff242424, UVRIA_AMARELO = 0xffffff00 };
enum { UVRIA_EXPULSO = 2 };
typedef struct {
    uvria_CHudComponent peca;
    int32_t x, y;                       /* 0x14 */
    int32_t desconhecido_1c;
    int32_t escolhido;                  /* 0x20 */
} uvria_CHudCompSetPieceTaker_14;
UVRIA_LAYOUT32(uvria_CHudCompSetPieceTaker_14, escolhido, 0x20);
typedef struct { int32_t desconhecido_0[15]; int32_t vermelhos; int32_t desconhecido_40[9]; } uvria_EstatTime_cobrador_14;
UVRIA_TAMANHO_FIXO(uvria_EstatTime_cobrador_14, 0x64);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x863c - 0x4a30 + UVRIA_PONTEIROS(33)];
    uint8_t lado_local;                 /* 0x863c */
    uint8_t desconhecido_863d[0x8a00 - 0x863d + UVRIA_PONTEIROS(19)];
    int32_t fase;                       /* 0x8a00 */
} uvria_TGame_cobrador_14;
UVRIA_LAYOUT32(uvria_TGame_cobrador_14, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_cobrador_14, lado_local, 0x863c);
UVRIA_LAYOUT32(uvria_TGame_cobrador_14, fase, 0x8a00);
UVRIA_JOGO(tGame) extern uvria_TGame_cobrador_14 uvria_tGame;
UVRIA_JOGO(STAT_tTeamStats) extern uvria_EstatTime_cobrador_14 uvria_STAT_tTeamStats[2];
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, uvria_TPlayerInfo *jogador, float largura);
typedef struct { uvria_letra nome[4][256]; uvria_letra valor[4][16]; int32_t total; } uvria_Atributos_14;

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* Texto que não couber é cortado; o que cabe vai pela função da original. */
static void escreve(uvria_letra *destino, int32_t limite, const uvria_letra *texto)
{
    int32_t n = 0;
    while (n < limite && texto[n]) ++n;
    if (n < limite) {
        uvria_xsprintf_c(destino, "%s", texto);
        return;
    }
    memcpy(destino, texto, (size_t)(limite - 1) * sizeof *destino);
    destino[limite - 1] = 0;
}

UVRIA_JOGO(_ZN15CHudTransitions13CubicOutAlphaEf) extern float uvria_CHudTransitions_CubicOutAlpha(float t);
UVRIA_JOGO(_ZN15CHudTransitions18GetProgressPercentEfff) extern float uvria_CHudTransitions_GetProgressPercent(float inicio, float fim, float atual);
UVRIA_JOGO(_ZN13CHudComponent23GetTransitionPercentageEv) extern float uvria_CHudComponent_GetTransitionPercentage(const uvria_CHudComponent *este);
static float aparece(uvria_CHudComponent *este, float inicio, float fim)
{
    return uvria_CHudTransitions_CubicOutAlpha(uvria_CHudTransitions_GetProgressPercent(inicio, fim, uvria_CHudComponent_GetTransitionPercentage(este)));
}

/* As linhas aparecem uma depois da outra. */
static float aparece_linha(uvria_CHudComponent *este, int32_t linha)
{
    float inicio = (float)linha * 0.013f;
    return aparece(este, inicio + 0.0f, inicio + 0.03f);
}

UVRIA_JOGO(_Z11FEBU_ButtonffffPwjbb) extern void uvria_FEBU_Button(float,float,float,float,uvria_letra *,uint32_t,bool,bool);
/* Botão com o fundo; devolve quanto o texto desce quando está apertado. */
static float botao(int32_t x, int32_t y, uint32_t cor, bool ativo, uvria_TPoint toque, bool tocando)
{
    bool apertado = tocando && toque.x >= x && toque.x <= x + UVRIA_LARGURA && toque.y >= y && toque.y <= y + UVRIA_ALTURA;
    uvria_FEBU_Button((float)x, (float)y, UVRIA_LARGURA, UVRIA_ALTURA, NULL, cor, ativo || apertado, false);
    return ativo || apertado ? 2.0f : 0.0f;
}

UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
static void prepara_texto(uvria_letra texto[256], int32_t largura)
{
    uvria_FESU_Capitalize(texto, texto, 256);
    uvria_FESU_SetFontScaleForWidth(texto, largura, -1.0f);
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
static void escreve_valor(uvria_Atributos_14 *a, int32_t valor)
{
    uvria_xsnprintf(a->valor[a->total], 16, u"%i", valor);
    ++a->total;
}

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
static void poe_rotulo(uvria_Atributos_14 *a, int32_t rotulo)
{
    escreve(a->nome[a->total], 256, uvria_FTSstring(rotulo));
}

UVRIA_JOGO(_Z18PU_GetSetPieceStatP11TPlayerInfo) extern int uvria_PU_GetSetPieceStat(const uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_Z18PU_GetCrossingStatP11TPlayerInfo) extern int uvria_PU_GetCrossingStat(const uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_Z18PU_GetShootingStatP11TPlayerInfo) extern int uvria_PU_GetShootingStat(const uvria_TPlayerInfo *jogador);
/* O que importa em cada cobrança.
 * defeito da original: fora das três cobranças, o cruzamento mostra de novo a nota da bola parada. */
static void junta_atributos(uvria_Atributos_14 *a, const uvria_TPlayerInfo *jogador, int32_t fase)
{
    a->total = 0;
    poe_rotulo(a, 0x8eb);
    escreve_valor(a, uvria_PU_GetSetPieceStat(jogador));
    if (fase != 5) {
        poe_rotulo(a, 0x2a);
        escreve_valor(a, fase == 4 || fase == 7 ? uvria_PU_GetCrossingStat(jogador) : uvria_PU_GetSetPieceStat(jogador));
    }
    if (fase == 4 || fase == 5) {
        poe_rotulo(a, 0x19);
        escreve_valor(a, uvria_PU_GetShootingStat(jogador));
    }
    uint8_t pe = jogador->desconhecido_54[3];
    poe_rotulo(a, 0x21);
    escreve(a->valor[a->total], 16, uvria_FTSstring(pe == 0 ? 0x2ed : pe == 1 ? 0x2ee : 0x665));
    ++a->total;
}

UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *texto,...);
UVRIA_JOGO(_Z14FEBU_RatingBoxffffj) extern void uvria_FEBU_RatingBox(float x,float y,float w,float h,uint32_t cor);
/* Desenha a ficha do escolhido ao lado da lista. Devolve a altura do último texto medido. */
static float mostra_ficha(uvria_CHudCompSetPieceTaker_14 *este, const uvria_TPlayerInfo *jogador, uint32_t branco, float altura)
{
    uvria_Atributos_14 a;
    float x = (float)(este->x + 120), y = (float)(este->y + 2), x_texto = (float)(este->x + 125);
    uvria_FTS2D_DrawRectCol(x, y, UVRIA_LARGURA, UVRIA_ALTURA, 0xfff0f0f0);
    uvria_FTS2D_DrawRectCol(x, y, UVRIA_LARGURA, UVRIA_ALTURA / 2, UVRIA_BRANCO);
    uvria_xstrlcpy(a.nome[0], uvria_FTSstring(0x69e), 256);
    prepara_texto(a.nome[0], 100);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_SetColour(UVRIA_ESCURO, 0);
    uvria_XGSFont_PrintUnicode(x_texto + 50.0f - 5.0f, y + 9.0f + altura * -0.5f, a.nome[0]);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(branco, 0);
    junta_atributos(&a, jogador, uvria_tGame.fase);
    for (int32_t k = 0; k < a.total; ++k) {
        float alfa = este->peca.estado == UVRIA_HUD_ENTRANDO ? aparece_linha(&este->peca, k) : 1.0f;
        uint32_t claro = uvria_XGSColour_AddPercentileAlpha(UVRIA_BRANCO, alfa), escuro = uvria_XGSColour_AddPercentileAlpha(UVRIA_ESCURO, alfa);
        float linha = y + (float)(UVRIA_ALTURA + UVRIA_ALTURA * k);
        uvria_FTS2D_DrawRectCol(x, linha, UVRIA_LARGURA, UVRIA_ALTURA, escuro);
        uvria_XGSFont_SetColour(claro, 0);
        uvria_XGSFont_SetAlign(0);
        uvria_FESU_SetFontScaleForWidth(a.nome[k], 150, -1.0f);
        float meio = linha + 9.0f;
        uvria_XGSFont_PrintUnicode(x_texto, meio - altura * 0.5f, a.nome[k]);
        uvria_XGSFont_SetAlign(2);
        uvria_XGSFont_SetColour(escuro, 0);
        uvria_FESU_SetFontScale(1.0f, -1.0f);
        altura = uvria_XGSFont_GetUnicodeTextDimensionsf(a.valor[k]).y;
        uvria_FEBU_RatingBox(x_texto + 100.0f - 12.0f - altura, meio - altura * 0.5f - 2.0f, altura + 4.0f, altura + 4.0f, claro);
        uvria_XGSFont_PrintUnicode(x_texto + 100.0f - 10.0f - altura * 0.5f, meio - altura * 0.5f, a.valor[k]);
    }
    return altura;
}

UVRIA_JOGO(_ZN5CTeam13GetPlayerInfoEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfo(const uvria_CTeam *este,int32_t lugar);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
/* Fundo da linha de quem não está escolhido; o expulso fica apagado e avermelhado. */
static void fundo_da_linha(const uvria_CHudCompSetPieceTaker_14 *este, int32_t i, int32_t linha, uint32_t escuro, float alfa)
{
    const uvria_TPlayerInfo *jogador = uvria_CTeam_GetPlayerInfo(&uvria_tGame.times[uvria_tGame.lado_local], i);
    if (jogador->desconhecido_6c[2] == UVRIA_EXPULSO && uvria_CMatchSetup_ms_tInfo.modo != UVRIA_MODO_TREINO) {
        uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UVRIA_BRANCO, alfa * 0.2f), 0);
        int32_t x = este->x;
        uint32_t cor = uvria_XGSColour_AddPercentileAlpha(uvria_XMixCol(0xffe6293b, escuro, 0.7f), alfa);
        uvria_FTS2D_DrawRectCol((float)x, (float)(linha + 20), UVRIA_LARGURA, UVRIA_ALTURA, cor);
    } else {
        uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UVRIA_BRANCO, alfa), 0);
        uvria_FTS2D_DrawRectCol((float)este->x, (float)(linha + 20), UVRIA_LARGURA, UVRIA_ALTURA, escuro);
    }
}

UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
static void mostra_linha(uvria_CHudCompSetPieceTaker_14 *este, uvria_CTeamLineup *escalacao, int32_t i, float centro)
{
    uvria_TPlayerInfo jogador;
    uvria_letra nome[256];
    float alfa = este->peca.estado == UVRIA_HUD_ENTRANDO ? aparece_linha(&este->peca, i) : 1.0f;
    uint32_t branco = uvria_XGSColour_AddPercentileAlpha(UVRIA_BRANCO, alfa), escuro = uvria_XGSColour_AddPercentileAlpha(UVRIA_ESCURO, alfa);
    uint32_t amarelo = uvria_XGSColour_AddPercentileAlpha(UVRIA_AMARELO, alfa);
    int32_t linha = este->y + i * UVRIA_ALTURA;
    if (!uvria_CDataBase_GetPlayerInfo(&jogador, uvria_CTeamLineup_GetID(escalacao, i), -2, true, NULL, -1)) return;
    uvria_FESU_GetPlayerName(nome, &jogador, 100.0f);
    float altura = uvria_XGSFont_GetUnicodeTextDimensionsf(nome).y;
    if (i == este->escolhido) {
        altura = mostra_ficha(este, &jogador, branco, altura);
        uvria_FTS2D_DrawRectCol((float)este->x, (float)(linha + 20), UVRIA_LARGURA, UVRIA_ALTURA, amarelo);
        uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(UVRIA_ESCURO, alfa), 0);
    } else {
        fundo_da_linha(este, i, linha, escuro, alfa);
    }
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(2);
    uvria_XGSFont_PrintUnicode(centro, (float)(linha + 29) + altura * -0.5f, nome);
}

static int32_t nome_da_cobranca(int32_t fase)
{
    return fase == 7 ? 0x8e : fase == 5 ? 0x8f : fase == 4 ? 0x91 : 0;
}

UVRIA_JOGO(_Z17XCTRL_TouchGetPosv) extern uvria_TPoint uvria_XCTRL_TouchGetPos(void);
UVRIA_JOGO(_Z23XCTRL_TouchHWIsTouchingv) extern uint8_t uvria_XCTRL_TouchHWIsTouching(void);
UVRIA_JOGO(_ZN21CHudCompSetPieceTaker18ms_bSelectingTakerE) extern bool uvria_CHudCompSetPieceTaker_ms_bSelectingTaker;
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement8GetRolesEv) extern uvria_CTeamRoles *uvria_CTeamManagement_GetRoles(uvria_CTeamManagement *este);
/* _ZN21CHudCompSetPieceTaker6RenderEv @00286a4c
 * versão segura: os textos têm limite de 256 letras, e os valores, de 16 (a original só reserva 4).

 *        uvria_CHudCompSetPieceTaker_ms_bSelectingTaker=0,1,1,1 uvria_tGame.fase=3,4,5,7 uvria_tGame.lado_local=0,1 ret(uvria_CDataBase_GetPlayerInfo)=0,1,1,1 uvria_CDataBase_GetPlayerInfo.sai.desconhecido_54=0,1,2
 *        ret(uvria_CTeam_GetPlayerInfo)=! ret(uvria_CTeam_GetPlayerInfo.desconhecido_6c)=0,1,2,2 uvria_CMatchSetup_ms_tInfo.modo=1,2,7 ret(uvria_FTSstring)=texto:Falta|Chute uvria_xsprintf_c.destino=texto:88|7|D|E */
void uvria_CHudCompSetPieceTaker_Render(uvria_CHudCompSetPieceTaker_14 *este)
{
    uvria_letra texto[256];
    if (este->peca.estado < UVRIA_HUD_ENTRANDO || este->peca.estado > UVRIA_HUD_SAINDO) return;
    este->y = uvria_STAT_tTeamStats[0].vermelhos > 0 || uvria_STAT_tTeamStats[1].vermelhos > 0 ? 31 : 26;
    uvria_TPoint toque = uvria_XCTRL_TouchGetPos();
    bool tocando = uvria_XCTRL_TouchHWIsTouching() == 1;
    uvria_XGSColour_AddPercentileAlpha(UVRIA_BRANCO, 0.85f);
    uint32_t escuro = uvria_XGSColour_AddPercentileAlpha(UVRIA_ESCURO, 0.95f);
    uvria_XGSColour_AddPercentileAlpha(UVRIA_AMARELO, 0.95f);
    float centro = (float)(este->x + 50);
    float desce = botao(este->x, este->y, UVRIA_BRANCO, uvria_CHudCompSetPieceTaker_ms_bSelectingTaker, toque, tocando);
    texto[0] = 0;
    int32_t cobranca = nome_da_cobranca(uvria_tGame.fase);
    if (cobranca) uvria_xstrlcpy(texto, uvria_FTSstring(cobranca), 256);
    uvria_XGSFont_SetColour(escuro, 0);
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(2);
    prepara_texto(texto, 92);
    float altura = uvria_XGSFont_GetUnicodeTextDimensionsf(texto).y;
    uvria_XGSFont_PrintUnicode(centro, desce + ((float)(este->y + 9) + altura * -0.5f), texto);
    if (!uvria_CHudCompSetPieceTaker_ms_bSelectingTaker) return;
    float alfa = este->peca.estado == UVRIA_HUD_ENTRANDO ? aparece(&este->peca, 0.143f, 0.163f) : 1.0f;
    uint32_t branco = uvria_XGSColour_AddPercentileAlpha(UVRIA_BRANCO, alfa);
    escuro = uvria_XGSColour_AddPercentileAlpha(UVRIA_ESCURO, alfa);
    desce = botao(este->x, este->y + 234, branco, false, toque, tocando);
    uvria_XGSFont_SetColour(escuro, 0);
    uvria_XGSFont_SetAlign(2);
    uvria_xstrlcpy(texto, uvria_FTSstring(0x6a9), 256);
    prepara_texto(texto, 98);
    uvria_XGSFont_PrintUnicode((float)(este->x + 50), desce + ((float)(este->y + 243) + altura * -0.5f), texto);
    uvria_CTeamLineup *escalacao = uvria_CTeamManagement_GetLineup(uvria_CTeam_GetTeamMan(&uvria_tGame.times[uvria_tGame.lado_local]));
    uvria_CTeamManagement_GetRoles(uvria_CTeam_GetTeamMan(&uvria_tGame.times[uvria_tGame.lado_local]));
    for (int32_t i = 0; i < UVRIA_ONZE; ++i) mostra_linha(este, escalacao, i, centro);
}
