/* Tela de opções e cópia das preferências do perfil. */
#include "uvria_CFESOptions.h"
UVRIA_JOGO(_ZTV11CFESOptions) extern const void *const uvria_vt_CFESOptions[];
UVRIA_JOGO(_ZN20CProfileGameSettingsD2Ev) extern uvria_Ajustes_opcoes *uvria_CProfileGameSettings_destroi(uvria_Ajustes_opcoes *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este,int32_t tipo,const uvria_letra *texto,int32_t id);

/* _ZN11CFESOptions12InitHelpTextEv @00235160 */
void uvria_CFESOptions_InitHelpText(uvria_CFESOptions *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    const uvria_letra *texto = uvria_FTSstring(0x34);
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, texto, -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
}

/* _ZN11CFESOptions8Render3DEv @002362c8 */
void uvria_CFESOptions_Render3D(uvria_CFESOptions *este)
{
    (void)este;
}
static void uvria_libera_opcoes(uvria_CFESOptions *este)
{
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESOptions + 2);
    uvria_CProfileGameSettings_destroi(&este->ajustes);
    uvria_CFEPanelScreen_destroi(&este->tela);
}

/* _ZN11CFESOptionsD2Ev @00236500 */
uvria_CFESOptions *uvria_CFESOptions_destroi(uvria_CFESOptions *este)
{
    uvria_libera_opcoes(este);
    return este;
}

/* _ZN11CFESOptionsD0Ev @0023653c */
void uvria_CFESOptions_destroi_e_apaga(uvria_CFESOptions *este)
{
    uvria_libera_opcoes(este);
    uvria_apaga(este);
}

/* _ZN11CFESOptions12IsFullscreenEv @00236580 */
bool uvria_CFESOptions_IsFullscreen(const uvria_CFESOptions *este)
{
    (void)este;
    return true;
}

typedef struct { uint8_t desconhecido_0[0x8aac + UVRIA_PONTEIROS(93)]; uint8_t restringe; uint8_t desconhecido_8aad[17]; bool em_partida; } uvria_TGame_opcoes;
UVRIA_LAYOUT32(uvria_TGame_opcoes, em_partida, 0x8abe);
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_Contexto_opcoes;
typedef struct { uint8_t desconhecido_0[16]; int32_t anuncios; uint8_t desconhecido_14[0x8bd8 - 20 + UVRIA_PONTEIROS(6)]; uvria_Ajustes_opcoes ajustes; } uvria_Perfil_opcoes;
typedef struct { uvria_CFEPanel *itens[4]; } uvria_Paineis_opcoes;
UVRIA_LAYOUT32(uvria_Perfil_opcoes, ajustes, 0x8bd8);
UVRIA_JOGO(tGame) extern uvria_TGame_opcoes uvria_tGame;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_opcoes *uvria_CContext_ms_pThis;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_opcoes uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile4LoadEv) extern void uvria_CMyProfile_Load(uvria_Perfil_opcoes *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t quantidade,float peso);
UVRIA_JOGO(_ZN11CFESOptions8InitMenuEi) extern void uvria_CFESOptions_InitMenu(uvria_CFESOptions *este,int32_t atual);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_PainelMenu_opcoes *uvria_CFEPanelMenu_cria(uvria_PainelMenu_opcoes *este,uvria_CFEPanel **paineis,int32_t *textos,int32_t total,int32_t tamanho,bool flag,int32_t inicial);
UVRIA_JOGO(iMenuItems) extern int32_t uvria_iMenuItems[4];
UVRIA_JOGO(iPauseMenuItems) extern int32_t uvria_iPauseMenuItems[4];
void uvria_CFESOptions_InitPanelMenu(uvria_CFESOptions *este);

/* _ZN11CFESOptions4InitEPvS0_ @002346b8
*/
void uvria_CFESOptions_Init(uvria_CFESOptions *este,void *a,void *b)
{
    (void)a; (void)b;
    este->em_partida = uvria_tGame.em_partida;
    if (uvria_CContext_ms_pThis->direcao == 2) {
        este->painel->atual = este->selecionado;
        return;
    }
    este->estado = 0;
    este->menu = NULL;
    uvria_CFEPanelScreen_AddPanel(&este->tela, 1, 4, 1.0f);
    if (!este->em_partida) uvria_CFEPanelScreen_AddPanel(&este->tela, 14, 1, 1.0f);
    if (!uvria_tGame.em_partida) uvria_CMyProfile_Load(&uvria_MP_cMyProfile);
    memcpy(&este->ajustes, &uvria_MP_cMyProfile.ajustes, sizeof este->ajustes);
    este->menu = NULL;
    uvria_CFESOptions_InitMenu(este, uvria_tGame.em_partida && uvria_tGame.restringe ? 2 : 0);
    uvria_CFESOptions_InitPanelMenu(este);
    este->painel->atual = este->selecionado;
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x149, -1);
}

static void uvria_opcao_indisponivel(uvria_PainelMenu_opcoes *menu, int indice)
{
    menu->opcoes[indice].bloqueada = true;
    menu->paineis[indice]->desconhecido_155[0] = 1;
}

