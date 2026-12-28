/* Tabela de jogadores da escalação: montagem, toque e desenho. */
#include "uvria_CFETable_15.h"
#include "uvria_FTS2D.h"

typedef struct {                /* o que cada linha mostra do jogador */
    int32_t nota, posicao_geral, posicao;
    float condicao;
    bool trocado, expulso, lesionado, amarelo, amarelo_e_vermelho, saiu, a_venda, fim_de_contrato, emprestado;
    uint8_t desconhecido_19[3];
} uvria_LinhaJogador_15;
UVRIA_TAMANHO32(uvria_LinhaJogador_15, 0x1c);

typedef struct { uint8_t desconhecido_0[0xb8 + UVRIA_PONTEIROS(8)]; uint32_t opcoes; } uvria_CFETeamTable_opcoes_15;
typedef struct { uint16_t id; } uvria_TPlayerInfo_id_15;

typedef struct {
    uvria_CFETable_15 base;
    uint8_t desconhecido_110[8];
    uvria_CFETeamTable_opcoes_15 *equipe;   /* a tela da escalação, dona desta tabela */
    int32_t categoria;                      /* 0 titulares, 1 banco, 2 reservas */
    uvria_LinhaJogador_15 *jogadores;
    uvria_letra titulo[128];
    uint8_t desconhecido_224[4];
    bool mostra_condicao, mostra_situacao;
    float toque_x, toque_y;
    uvria_TPoint secundaria;
    void *time;
} uvria_CFEPlayerTable_15;
UVRIA_LAYOUT32(uvria_CFEPlayerTable_15, equipe, 0x118);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_15, titulo, 0x124);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_15, mostra_condicao, 0x228);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_15, toque_x, 0x22c);
UVRIA_LAYOUT32(uvria_CFEPlayerTable_15, time, 0x23c);

