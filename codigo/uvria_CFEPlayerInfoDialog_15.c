/* Ficha do jogador: escolha do que mostrar e a página da temporada (valor, contrato, salário, lesão e moral). */
#include "uvria_CFEComponent.h"
#include "uvria_FTS2D.h"

typedef struct { uint16_t id; uint8_t desconhecido_2[0x72]; } uvria_Ficha_15;
UVRIA_TAMANHO_FIXO(uvria_Ficha_15, 0x74);
typedef struct {
    uint8_t desconhecido_0[4], jogos_fora, desconhecido_5[7], moral, desconhecido_d[0x1f], contrato, desconhecido_2d[3];
    int32_t salario;
    bool a_venda, emprestado;
    uint8_t desconhecido_36[10];
} uvria_Temporada_do_jogador_15;
UVRIA_LAYOUT_FIXO(uvria_Temporada_do_jogador_15, moral, 0xc);
UVRIA_LAYOUT_FIXO(uvria_Temporada_do_jogador_15, salario, 0x30);
UVRIA_TAMANHO_FIXO(uvria_Temporada_do_jogador_15, 0x40);
enum { FICHA_TEMPORADA = 1, MODO_LARGO = 4 };

UVRIA_JOGO(_ZN19CFEPlayerInfoDialog18ms_bRender3DPlayerE) extern bool uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog14ms_pPlayerInfoE) extern uvria_Ficha_15 *uvria_CFEPlayerInfoDialog_jogador;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eTypeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eType;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eModeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eMode;
UVRIA_JOGO(_ZN12CFEComponent16s_fAlpha_GeneralE) extern float uvria_CFEComponent_s_fAlpha_General;
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_Temporada_do_jogador_15 *uvria_CTeamManagement_GetSeasonPlayerStateByID(void *este, int32_t id);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a, uint32_t b, float t);
UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern void *uvria_CSeason_GetTeamManagement(void);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int modo);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int fonte);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x, float y, const uvria_letra *texto, ...);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t a, int32_t b, bool opcao);
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(void *jogador, int32_t a, bool b);
UVRIA_JOGO(_Z28FESU_GetContractLengthStringi) extern const uvria_letra *uvria_FESU_GetContractLengthString(int32_t duracao);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(void *imagem, const char *nome, bool a, int32_t indice, bool b, bool c);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(void *imagem, float x, float y, float w, float h, uint32_t cor);
UVRIA_JOGO(_Z24FTS2D_DrawTexScaleColRotP6TImageffffjfff) extern void uvria_FTS2D_DrawTexScaleColRot_imagem(const uvria_Imagem_2d *imagem, float x, float y, float w, float h, uint32_t cor, float angulo, float px, float py);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(void *este);
UVRIA_JOGO(_Z17FTS2D_DrawLineColffffjb) extern void uvria_FTS2D_DrawLineCol(float x, float y, float w, float h, uint32_t cor, bool opcao);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(void *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(void *este);
UVRIA_JOGO(_ZN12CFEComponent10IsOnScreenEv) extern bool uvria_CFEComponent_IsOnScreen(void *este);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor, uint32_t modo);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor, float alfa);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog17RenderDefaultInfoEP5TRect) extern void uvria_CFEPlayerInfoDialog_RenderDefaultInfo(void *este, uvria_TRect *area);

/* verde quando a moral está alta, amarelo no meio, vermelho embaixo */
static uint32_t cor_da_moral(uint32_t moral)
{
    const uint32_t verde = 0xff10c864, amarelo = 0xffffc832, laranja = 0xfff29132, vermelho = 0xffff323c;
    if (moral >= 67) return uvria_XMixCol(verde, amarelo, (100.0f - (float)moral) / 34.0f);
    if (moral >= 34) return uvria_XMixCol(amarelo, laranja, (66.0f - (float)moral) / 33.0f);
    return uvria_XMixCol(laranja, vermelho, (33.0f - (float)moral) / 33.0f);
}