/* _ZN11CFESOptions13InitPanelMenuEv @00234fe8
*/
void uvria_CFESOptions_InitPanelMenu(uvria_CFESOptions *este)
{
    uvria_Paineis_opcoes *coluna = uvria_novo_vetor(sizeof *coluna, 0, 0);
    /* As quatro entradas são substituídas antes de a coluna ser entregue ao menu. */
    memset(coluna, 0, sizeof *coluna);
    for (int i = 0; i < 4; ++i) coluna->itens[i] = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, i);
    bool pausa = este->em_partida;
    uvria_PainelMenu_opcoes *menu = uvria_novo(sizeof *menu, 0, 0);
    este->painel = uvria_CFEPanelMenu_cria(menu, coluna->itens, pausa ? uvria_iPauseMenuItems : uvria_iMenuItems, 4, 90, true, -1);
    if (uvria_tGame.em_partida && uvria_tGame.restringe) {
        uvria_opcao_indisponivel(este->painel, 0);
        uvria_opcao_indisponivel(este->painel, 1);
        uvria_opcao_indisponivel(este->painel, 3);
        este->painel->selecao = 2;
    }
}

UVRIA_JOGO(iAdvanced) extern int32_t uvria_iAdvanced[4];
UVRIA_JOGO(iAdvancedAdverts) extern int32_t uvria_iAdvancedAdverts[4];
UVRIA_JOGO(iLangOps) extern int32_t uvria_iLangOps[9];
UVRIA_JOGO(iOnOffOps) extern int32_t uvria_iOnOffOps[2];
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_CFEMenu *uvria_CFEMenu_cria(uvria_CFEMenu *este,int32_t total,int32_t *itens,int32_t a,int32_t b,int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_CFEMenu *este,int32_t indice,int32_t botao,bool trava,const int32_t *textos,int32_t inicio,int32_t total,int32_t *valor,float escala,uvria_letra **nomes,int32_t extra);

/* _ZN11CFESOptions18SetAdvancedOptionsEv @002351e4
*/
void uvria_CFESOptions_SetAdvancedOptions(uvria_CFESOptions *este)
{
    int32_t anuncios = uvria_MP_cMyProfile.anuncios;
    uvria_CFEMenu *menu = uvria_novo(sizeof *menu, 0, 0);
    este->menu = uvria_CFEMenu_cria(menu, 4, anuncios == 1 ? uvria_iAdvancedAdverts : uvria_iAdvanced, 1, anuncios == 1 ? 5 : 4, 1);
    uvria_CFEMenu_SetOption(este->menu, 0, 1, false, uvria_iLangOps, 0, 9, &uvria_MP_cMyProfile.ajustes.idioma, 1.0f, NULL, 0);
    uvria_CFEMenu_SetOption(este->menu, 1, 1, false, uvria_iOnOffOps, 0, 2, &uvria_MP_cMyProfile.ajustes.social, 1.0f, NULL, 0);
    uvria_CFEMenu_SetOption(este->menu, 2, 1, false, uvria_iOnOffOps, 0, 2, &uvria_MP_cMyProfile.ajustes.opcao_avancada, 1.0f, NULL, 0);
}

typedef struct { uint8_t desconhecido_0[12]; int32_t modo; } uvria_Partida_opcoes;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Partida_opcoes uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_Perfil_opcoes *este);
UVRIA_JOGO(_ZN20CProfileGameSettings26ApplyProfileOptionsToMatchEb) extern void uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(uvria_Ajustes_opcoes *este,bool aplicar);
UVRIA_JOGO(_ZN11CMatchSetup18SetMatchPropertiesE10EMatchTypeib13EMatchSubTypeiib) extern void uvria_CMatchSetup_SetMatchProperties(int32_t tipo,int32_t a,bool b,int32_t subtipo,int32_t lado1,int32_t lado2,bool c);
UVRIA_JOGO(_ZN20CXGSSocialNetworking8LoggedInEi) extern bool uvria_CXGSSocialNetworking_LoggedIn(int32_t rede);

/* _ZN11CFESOptions4ExitEv @00235360
*/
void uvria_CFESOptions_Exit(uvria_CFESOptions *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (este->painel) {
        uvria_CFEComponent *p = &este->painel->peca;
        p->vt->destroi_e_apaga(p); este->painel = NULL;
    }
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    if (!uvria_tGame.em_partida) {
        uvria_CProfileGameSettings_ApplyProfileOptionsToMatch(&uvria_MP_cMyProfile.ajustes, true);
        if (!uvria_CMatchSetup_ms_tInfo.modo) uvria_CMatchSetup_SetMatchProperties(0, 1, true, 0, -1, -1, false);
    }
    if (este->menu) {
        uvria_CFEComponent *p = &este->menu->peca;
        p->vt->destroi_e_apaga(p); este->menu = NULL;
    }
    if (uvria_MP_cMyProfile.ajustes.social && !uvria_CXGSSocialNetworking_LoggedIn(8)) {
        uvria_MP_cMyProfile.ajustes.social = 0;
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
}
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float x,float y,float largura,float altura,uint32_t cor);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este,bool fundo,bool sobreposto,void (*desenha)(void *),void *dados);
UVRIA_JOGO(_ZN12CFEComponent15SetManualOffsetEff) extern void uvria_CFEComponent_SetManualOffset(uvria_CFEComponent *este,float x,float y);