typedef struct { void *base, *tipo; uvria_CFETable_vt_15 vt; } uvria_Tabela_CFEPlayerTable_15;
UVRIA_JOGO(_ZTV14CFEPlayerTable) extern const uvria_Tabela_CFEPlayerTable_15 uvria_vt_CFEPlayerTable;
UVRIA_JOGO(dado_00730afc) extern float uvria_CFEPlayerTable_fase_brilho;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN12CFETableCell6RenderEbbifbii) extern void uvria_CFETableCell_Render_detalhe(void *este, bool selecionada, bool marcada, int32_t seta, float escala, bool titulo, int32_t cor, int32_t fundo);
UVRIA_JOGO(_ZN8CFETable12GetCellIndexEii) extern int32_t uvria_CFETable_GetCellIndex(void *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN8CFETableC2Eii10EGroupTypeS0_P8CFEPanel) extern void *uvria_CFETable_cria(void *este, int32_t linhas, int32_t colunas, int32_t grupo, int32_t outro, void *painel);
UVRIA_JOGO(_ZN12CFETeamTable7GetTeamEv) extern void *uvria_CFETeamTable_GetTeam(void *este);
UVRIA_JOGO(_ZN8CFETable11SetColWidthEif) extern void uvria_CFETable_SetColWidth(void *este, int32_t coluna, float w);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CFETable17SetColTextYOffsetEif) extern void uvria_CFETable_SetColTextYOffset(void *este, int32_t coluna, float y);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *saida, const uvria_letra *entrada, int32_t maximo);
UVRIA_JOGO(_ZN8CFETable12SetRowHeightEif) extern void uvria_CFETable_SetRowHeight(void *tab, int32_t l, float altura);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x, float *y);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(void *este);
UVRIA_JOGO(_ZN12CFEComponent11InTouchRectEi) extern bool uvria_CFEComponent_InTouchRect(void *este, int32_t area);
UVRIA_JOGO(_ZN8CFETable12SetHighlightEii) extern void uvria_CFETable_SetHighlight(void *este, int32_t coluna, int32_t linha);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern bool uvria_CFEComponent_Scroller_Process_Component(void *este);
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(void *este);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN12CFEComponent16GetTouchPositionERfS0_) extern void uvria_CFEComponent_GetTouchPosition(void *este, float *x, float *y);
UVRIA_JOGO(_ZN12CFETeamTable17NewSelectionEventE16eFETeamTableTypeii) extern void uvria_CFETeamTable_NewSelectionEvent(void *este, int32_t tipo, int32_t indice, int32_t outro);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t id, float volume);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(void *este);
UVRIA_JOGO(_ZN8CContext22GetNativeXFromUniformXEf) extern float uvria_CContext_GetNativeXFromUniformX(float x);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_ZN8CContext22GetNativeYFromUniformYEf) extern float uvria_CContext_GetNativeYFromUniformY(float y);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_Z26XGS2D_EnableScissorTestingiiii) extern void uvria_XGS2D_EnableScissorTesting(int x, int y, int largura, int altura);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern void *uvria_CTeamManagement_GetLineup(void *e);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern void *uvria_CTeam_GetTeamMan(void *time);
UVRIA_JOGO(_ZN5CTeam17GetPlayerInfoByIDEi) extern uvria_TPlayerInfo_id_15 *uvria_CTeam_GetPlayerInfoByID(void *este, int32_t id);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int uvria_CTeamLineup_GetID(const void *e, int n);
UVRIA_JOGO(_ZN10CGameSetup23GetFixedPlayerControlIDEi) extern int32_t uvria_CGameSetup_GetFixedPlayerControlID(int32_t lado);
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int uvria_CMatchSetup_GetUserSide(int32_t jogador);
UVRIA_JOGO(_Z22FTS2D_SetBlendAdditivev) extern void uvria_FTS2D_SetBlendAdditive(void);
UVRIA_JOGO(_Z14FEBU_Highlightffffi) extern void uvria_FEBU_Highlight(float x, float y, float w, float h, int32_t cor);
UVRIA_JOGO(_Z22FTS2D_SetBlendModulatev) extern void uvria_FTS2D_SetBlendModulate(void);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN8CFETable19GetRowHighlightRectEi) extern uvria_TRect uvria_CFETable_GetRowHighlightRect(void *este, int32_t linha);
UVRIA_JOGO(_ZN12CFETableCell7IsEmptyEv) extern bool uvria_CFETableCell_IsEmpty(void *este);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a, uint32_t b, float t);
UVRIA_JOGO(_Z14FEBU_RatingBoxffffj) extern void uvria_FEBU_RatingBox(float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_ZN8CFEPitch25GetPlayerPosColourFromPosEh) extern uint32_t uvria_CFEPitch_GetPlayerPosColourFromPos(uint8_t setor);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float x, float y);
UVRIA_JOGO(_Z24XGSFont_PrintRotfUnicodefffffPKwz) extern void uvria_XGSFont_PrintRotfUnicode(float x, float y, float angulo, float origem_x, float origem_y, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z23FESU_GetPlayerPosStringi) extern const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao);
UVRIA_JOGO(_Z17FTS2D_DrawLineColffffjb) extern void uvria_FTS2D_DrawLineCol(float x, float y, float w, float h, uint32_t cor, bool opcao);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_ZN8CFETable14HasColumnTitleEv) extern bool uvria_CFETable_HasColumnTitle(void *este);
UVRIA_JOGO(_ZN8CFETable21RenderTitleBackgroundEv) extern void uvria_CFETable_RenderTitleBackground(void *este);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(void *este, void *rolagem, void *tela);
UVRIA_JOGO(_ZN14CFEPlayerTable20RefreshCellPositionsEv) extern void uvria_CFEPlayerTable_RefreshCellPositions(void *este);
UVRIA_JOGO(_Z27XGS2D_DisableScissorTestingv) extern void uvria_XGS2D_DisableScissorTesting(void);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino, const char *formato, ...);

static uvria_CFETableCell_15 *celula(uvria_CFEPlayerTable_15 *este, int32_t coluna, int32_t linha)
{
    return este->base.celulas[uvria_CFETable_GetCellIndex(este, coluna, linha)];
}

