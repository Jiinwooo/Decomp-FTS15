/* Campo tático: posição de cada atleta na formação e desenho com nome, nota, cartões e trocas. */
#include "uvria_CFEPitch_14.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"

enum { UVRIA_LUGARES = 11, UVRIA_FORMACOES = 20, UVRIA_MAX_EXPULSOS = 5 };
typedef struct {
    int32_t defesas, meias, atacantes, desconhecido_c;
    int32_t nivel[11];                  /* 0x10: a altura de cada um dentro da linha */
} uvria_Formacao_14;
UVRIA_TAMANHO_FIXO(uvria_Formacao_14, 0x3c);
typedef struct { uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)]; bool em_partida; } uvria_TGame_campo_14;

UVRIA_JOGO(FS_iFormationInfo) extern const uvria_Formacao_14 uvria_FS_formacoes[21];
UVRIA_JOGO(FS_iFormationPlayerPos) extern const int32_t uvria_FS_iFormationPlayerPos[20][11];
UVRIA_JOGO(tGame) extern uvria_TGame_campo_14 uvria_tGame;
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_Imagem_2d *imagem, float x, float y, float largura, float altura);

/* Conta os vizinhos de linha com o mesmo nível e diz a posição do atleta entre eles. */
static int32_t conta_nivel(const uvria_Formacao_14 *f, int32_t indice, int32_t *ordem, int32_t quantos)
{
    int32_t conta = 0, primeiro = indice - *ordem;
    for (int32_t k = primeiro; k < primeiro + quantos && k < UVRIA_LUGARES; ++k) {
        if (f->nivel[k] != f->nivel[indice]) continue;
        if (k == indice) *ordem = conta;
        ++conta;
    }
    return conta;
}

UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
/* _ZN8CFEPitch18GetFormationTPointEiiffi @001fcbc0
 * trecho morto 0x1fcd78..0x1fcda0: a terceira linha só é escolhida quando defesas + meias < indice, então a pergunta repetida nunca falha.
 * guarda: atleta fora dos onze ou formação negativa.
*/
uvria_CXGSVector32x2 uvria_CFEPitch_GetFormationTPoint(int32_t formacao, int32_t indice, float largura, float altura, int32_t mentalidade)
{
    uvria_CXGSVector32x2 ponto;
    if (indice <= 0 || indice >= UVRIA_LUGARES) {       /* o goleiro */
        ponto.x = largura * 0.5f;
        ponto.y = altura * 8.0f / 10.0f;
        return ponto;
    }
    if (formacao >= UVRIA_FORMACOES || formacao < 0) formacao = 0;
    const uvria_Formacao_14 *f = &uvria_FS_formacoes[formacao];
    int32_t zona = uvria_FS_iFormationPlayerPos[formacao][indice];
    int32_t ordem = indice - 1, quantos;
    if (indice > f->defesas + f->meias) {
        ponto.y = altura * 5.0f / 24.0f;
        ordem -= f->defesas + f->meias;
        quantos = f->atacantes;
    } else if (indice > f->defesas) {
        ponto.y = altura * 0.5f;
        ordem -= f->defesas;
        quantos = f->meias;
    } else {
        ponto.y = altura * 9.0f / 12.0f;
        quantos = f->defesas;
    }
    int32_t conta = conta_nivel(f, indice, &ordem, quantos);
    int32_t passo = (int32_t)(altura / 20.0f);
    float divisao = largura / (float)conta, minimo = largura * 0.18f, maximo = largura * 0.35f;
    float espaco = uvria_XMATH_ClampFloat(divisao, minimo, maximo);
    switch (zona) {
    case 1: case 2: case 3: case 4: ponto.y = ponto.y - (float)passo; break;
    case 8: if (conta >= 2) espaco = uvria_XMATH_ClampFloat(espaco * 0.6f, minimo, maximo); break;
    case 14: case 15: case 18: if (conta >= 2) espaco = uvria_XMATH_ClampFloat(espaco * 1.2f, minimo, divisao); break;
    case 16: case 17: espaco = uvria_XMATH_ClampFloat(espaco * 1.8f, minimo, divisao); break;
    }
    ponto.x = espaco * 0.5f + ((float)ordem * espaco + (largura * 0.5f - (float)conta * espaco * 0.5f));
    ponto.y = ponto.y + (float)((1 - mentalidade / 50) * passo) - (float)(f->nivel[indice] * passo);
    if (largura > altura) ponto.y = uvria_XMATH_ClampFloat(ponto.y + -10.0f, 10.0f, altura * 0.8f);
    return ponto;
}

