/* Perfil do jogador: menu, estatísticas e replays. */
#include "uvria_CFESMyProfile.h"
typedef struct uvria_Menu_perfil_tela uvria_Menu_perfil_tela;
typedef struct {
    void (*destroi)(uvria_Menu_perfil_tela *); void (*destroi_e_apaga)(uvria_Menu_perfil_tela *);
    bool (*Process)(uvria_Menu_perfil_tela *); void (*Render)(uvria_Menu_perfil_tela *);
} uvria_Menu_perfil_tela_vt;
struct uvria_Menu_perfil_tela {
    const uvria_Menu_perfil_tela_vt *vt; uvria_TRect desenho;
    uvria_CFEScreen *tela; uvria_CFEScroller *rolagem; uint8_t transicao[4]; uvria_CFEPanel *painel;
    uint8_t desconhecido_24[0xb4-0x24]; int32_t selecao; uint8_t desconhecido_b8[4];
    uint8_t *alteradas; uint8_t desconhecido_c0[8]; void *opcoes; uvria_CFEComponent **paineis; int32_t atual, reservado;
};
UVRIA_LAYOUT32(uvria_Menu_perfil_tela,selecao,0xb4);
UVRIA_LAYOUT32(uvria_Menu_perfil_tela,paineis,0xcc);
UVRIA_TAMANHO32(uvria_Menu_perfil_tela,0xd8);
UVRIA_JOGO(_ZN13CFESMyProfile7m_pMenuE) extern uvria_Menu_perfil_tela *uvria_CFESMyProfile_menu;
UVRIA_JOGO(_ZTV13CFESMyProfile) extern const void *const uvria_vt_CFESMyProfile[];
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
/* _ZN13CFESMyProfileC2Ev @00231c18 */
uvria_CFESMyProfile *uvria_CFESMyProfile_cria(uvria_CFESMyProfile *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt=(const uvria_CFEScreen_vt *)(uvria_vt_CFESMyProfile + 2);
    este->quadros=NULL; return este;
}
/* _ZN13CFESMyProfile12InitHelpTextEv @00232958 */
void uvria_CFESMyProfile_InitHelpText(uvria_CFESMyProfile *este)
{
    uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_NewHelpText(ajuda,1,uvria_FTSstring(0x34),-1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda,0x12,NULL,-1);
}
/* _ZN13CFESMyProfile6RenderEv @00232d40 */
void uvria_CFESMyProfile_Render(uvria_CFESMyProfile *este)
{
    uvria_CFEPanelScreen_Render(&este->tela,true,false,NULL,NULL);
    uvria_CFESMyProfile_menu->vt->Render(uvria_CFESMyProfile_menu);
}
/* _ZN13CFESMyProfileD0Ev @00232ec4 */
void uvria_CFESMyProfile_destroi_e_apaga(uvria_CFESMyProfile *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela); uvria_apaga(este);
}
/* _ZN13CFESMyProfile12IsFullscreenEv @00232ed4 */
bool uvria_CFESMyProfile_IsFullscreen(const uvria_CFESMyProfile *este)
{
    (void)este; return true;
}
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_perfil_tela;
typedef struct { uvria_CFEPanel *itens[6]; } uvria_Paineis_perfil_tela;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_perfil_tela *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN13CFESMyProfile9InitStatsEv) extern void uvria_CFESMyProfile_InitStats(uvria_CFESMyProfile *este);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *este,int32_t botao,const uvria_letra *texto);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN16CFESReplayViewer9FreeFilesEv) extern void uvria_CFESReplayViewer_FreeFiles(void);
void uvria_CFESMyProfile_InitMenu(uvria_CFESMyProfile *este);
/* _ZN13CFESMyProfile4InitEPvS0_ @00231c4c
*/
void uvria_CFESMyProfile_Init(uvria_CFESMyProfile *este,void *a,void *b)
{
    (void)a; (void)b;
    if (uvria_CContext_ms_pThis->direcao==2) {
        uvria_CFESMyProfile_InitStats(este);
        uvria_CFEHelpTextManager *ajuda=este->tela.tela.ajuda;
        uvria_CFEHelpTextManager_UpdateText(ajuda,1,uvria_FTSstring(0x34));
        ajuda=este->tela.tela.ajuda; uvria_CFEHelpTextManager_UpdateText(ajuda,0x12,uvria_FTSstring(0x5d));
        return;
    }
    uvria_CFEPanelScreen_AddPanel(&este->tela,1,1,1.0f); uvria_CFEPanelScreen_AddPanel(&este->tela,2,1,1.0f);
    uvria_CFEPanelScreen_AddPanel(&este->tela,4,2,1.0f); uvria_CFEPanelScreen_AddPanel(&este->tela,8,2,1.0f);
    uvria_CFESMyProfile_InitMenu(este); uvria_FE_eMode=0;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo,0x157,-1);
    uvria_CFESMyProfile_InitStats(este); uvria_CFESReplayViewer_FreeFiles();
}
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN13CFESMyProfile19iMyProfileMenuItemsE) extern int32_t uvria_CFESMyProfile_rotulos[6];
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_Menu_perfil_tela *uvria_CFEPanelMenu_cria(uvria_Menu_perfil_tela *este,uvria_CFEPanel **paineis,int32_t *textos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
/* _ZN13CFESMyProfile8InitMenuEv @00232840
 * No ARM, 0x2328e0 exigiria avançar 5 para 6 pelo caminho genérico,
 * mas o índice 5 sempre segue direto para o último painel.
*/
void uvria_CFESMyProfile_InitMenu(uvria_CFESMyProfile *este)
{
    uvria_Paineis_perfil_tela *lista=uvria_novo_vetor(sizeof *lista,0,0);
    *lista=(uvria_Paineis_perfil_tela){0};
    for (int32_t coluna=0;coluna<3;++coluna) lista->itens[coluna]=uvria_CFEPanelScreen_GetPanel(&este->tela,coluna,0);
    lista->itens[3]=uvria_CFEPanelScreen_GetPanel(&este->tela,2,1);
    lista->itens[4]=uvria_CFEPanelScreen_GetPanel(&este->tela,3,1);
    lista->itens[5]=uvria_CFEPanelScreen_GetPanel(&este->tela,3,0);
    uvria_Menu_perfil_tela *menu=uvria_novo(sizeof *menu,0,0);
    uvria_CFESMyProfile_menu=uvria_CFEPanelMenu_cria(menu,lista->itens,uvria_CFESMyProfile_rotulos,6,90,false,-1);
}
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
/* _ZN13CFESMyProfile4ExitEv @00232998 */
void uvria_CFESMyProfile_Exit(uvria_CFESMyProfile *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela); uvria_CFESReplayViewer_FreeFiles();
    if (uvria_CFESMyProfile_menu) {
        uvria_CFESMyProfile_menu->vt->destroi_e_apaga(uvria_CFESMyProfile_menu); uvria_CFESMyProfile_menu=NULL;
    }
    if (este->quadros) {
        for (size_t i=0;i<sizeof este->quadros->itens/sizeof este->quadros->itens[0];++i) {
            uvria_CFEComponent *quadro=este->quadros->itens[i];
            if (quadro) { quadro->vt->destroi_e_apaga(quadro); este->quadros->itens[i]=NULL; }
        }
        if (este->quadros) uvria_apaga_vetor(este->quadros);
    }
    este->quadros=NULL;
}
