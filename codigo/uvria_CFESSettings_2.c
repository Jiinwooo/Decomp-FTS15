/* Navegação das configurações. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
typedef struct uvria_ComponenteSettings_2 uvria_ComponenteSettings_2;
typedef struct {
    void (*destroi)(uvria_ComponenteSettings_2 *);
    void (*destroi_e_apaga)(uvria_ComponenteSettings_2 *);
    bool (*Process)(uvria_ComponenteSettings_2 *);
    void (*Render)(uvria_ComponenteSettings_2 *);
    void (*SetW)(uvria_ComponenteSettings_2 *,float);
    void (*SetH)(uvria_ComponenteSettings_2 *,float);
    float (*GetXOffset)(uvria_ComponenteSettings_2 *);
    float (*GetYOffset)(uvria_ComponenteSettings_2 *);
} uvria_MenuSettings_vt_2;
struct uvria_ComponenteSettings_2 {
    const uvria_MenuSettings_vt_2 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
};
UVRIA_TAMANHO32(uvria_ComponenteSettings_2,0xa4);
typedef struct {
    uvria_ComponenteSettings_2 peca;
    int32_t total;
    uint8_t desconhecido_a8[12];
    int32_t escolha;
    uint8_t desconhecido_b8[4];
    uint8_t *alteradas;
    uint8_t desconhecido_c0[8];
    uvria_Opcao_painel *opcoes;
    uvria_CFEPanel **paineis;
    int32_t selecao;
    uint8_t desconhecido_d4;
    bool flag_d5;
    uint8_t desconhecido_d6[2];
} uvria_MenuSettings_2;
UVRIA_TAMANHO32(uvria_MenuSettings_2,0xd8);
typedef struct { uvria_CFEPanelScreen tela; uvria_MenuSettings_2 *menu; } uvria_CFESSettings_2;
UVRIA_LAYOUT32(uvria_CFESSettings_2,menu,0xec);
typedef struct { uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)]; bool multiplayer; } uvria_TGameSettings_2;
UVRIA_JOGO(tGame) extern uvria_TGameSettings_2 uvria_tGame;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_Z21IGM_MPPauseUpdateLinkv) extern bool uvria_IGM_MPPauseUpdateLink(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool avancar,void *dados,void *extra);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
/* _ZN12CFESSettings7ProcessEv @00240f90
*/
void uvria_CFESSettings_Process(uvria_CFESSettings_2 *este)
{
    uvria_CFEPanelScreen_Process(&este->tela);
    if(uvria_XNET_bAreLinked && !uvria_IGM_MPPauseUpdateLink()) uvria_FE_BackToScreen(true,false,true);
    if(este->menu->peca.vt->Process(&este->menu->peca)) {
        int32_t escolha=este->menu->escolha;
        if(!uvria_tGame.multiplayer && escolha==2) uvria_FE_ForwardToScreen(15,true,NULL,NULL);
        else if(escolha==1) uvria_FE_ForwardToScreen(9,true,NULL,NULL);
        else if(escolha==0) uvria_FE_ForwardToScreen(2,true,NULL,NULL);
    }
    if(uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda)==1) uvria_FE_BackToScreen(true,false,true);
}