/* _ZN19CFEPlayerInfoDialog16RenderSeasonInfoEP5TRect @001fee88
*/
void uvria_CFEPlayerInfoDialog_RenderSeasonInfo(uvria_CFEComponent *este, const uvria_TRect *area)
{
    uvria_Temporada_do_jogador_15 *temporada = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CSeason_GetTeamManagement(), uvria_CFEPlayerInfoDialog_jogador->id);
    if (!temporada) return;
    const float passo = (area->altura - 25.0f) / 6.0f, x = area->x + 5.0f, direita = area->x + area->largura * 0.5f + 4.0f;
    uvria_XGSFont_SetAlign(0);
    uvria_FESU_SetFont(1);

    uvria_letra texto[256];
    float y = area->y + 25.0f;
    uvria_xsprintf_c(texto, "%s:", uvria_FTSstring(0x244));
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
    uvria_XGSFont_SetAlign(1);
    uvria_xsprintf_c(texto, "%s", uvria_FESU_GetMoneyString(uvria_CCompFinance_GetPlayerValue(uvria_CFEPlayerInfoDialog_jogador, -1, 0), -1, -1, -1, 1));
    uvria_XGSFont_PrintfUnicode(direita, y, u"%s", texto);

    y += passo + 1.0f;
    uvria_XGSFont_SetAlign(0);
    uvria_xsprintf_c(texto, "%s:", uvria_FTSstring(0x7dd));
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
    uvria_XGSFont_SetAlign(1);
    uvria_xsprintf_c(texto, "%s", temporada->emprestado ? uvria_FTSstring(0xa7f) : uvria_FESU_GetContractLengthString(temporada->contrato));
    uvria_XGSFont_PrintfUnicode(direita, y, u"%s", texto);

    y += passo;
    uvria_XGSFont_SetAlign(0);
    uvria_xsprintf_c(texto, "%s:", uvria_FTSstring(0x8be));
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
    uvria_XGSFont_SetAlign(1);
    uvria_xsprintf_c(texto, "%s", uvria_FESU_GetMoneyString(temporada->salario, -1, 2, -1, 1));
    uvria_XGSFont_PrintfUnicode(direita, y, u"%s", texto);

    y += passo;
    uvria_XGSFont_SetAlign(0);
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", uvria_FTSstring(temporada->a_venda ? 0x7d6 : 0x8b6));

    y += passo;
    float depois_do_icone = x;
    if (temporada->jogos_fora) {
        const uvria_letra *formato = uvria_FTSstring(temporada->jogos_fora >= 2 ? 0x7e0 : 0x9b2);
        uvria_xsnprintf(texto, 256, formato, temporada->jogos_fora);
        uvria_Imagem_2d lesao;
        uvria_FETU_GetImage(&lesao, "injured.png", 0, -1, 0, 0);
        uvria_FTS2D_DrawTexScaleCol_imagem(&lesao, x, y + (float)(lesao.meia_altura / 4), 8.0f, 8.0f, 0xffffffff);
        depois_do_icone = x + (float)lesao.meia_largura + 2.0f;
    } else uvria_xsprintf_c(texto, "%s", uvria_FTSstring(0x8b7));
    uvria_XGSFont_PrintfUnicode(depois_do_icone, y, u"%s", texto);

    y += passo;
    uvria_xsprintf_c(texto, "%s:", uvria_FTSstring(0x982));
    uvria_XGSFont_PrintfUnicode(x, y, u"%s", texto);
    const float virada = (100.0f - (float)temporada->moral) / 100.0f * 3.1415927f;      /* a seta aponta para cima com 100 e para baixo com 0 */
    const uint32_t cor = cor_da_moral(temporada->moral);
    uvria_Imagem_2d seta;
    uvria_FETU_GetImage(&seta, "morale.png", 0, -1, 0, 0);
    uvria_FTS2D_DrawTexScaleColRot_imagem(&seta, direita - 14.0f, y - 2.0f, 16.0f, 16.0f, cor, virada, -999999.0f, -999999.0f);
    uvria_XGSFont_SetAlign(1);
    for (int32_t i = 0; i < 6; ++i) {
        const float x_linha = uvria_CFEComponent_GetDrawX(este);
        uvria_FTS2D_DrawLineCol(x_linha, passo * (float)i + (area->y + 20.0f), uvria_CFEComponent_GetDrawW(este) * 0.5f + 5.0f, 0.0f, 0xffa0a0a0, 0);
    }
}

/* _ZN19CFEPlayerInfoDialog6RenderEv @001ff5dc
*/
void uvria_CFEPlayerInfoDialog_Render(uvria_CFEComponent *este)
{
    uvria_TRect area = uvria_CFEComponent_GetDrawRect(este);
    if (uvria_CFEPlayerInfoDialog_ms_eMode == MODO_LARGO) area.largura += area.largura;
    if (!uvria_CFEComponent_IsOnScreen(este) || !uvria_CFEPlayerInfoDialog_ms_bRender3DPlayer) return;
    uvria_FESU_SetFont(3);
    uvria_XGSFont_SetColour(uvria_XGSColour_AddPercentileAlpha(0xffffffff, uvria_CFEComponent_s_fAlpha_General), 0);
    uvria_XGSFont_SetAlign(2);
    if (!uvria_CFEPlayerInfoDialog_jogador) return;
    uvria_FESU_SetFont(1);
    if (uvria_CFEPlayerInfoDialog_ms_eType == FICHA_TEMPORADA) uvria_CFEPlayerInfoDialog_RenderSeasonInfo(este, &area);
    else uvria_CFEPlayerInfoDialog_RenderDefaultInfo((void *)(intptr_t)uvria_CFEPlayerInfoDialog_ms_eType, &area);     /* não usa o primeiro argumento; a original deixa o tipo ali */
}