/* _ZN14CFEPlayerTableC2EP12CFETeamTableiiPKw10EGroupTypeS4_i @00201998
*/
uvria_CFEPlayerTable_15 *uvria_CFEPlayerTable_cria(uvria_CFEPlayerTable_15 *este, uvria_CFETeamTable_opcoes_15 *equipe, int32_t linhas, int32_t colunas, const uvria_letra *titulo, int32_t selecao, int32_t destaque, int32_t time)
{
    static const float largura[5] = { 0.08f, 0.13f, 0.11f, 0.52f, 0.16f };
    uvria_CFETable_cria(este, linhas, colunas, selecao, destaque, NULL);
    este->base.vt = &uvria_vt_CFEPlayerTable.vt;
    este->equipe = equipe;
    este->mostra_condicao = true;
    este->mostra_situacao = false;
    este->time = uvria_CFETeamTable_GetTeam(equipe);
    for (int32_t i = 0; i < 5; ++i) uvria_CFETable_SetColWidth(este, i, (uvria_CContext_s_fViewportWidth * 0.25f - 4.0f) * largura[i]);
    float w = uvria_CContext_s_fViewportWidth * 0.25f - 4.0f;
    este->base.vt->SetW(&este->base, w * largura[4] + (w * largura[3] + (w * largura[2] + (w * largura[0] + w * largura[1]))));
    uvria_CFETable_SetColTextYOffset(este, 0, -1.0f);
    uvria_CFETable_SetColTextYOffset(este, 2, -1.0f);
    este->jogadores = uvria_novo_vetor((uint32_t)linhas * (uint32_t)sizeof(uvria_LinhaJogador_15), 0, 0);
    memset(este->titulo, 0, sizeof este->titulo);
    for (int32_t i = 0; i < linhas; ++i) {
        uvria_LinhaJogador_15 *j = &este->jogadores[i];
        j->nota = -1;
        j->posicao = -1;
        j->condicao = 1.0f;
        j->trocado = j->expulso = j->lesionado = j->amarelo = j->amarelo_e_vermelho = j->saiu = false;
    }
    if (titulo && time != -1) {
        bool nome_curto = (este->equipe->opcoes & 0x10) != 0;
        const uvria_letra *nome = uvria_CDataBase_GetTeamName(time, 2, true, -1);
        uvria_xsnprintf(este->titulo, 128, u"%s %s", nome, nome_curto ? uvria_FTSstring(0x34b) : titulo);
    } else if (titulo) uvria_xstrlcpy(este->titulo, titulo, 128);
    uvria_FESU_Capitalize(este->titulo, este->titulo, 0x80);
    uvria_CFETable_SetRowHeight(este, -2, uvria_CContext_s_fViewportHeight * 0.0625f);
    return este;
}

/* o dedo está na parte visível? Só os reservas rolam */
static bool dedo_na_janela(uvria_CFEPlayerTable_15 *este)
{
    if (este->categoria != 2) return true;
    float x, y;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x, &y);
    uvria_CFETable_GetCellIndex(este, 0, -1);
    if (!este->base.rolagem) return true;
    float rolado = este->base.rolagem->desvio_y, topo = uvria_CFEComponent_GetDrawY(este) - rolado;
    return !(y < topo) && !(y > topo + este->base.rolagem->tocavel.altura);
}

/* realça a célula debaixo do dedo */
static void realca_tocada(uvria_CFEPlayerTable_15 *este, bool na_janela)
{
    for (int32_t c = 0; c < este->base.colunas - 1; ++c)
        for (int32_t l = 0; l < este->base.linhas; ++l) {
            uvria_CFETableCell_15 *z = celula(este, c, l);
            if (na_janela && uvria_CFEComponent_InTouchRect(z, 0)) { uvria_CFETable_SetHighlight(este, c, l); return; }
        }
    uvria_CFETable_SetHighlight(este, -3, -3);
}

/* _ZN14CFEPlayerTable7ProcessEv @00201dc4
*/
int32_t uvria_CFEPlayerTable_Process(uvria_CFEPlayerTable_15 *este)
{
    if (este->categoria == 2) uvria_CFEComponent_GetDrawY(este);
    uvria_CFEComponent_Scroller_Process_Component(este);
    if (uvria_CFEComponent_IsScrolling(este)) {
        if (uvria_CFETouchPointer_Released()) uvria_CFETable_SetHighlight(este, -1, -1);
        for (int32_t c = 0; c < este->base.colunas; ++c)
            for (int32_t l = 0; l < este->base.linhas; ++l) {
                int32_t i = uvria_CFETable_GetCellIndex(este, c, l);
                if (l != este->base.selecao.y && l != este->base.vt->GetSecondarySelection(&este->base).y) este->base.celulas[i]->realce = -1;
            }
        return 1;
    }
    bool na_janela = dedo_na_janela(este);
    if (uvria_CFETouchPointer_HeldDown()) {
        uvria_CFEComponent_GetTouchPosition(este, &este->toque_x, &este->toque_y);
        realca_tocada(este, na_janela);
    }
    if (!uvria_CFETouchPointer_Released()) return 0;
    float x, y;
    uvria_CFEComponent_GetTouchPosition(este, &x, &y);
    uvria_CFETable_SetHighlight(este, -3, -3);
    if (este->toque_x != x || este->toque_y != y) return 0;
    for (int32_t c = 0; c < este->base.colunas - 1; ++c)
        for (int32_t l = 0; l < este->base.linhas; ++l) {
            int32_t i = uvria_CFETable_GetCellIndex(este, c, l);
            uvria_CFEComponent *z = &este->base.celulas[i]->peca;
            z->vt->Process(z);
            if (na_janela && uvria_CFEComponent_InTouchRect(z, 0)) {
                uvria_CFETeamTable_NewSelectionEvent(este->equipe, este->categoria, l, c);
                uvria_SNDFE_PlaySFX(1, 1.0f);
                return 3;
            }
            este->base.celulas[i]->realce = -1;
        }
    return 0;
}