typedef struct {
    float alfa;
    uint32_t branco;
    int32_t formacao, defesas, meias, atacantes;
    int32_t na_defesa, no_meio, sairam; /* quantos de cada já desenhados */
    int32_t expulsos[UVRIA_MAX_EXPULSOS];
    uvria_letra texto[128];
} uvria_Desenho_campo_14;
typedef struct {
    int32_t indice, vizinhos;           /* vizinhos: quantos dividem a largura do nome */
    uvria_TPlayerInfo *jogador;
    float x, y, tamanho, largura_campo;
    bool saiu, no_meio, destaque;
    uint32_t cor;
} uvria_Atleta_campo_14;

UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *este);
static uvria_CXGSVector32x2 canto(const uvria_CFEPitch_14 *este)
{
    uvria_CXGSVector32x2 p;
    p.x = uvria_CFEComponent_GetDrawX(&este->peca);
    p.y = uvria_CFEComponent_GetDrawY(&este->peca);
    return p;
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z24FTS2D_DrawTexScaleColRotP6TImageffffjfff) extern void uvria_FTS2D_DrawTexScaleColRot_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor,float angulo,float px,float py);
UVRIA_JOGO(_Z14FEBU_DrawPitchffffjj) extern void uvria_FEBU_DrawPitch(float x,float y,float w,float h,uint32_t fundo,uint32_t linha);
static void desenha_gramado(uvria_CFEPitch_14 *este, const uvria_Desenho_campo_14 *d, uvria_CXGSVector32x2 p, uint32_t apagado)
{
    if (!este->compacto) {
        uvria_Imagem_2d radar;
        uvria_FETU_GetImage(&radar, "data/hud/HUD_Radar.png", false, -1, false, false);
        if (!este->compacto) {
            bool deitado = este->deitado;
            float largura = uvria_CFEComponent_GetDrawW(&este->peca), altura = uvria_CFEComponent_GetDrawH(&este->peca);
            if (deitado) uvria_FTS2D_DrawTexScaleCol_imagem(&radar, p.x, p.y, largura, altura, apagado);
            else uvria_FTS2D_DrawTexScaleColRot_imagem(&radar, p.x, p.y, largura, altura, d->branco, 1.57079637f, -1.0f, -1.0f);
            return;
        }
    }
    float largura = uvria_CFEComponent_GetDrawW(&este->peca);
    uvria_FEBU_DrawPitch(p.x, p.y, largura, uvria_CFEComponent_GetDrawH(&este->peca), d->branco, 0xffa0a0a0);
}

/* Quem levou vermelho não aparece. */
static void junta_expulsos(const uvria_CFEPitch_14 *este, const uvria_CTeam *time, int32_t *expulsos)
{
    for (int32_t i = 0; i < UVRIA_MAX_EXPULSOS; ++i) expulsos[i] = -1;
    if (!este->esconde_expulsos || !uvria_tGame.em_partida) return;
    int32_t total = 0;
    for (int32_t i = 0; i < UVRIA_LUGARES && total < UVRIA_MAX_EXPULSOS; ++i) {
        const uvria_TPlayerInfo *jogador = &time->jogadores[i];
        if (jogador->desconhecido_6c[2] == 2) expulsos[total++] = jogador->id;
    }
}

static bool expulso(const uvria_Desenho_campo_14 *d, int32_t id)
{
    for (int32_t i = 0; i < UVRIA_MAX_EXPULSOS; ++i) if (id == d->expulsos[i]) return true;
    return false;
}

