/* Tela feita de painéis em até 4 colunas. */
#include "uvria_CFEPanelScreen.h"

UVRIA_JOGO(_ZTV14CFEPanelScreen) extern const void *const uvria_vt_CFEPanelScreen[];
UVRIA_JOGO(_ZN9CFEScreenC2Ev) extern uvria_CFEScreen *uvria_CFEScreen_cria(uvria_CFEScreen *este);
UVRIA_JOGO(_ZN9CFEScreenD2Ev) extern uvria_CFEScreen *uvria_CFEScreen_destroi(uvria_CFEScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen15DeleteAllPanelsEv) extern void uvria_CFEPanelScreen_DeleteAllPanels(uvria_CFEPanelScreen *este);

/* _ZN14CFEPanelScreenC2Ev @001fa5e4 */
uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este)
{
    uvria_CFEScreen_cria(&este->tela);
    este->tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFEPanelScreen + 2);
    memset(este->paineis, 0, sizeof este->paineis);
    memset(este->totais, 0, sizeof este->totais);
    memset(este->desconhecido_dc, 0, sizeof este->desconhecido_dc);
    return este;
}

/* _ZN14CFEPanelScreenD1Ev @001fa640 */
uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este)
{
    uvria_CFEScreen_destroi(&este->tela);
    return este;
}

/* _ZN14CFEPanelScreenD0Ev @001fa644 */
void uvria_CFEPanelScreen_destroi_e_apaga(uvria_CFEPanelScreen *este)
{
    uvria_CFEScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN14CFEPanelScreen8GetPanelEii @001fa654
*/
uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem)
{
    return este->paineis[coluna][ordem];
}

/* _ZN14CFEPanelScreen4ExitEv @001fb0a4 */
void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanelScreen_DeleteAllPanels(este);
}

/* _ZN14CFEPanelScreen11DeletePanelEii @001fb1e8 : defeito da original: quem tem um painel aberto ao lado só fecha o do lado, e some sem ser apagado
*/
void uvria_CFEPanelScreen_DeletePanel(uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem)
{
    uvria_CFEPanel *p = este->paineis[coluna][ordem];
    este->totais[coluna]--;
    if (coluna < 3 && p->aberto[coluna] >= 0) uvria_CFEPanelScreen_DeletePanel(este, coluna + 1, p->aberto[coluna]);
    else if (coluna < 3 || p) p->peca.vt->destroi_e_apaga(&p->peca);
    este->paineis[coluna][ordem] = NULL;
}

/* _ZN14CFEPanelScreen12RenderOver3DEv @001fb258 */
void uvria_CFEPanelScreen_RenderOver3D(uvria_CFEPanelScreen *este)
{
    (void)este;
}

/* _ZN14CFEPanelScreen8Render3DEv @001fb25c */
void uvria_CFEPanelScreen_Render3D(uvria_CFEPanelScreen *este)
{
    (void)este;
}