/* só desenha dentro da janela que rola */
static void recorta(uvria_CFEPlayerTable_15 *este)
{
    uvria_CFETableCell_15 *titulo = celula(este, 0, -1);
    float y = uvria_CFEComponent_GetDrawY(este), rolado = este->base.rolagem->desvio_y;
    float topo = (y - rolado) + uvria_CFEComponent_GetDrawH(titulo);
    int32_t x1 = (int32_t)uvria_CContext_GetNativeXFromUniformX(uvria_CFEComponent_GetDrawX(este) - 8.0f);
    int32_t y1 = (int32_t)uvria_CContext_GetNativeYFromUniformY(topo - 1.0f);
    float x = uvria_CFEComponent_GetDrawX(este);
    int32_t x2 = (int32_t)uvria_CContext_GetNativeXFromUniformX(x + uvria_CFEComponent_GetDrawW(este) + 12.0f);
    float fim = topo + este->base.rolagem->tocavel.altura;
    int32_t y2 = (int32_t)uvria_CContext_GetNativeYFromUniformY(fim - uvria_CFEComponent_GetDrawH(titulo));
    uvria_XGS2D_EnableScissorTesting(x1, y1, x2, y2);
}

/* No mestre da carreira de jogador, a linha dele pulsa em branco */
static void pulsa_jogador_fixo(uvria_CFEPlayerTable_15 *este, uvria_CFETableCell_15 *z, int32_t linha)
{
    if (este->categoria != 0 || (uvria_FE_eMode & ~4) != 8) return;
    void *escalacao = uvria_CTeamManagement_GetLineup(uvria_CTeam_GetTeamMan(este->time));
    uvria_TPlayerInfo_id_15 *jogador = uvria_CTeam_GetPlayerInfoByID(este->time, uvria_CTeamLineup_GetID(escalacao, linha));
    if (jogador->id != uvria_CGameSetup_GetFixedPlayerControlID(uvria_CMatchSetup_GetUserSide(0))) return;
    int32_t luz = (int32_t)(sinf(uvria_CFEPlayerTable_fase_brilho) * 50.0f + 50.0f);
    uint32_t cor = 0xff000000u | (uint32_t)luz << 16 | (uint32_t)luz << 8 | (uint32_t)(luz * 2 / 3);
    uvria_FTS2D_SetBlendAdditive();
    float x = uvria_CFEComponent_GetDrawX(este), y = uvria_CFEComponent_GetDrawY(z);
    float w = uvria_CFEComponent_GetDrawW(este), h = uvria_CFEComponent_GetDrawH(z);
    uvria_FEBU_Highlight(x, y, w, h, cor);
    uvria_FTS2D_SetBlendModulate();
    uvria_CFEPlayerTable_fase_brilho += 0.1f;
}

