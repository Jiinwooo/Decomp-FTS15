/* Navegação da tela Meu Clube. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu.h"
typedef struct uvria_ComponenteMyClub_2 uvria_ComponenteMyClub_2;
typedef struct {
    void (*destroi)(uvria_ComponenteMyClub_2 *);
    void (*destroi_e_apaga)(uvria_ComponenteMyClub_2 *);
    bool (*Process)(uvria_ComponenteMyClub_2 *);
    void (*Render)(uvria_ComponenteMyClub_2 *);
    void (*SetW)(uvria_ComponenteMyClub_2 *,float);
    void (*SetH)(uvria_ComponenteMyClub_2 *,float);
    float (*GetXOffset)(uvria_ComponenteMyClub_2 *);
    float (*GetYOffset)(uvria_ComponenteMyClub_2 *);
} uvria_MenuMyClub_vt_2;
struct uvria_ComponenteMyClub_2 {
    const uvria_MenuMyClub_vt_2 *vt;
    uvria_TRect desenho;
    uvria_CFEScreen *tela;
    uvria_CFEScroller *rolagem;
    uint8_t desconhecido_1c[4];
    uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0x68-0x24];
    int32_t ancora,desvio_x,desvio_y;
    uvria_TRect toque,desenho_inicial,toque_inicial;
};
UVRIA_TAMANHO32(uvria_ComponenteMyClub_2,0xa4);
typedef struct {
    uvria_ComponenteMyClub_2 peca;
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
} uvria_MenuMyClub_2;
UVRIA_TAMANHO32(uvria_MenuMyClub_2,0xd8);
typedef struct { uvria_CFEComponent *itens[6]; } uvria_ListaStatsMyClub_2;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_ListaStatsMyClub_2 *estatisticas;
    uvria_MenuMyClub_2 *menu;
    uint8_t desconhecido_f4[0x108-0xf4];
    void *dados;
} uvria_CFESSeasonMyClub_2;
UVRIA_LAYOUT32(uvria_CFESSeasonMyClub_2,dados,0x108);
UVRIA_JOGO(_ZN16CFESSeasonMyClub8InitMenuEv) extern void uvria_CFESSeasonMyClub_InitMenu(uvria_CFESSeasonMyClub_2 *este);

typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_ContextoMyClub_2;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_ContextoMyClub_2 *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN7CSeason16GetIsManagerModeEv) extern bool uvria_CSeason_GetIsManagerMode(void);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(FE_eModePrev) extern int32_t uvria_FE_eModePrev;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t id);
UVRIA_JOGO(_ZN8CFETitle5SetupEPKwi) extern void uvria_CFETitle_Setup_texto(uvria_CFETitle *este,const uvria_letra *texto,int32_t opcao);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN16CFESSeasonMyClub9InitStatsEv) extern void uvria_CFESSeasonMyClub_InitStats(uvria_CFESSeasonMyClub_2 *este);

/* _ZN16CFESSeasonMyClub4InitEPvS0_ @0025290c
*/
void uvria_CFESSeasonMyClub_Init(uvria_CFESSeasonMyClub_2 *este,void *dados,void *ignorado)
{
    (void)ignorado;
    uvria_FE_eMode=uvria_CSeason_GetIsManagerMode()!=0?3:5;
    if(uvria_CContext_ms_pThis->direcao!=2) {
        este->dados=dados;
        uvria_FE_eModePrev=uvria_FE_eMode;
        uvria_CFETitle_Setup_texto(este->tela.tela.titulo,uvria_FTSstring(0x8bc),-1);
        uvria_CFEPanelScreen_AddPanel(&este->tela,3,2,1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela,12,1,1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela,4,1,1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela,8,1,1.0f);
        uvria_CFESSeasonMyClub_InitMenu(este);
    }
    uvria_CFESSeasonMyClub_InitStats(este);
}
