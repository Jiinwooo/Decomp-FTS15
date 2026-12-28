/* Ficha com o número que mais conta para o atleta, mostrada nas cenas da partida. */
#include "uvria_CHudCompPlayerStats.h"
#include "uvria_CTeam.h"
#include "uvria_pontos.h"
#include "uvria_FTS2D.h"

typedef struct {                        /* os números do atleta no jogo; os nomes são prováveis, tirados do texto que acompanha cada um */
    int32_t desconhecido_0;
    int32_t passes, passes_certos;      /* 4 */
    int32_t desarmes, desarmes_certos;  /* 0xc */
    int32_t divididas, divididas_ganhas;        /* 0x14 */
    int32_t desconhecido_1c;
    int32_t chutes_fora, chutes_no_gol; /* 0x20 */
    int32_t defesas, gols;              /* 0x28 */
    int32_t desconhecido_30[9];
    int32_t bloqueios;                  /* 0x54 */
    int32_t desconhecido_58[(0x2b4 - 0x58) / 4];
    bool fixado;                        /* 0x2b4: mostra mesmo sem nenhum número */
    uint8_t desconhecido_2b5[3];
    int32_t jogador, time;              /* 0x2b8 */
} uvria_EstatJogador_hud_14;
UVRIA_LAYOUT_FIXO(uvria_EstatJogador_hud_14, desarmes, 0xc);
UVRIA_LAYOUT_FIXO(uvria_EstatJogador_hud_14, defesas, 0x28);
UVRIA_LAYOUT_FIXO(uvria_EstatJogador_hud_14, bloqueios, 0x54);
UVRIA_LAYOUT_FIXO(uvria_EstatJogador_hud_14, fixado, 0x2b4);
UVRIA_TAMANHO_FIXO(uvria_EstatJogador_hud_14, 0x2c0);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;                       /* 0x8aab */
} uvria_TGame_ficha_14;
UVRIA_LAYOUT32(uvria_TGame_ficha_14, times, 0x2840);
UVRIA_LAYOUT32(uvria_TGame_ficha_14, lado, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGame_ficha_14 uvria_tGame;
UVRIA_JOGO(STAT_tPlayerHUDStats) extern uvria_EstatJogador_hud_14 uvria_STAT_tPlayerHUDStats;

static const uvria_TPlayerInfo *jogador_da_ficha(void)
{
    return &uvria_tGame.times[uvria_STAT_tPlayerHUDStats.time].jogadores[uvria_STAT_tPlayerHUDStats.jogador];
}

UVRIA_JOGO(_Z23PU_GetGeneralPosFromPosi) extern int32_t uvria_PU_GetGeneralPosFromPos(int32_t posicao);
/* Quanto há para contar, conforme o setor: 1 = defesa, 0 = goleiro. */
static int32_t total_de_lances(const uvria_TPlayerInfo *jogador)
{
    const uvria_EstatJogador_hud_14 *e = &uvria_STAT_tPlayerHUDStats;
    int32_t gols = jogador->desconhecido_6c[0] ? e->gols : 0;
    if (uvria_PU_GetGeneralPosFromPos(jogador->posicao) == 1) return e->desarmes + gols + e->divididas;
    if (uvria_PU_GetGeneralPosFromPos(jogador->posicao) == 0) return e->defesas + gols;
    return e->chutes_fora + e->chutes_no_gol + e->gols;
}

UVRIA_JOGO(_ZN15CHudTransitions13CubicOutAlphaEf) extern float uvria_CHudTransitions_CubicOutAlpha(float t);
UVRIA_JOGO(_ZN15CHudTransitions18GetProgressPercentEfff) extern float uvria_CHudTransitions_GetProgressPercent(float inicio, float fim, float atual);
UVRIA_JOGO(_ZN13CHudComponent23GetTransitionPercentageEv) extern float uvria_CHudComponent_GetTransitionPercentage(const uvria_CHudComponent *este);
static float aparece(const uvria_CHudComponent *este)
{
    return uvria_CHudTransitions_CubicOutAlpha(uvria_CHudTransitions_GetProgressPercent(0.2f, 0.4f, uvria_CHudComponent_GetTransitionPercentage(este)));
}

typedef struct {
    uvria_TRect nome, estat;            /* as duas faixas */
    float y_nome, y_estat, x_nome, x_estat;
    float alfa_escudo, alfa_estat, alfa_nome;
} uvria_LugarFicha_14;

UVRIA_JOGO(_ZN15CHudTransitions16ExpandFromMiddleE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromMiddle(uvria_TRect destino,float inicio,float fim,float atual);
UVRIA_JOGO(_ZN15CHudTransitions13ExpandFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromTop(uvria_TRect destino, float inicio, float fim, float atual);
UVRIA_JOGO(_ZN15CHudTransitions13MoveInFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_MoveInFromTop(uvria_TRect destino, float inicio, float fim, float atual);
static void entra(uvria_LugarFicha_14 *l, const uvria_CHudComponent *este, float y, float largura)
{
    uvria_TRect faixa = { 0.0f, y, largura, 22.0f }, estat = { 0.0f, y + 22.0f, largura, 14.0f }, sobe;
    l->nome = uvria_CHudTransitions_ExpandFromMiddle(faixa, 0.0f, 0.3f, uvria_CHudComponent_GetTransitionPercentage(este));
    l->estat = uvria_CHudTransitions_ExpandFromMiddle(l->estat, 0.0f, 0.3f, uvria_CHudComponent_GetTransitionPercentage(este));
    l->estat = uvria_CHudTransitions_ExpandFromTop(l->estat, 0.1f, 0.4f, uvria_CHudComponent_GetTransitionPercentage(este));
    sobe = uvria_CHudTransitions_MoveInFromTop(estat, 0.1f, 0.4f, uvria_CHudComponent_GetTransitionPercentage(este));
    l->y_estat = sobe.y;
    l->x_estat = sobe.x + 30.0f + 38.0f + 20.0f;
    sobe = uvria_CHudTransitions_MoveInFromTop(faixa, 0.2f, 0.4f, uvria_CHudComponent_GetTransitionPercentage(este));
    l->y_nome = sobe.y;
    l->x_nome = sobe.x + 38.0f + 30.0f;
    l->alfa_escudo = aparece(este);
    l->alfa_estat = aparece(este);
    l->alfa_nome = aparece(este);
}

UVRIA_JOGO(_Z15FEBU_RoundedBoxP5TRectjbfifbj) extern void uvria_FEBU_RoundedBox(uvria_TRect *,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_ZN13CHudComponent23GetBestTextTeamColourBWEii) extern uint32_t uvria_CHudComponent_GetBestTextTeamColourBW(int32_t time,int32_t uniforme);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
/* Devolve a cor do texto, a que se lê melhor sobre a cor do time. */
static uint32_t desenha_faixas(const uvria_LugarFicha_14 *l, uint32_t cor, int32_t lado)
{
    uvria_TRect estat = l->estat;
    uint32_t clara = uvria_XMixCol(cor, 0xffffffff, 0.18f);
    uint32_t texto = uvria_CHudComponent_GetBestTextTeamColourBW(lado, -1);
    uvria_FEBU_RoundedBox_coordenadas(l->nome.x, l->nome.y, l->nome.largura, l->nome.altura, cor, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FEBU_RoundedBox_coordenadas(l->nome.x, l->nome.y, l->nome.largura, l->nome.altura * 0.5f, clara, true, 0.0f, 15, 1.0f, false, 0xff000000);
    uvria_FEBU_RoundedBox(&estat, uvria_XGSColour_AddPercentileAlpha(0xffffffff, 0.5f), true, 0.0f, 15, 1.0f, false, 0xff000000);
    return texto;
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
/* Porcentagem de acerto; sem nenhuma tentativa conta como uma. */
static void porcento(uvria_letra valor[256], int32_t certos, int32_t total)
{
    uvria_xsnprintf(valor, 256, u"%i%%", certos * 100 / (total <= 1 ? 1 : total));
}

static bool numero(uvria_letra valor[256], int32_t quanto)
{
    if (quanto == 0) return false;
    uvria_xsnprintf(valor, 256, u"%i", quanto);
    return true;
}

/* Escolhe o número da posição e devolve o texto do nome dele; -1 = não há nada para mostrar. */
static int32_t escolhe_numero(uvria_letra valor[256], const uvria_TPlayerInfo *jogador)
{
    const uvria_EstatJogador_hud_14 *e = &uvria_STAT_tPlayerHUDStats;
    int32_t posicao = (uint8_t)jogador->posicao;
    if (posicao == 1) {
        if (e->desarmes || e->divididas) {
            porcento(valor, e->divididas_ganhas + e->desarmes_certos, e->divididas + e->desarmes);
            return 0x4d7;
        }
        if (numero(valor, e->bloqueios)) return 0x4d;
        if (numero(valor, e->gols)) return 0xbe;
    } else if (posicao == 0) {
        bool marcou = numero(valor, e->gols);
        if (numero(valor, e->defesas)) return 0x4d8;
        if (marcou) return 0xbe;
    } else {
        if (numero(valor, e->gols)) return 0xbe;
        if (numero(valor, e->chutes_no_gol)) return 0x4a;
        if (numero(valor, e->chutes_fora)) return 0x4dd;
    }
    if (e->passes == 0) return -1;
    porcento(valor, e->passes_certos, e->passes);
    return 0x51;
}

UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void escreve_nome(const uvria_LugarFicha_14 *l, const uvria_TPlayerInfo *jogador, uint32_t cor)
{
    uvria_letra nome[17], numero_camisa[8];
    float y = l->y_nome + 4.0f;
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cor, l->alfa_nome), 0);
    uvria_FESU_Capitalize(nome, jogador->nomes[1], 17);
    uvria_XGSFont_PrintfUnicode(l->x_nome + 50.0f, y, u"%s", nome);
    uvria_xsnprintf(numero_camisa, 8, u"%i", jogador->desconhecido_54[1]);
    uvria_XGSFont_PrintfUnicode(l->x_nome + 20.0f, y, u"%s", numero_camisa);
}

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN13CHudComponent13GetTeamColourEi) extern uint32_t uvria_CHudComponent_GetTeamColour(int32_t lado);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool grande, int32_t a, int32_t b, int32_t c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN19CHudCompPlayerStats6RenderEv @00283474
 * versão segura: o nome do número tem limite de 256 letras e vai fora do formato.

 *        uvria_STAT_tPlayerHUDStats.divididas=0,0,1 uvria_STAT_tPlayerHUDStats.passes=0,0,1,5 uvria_STAT_tPlayerHUDStats.bloqueios=0,0,1 uvria_STAT_tPlayerHUDStats.defesas=0,0,1 uvria_STAT_tPlayerHUDStats.fixado=0,1 uvria_STAT_tPlayerHUDStats.jogador=0..10 uvria_STAT_tPlayerHUDStats.time=0,1 uvria_tGame.times.jogadores=[11]
 *        uvria_tGame.times.jogadores.posicao=0,1,1,5 uvria_tGame.times.jogadores.desconhecido_6c=0,1 ret(uvria_PU_GetGeneralPosFromPos)=0,1,2 uvria_tGame.lado=0,1 ret(uvria_FTSstring)=texto:Gols|Passes~certos
 *        uvria_CContext_s_fViewportWidth=300.0..900.0 uvria_CContext_s_fViewportHeight=200.0..600.0 */
void uvria_CHudCompPlayerStats_Render(uvria_CHudCompPlayerStats *este)
{
    if (este->peca.estado < UVRIA_HUD_ENTRANDO || este->peca.estado > UVRIA_HUD_SAINDO) return;
    const uvria_TPlayerInfo *jogador = jogador_da_ficha();
    if (!uvria_STAT_tPlayerHUDStats.fixado && total_de_lances(jogador) + uvria_STAT_tPlayerHUDStats.passes == 0) return;
    float largura = uvria_CContext_s_fViewportWidth, y = uvria_CContext_s_fViewportHeight - 72.0f;
    uvria_LugarFicha_14 lugar = { { 0.0f, y, largura, 22.0f }, { 0.0f, y + 22.0f, largura, 14.0f }, y, y + 22.0f, 68.0f, 88.0f, 1.0f, 1.0f, 1.0f };
    if (este->peca.estado == UVRIA_HUD_ENTRANDO) entra(&lugar, &este->peca, y, largura);
    int32_t lado = uvria_tGame.lado ^ uvria_STAT_tPlayerHUDStats.time;
    uint32_t cor = uvria_XMixCol(uvria_CHudComponent_GetTeamColour(lado), 0xff000000, 0.2f);
    uint32_t cor_texto = desenha_faixas(&lugar, cor, lado);
    uvria_Imagem_2d escudo;
    uvria_FETU_GetTeamLogo(&escudo, uvria_tGame.times[uvria_STAT_tPlayerHUDStats.time].id, false, -1, -2, 3);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, 30.0f, y + 11.0f - 19.0f, 38.0f, 38.0f, uvria_XGSColour_AddPercentileAlpha(0xffffffff, lugar.alfa_escudo));
    escreve_nome(&lugar, jogador, cor_texto);
    uvria_letra valor[256], titulo[256];
    int32_t id = escolhe_numero(valor, jogador);
    if (id < 0) return;
    uint32_t preto = uvria_XGSColour_AddPercentileAlpha(0xff000000, lugar.alfa_estat);
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(preto, 0);
    uvria_xsnprintf(titulo, 256, u"%s", uvria_FTSstring(id));
    uvria_FESU_Capitalize(titulo, titulo, 256);
    uvria_XGSFont_PrintfUnicode(lugar.x_estat, lugar.y_estat + 1.0f, u"%s       %s", titulo, valor);
}