static void desenha_realces(uvria_CFEPlayerTable_15 *este)
{
    for (int32_t c = 0; c < este->base.colunas - 1; ++c)
        for (int32_t l = 0; l < este->base.linhas; ++l) {
            if (este->base.tipo_destaque == 3) {        /* coluna inteira */
                if (l != 0) continue;
                uvria_CFETableCell_15 *z = celula(este, c, 0);
                if (c != este->base.destaque.x) continue;
                float x = uvria_CFEComponent_GetDrawX(z), y = uvria_CFEComponent_GetDrawY(este);
                float w = uvria_CFEComponent_GetDrawW(z), h = uvria_CFEComponent_GetDrawH(este);
                uvria_FTS2D_DrawRectCol(x, y, w, h - 3.0f, (uint32_t)(int32_t)(uvria_CFEComponent_s_fAlpha_General * 170.0f) << 24 | 0x202020);
            } else if (este->base.tipo_destaque == 2 && c == 0) {       /* linha inteira */
                uvria_CFETableCell_15 *z = celula(este, 0, l);
                uvria_TRect r = uvria_CFETable_GetRowHighlightRect(este, l);
                uint32_t cor = 0xff2171bb;
                if (l != este->base.selecao.y) cor = l == este->base.vt->GetSecondarySelection(&este->base).y ? 0xffe6293b : 0x8c141428;
                uvria_FTS2D_DrawRectCol(r.x, r.y, r.largura, r.altura, cor);
                if (l == este->base.destaque.y) {
                    uvria_FTS2D_SetBlendAdditive();
                    uvria_FEBU_Highlight(r.x, r.y, r.largura, r.altura, 0xff202020);
                    uvria_FTS2D_SetBlendModulate();
                }
                pulsa_jogador_fixo(este, z, l);
            }
        }
}

/* barra fina de condição física, embaixo do nome */
static void desenha_condicao(uvria_CFEPlayerTable_15 *este)
{
    for (int32_t l = 0; l < este->base.linhas; ++l) {
        if (uvria_CFETableCell_IsEmpty(celula(este, 3, l))) continue;
        uvria_CFETableCell_15 *z = celula(este, 3, l);
        float x = uvria_CFEComponent_GetDrawX(z), y = uvria_CFEComponent_GetDrawY(z);
        float w = uvria_CFEComponent_GetDrawW(z), h = uvria_CFEComponent_GetDrawH(z);
        if (!este->base.rolagem) y = floorf(y + y + 0.5f) * 0.5f;
        w = w - 5.0f - 1.0f;
        uint32_t cor = 0xffff0000;
        if (este->jogadores[l].lesionado) w *= 0.8f;
        else {
            float t = este->jogadores[l].condicao;
            if (!(t > 0.1f)) t = 0.1f;
            if (t > 0.5f) cor = uvria_XMixCol(0xffffff00, 0xff19d242, (t - 0.5f) + (t - 0.5f));
            else cor = uvria_XMixCol(0xffff0000, 0xffffff00, t + t);
            w *= t;
        }
        uvria_FTS2D_DrawRectCol(x + 0.5f, (float)((double)(h + y - 4.0f) + 0.5 + 0.0), w, 1.5f, cor);
    }
}

static void desenha_nota(uvria_CFETableCell_15 *z, const uvria_TRect *faixa, int32_t nota)
{
    float x = uvria_CFEComponent_GetDrawX(z), w = uvria_CFEComponent_GetDrawW(z);
    int32_t lado = (int32_t)((w > faixa->altura ? faixa->altura : w) - 2.0f);
    x = x + (w - (float)lado) * 0.5f - 2.0f;
    float y = faixa->y + faixa->altura * 0.5f - (float)(lado / 2);
    uvria_FEBU_RatingBox(x, y, (float)lado, (float)lado, 0xffffffff);
    uvria_FESU_SetFont(1);
    uvria_XGSFont_SetAlign(0);
    uvria_letra texto[8];
    uvria_xsnprintf(texto, 8, u"%i", nota);
    uvria_CXGSVector32x2 t = uvria_XGSFont_GetUnicodeTextDimensions(texto);
    uvria_XGSFont_SetColour(0xff242424, 0);
    uvria_XGSFont_PrintfUnicode(x + ((float)lado - t.x) * 0.5f, y + ((float)lado - t.y) * 0.5f, u"%s", texto);
}

/* faixa vertical com a sigla da posição */
static void desenha_posicao(uvria_CFETableCell_15 *z, const uvria_TRect *faixa, const uvria_LinhaJogador_15 *jogador)
{
    float x = uvria_CFEComponent_GetDrawX(z), w = uvria_CFEComponent_GetDrawW(z);
    uint32_t cor = uvria_XMixCol(uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)jogador->posicao_geral), 0xff000000, 0.2f);
    cor = uvria_XGSColour_AddPercentileAlpha(cor, 1.0f);
    uvria_FTS2D_DrawRectCol(x, faixa->y, uvria_CFEComponent_GetDrawW(z), faixa->altura, cor);
    uvria_FESU_SetFont(0);
    uvria_FESU_SetFontScale(0.9f, -1.0f);
    uvria_XGSFont_SetColour(0xffffffff, 0);
    uvria_XGSFont_SetAlign(2);
    float meio = x + w * 0.5f, y = faixa->y + faixa->altura * 0.5f - 4.5f, centro = faixa->y + uvria_CFEComponent_GetDrawH(z) * 0.5f;
    uvria_XGSFont_PrintRotfUnicode(meio + 1.0f, y, -1.5707964f, meio, centro, u"%s", uvria_FESU_GetPlayerPosString(jogador->posicao));
}