/* _ZN11CFESOptions6RenderEv @002361bc */
void uvria_CFESOptions_Render(uvria_CFESOptions *este)
{
    if (este->em_partida) {
        uvria_CFEPanel *p = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
        float x = uvria_CFEComponent_GetDrawX(&p->peca);
        uvria_FTS2D_DrawRectCol(x, 0, uvria_CContext_s_fViewportWidth, uvria_CContext_s_fViewportHeight, 0x801e1e1eu);
    }
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    if (este->em_partida) {
        uvria_CFEMenu *menu = este->menu;
        uvria_CFEPanel *p = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
        float x = uvria_CFEComponent_GetDrawX(&p->peca);
        p = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, 0);
        float largura = uvria_CFEComponent_GetDrawW(&p->peca);
        uvria_CFEComponent_SetManualOffset(&menu->peca, x + largura, 0);
        este->menu->peca.vt->Render(&este->menu->peca);
    }
    este->painel->peca.vt->Render(&este->painel->peca);
}
/* A área de texto é BSS privada do menu, sem nome exportado. */
UVRIA_JOGO(dado_00732330) extern uvria_letra uvria_texto_clipboard_opcoes[64];
UVRIA_JOGO(_Z31XGSClipboard_AddTextToClipboardPw) extern void uvria_XGSClipboard_AddTextToClipboard(uvria_letra *texto);
UVRIA_JOGO(_Z33XGSClipboard_GetTextFromClipboardPwi) extern void uvria_XGSClipboard_GetTextFromClipboard(uvria_letra *texto,int32_t capacidade);
/* _ZN11CFESOptions13InformationCBEiPv @00236174
*/
bool uvria_CFESOptions_InformationCB(int32_t opcao,void *dados)
{
    (void)dados;
    if (!opcao) {
        uvria_letra texto[64];
        uvria_XGSClipboard_AddTextToClipboard(uvria_texto_clipboard_opcoes);
        uvria_XGSClipboard_GetTextFromClipboard(texto,64);
    }
    return true;
}
typedef struct {
    int32_t total; uvria_letra rotulos[31][512]; float altura,largura; int32_t tipo;
} uvria_Estatistica_opcoes;
UVRIA_LAYOUT32(uvria_Estatistica_opcoes,rotulos,4);
UVRIA_LAYOUT32(uvria_Estatistica_opcoes,altura,0x7c04);
UVRIA_TAMANHO32(uvria_Estatistica_opcoes,0x7c10);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern uvria_Estatistica_opcoes *uvria_CStat_cria_tipo(uvria_Estatistica_opcoes *este,int32_t tipo);
UVRIA_JOGO(iSettings) extern int32_t uvria_iSettings[5];
UVRIA_JOGO(iDisplay) extern int32_t uvria_iDisplay[8];
UVRIA_JOGO(iAudio) extern int32_t uvria_iAudio[3];
UVRIA_JOGO(_ZN10CMyProfile17IsVIPAreaUnlockedE15EVipPassTrigger) extern bool uvria_CMyProfile_IsVIPAreaUnlocked(uvria_Perfil_opcoes *perfil,int32_t area);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino,const uvria_letra *formato,...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN11CFESOptions14GetGameOptionsEi @002362cc
 * 0x2363d4 e 0x2363d8 são inalcançáveis: 0x236314 já saiu para menu maior que 3, e o laço não altera r5.
*/
uvria_Estatistica_opcoes uvria_CFESOptions_GetGameOptions(int32_t menu)
{
    uvria_Estatistica_opcoes ficha;
    uvria_CStat_cria_tipo(&ficha,0);
    uvria_xsprintf(ficha.rotulos[0],uvria_FTSstring(uvria_iMenuItems[menu]));
    const int32_t *lista=NULL; int32_t n=0;
    switch(menu) {
    case 0: lista=uvria_iSettings; n=sizeof uvria_iSettings/sizeof *lista; break;
    case 1: lista=uvria_iDisplay; n=sizeof uvria_iDisplay/sizeof *lista; break;
    case 2: lista=uvria_iAudio; n=sizeof uvria_iAudio/sizeof *lista; break;
    case 3: lista=uvria_iAdvanced; n=sizeof uvria_iAdvanced/sizeof *lista; break;
    }
    for (int32_t i=0;i<n;++i) {
        bool trancada=menu==0 && i==1 && !uvria_CMyProfile_IsVIPAreaUnlocked(&uvria_MP_cMyProfile,5);
        const uvria_letra *rotulo=uvria_FTSstring(lista[i]);
        if (trancada) {
            const uvria_letra *aviso=uvria_FTSstring(0x9df);
            uvria_xsprintf_c(ficha.rotulos[i+1],"%s %s",rotulo,aviso);
        } else uvria_xsprintf(ficha.rotulos[i+1],rotulo);
    }
    ficha.total=n+1; return ficha;
}
