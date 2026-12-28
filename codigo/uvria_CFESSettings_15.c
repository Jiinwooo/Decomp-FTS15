/* Menu de configurações: cinco opções no menu principal, duas durante a partida. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_15.h"

typedef struct { uvria_CFEPanelScreen tela; uvria_CFEPanelMenu_15 *menu; } uvria_CFESSettings_15;
UVRIA_LAYOUT32(uvria_CFESSettings_15, menu, 0xec);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_das_configuracoes_15;
typedef struct { uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)]; bool em_partida; } uvria_Jogo_das_configuracoes_15;

typedef struct { uvria_CFEPanel_15 *itens[2]; } uvria_Dois_paineis_15;
typedef struct { uvria_Dois_paineis_15 sempre; uvria_CFEPanel_15 *fora_da_partida[3]; } uvria_Cinco_paineis_15;

UVRIA_JOGO(tGame) extern uvria_Jogo_das_configuracoes_15 uvria_tGame;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_das_configuracoes_15 *uvria_CContext_ms_pThis;
UVRIA_JOGO(iSettingsMenuItems) extern const int32_t uvria_iSettingsMenuItems[5];
UVRIA_JOGO(_ZN8CFEPanelC2Ev) extern uvria_CFEPanel_15 *uvria_CFEPanel_cria(uvria_CFEPanel_15 *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel_15 *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_CFEPanelMenu_15 *uvria_CFEPanelMenu_cria(uvria_CFEPanelMenu_15 *este, uvria_Cinco_paineis_15 *paineis, const int32_t *textos, int32_t total, int32_t altura, bool fixa, int32_t selecionada);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(void *este, int32_t colunas, int32_t linha, float peso);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int heap, int marca);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(void *este, int32_t id, int32_t opcao);

/* _ZN12CFESSettings4InitEPvS0_ @00240cac : cada painel novo se perde na hora, trocado pelo que a tela já tem; é um vazamento da original
*/
void uvria_CFESSettings_Init(uvria_CFESSettings_15 *este, void *a, void *b)
{
    (void)a;
    (void)b;
    if (uvria_CContext_ms_pThis->direcao == 2) return;
    const int32_t total = uvria_tGame.em_partida ? 2 : 5;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 1, total, 1.0f);
    uvria_Cinco_paineis_15 *paineis = uvria_novo_vetor(total == 2 ? sizeof paineis->sempre : sizeof *paineis, 0, 0);
    for (int32_t i = 0; i < total; ++i) {
        uvria_CFEPanel_cria(uvria_novo(sizeof(uvria_CFEPanel_15), 0, 0));
        *(i < 2 ? &paineis->sempre.itens[i] : &paineis->fora_da_partida[i - 2]) = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, i);
    }
    este->menu = uvria_CFEPanelMenu_cria(uvria_novo(sizeof *este->menu, 0, 0), paineis, uvria_iSettingsMenuItems, total, 30, 0, -1);
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x32, -1);
}
