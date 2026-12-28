/* Aviso de substituição: quem sai e quem entra, em três faixas que entram animadas. */
#include "uvria_CHudComponent.h"
#include "uvria_CTeam.h"
#include "uvria_FTS2D.h"
#include "uvria_pontos.h"

typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uint8_t desconhecido_4a30[0x8aab - 0x4a30 + UVRIA_PONTEIROS(52)];
    uint8_t lado;                       /* 0x8aab */
} uvria_TGame_troca_14;
UVRIA_LAYOUT32(uvria_TGame_troca_14, lado, 0x8aab);
typedef struct { uvria_letra *texto; } uvria_NomeTroca_14;
enum { UVRIA_NOME_TROCA = 128 };

UVRIA_JOGO(tGame) extern uvria_TGame_troca_14 uvria_tGame;
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_Imagem_2d *imagem, int32_t time, bool grande, int32_t a, int32_t b, int32_t c);

typedef struct {
    uvria_TRect titulo, sai, entra;     /* as três faixas */
    uvria_TRect texto, nomes_sai, nomes_entra;
    float alfa_titulo, alfa_sai, alfa_entra;
    float y_escudo;
} uvria_AvisoTroca_14;

UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
static void arruma(uvria_AvisoTroca_14 *a)
{
    float w = uvria_CContext_s_fViewportWidth, y = uvria_CContext_s_fViewportHeight + -60.0f + -40.0f;
    a->titulo = (uvria_TRect){ 0.0f, y, w, 22.0f };
    a->sai = (uvria_TRect){ 0.0f, y + 22.0f, w, 22.0f };
    a->entra = (uvria_TRect){ 0.0f, a->sai.y + 22.0f, w, 22.0f };
    a->texto = a->titulo;
    a->nomes_sai = a->sai;
    a->nomes_entra = a->entra;
    a->alfa_titulo = a->alfa_sai = a->alfa_entra = 1.0f;
    a->y_escudo = y + 11.0f + -19.0f;
}

UVRIA_JOGO(_ZN15CHudTransitions13CubicOutAlphaEf) extern float uvria_CHudTransitions_CubicOutAlpha(float t);
UVRIA_JOGO(_ZN15CHudTransitions18GetProgressPercentEfff) extern float uvria_CHudTransitions_GetProgressPercent(float inicio, float fim, float atual);
UVRIA_JOGO(_ZN13CHudComponent23GetTransitionPercentageEv) extern float uvria_CHudComponent_GetTransitionPercentage(const uvria_CHudComponent *este);
static float alfa_entre(const uvria_CHudComponent *este, float inicio, float fim)
{
    return uvria_CHudTransitions_CubicOutAlpha(uvria_CHudTransitions_GetProgressPercent(inicio, fim, uvria_CHudComponent_GetTransitionPercentage(este)));
}

