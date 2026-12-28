/* Modo Editar: a caixa de diálogo que escolhe a cor da chuteira. */
#include "uvria_CFEMenu.h"
#include "uvria_CFEButton.h"
#include "uvria_CMessageBox.h"

UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t v, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_ZN12CFEComponent11SetPositionEff7EOffsetP8CFEPanel) extern void uvria_CFEComponent_SetPosition(uvria_CFEComponent *este, float x, float y, int32_t ancora, uvria_CFEPanel *painel);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este, float x, float y);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawXEf) extern void uvria_CFEComponent_SetDrawX(uvria_CFEComponent *este, float x);
UVRIA_JOGO(_ZN12CFEComponent8SetDrawYEf) extern void uvria_CFEComponent_SetDrawY(uvria_CFEComponent *este, float y);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchXEf) extern void uvria_CFEComponent_SetTouchX(uvria_CFEComponent *este, float x);
UVRIA_JOGO(_ZN12CFEComponent9SetTouchYEf) extern void uvria_CFEComponent_SetTouchY(uvria_CFEComponent *este, float y);
UVRIA_JOGO(_ZN7CFEMenu10SetTextColEj) extern void uvria_CFEMenu_SetTextCol(uvria_CFEMenu *este, uint32_t cor);
UVRIA_JOGO(_ZN7CFEMenu11SetArrowColEj) extern void uvria_CFEMenu_SetArrowCol(uvria_CFEMenu *este, uint32_t cor);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_CFEMenu *este, int32_t indice, int32_t botao, bool trava, const int32_t *textos, int32_t inicio, int32_t total, int32_t *valor, float escala, uvria_letra **rotulos, int32_t qual);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_CFEMenu *uvria_CFEMenu_cria(uvria_CFEMenu *este, int32_t total, int32_t *itens, int32_t coluna, int32_t linha, int32_t estilo);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *este, const uvria_letra *texto, float x, float y, float largura, float altura, uint32_t cor, bool a, bool b);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN22CFEBootsColourSelector9ms_iBootsE) extern int32_t uvria_CFEBootsColourSelector_ms_iBoots;
UVRIA_JOGO(_ZN22CFEBootsColourSelector14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFEBootsColourSelector_ms_pMessageBox;
UVRIA_JOGO(_ZN22CFEBootsColourSelector8ms_pMenuE) extern uvria_CFEMenu *uvria_CFEBootsColourSelector_ms_pMenu;
UVRIA_JOGO(_ZN22CFEBootsColourSelector16ms_pAcceptButtonE) extern uvria_CFEButton *uvria_CFEBootsColourSelector_ms_pAcceptButton;
UVRIA_JOGO(_ZN22CFEBootsColourSelector16ms_pCancelButtonE) extern uvria_CFEButton *uvria_CFEBootsColourSelector_ms_pCancelButton;
UVRIA_JOGO(dado_006057e8) extern const int32_t uvria_nomes_das_chuteiras[12];     /* ids de texto */

/* _ZN22CFEBootsColourSelector8SetBootsEi @001dc3ec */
void uvria_CFEBootsColourSelector_SetBoots(int32_t chuteira)
{
    uvria_CFEBootsColourSelector_ms_iBoots = chuteira;
}

static int32_t largura_da_caixa(void)
{
    float tela = uvria_CContext_s_fViewportWidth;
    return uvria_XMATH_Clamp((int32_t)(tela + -160.0f), (int32_t)(tela * 0.5f), (int32_t)uvria_CContext_s_fViewportHeight);
}

static void posiciona_caixa(uvria_CMessageBox *caixa)
{
    float x = uvria_CContext_s_fViewportWidth * 0.5f - (float)(largura_da_caixa() / 2);
    uvria_CFEComponent_SetDrawX(&caixa->peca, x);
    uvria_CFEComponent_SetTouchX(&caixa->peca, x);
    uvria_CFEComponent_SetDrawY(&caixa->peca, 95.0f);
    uvria_CFEComponent_SetTouchY(&caixa->peca, 95.0f);
    caixa->peca.vt->SetW(&caixa->peca, (float)largura_da_caixa());
    caixa->peca.vt->SetH(&caixa->peca, 90.0f);
}

static void monta_menu(uvria_TRect r)
{
    if (!uvria_CFEBootsColourSelector_ms_pMenu) {
        uvria_CFEMenu *menu = uvria_novo(sizeof *menu, 0, 0);
        uvria_CFEBootsColourSelector_ms_pMenu = uvria_CFEMenu_cria(menu, 1, NULL, 1, 0, 0);
    }
    uvria_CFEMenu_SetOption(uvria_CFEBootsColourSelector_ms_pMenu, 0, 2, false, uvria_nomes_das_chuteiras, 0, 12, &uvria_CFEBootsColourSelector_ms_iBoots, 1.0f, NULL, 0);
    uvria_CFEBootsColourSelector_ms_pMenu->largura = r.largura;
    uvria_CFEBootsColourSelector_ms_pMenu->opcoes[0].alinhamento = 2;
    uvria_CFEComponent_SetPosition(&uvria_CFEBootsColourSelector_ms_pMenu->peca, r.x, r.y + 28.0f, 0, NULL);
    uvria_CFEMenu_SetTextCol(uvria_CFEBootsColourSelector_ms_pMenu, 0xff242424);
    uvria_CFEMenu_SetArrowCol(uvria_CFEBootsColourSelector_ms_pMenu, 0xff1c619f);
}

static void monta_botao(uvria_CFEButton **botao, int32_t texto, float x, float y, float largura)
{
    if (*botao) return;
    uvria_CFEButton *novo = uvria_novo(sizeof *novo, 0, 0);
    uvria_CFEButton_cria(novo);
    *botao = novo;
    uvria_CFEButton_Setup(novo, uvria_FTSstring(texto), x, y, largura, 30.0f, 0xff1c619f, false, false);
}

/* _ZN22CFEBootsColourSelector4InitEP11CMessageBox @001dc40c

 *   uvria_CContext_s_fViewportWidth=300.0..1000.0 uvria_CContext_s_fViewportHeight=200.0..600.0 ret(uvria_XMATH_Clamp)=100..600 */
void uvria_CFEBootsColourSelector_Init(uvria_CMessageBox *caixa)
{
    uvria_CFEBootsColourSelector_ms_pMessageBox = caixa;
    posiciona_caixa(caixa);
    uvria_TRect r = uvria_CFEComponent_GetDrawRect(&caixa->peca);
    monta_menu(r);
    float largura = (r.largura + -8.0f) * 0.5f;
    float y = r.y + r.altura + -30.0f + -2.0f + -2.0f;
    monta_botao(&uvria_CFEBootsColourSelector_ms_pCancelButton, 0xe7, r.x + 2.0f, y, largura);
    monta_botao(&uvria_CFEBootsColourSelector_ms_pAcceptButton, 0x37, r.x + r.largura + -2.0f - largura, y, largura);
}

static void apaga_botao(uvria_CFEButton **botao)
{
    if (*botao) {
        (*botao)->peca.vt->destroi_e_apaga(&(*botao)->peca);
        *botao = NULL;
    }
}

/* _ZN22CFEBootsColourSelector8ShutDownEv @001dc7dc */
void uvria_CFEBootsColourSelector_ShutDown(void)
{
    if (uvria_CFEBootsColourSelector_ms_pMenu) {
        uvria_CFEComponent *menu = &uvria_CFEBootsColourSelector_ms_pMenu->peca;
        menu->vt->destroi_e_apaga(menu);
        uvria_CFEBootsColourSelector_ms_pMenu = NULL;
    }
    apaga_botao(&uvria_CFEBootsColourSelector_ms_pAcceptButton);
    apaga_botao(&uvria_CFEBootsColourSelector_ms_pCancelButton);
}

static void desenha(uvria_CFEComponent *peca, float y)
{
    uvria_CFEComponent_SetManualOffset(peca, 0.0f, y);
    peca->vt->Render(peca);
}

/* _ZN22CFEBootsColourSelector6RenderEPv @001dc8c0 */
void uvria_CFEBootsColourSelector_Render(void *dados)
{
    (void)dados;
    uvria_CFEComponent *caixa = &uvria_CFEBootsColourSelector_ms_pMessageBox->peca;
    float y = caixa->vt->GetYOffset(caixa);
    desenha(&uvria_CFEBootsColourSelector_ms_pMenu->peca, y);
    desenha(&uvria_CFEBootsColourSelector_ms_pCancelButton->peca, y);
    desenha(&uvria_CFEBootsColourSelector_ms_pAcceptButton->peca, y);
}

/* _ZN22CFEBootsColourSelector7ProcessEv @001dc978 : diz se a caixa pode fechar
*/
int32_t uvria_CFEBootsColourSelector_Process(void)
{
    if (!uvria_CFEBootsColourSelector_ms_pMenu) return false;
    uvria_CFEComponent *peca = &uvria_CFEBootsColourSelector_ms_pMenu->peca;
    peca->vt->Process(peca);
    peca = &uvria_CFEBootsColourSelector_ms_pAcceptButton->peca;
    if (peca->vt->Process(peca)) {
        uvria_CFEBootsColourSelector_ms_pMessageBox->selecao = 0;
        return true;
    }
    peca = &uvria_CFEBootsColourSelector_ms_pCancelButton->peca;
    return peca->vt->Process(peca);
}