static void acha_lugar(uvria_CFEPitch_14 *este, const uvria_Desenho_campo_14 *d, uvria_Atleta_campo_14 *a, uvria_CXGSVector32x2 p, int32_t mentalidade)
{
    if (este->deitado) {
        float altura = uvria_CFEComponent_GetDrawH(&este->peca), largura = uvria_CFEComponent_GetDrawW(&este->peca);
        uvria_CXGSVector32x2 lugar = uvria_CFEPitch_GetFormationTPoint(d->formacao, a->indice, altura, largura, mentalidade);
        a->x = p.x + (uvria_CFEComponent_GetDrawW(&este->peca) - lugar.y);
        a->y = p.y + lugar.x;
    } else {
        float largura = uvria_CFEComponent_GetDrawW(&este->peca), altura = uvria_CFEComponent_GetDrawH(&este->peca);
        uvria_CXGSVector32x2 lugar = uvria_CFEPitch_GetFormationTPoint(d->formacao, a->indice, largura, altura, -1);
        a->x = p.x + lugar.x;
        a->y = p.y + lugar.y;
    }
}

UVRIA_JOGO(_Z23PU_GetGeneralPosFromPosi) extern int32_t uvria_PU_GetGeneralPosFromPos(int32_t posicao);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
/* Cor pela posição e quantos dividem a linha com ele. */
static void classifica(uvria_Desenho_campo_14 *d, uvria_Atleta_campo_14 *a)
{
    static const uint32_t cores[] = { 0xff3264ff, 0xff10c864, 0xffffc832 };
    int32_t i = a->indice, posicao = i < UVRIA_LUGARES ? uvria_PU_GetGeneralPosFromPos(uvria_FS_iFormationPlayerPos[d->formacao][i]) : a->jogador->setor;
    bool na_defesa = i > 0 && i <= d->defesas;
    int32_t linha = 0;
    a->no_meio = i > d->defesas && i <= d->defesas + d->meias;
    if (!a->saiu && na_defesa) {
        linha = d->defesas;
        ++d->na_defesa;
    } else if (!a->saiu && a->no_meio) {
        linha = d->meias;
        ++d->no_meio;
    }
    a->cor = uvria_XGSColour_AddPercentileAlpha((uint8_t)posicao <= 2 ? cores[(uint8_t)posicao] : 0xffff323c, d->alfa);
    a->vizinhos = 0;
    if (posicao >= 0 && posicao <= 2) a->vizinhos = linha ? linha : 1;
    else if (posicao == 3) a->vizinhos = linha ? linha : d->atacantes;
}