UVRIA_JOGO(_ZN15CHudTransitions16ExpandFromMiddleE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromMiddle(uvria_TRect destino,float inicio,float fim,float atual);
UVRIA_JOGO(_ZN15CHudTransitions13MoveInFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_MoveInFromTop(uvria_TRect destino, float inicio, float fim, float atual);
UVRIA_JOGO(_ZN15CHudTransitions13ExpandFromTopE5TRectfff) extern uvria_TRect uvria_CHudTransitions_ExpandFromTop(uvria_TRect destino, float inicio, float fim, float atual);
static void anima(const uvria_CHudComponent *este, uvria_AvisoTroca_14 *a)
{
    a->titulo = uvria_CHudTransitions_ExpandFromMiddle(a->titulo, 0.0f, 0.5f, uvria_CHudComponent_GetTransitionPercentage(este));
    a->texto = uvria_CHudTransitions_MoveInFromTop(a->texto, 0.0f, 0.5f, uvria_CHudComponent_GetTransitionPercentage(este));
    a->sai = uvria_CHudTransitions_ExpandFromMiddle(a->sai, 0.0f, 0.5f, uvria_CHudComponent_GetTransitionPercentage(este));
    a->sai = uvria_CHudTransitions_ExpandFromTop(a->sai, 0.0f, 0.4f, uvria_CHudComponent_GetTransitionPercentage(este));
    a->entra = uvria_CHudTransitions_ExpandFromTop(a->entra, 0.45f, 0.85f, uvria_CHudComponent_GetTransitionPercentage(este));
    a->alfa_titulo = alfa_entre(este, 0.3f, 0.5f);
    a->alfa_sai = alfa_entre(este, 0.1f, 0.5f);
    a->alfa_entra = alfa_entre(este, 0.55f, 0.95f);
    a->nomes_sai = uvria_CHudTransitions_MoveInFromTop(a->nomes_sai, 0.0f, 0.4f, uvria_CHudComponent_GetTransitionPercentage(este));
    a->nomes_entra = uvria_CHudTransitions_MoveInFromTop(a->nomes_entra, 0.45f, 0.85f, uvria_CHudComponent_GetTransitionPercentage(este));
}

UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float,float,float,float,uint32_t,bool,float,int32_t,float,bool,uint32_t);
static void desenha_faixa(const uvria_TRect *r, float altura, uint32_t cor)
{
    uvria_FEBU_RoundedBox_coordenadas(r->x, r->y, r->largura, altura, cor, true, 0.0f, 15, 1.0f, false, 0xff000000);
}

UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_ZN13CHudComponent13GetTeamColourEi) extern uint32_t uvria_CHudComponent_GetTeamColour(int32_t lado);
UVRIA_JOGO(_ZN13CHudComponent23GetBestTextTeamColourBWEii) extern uint32_t uvria_CHudComponent_GetBestTextTeamColourBW(int32_t time,int32_t uniforme);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t,float);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(const uvria_Imagem_2d *imagem,float x,float y,float w,float h,uint32_t cor);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino, const uvria_letra *texto, int32_t capacidade);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
static void desenha_titulo(const uvria_AvisoTroca_14 *a, int32_t time)
{
    uvria_Imagem_2d escudo;
    uvria_letra texto[256];
    uint32_t escura = uvria_XMixCol(uvria_CHudComponent_GetTeamColour(uvria_tGame.lado ^ time), 0xff000000, 0.2f);
    uint32_t clara = uvria_XMixCol(escura, 0xffffffff, 0.18f);
    uint32_t cor_texto = uvria_CHudComponent_GetBestTextTeamColourBW(uvria_tGame.lado ^ time, -1);
    uvria_FETU_GetTeamLogo(&escudo, uvria_tGame.times[time].id, false, -1, -2, 3);
    uint32_t cor_escudo = uvria_XGSColour_AddPercentileAlpha(0xffffffff, a->alfa_titulo);
    desenha_faixa(&a->sai, a->sai.altura, uvria_XGSColour_AddPercentileAlpha(0xffffffff, 0.6f));
    desenha_faixa(&a->entra, a->entra.altura, uvria_XGSColour_AddPercentileAlpha(0xffa0a0a0, 0.6f));
    desenha_faixa(&a->titulo, a->titulo.altura, escura);
    desenha_faixa(&a->titulo, a->titulo.altura * 0.5f, clara);
    uvria_FTS2D_DrawTexScaleCol_imagem(&escudo, 30.0f, a->y_escudo, 38.0f, 38.0f, cor_escudo);
    uvria_XGSFont_SetAlign(2);
    uvria_FESU_SetFont(2);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cor_texto, a->alfa_titulo), 0);
    uvria_FESU_Capitalize(texto, uvria_FTSstring(0x109), 256);
    uvria_XGSFont_PrintfUnicode(a->texto.x + a->texto.largura * 0.5f, a->texto.y + 4.0f, u"%s", texto);
}

UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
static void solta(uvria_NomeTroca_14 *nomes, int32_t i)
{
    if (nomes[i].texto) uvria_apaga_vetor(nomes[i].texto);
}

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
static uvria_letra *novo_nome(void)
{
    return uvria_novo_vetor(UVRIA_NOME_TROCA * sizeof(uvria_letra), 0, 0);
}

UVRIA_JOGO(_Z17SUB_GetSubPlayersiiRiS_) extern bool uvria_SUB_GetSubPlayers(int time,int indice,int *sai,int *entra);
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfoByID(const uvria_CTeam *este, int id);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, uvria_TPlayerInfo *jogador, float largura);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
/* Lê os nomes de cada troca e soma as larguras. Falso quando falta uma delas. */
static bool junta_nomes(int32_t time, int32_t quantas, uvria_NomeTroca_14 *saem, uvria_NomeTroca_14 *entram, float *largura_sai, float *largura_entra)
{
    float soma_sai = (float)(quantas - 1) * 12.0f, soma_entra = soma_sai;
    const uvria_CTeam *equipe = &uvria_tGame.times[time];
    for (int32_t i = 0; i < quantas; ++i) {
        int sai, entra;
        if (!uvria_SUB_GetSubPlayers(time, i, &sai, &entra)) return false;
        saem[i].texto = novo_nome();
        entram[i].texto = novo_nome();
        uvria_TPlayerInfo *um = uvria_CTeam_GetPlayerInfoByID(equipe, sai), *outro = uvria_CTeam_GetPlayerInfoByID(equipe, entra);
        uvria_FESU_GetPlayerName(saem[i].texto, um, uvria_CContext_s_fViewportWidth);
        uvria_FESU_GetPlayerName(entram[i].texto, outro, uvria_CContext_s_fViewportWidth);
        soma_sai += uvria_XGSFont_GetUnicodeTextDimensions(saem[i].texto).x + 15.0f + 3.0f;
        soma_entra += uvria_XGSFont_GetUnicodeTextDimensions(entram[i].texto).x + 15.0f + 3.0f;
    }
    *largura_sai = soma_sai;
    *largura_entra = soma_entra;
    return true;
}

static void desenha_quadrado(float x, float y, uint32_t cor)
{
    uvria_FEBU_RoundedBox_coordenadas(x, y, 15.0f, 15.0f, cor, true, 0.0f, 15, 1.0f, false, 0xff000000);
}