static void desenha_fundos(uvria_CFEPlayerTable_15 *este)
{
    for (int32_t l = 0; l < este->base.linhas; ++l) {
        uvria_CFETableCell_15 *z = celula(este, 4, l);
        const uvria_TRect faixa = uvria_CFETable_GetRowHighlightRect(este, l);
        if (uvria_CFETableCell_IsEmpty(z)) desenha_nota(z, &faixa, este->jogadores[l].nota);
        z = celula(este, 1, l);
        if (!uvria_CFETableCell_IsEmpty(z)) {
            float x = uvria_CFEComponent_GetDrawX(z), w = uvria_CFEComponent_GetDrawW(z);
            uvria_FTS2D_DrawRectCol(x, faixa.y, w, faixa.altura, uvria_XGSColour_AddPercentileAlpha(0xff303030, 1.0f));
        }
        z = celula(este, 0, l);
        if (uvria_CFETableCell_IsEmpty(z)) desenha_posicao(z, &faixa, &este->jogadores[l]);
    }
    for (int32_t l = 1; l < este->base.linhas; ++l) {   /* linhas entre os jogadores */
        uvria_CFETableCell_15 *z = celula(este, 2, l);
        if (!z || uvria_CFETableCell_IsEmpty(z)) continue;
        float x = uvria_CFEComponent_GetDrawX(este), y = uvria_CFEComponent_GetDrawY(z);
        uvria_FTS2D_DrawLineCol(x, y, uvria_CFEComponent_GetDrawW(este) - 1.0f, 0.0f, 0x8cffffff, false);
    }
}

/* cartões que o jogador recebeu nesta partida */
static uvria_CFETableCell_15 *desenha_cartoes(uvria_CFEPlayerTable_15 *este, int32_t linha, uint32_t branco)
{
    uvria_Imagem_2d amarelo, vermelho;
    uvria_FETU_GetImage(&amarelo, "yellow_card.png", false, -1, false, false);
    uvria_FETU_GetImage(&vermelho, "red_card.png", false, -1, false, false);
    uvria_CFETableCell_15 *z = celula(este, 2, linha);
    float x = uvria_CFEComponent_GetDrawX(z);
    x = x + (uvria_CFEComponent_GetDrawW(z) - 12.0f) * 0.5f;
    float y = uvria_CFEComponent_GetDrawY(z);
    y = y + (uvria_CFEComponent_GetDrawH(z) - 12.0f) * 0.5f;
    uvria_CFEComponent_GetDrawW(z);
    uvria_CFEComponent_GetDrawH(z);
    const uvria_LinhaJogador_15 *j = &este->jogadores[linha];
    if (j->amarelo_e_vermelho) {
        uvria_FTS2D_DrawTexScaleCol_imagem(&amarelo, x - 1.0f, y - 1.0f, 12.0f, 12.0f, branco);
        uvria_FTS2D_DrawTexScaleCol_imagem(&vermelho, x, y, 12.0f, 12.0f, branco);
    } else if (j->expulso) uvria_FTS2D_DrawTexScaleCol_imagem(&vermelho, x, y, 12.0f, 12.0f, branco);
    else if (j->amarelo) uvria_FTS2D_DrawTexScaleCol_imagem(&amarelo, x, y, 12.0f, 12.0f, branco);
    return z;
}

/* machucado e setas de substituição, junto do nome */
static void desenha_avisos(const uvria_LinhaJogador_15 *j, const uvria_TRect *z, uint32_t branco)
{
    uvria_Imagem_2d imagem, seta;
    if (j->lesionado) {
        uvria_FETU_GetImage(&imagem, "injured.png", false, -1, false, false);
        uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, z->x + z->largura - 7.0f - 5.0f, z->y + z->altura - 8.5f, 7.0f, 7.0f, branco);
    }
    if ((!j->saiu && !j->trocado) || j->amarelo_e_vermelho || j->expulso || j->amarelo) return;
    uvria_FETU_GetImage(&seta, j->saiu ? "sub_off_arrow.png" : "sub_on_arrow.png", false, -1, false, false);
    uvria_FTS2D_DrawTexScaleCol_imagem(&seta, z->x - 9.5f, z->y + (z->altura - 7.0f) * 0.5f, 7.0f, 7.0f, branco);
}