UVRIA_JOGO(_ZN15CTeamManagement10GetTacticsEv) extern uvria_CTeamTactics *uvria_CTeamManagement_GetTactics(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
/* Os substituídos vão para uma coluna ao lado; o goleiro tem lugar fixo. */
static void corrige_lugar(uvria_CFEPitch_14 *este, uvria_Desenho_campo_14 *d, uvria_Atleta_campo_14 *a)
{
    const uvria_CFEComponent *peca = &este->peca;
    a->largura_campo = uvria_CFEComponent_GetDrawW(peca);
    float altura = uvria_CFEComponent_GetDrawH(peca);
    if (este->deitado) {
        a->tamanho = altura / 14.0f;
    } else {
        a->tamanho = a->largura_campo / 20.0f;
        if (!(a->tamanho < 18.0f)) a->tamanho = 18.0f;
    }
    if (a->saiu) {
        uvria_CXGSVector32x2 p = canto(este);
        float terco = uvria_CFEComponent_GetDrawH(peca) / 3.0f;
        float passo = uvria_CFEComponent_GetDrawH(peca) / 6.0f;
        a->x = p.x + -25.0f;
        a->y = p.y + terco + (float)d->sairam * passo;
        ++d->sairam;
    }
    if (a->indice == 0) {
        float y = uvria_CFEComponent_GetDrawY(peca), h = uvria_CFEComponent_GetDrawH(peca);
        float x = uvria_CFEComponent_GetDrawX(peca);
        if (este->deitado) {
            a->y = y + h * 0.5f;
            a->x = x + 5.0f;
        } else {
            a->y = y + h + -27.0f;
            a->x = x + uvria_CFEComponent_GetDrawW(peca) * 0.5f;
        }
    } else if (este->deitado && !a->saiu) {
        int8_t tatica = (int8_t)uvria_CTeamManagement_GetTactics(uvria_CTeam_GetTeamMan(este->time))->estilo;
        if (tatica == 2) a->x += 8.0f;
        else if (tatica == 0) a->x += -8.0f;
    }
}

static bool tem_destaque(const uvria_CFEPitch_14 *este, int32_t i)
{
    return i < UVRIA_LUGARES && este->mostrar_destaques && este->destaques[i];
}

UVRIA_JOGO(_Z14FEBU_RatingBoxffffj) extern void uvria_FEBU_RatingBox(float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
static void desenha_marca(uvria_CFEPitch_14 *este, const uvria_Atleta_campo_14 *a)
{
    float meio = a->tamanho * 0.5f, x = a->x - meio, y = a->y - meio;
    if (tem_destaque(este, a->indice)) uvria_FEBU_RatingBox(x + -1.0f, y + -1.0f, a->tamanho + 2.0f, a->tamanho + 2.0f, 0xffffffff);
    uint32_t cor = este->mostrar_estatisticas ? uvria_XMixCol(a->cor, 0xff000000, 0.1f) : a->cor;
    uvria_FEBU_RatingBox(x, y, a->tamanho, a->tamanho, cor);
    if (tem_destaque(este, a->indice)) {
        uvria_FTS2D_SetBlendAdditive();
        uvria_FEBU_RatingBox(x, y, a->tamanho, a->tamanho, 0xff444444);
        uvria_FTS2D_SetBlendModulate();
    }
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo *j);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void desenha_nota(uvria_Desenho_campo_14 *d, const uvria_Atleta_campo_14 *a)
{
    uvria_xsnprintf(d->texto, 128, u"%i", uvria_PU_GetPlayerRating_ficha(a->jogador));
    uvria_FESU_SetFontScaleForWidth(d->texto, (int32_t)(a->tamanho + -2.0f), -1.0f);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    float altura = uvria_XGSFont_GetUnicodeTextDimensions(d->texto).y;
    uvria_XGSFont_PrintfUnicode(a->x + 0.5f, a->y - altura * 0.5f, u"%s", d->texto);
}

static void pega_icone(uvria_Imagem_2d *imagem, const char *nome)
{
    uvria_FETU_GetImage(imagem, nome, false, -1, false, false);
}

UVRIA_JOGO(_Z18STAT_PlayerGetStatiP11TPlayerInfo15EPlayerGameStat) extern int uvria_STAT_PlayerGetStat(int time,uvria_TPlayerInfo *jogador,int tipo);
static void desenha_cartoes(uvria_CFEPitch_14 *este, const uvria_Atleta_campo_14 *a)
{
    uvria_Imagem_2d amarelo, vermelho;
    if (uvria_STAT_PlayerGetStat(este->lado, a->jogador, 0x12)) {
        pega_icone(&amarelo, "yellow_card.png");
        if (uvria_STAT_PlayerGetStat(este->lado, a->jogador, 0x13)) {
            pega_icone(&vermelho, "red_card.png");
            uvria_FTS2D_DrawTexScale_imagem(&amarelo, a->x + 4.0f, a->y + -6.0f, 15.0f, 15.0f);
            uvria_FTS2D_DrawTexScale_imagem(&vermelho, a->x + 6.0f, a->y + -8.0f, 15.0f, 15.0f);
        } else {
            uvria_FTS2D_DrawTexScale_imagem(&amarelo, a->x + 5.0f, a->y + -7.0f, 15.0f, 15.0f);
        }
    } else if (uvria_STAT_PlayerGetStat(este->lado, a->jogador, 0x13)) {
        pega_icone(&vermelho, "red_card.png");
        uvria_FTS2D_DrawTexScale_imagem(&vermelho, a->x + 5.0f, a->y + -7.0f, 15.0f, 15.0f);
    }
}

UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
UVRIA_JOGO(_Z18STAT_ManOfTheMatchRiS_) extern void uvria_STAT_ManOfTheMatch(int32_t *time,int32_t *jogador);
static void desenha_estatistica(uvria_CFEPitch_14 *este, uvria_Desenho_campo_14 *d, const uvria_Atleta_campo_14 *a)
{
    int32_t segunda = este->estatistica_secundaria;
    int32_t valor = uvria_STAT_PlayerGetStat(este->lado, a->jogador, este->estatistica);
    if (segunda != 23) valor += uvria_STAT_PlayerGetStat(este->lado, a->jogador, este->estatistica_secundaria);
    uvria_xsnprintf(d->texto, 128, u"%i", valor);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_CXGSVector32x2 tamanho = uvria_XGSFont_GetUnicodeTextDimensions(d->texto);
    uvria_XGSFont_PrintUnicode(a->x - tamanho.x * 0.5f, a->y - tamanho.y * 0.5f, d->texto);
    desenha_cartoes(este, a);
    int32_t time, craque;
    uvria_STAT_ManOfTheMatch(&time, &craque);
    if (este->lado == time && a->indice == craque) {
        uvria_Imagem_2d estrela;
        pega_icone(&estrela, "icon_star.png");
        uvria_FTS2D_DrawTexScale_imagem(&estrela, a->x + -20.0f, a->y + -5.0f, 10.0f, 10.0f);
    }
}

/* Com cinco no meio-campo os nomes se alternam: um embaixo, o seguinte em cima. */
static bool nome_em_cima(const uvria_Desenho_campo_14 *d)
{
    int32_t n = d->no_meio;
    if (d->formacao == 5 || d->formacao == 7) return n == 2 || n == 4;
    return d->formacao == 13 && (n == 1 || n == 5);
}

static int32_t largura_do_nome(const uvria_CFEPitch_14 *este, const uvria_Atleta_campo_14 *a)
{
    if (este->deitado) return 46;
    float partes = a->vizinhos == 6 ? 4.0f : (float)a->vizinhos;
    return partes > 0.0f ? (int32_t)(a->largura_campo * 3.0f * 0.25f / partes) : 0;
}

UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
static void desenha_nome(uvria_CFEPitch_14 *este, uvria_Desenho_campo_14 *d, const uvria_Atleta_campo_14 *a)
{
    uvria_CXGSVector32x2 tamanho;
    float x = a->x, y = a->tamanho * 0.5f + a->y + 2.0f;
    uvria_FESU_GetPlayerName(d->texto, a->jogador, 128.0f);
    uvria_FESU_SetFont(0);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFontScale(1.0f, 1.0f);
    if (!este->deitado && a->no_meio && d->meias == 5) {
        uvria_FESU_SetFontScaleForWidth(d->texto, 110, -1.0f);
        tamanho = uvria_XGSFont_GetUnicodeTextDimensions(d->texto);
        if (nome_em_cima(d)) y = a->y - a->tamanho * 0.5f - tamanho.y + -2.0f;
    } else {
        uvria_FESU_SetFontScaleForWidth(d->texto, largura_do_nome(este, a), -1.0f);
        tamanho = uvria_XGSFont_GetUnicodeTextDimensions(d->texto);
    }
    uint8_t troca = a->jogador->substituicao;
    if (a->saiu) {
        uvria_FESU_SetFontScaleForWidth(d->texto, 40, -1.0f);
        uvria_XGSFont_SetColour(d->branco, 0);
        x += -3.0f;
        uvria_XGSFont_PrintfUnicode(x, y, u"%s", d->texto);
        tamanho = uvria_XGSFont_GetUnicodeTextDimensions(d->texto);
        uvria_FESU_SetFontScale(1.0f, -1.0f);
    } else {
        if (((troca & 0x14) == 4 || (troca & 0x18) == 8) && este->substituicoes) x += -3.0f;
        uvria_XGSFont_SetColour(d->branco, 0);
        uvria_XGSFont_PrintfUnicode(x, y, u"%s", d->texto);
    }
    troca = a->jogador->substituicao;
    if (!este->substituicoes) return;
    uvria_Imagem_2d seta;
    if ((troca & 0x14) == 4) pega_icone(&seta, "sub_on_arrow.png");
    else if ((troca & 0x18) == 8) pega_icone(&seta, "sub_off_arrow.png");
    else return;
    uvria_FTS2D_DrawTexScale_imagem(&seta, x + tamanho.x * 0.5f + 2.0f, y + 2.0f, 6.0f, 6.0f);
}

UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent25Scroller_RenderWrapCopiesEv) extern void uvria_CFEComponent_Scroller_RenderWrapCopies(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfoByID(const uvria_CTeam *este, int id);
UVRIA_JOGO(_ZN5CTeam11GetPlayerIDEi) extern int uvria_CTeam_GetPlayerID(const uvria_CTeam *este, int32_t lugar);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN8CFEPitch6RenderEv @001fbab8
 * versão segura: a lista de expulsos para em cinco; nomes não servem de formato.
 * guarda: formação fora da tabela; nome sem vizinhos na linha fica sem largura.
 * trecho morto 0x1fc828..0x1fc844: só entraria um defensor, mas ali o atleta já é do meio-campo.

 *        ret(uvria_CFEComponent_IsOnScreen)=0,1,1,1,1,1,1,1 ret(uvria_CTeam_GetPlayerInfoByID)=! ret(uvria_CTeam_GetPlayerInfoByID.substituicao)=0,4,8,12,16,20,24 ret(uvria_CTeam_GetPlayerInfoByID.setor)=0..3
 *        ret(uvria_PU_GetGeneralPosFromPos)=0..3 ret(uvria_CTeam_GetTeamMan)=! ret(uvria_CTeamManagement_GetTactics)=! ret(uvria_CFEComponent_GetDrawW)=100.0..500.0 ret(uvria_CFEComponent_GetDrawH)=100.0..500.0
 *        ret(uvria_STAT_PlayerGetStat)=0,1,3 este.estatistica_secundaria=0,23 uvria_FESU_GetPlayerName.saida=texto:Bola|Gol este.lado=0,1 uvria_STAT_ManOfTheMatch.time=0,1 uvria_STAT_ManOfTheMatch.jogador=0..10
 *        trecho_morto=0x1fc828..0x1fc844 */
void uvria_CFEPitch_Render(uvria_CFEPitch_14 *este)
{
    if (!uvria_CFEComponent_IsOnScreen(&este->peca)) return;
    uvria_CFEComponent_Scroller_RenderWrapCopies(&este->peca);
    uvria_Desenho_campo_14 d;
    uvria_CXGSVector32x2 p = canto(este);
    d.alfa = uvria_CFEComponent_s_fAlpha_General;
    uvria_XGSColour_AddPercentileAlpha(0xffff323c, d.alfa);
    d.branco = uvria_XGSColour_AddPercentileAlpha(0xffffffff, d.alfa);
    uint32_t apagado = uvria_XGSColour_AddPercentileAlpha(0x96ffffff, d.alfa);
    desenha_gramado(este, &d, p, apagado);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(1);

    const uvria_CTeam *time = este->time;
    int32_t total = time->total_jogadores, mentalidade = time->estilo;
    d.formacao = time->formacao;
    junta_expulsos(este, time, d.expulsos);
    if (total < UVRIA_LUGARES || d.formacao >= UVRIA_FORMACOES) return;
    if (!este->substituicoes) total = UVRIA_LUGARES;
    const uvria_Formacao_14 *f = &uvria_FS_formacoes[d.formacao];
    d.defesas = f->defesas;
    d.meias = f->meias;
    d.atacantes = f->atacantes;
    d.na_defesa = d.no_meio = d.sairam = 0;
    for (int32_t i = 0; i < total; ++i) {
        uvria_Atleta_campo_14 a;
        a.indice = i;
        a.x = a.y = 0.0f;
        a.jogador = uvria_CTeam_GetPlayerInfoByID(este->time, uvria_CTeam_GetPlayerID(este->time, i));
        a.saiu = (a.jogador->substituicao & 0x18) == 8 && este->substituicoes;
        if (i >= UVRIA_LUGARES && !a.saiu) continue;
        uvria_FESU_SetFontScale(1.0f, -1.0f);
        if (expulso(&d, a.jogador->id)) continue;
        uvria_PU_GetPlayerRating_ficha(a.jogador);
        if (!a.saiu) acha_lugar(este, &d, &a, p, mentalidade);
        classifica(&d, &a);
        corrige_lugar(este, &d, &a);
        desenha_marca(este, &a);
        if (este->mostrar_nota) desenha_nota(&d, &a);
        if (este->mostrar_estatisticas) desenha_estatistica(este, &d, &a);
        if (este->mostrar_nome) desenha_nome(este, &d, &a);
    }
}