static void desenha_seta(uvria_Imagem_2d *seta, float x, float y, float alfa)
{
    uvria_FTS2D_DrawTexScaleCol_imagem(seta, x + 3.0f, y + 3.0f, 9.0f, 9.0f, uvria_XGSColour_AddPercentileAlpha(0xff303030, alfa));
}

static void escreve_nome(const uvria_letra *nome, float x, float y, uint32_t cor, float alfa)
{
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(cor, alfa), 0);
    uvria_XGSFont_PrintfUnicode(x + 15.0f + 3.0f, y + 1.0f, u"%s", nome);
}

UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_Imagem_2d *imagem,const char *nome,bool a,int32_t indice,bool b,bool c);
static void desenha_nomes(const uvria_AvisoTroca_14 *a, int32_t quantas, uvria_NomeTroca_14 *saem, uvria_NomeTroca_14 *entram, float largura_sai, float largura_entra)
{
    float x_sai = a->nomes_sai.x + (a->nomes_sai.largura - largura_sai) * 0.5f, y_sai = a->nomes_sai.y + 3.0f;
    float x_entra = a->nomes_entra.x + (a->nomes_entra.largura - largura_entra) * 0.5f, y_entra = a->nomes_entra.y + 3.0f;
    uint32_t cor_sai = 0xe6293b | (uint32_t)(int32_t)(a->alfa_sai * 255.0f) << 24;
    uint32_t cor_entra = 0x3be629 | (uint32_t)(int32_t)(a->alfa_entra * 255.0f) << 24;
    for (int32_t i = 0; i < quantas; ++i) {
        uvria_Imagem_2d fora, dentro;
        float passo_sai = uvria_XGSFont_GetUnicodeTextDimensions(saem[i].texto).x + 12.0f + 15.0f + 3.0f;
        float passo_entra = uvria_XGSFont_GetUnicodeTextDimensions(entram[i].texto).x + 12.0f + 15.0f + 3.0f;
        desenha_quadrado(x_sai, y_sai, cor_sai);
        desenha_quadrado(x_entra, y_entra, cor_entra);
        uvria_FETU_GetImage(&fora, "sub_off_arrow.png", false, -1, false, false);
        uvria_FETU_GetImage(&dentro, "sub_on_arrow.png", false, -1, false, false);
        desenha_seta(&fora, x_sai, y_sai, a->alfa_sai);
        desenha_seta(&dentro, x_entra, y_entra, a->alfa_entra);
        escreve_nome(saem[i].texto, x_sai, y_sai, 0xff242424, a->alfa_sai);
        escreve_nome(entram[i].texto, x_entra, y_entra, 0xffffffff, a->alfa_entra);
        solta(saem, i);
        solta(entram, i);
        x_sai += passo_sai;
        x_entra += passo_entra;
    }
}

UVRIA_JOGO(_Z26SUB_GetFirstPendingSubTeamv) extern int uvria_SUB_GetFirstPendingSubTeam(void);
UVRIA_JOGO(_Z20SUB_PendingSubsCounti) extern int uvria_SUB_PendingSubsCount(int time);
/* _ZN20CHudCompSubstitution6RenderEv @00287ac8
 * versão segura: nomes e título não servem de formato.

 *        ret(uvria_CTeam_GetPlayerInfoByID)=! ret(uvria_FTSstring)=texto:Troca|Muda ret(uvria_CHudTransitions_CubicOutAlpha)=0.0..1.0 */
void uvria_CHudCompSubstitution_Render(uvria_CHudComponent *este)
{
    if (este->estado < UVRIA_HUD_ENTRANDO || este->estado > UVRIA_HUD_SAINDO) return;
    int32_t time = uvria_SUB_GetFirstPendingSubTeam();
    if (time < 0) return;
    int32_t quantas = uvria_SUB_PendingSubsCount(time);
    if (quantas < 1) return;
    uvria_AvisoTroca_14 a;
    arruma(&a);
    if (este->estado == UVRIA_HUD_ENTRANDO) anima(este, &a);
    desenha_titulo(&a, time);

    float largura_sai, largura_entra;
    uvria_NomeTroca_14 *saem = uvria_novo_vetor((uint32_t)quantas * sizeof *saem, 0, 0);
    uvria_NomeTroca_14 *entram = uvria_novo_vetor((uint32_t)quantas * sizeof *entram, 0, 0);
    for (int32_t i = 0; i < quantas; ++i) saem[i].texto = NULL;
    for (int32_t i = 0; i < quantas; ++i) entram[i].texto = NULL;
    if (junta_nomes(time, quantas, saem, entram, &largura_sai, &largura_entra)) {
        desenha_nomes(&a, quantas, saem, entram, largura_sai, largura_entra);
    } else {
        for (int32_t i = 0; i < quantas; ++i) {
            solta(saem, i);
            solta(entram, i);
        }
    }
    if (saem) uvria_apaga_vetor(saem);
    if (entram) uvria_apaga_vetor(entram);
}