/* emprestado, à venda ou em fim de contrato */
static void desenha_situacao(uvria_CFETableCell_15 *z, const uvria_LinhaJogador_15 *j, uint32_t branco)
{
    if (!uvria_CFETableCell_IsEmpty(z)) return;
    float x = uvria_CFEComponent_GetDrawX(z), y = uvria_CFEComponent_GetDrawY(z);
    float w = uvria_CFEComponent_GetDrawW(z);
    y = y + (uvria_CFEComponent_GetDrawH(z) - w) * 0.5f;
    const char *nome = j->emprestado ? "loan_icon.png" : j->a_venda ? "transferlist_icon.png" : j->fim_de_contrato ? "contract_icon.png" : NULL;
    if (!nome) return;
    uvria_Imagem_2d imagem;
    uvria_FETU_GetImage(&imagem, nome, false, -1, false, false);
    if (j->emprestado || !j->a_venda) { x += 2.0f; y += 2.0f; w -= 3.0f; }
    uvria_FTS2D_DrawTexScaleCol_imagem(&imagem, x, y, w, w, branco);
}

static void desenha_celulas(uvria_CFEPlayerTable_15 *este, uint32_t branco)
{
    for (int32_t c = 0; c < este->base.colunas; ++c)
        for (int32_t l = 0; l < este->base.linhas; ++l) {
            if (c == 6 && !(este->equipe->opcoes & 0x10)) continue;
            uvria_CFETableCell_15 *z = celula(este, c, l);
            uvria_TRect r;
            r.x = uvria_CFEComponent_GetDrawX(z);
            r.y = uvria_CFEComponent_GetDrawY(z);
            r.largura = uvria_CFEComponent_GetDrawW(z);
            r.altura = uvria_CFEComponent_GetDrawH(z);
            const uvria_LinhaJogador_15 *j = &este->jogadores[l];
            if (l == este->base.selecao.y || l == este->base.vt->GetSecondarySelection(&este->base).y ||
                (uvria_CFEComponent_GetDrawW(z) != 0.0f && uvria_CFEComponent_GetDrawH(z) != 0.0f))
                uvria_CFETableCell_Render_detalhe(z, false, j->saiu, 0, 1.0f, false, -1, -1);
            if (c == 2) {
                z = desenha_cartoes(este, l, branco);
                if (este->mostra_situacao) desenha_situacao(z, j, branco);
            } else if (c == 3) desenha_avisos(j, &r, branco);
        }
}

static void desenha_titulos(uvria_CFEPlayerTable_15 *este)
{
    if (!uvria_CFETable_HasColumnTitle(este)) return;
    uvria_CFETable_RenderTitleBackground(este);
    for (int32_t c = -1; c < este->base.colunas; ++c) {
        if (uvria_CFETableCell_IsEmpty(celula(este, c, -1))) continue;
        uvria_CFEComponent_SetScroller(celula(este, c, -1), este->base.rolagem, NULL);
        bool ordenada = c == este->base.coluna_ordenada;
        int32_t seta = este->base.crescente ? 1 : 2;
        uvria_CFETableCell_Render_detalhe(celula(este, c, -1), false, ordenada, seta, 1.0f, true, -1, -1);
    }
}

/* _ZN14CFEPlayerTable6RenderEv @00202568 : 0x202fb8 é "terminou o laço sem nenhuma linha", mas só chega ali quem entrou no laço, com linhas >= 1
*/
void uvria_CFEPlayerTable_Render(uvria_CFEPlayerTable_15 *este)
{
    if (este->base.rolagem) recorta(este);
    uvria_CFEComponent_GetDrawX(este);
    uvria_CFEPlayerTable_RefreshCellPositions(este);
    uint32_t branco = uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General);
    uvria_XGSColour_AddPercentileAlpha(0xff000000, uvria_CFEComponent_s_fAlpha_General);
    desenha_realces(este);
    if (este->mostra_condicao) desenha_condicao(este);
    desenha_fundos(este);
    desenha_celulas(este, branco);
    if (este->base.rolagem) uvria_XGS2D_DisableScissorTesting();
    desenha_titulos(este);
}
