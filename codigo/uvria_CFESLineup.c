/* Montagem e apresentação da tela de escalação. */
#include "uvria_CFESLineup.h"
#include "uvria_CFEPanelMenu.h"
#include "uvria_CFEMenu.h"
#include "uvria_CTeam.h"


typedef struct {
    uint8_t desconhecido_0[9 + UVRIA_PONTEIROS(1)]; bool bloqueada;
    uint8_t desconhecido_a[0x30 - 0xa + UVRIA_PONTEIROS(3)]; const char *imagem; uint8_t desconhecido_34[4];
} uvria_Opcao_escalacao;
typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xbc - 0xa4]; uint8_t *alteradas;
    uint8_t desconhecido_c0[8]; uvria_Opcao_escalacao *opcoes;
    uvria_CFEPanel **paineis; uint8_t desconhecido_d0[8];
} uvria_Menu_escalacao;
UVRIA_LAYOUT32(uvria_Menu_escalacao, opcoes, 0xc8);
UVRIA_LAYOUT32(uvria_Menu_escalacao, paineis, 0xcc);
UVRIA_TAMANHO32(uvria_Menu_escalacao, 0xd8);
typedef struct {
    int32_t id; uint8_t lesao; uint8_t desconhecido_5[3]; int32_t energia;
    uint8_t moral; uint8_t desconhecido_d[0x2c - 0xd]; uint8_t duracao;
    uint8_t desconhecido_2d[0x34 - 0x2d]; uint8_t transferivel, emprestado;
    uint8_t desconhecido_36[0x40 - 0x36];
} uvria_Estado_escalacao;
UVRIA_LAYOUT_FIXO(uvria_Estado_escalacao, transferivel, 0x34);
UVRIA_TAMANHO_FIXO(uvria_Estado_escalacao, 0x40);

UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZTV10CFESLineup) extern const void *const uvria_vt_CFESLineup[];
UVRIA_JOGO(_ZN10CFESLineup16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESLineup_dialogo;
UVRIA_JOGO(_ZN10CFESLineup12m_pPanelMenuE) extern uvria_Menu_escalacao *uvria_CFESLineup_painel_menu;

/* _ZN10CFESLineupC2Ev @0026d124 */
uvria_CFESLineup *uvria_CFESLineup_cria(uvria_CFESLineup *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESLineup + 2);
    uvria_CFESLineup_dialogo = NULL;
    este->animacao_destaque = NULL;
    uvria_CFESLineup_painel_menu = NULL;
    return este;
}

/* _ZN10CFESLineup6RenderEv @00271628 */
void uvria_CFESLineup_Render(uvria_CFESLineup *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    uvria_Menu_escalacao *menu = uvria_CFESLineup_painel_menu;
    if (menu) menu->peca.vt->Render(&menu->peca);
}

/* _ZN10CFESLineupD0Ev @00271c18 */
void uvria_CFESLineup_destroi_e_apaga(uvria_CFESLineup *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN10CFESLineup12IsFullscreenEv @00271c28 */
bool uvria_CFESLineup_IsFullscreen(const uvria_CFESLineup *este)
{
    (void)este;
    return true;
}

/* Campos do desenho do campo usados pela tela, sem impor a estrutura à classe CFEPitch. */
typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[8 + UVRIA_PONTEIROS(2)];
    bool mostra_a, mostra_b;
    uint8_t desconhecido_ae;
    bool mostra_c;
    uint8_t desconhecido_b0[0xd0 - 0xb0];
} uvria_CFEPitch_escalacao;
UVRIA_LAYOUT32(uvria_CFEPitch_escalacao, mostra_a, 0xac);
UVRIA_LAYOUT32(uvria_CFEPitch_escalacao, mostra_b, 0xad);
UVRIA_LAYOUT32(uvria_CFEPitch_escalacao, mostra_c, 0xaf);
UVRIA_TAMANHO32(uvria_CFEPitch_escalacao, 0xd0);

UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN8CFEPanel17NullAllComponentsEv) extern void uvria_CFEPanel_NullAllComponents(uvria_CFEPanel *este);
UVRIA_JOGO(_ZN10CFESLineup9ms_pPitchE) extern uvria_CFEPitch_escalacao *uvria_CFESLineup_campo;
UVRIA_JOGO(_ZN10CFESLineup8ms_pTeamE) extern uvria_CTeam *uvria_CFESLineup_time;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN8CFEPitchC1Ev) extern uvria_CFEPitch_escalacao *uvria_CFEPitch_cria(uvria_CFEPitch_escalacao *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFEPitch5SetupEP5CTeamfbb) extern void uvria_CFEPitch_Setup(uvria_CFEPitch_escalacao *este, uvria_CTeam *time, float altura, bool ativo, bool secundario);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, uvria_CFEComponent *peca, float x, float y, int32_t ancora, bool a, bool b);

/* _ZN10CFESLineup10SetupPitchEv @0026d958
*/
void uvria_CFESLineup_SetupPitch(uvria_CFESLineup *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_CFEPanel_NullAllComponents(painel);
    uvria_CFEPitch_escalacao *campo = uvria_CFESLineup_campo;
    if (campo) campo->peca.vt->destroi_e_apaga(&campo->peca);
    campo = uvria_novo(sizeof *campo, 0, 0);
    uvria_CFEPitch_cria(campo);
    uvria_CFESLineup_campo = campo;
    uvria_CTeam *time = uvria_CFESLineup_time;
    float altura = uvria_CFEComponent_GetDrawH(&painel->peca);
    uvria_CFEPitch_Setup(campo, time, altura, true, false);
    campo = uvria_CFESLineup_campo;
    campo->mostra_a = false;
    campo->mostra_b = false;
    campo->mostra_c = false;
    float largura = uvria_CFEComponent_GetDrawW(&painel->peca);
    altura = uvria_CFEComponent_GetDrawH(&painel->peca);
    uvria_CFEPanel_AddComponent(painel, &campo->peca, (largura - altura) * 0.5f, 1.0f, 0, false, false);
}

typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xb4 - 0xa4];
    float altura, largura;
    uint8_t desconhecido_bc[0xd0 - 0xbc];
    uvria_Mudanca_menu *mudancas;
    uint8_t desconhecido_d4[8];
    uvria_Opcao_menu *opcoes;
    uint8_t desconhecido_e0[8];
    bool ajustavel;
    uint8_t desconhecido_e9[3];
    int32_t coluna;
} uvria_CFEMenu_escalacao;
UVRIA_LAYOUT32(uvria_CFEMenu_escalacao, altura, 0xb4);
UVRIA_LAYOUT32(uvria_CFEMenu_escalacao, mudancas, 0xd0);
UVRIA_LAYOUT32(uvria_CFEMenu_escalacao, opcoes, 0xdc);
UVRIA_LAYOUT32(uvria_CFEMenu_escalacao, ajustavel, 0xe8);
UVRIA_TAMANHO32(uvria_CFEMenu_escalacao, 0xf0);
typedef struct { uvria_letra letras[256]; } uvria_Nome_formacao;
typedef struct { uvria_Nome_formacao *nomes[20]; } uvria_Textos_formacao;

UVRIA_JOGO(_ZN10CFESLineup18m_iLineupFormationE) extern int32_t uvria_CFESLineup_formacao;
UVRIA_JOGO(_ZN10CFESLineup19m_iInitialFormationE) extern int32_t uvria_CFESLineup_formacao_inicial;
UVRIA_JOGO(_ZN10CFESLineup19m_iLineupPhilosophyE) extern int32_t uvria_CFESLineup_estilo;
UVRIA_JOGO(_ZN10CFESLineup20m_iInitialPhilosophyE) extern int32_t uvria_CFESLineup_estilo_inicial;
UVRIA_JOGO(_ZN10CFESLineup15ms_pTacticsMenuE) extern uvria_CFEMenu_escalacao *uvria_CFESLineup_menu_tatico;
UVRIA_JOGO(_ZN12CTeamTactics18GetPhilosopyOptionEi) extern int uvria_CTeamTactics_GetPhilosopyOption(int32_t estilo);
UVRIA_JOGO(_ZN12CTeamTactics16GetFormationNameEi) extern const char *uvria_CTeamTactics_GetFormationName(int32_t formacao);
UVRIA_JOGO(_ZN12CTeamTactics19ms_iPhilosophyNamesE) extern const int32_t uvria_CTeamTactics_ms_iPhilosophyNames[3];
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_CFEMenu_escalacao *uvria_CFEMenu_cria(uvria_CFEMenu_escalacao *este, int32_t total, int32_t *itens, int32_t a, int32_t b, int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_CFEMenu_escalacao *este, int32_t indice, int32_t botao, bool trava, const int32_t *textos, int32_t inicio, int32_t total, int32_t *valor, float escala, uvria_Nome_formacao **nomes, int32_t extra);

/* _ZN10CFESLineup16SetupTacticsMenuEv @0026da74
*/
void uvria_CFESLineup_SetupTacticsMenu(uvria_CFESLineup *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_CFESLineup_formacao = uvria_CFESLineup_time->formacao;
    uvria_CFESLineup_estilo = uvria_CTeamTactics_GetPhilosopyOption(uvria_CFESLineup_time->estilo);
    uvria_CFESLineup_formacao_inicial = uvria_CFESLineup_formacao;
    uvria_CFESLineup_estilo_inicial = uvria_CFESLineup_estilo;

    uvria_Textos_formacao *lista = uvria_novo_vetor(sizeof *lista, 0, 0);
    for (int32_t i = 0; i < 20; ++i) {
        uvria_Nome_formacao *nome = uvria_novo_vetor(sizeof *nome, 0, 0);
        lista->nomes[i] = nome;
        uvria_xstrcpy(nome->letras, (const uvria_letra *)uvria_CTeamTactics_GetFormationName(i));
    }
    uvria_CFEMenu_escalacao *menu = uvria_CFESLineup_menu_tatico;
    if (menu) menu->peca.vt->destroi_e_apaga(&menu->peca);
    menu = uvria_novo(sizeof *menu, 0, 0);
    uvria_CFESLineup_menu_tatico = menu = uvria_CFEMenu_cria(menu, 2, NULL, 1, 2, 1);
    menu->ajustavel = true;
    menu->coluna = 1;
    uvria_CFEMenu_SetOption(menu, 0, 2, false, NULL, 0, 20, &uvria_CFESLineup_formacao, 1.0f, lista->nomes, 0);
    uvria_CFEMenu_SetOption(uvria_CFESLineup_menu_tatico, 1, 2, false, uvria_CTeamTactics_ms_iPhilosophyNames, 0, 3, &uvria_CFESLineup_estilo, 1.0f, NULL, 0);
    menu = uvria_CFESLineup_menu_tatico;
    menu->largura = uvria_CFEComponent_GetDrawW(&painel->peca);
    menu = uvria_CFESLineup_menu_tatico;
    menu->altura = uvria_CFEComponent_GetDrawH(&painel->peca) * 0.15f;
    menu = uvria_CFESLineup_menu_tatico;
    float y = uvria_CFEComponent_GetDrawH(&painel->peca);
    y += -0.3f * uvria_CFEComponent_GetDrawH(&painel->peca);
    uvria_CFEPanel_AddComponent(painel, &menu->peca, 0, y, 0, false, false);
    uvria_CFESLineup_menu_tatico->peca.desconhecido_1c[0] = 1;
    for (int32_t i = 0; i < 20; ++i) {
        if (lista->nomes[i]) { uvria_apaga_vetor(lista->nomes[i]); lista->nomes[i] = NULL; }
    }
    uvria_apaga_vetor(lista);
}

#include "uvria_CTeamManagement.h"

typedef struct { uvria_CFEComponent peca; uvria_CFEComponent *tabela; } uvria_CFETeamTable_escalacao;
UVRIA_LAYOUT32(uvria_CFETeamTable_escalacao, tabela, 0xa4);
typedef struct { uint8_t desconhecido_0[0x24]; uvria_letra nome[16]; } uvria_Jogador_titulo;
typedef struct { uint8_t dados[0x1c + UVRIA_PONTEIROS(5)]; } uvria_Texturas_uniforme_escalacao;
UVRIA_JOGO(_ZN10CFESLineup13ms_pTeamTableE) extern uvria_CFETeamTable_escalacao *uvria_CFESLineup_tabela;
UVRIA_JOGO(_ZN10CFESLineup17ms_pCurrentPlayerE) extern uvria_TPlayerInfo *uvria_CFESLineup_jogador;
UVRIA_JOGO(_ZN10CFESLineup22ms_pCurrentPlayerStateE) extern uvria_Estado_escalacao *uvria_CFESLineup_estado;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog14ms_pPlayerInfoE) extern uvria_Jogador_titulo *uvria_CFEPlayerInfoDialog_jogador;
UVRIA_JOGO(_ZN10CFESLineup20ms_tBuildKitTexturesE) extern uvria_Texturas_uniforme_escalacao uvria_CFESLineup_texturas;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialogC2Ev) extern uvria_CFEComponent *uvria_CFEPlayerInfoDialog_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog4InitE17EPlayerDialogType17EPlayerDialogMode5TRect) extern void uvria_CFEPlayerInfoDialog_Init(uvria_CFEComponent *este,int32_t tipo,int32_t modo, uvria_TRect area);
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_Estado_escalacao *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este,int32_t id);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este, int32_t time, uvria_TPlayerInfo *jogador, int32_t uniforme, uvria_Texturas_uniforme_escalacao *texturas, void *estatisticas, int32_t indice, int32_t modo);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *texto);

/* _ZN10CFESLineup17SetupPlayerDialogEi @0026e2dc
*/
void uvria_CFESLineup_SetupPlayerDialog(uvria_CFESLineup *este, int32_t indice)
{
    uvria_CFEComponent *antigo = uvria_CFESLineup_dialogo;
    if (antigo) { antigo->vt->destroi_e_apaga(antigo); uvria_CFESLineup_dialogo = NULL; }
    uvria_CFESLineup_dialogo = uvria_CFEPlayerInfoDialog_cria(uvria_novo(sizeof *antigo, 0, 0));
    (void)uvria_CFEComponent_GetDrawX(uvria_CFESLineup_tabela->tabela);
    (void)uvria_CFEComponent_GetDrawW(uvria_CFESLineup_tabela->tabela);
    uvria_CFEComponent *dialogo = uvria_CFESLineup_dialogo;
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_CFEPlayerInfoDialog_Init(dialogo, 1, 0, uvria_CFEComponent_GetDrawRect(&painel->peca));
    uvria_CTeam *time = uvria_CFESLineup_time;
    uvria_CFESLineup_jogador = &time->jogadores[indice];
    uvria_CTeamManagement *tecnico = uvria_CTeam_GetTeamMan(time);
    uvria_CFESLineup_estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, uvria_CFESLineup_jogador->id);
    dialogo = uvria_CFESLineup_dialogo;
    int32_t id = uvria_CSeason_GetUserTeamID();
    uvria_CFEPlayerInfoDialog_SetupPlayer(dialogo, id, uvria_CFESLineup_jogador, 0, &uvria_CFESLineup_texturas, NULL, -1, 0);
    painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_CFEPanel_AddComponent(painel, uvria_CFESLineup_dialogo, 0, 0, 0, false, false);
    uvria_CFEPanel_SetTitle(painel, uvria_CFEPlayerInfoDialog_jogador->nome);
}

typedef struct { uvria_CFEPanel *itens[4]; } uvria_Paineis_escalacao;
UVRIA_JOGO(iButtonText) extern int32_t uvria_iButtonText[4];
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_Menu_escalacao *uvria_CFEPanelMenu_cria(uvria_Menu_escalacao *este, uvria_CFEPanel **paineis, int32_t *textos, int32_t total, int32_t tamanho, bool flag, int32_t inicial);

static void uvria_bloqueio_escalacao(uvria_Menu_escalacao *menu, int indice, bool bloqueio)
{
    menu->opcoes[indice].bloqueada = bloqueio;
    /* O primeiro byte depois de vip é o bloqueio visual desse painel. */
    menu->paineis[indice]->desconhecido_155[0] = bloqueio;
}
static bool uvria_bloqueia_contrato(const uvria_Estado_escalacao *estado)
{
    return estado->emprestado || estado->duracao >= 5 || estado->transferivel;
}

/* _ZN10CFESLineup12SetupButtonsEv @0026e4a0
*/
void uvria_CFESLineup_SetupButtons(uvria_CFESLineup *este)
{
    uvria_Paineis_escalacao *coluna = uvria_novo_vetor(sizeof *coluna, 0, 0);
    memset(coluna, 0, sizeof *coluna);
    for (int i = 0; i < 4; ++i)
        coluna->itens[i] = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, i + 1);
    uvria_Menu_escalacao *menu = uvria_novo(sizeof *menu, 0, 0);
    menu = uvria_CFEPanelMenu_cria(menu, coluna->itens, uvria_iButtonText, 4, 90, false, -1);
    uvria_CFESLineup_painel_menu = menu;
    if (!menu) return;
    uvria_Estado_escalacao *estado = uvria_CFESLineup_estado;
    uvria_bloqueio_escalacao(menu, 0, uvria_bloqueia_contrato(estado));
    menu = uvria_CFESLineup_painel_menu;
    bool bloqueia = estado->emprestado != 0;
    if (menu) uvria_bloqueio_escalacao(menu, 1, bloqueia);
}

typedef struct { uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)]; bool em_partida; } uvria_TGame_escalacao;
UVRIA_LAYOUT32(uvria_TGame_escalacao, em_partida, 0x8abe);
UVRIA_JOGO(tGame) extern uvria_TGame_escalacao uvria_tGame;
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN10CFESLineup14ms_eLineupModeE) extern int32_t uvria_CFESLineup_modo;
UVRIA_JOGO(_ZN10CFESLineup10ms_eTMModeE) extern int32_t uvria_CFESLineup_modo_tecnico;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este,int32_t tipo,bool ativo);
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto);

/* _ZN10CFESLineup12InitHelpTextEv @0026e728
*/
void uvria_CFESLineup_InitHelpText(uvria_CFESLineup *este)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    uvria_CFEHelpTextManager *ajuda = tela->ajuda;
    const uvria_letra *texto = uvria_FTSstring(0x34);
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, texto, -1);
    uvria_CFEHelpTextManager_NewHelpText(tela->ajuda, 2, NULL, -1);
    uvria_CFEHelpTextManager_SetActive(tela->ajuda, 2, false);
    if ((uvria_FE_eMode == 3 || uvria_FE_eMode == 12) && !uvria_CFESLineup_modo) {
        uvria_CFEHelpTextManager_NewHelpText(tela->ajuda, 22, NULL, -1);
        ajuda = tela->ajuda;
        texto = uvria_FTSstring(uvria_CFESLineup_modo_tecnico ? 0xac2 : 0xac3);
        uvria_CFEHelpTextManager_UpdateText(ajuda, 22, texto);
    }
    if (!uvria_tGame.em_partida) {
        uvria_CFEHelpTextManager_NewHelpText(tela->ajuda, 3, NULL, -1);
        uvria_CFEHelpTextManager_SetActive(tela->ajuda, 3, false);
    }
}

UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);

UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN10CFESLineup15ms_bSetupTablesE) extern bool uvria_CFESLineup_atualiza_tabelas;
UVRIA_JOGO(_ZN10CFESLineup17ms_bUpdateButtonsE) extern bool uvria_CFESLineup_atualiza_botoes;
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool a,const char *nome);

static bool uvria_muda_lista_transferencias(int32_t escolha, uvria_TPlayerInfo *jogador, bool listar)
{
    uvria_CTeamManagement *tecnico = uvria_CTeam_GetTeamMan(uvria_CFESLineup_time);
    uvria_Estado_escalacao *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, jogador->id);
    if (escolha) return false;
    estado->transferivel = listar;
    if (listar) estado->moral = estado->moral > 24 ? estado->moral - 25 : 0;
    else estado->moral = (uint8_t)(estado->moral + 15); /* A soma original volta a zero antes do clamp. */
    estado->moral = (uint8_t)uvria_XMATH_Clamp(estado->moral, 0, 100);
    uvria_CFEComponent *dialogo = uvria_CFESLineup_dialogo;
    int32_t time = uvria_CSeason_GetUserTeamID();
    uvria_CFEPlayerInfoDialog_SetupPlayer(dialogo, time, jogador, 0, &uvria_CFESLineup_texturas, NULL, -1, 0);
    uvria_CFESLineup_atualiza_tabelas = true;
    uvria_CFESLineup_atualiza_botoes = true;
    bool trava = uvria_bloqueia_contrato(uvria_CFESLineup_estado);
    if (uvria_CFESLineup_painel_menu) uvria_bloqueio_escalacao(uvria_CFESLineup_painel_menu, 0, trava);
    uvria_CSeason_Save(false, NULL);
    return false;
}

/* _ZN10CFESLineup14UnlistPlayerCBEiPv @00270acc
*/
bool uvria_CFESLineup_UnlistPlayerCB(int32_t escolha, uvria_TPlayerInfo *jogador)
{
    return uvria_muda_lista_transferencias(escolha, jogador, false);
}

/* _ZN10CFESLineup20TransferListPlayerCBEiPv @00270c60
*/
bool uvria_CFESLineup_TransferListPlayerCB(int32_t escolha, uvria_TPlayerInfo *jogador)
{
    return uvria_muda_lista_transferencias(escolha, jogador, true);
}

UVRIA_JOGO(_ZN20CFESelectShirtNumber23ms_iSelectedShirtNumberE) extern int32_t uvria_CFESelectShirtNumber_numero;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog18UpdateAtlasTextureEv) extern void uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFETeamTable23UpdateSelectedPlayerRowEv) extern void uvria_CFETeamTable_UpdateSelectedPlayerRow(uvria_CFETeamTable_escalacao *este);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern uint8_t *uvria_CDataBase_GetTeamSpecificData(int32_t time,int32_t id,void *ligacao,int32_t indice);
UVRIA_JOGO(_ZN9CDataBase4SaveEPKc) extern void uvria_CDataBase_Save(const char *nome);

/* _ZN10CFESLineup14EditShirtNumCBEiPv @0027122c
*/
bool uvria_CFESLineup_EditShirtNumCB(int32_t escolha,void *dado)
{
    (void)dado;
    if (escolha == 1) {
        uvria_CFESLineup_atualiza_tabelas = true;
        uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFESLineup_dialogo);
        uvria_CFETeamTable_UpdateSelectedPlayerRow(uvria_CFESLineup_tabela);
    } else if (!escolha) {
        uint8_t numero = (uint8_t)uvria_CFESelectShirtNumber_numero;
        int32_t time = uvria_CSeason_GetUserTeamID();
        uint8_t *numero_no_time = uvria_CDataBase_GetTeamSpecificData(time, uvria_CFESLineup_jogador->id, NULL, 0);
        *numero_no_time = numero;
        uvria_CFESLineup_jogador->desconhecido_54[1] = numero;
        uvria_CFESLineup_atualiza_tabelas = true;
        uvria_CDataBase_Save(NULL);
        uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFESLineup_dialogo);
    }
    return false;
}

UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(MP_cMyProfile) extern uint8_t uvria_MP_cMyProfile[1];
UVRIA_JOGO(_ZN7CSeason20GetHealPlayerCreditsEii) extern int32_t uvria_CSeason_GetHealPlayerCredits(int32_t lesao,int32_t energia);
UVRIA_JOGO(_ZN10CMyProfile10GetCreditsEv) extern int32_t uvria_CMyProfile_GetCredits(void *este);
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
UVRIA_JOGO(_ZN7CSeason10HealPlayerEP11TPlayerInfoP18TSeasonPlayerState) extern void uvria_CSeason_HealPlayer(uvria_TPlayerInfo *jogador,uvria_Estado_escalacao *estado);
UVRIA_JOGO(_ZN14CLoadingScreen15ms_bSetupTablesE) extern bool uvria_CLoadingScreen_atualiza_tabelas;
UVRIA_JOGO(_ZN8CCredits24NotEnoughCreditsCallbackEiPv) extern bool uvria_CCredits_NotEnoughCreditsCallback(int32_t escolha,void *dados);

/* _ZN10CFESLineup18HealPlayerCallbackEiPv @00271310 : saldo igual ao custo não basta no original.
*/
bool uvria_CFESLineup_HealPlayerCallback(int32_t escolha,uvria_TPlayerInfo *jogador)
{
    uvria_CTeamManagement *tecnico = uvria_CTeam_GetTeamMan(uvria_CFESLineup_time);
    uvria_Estado_escalacao *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, jogador->id);
    if (escolha) return false;
    uvria_CREDITS_eSpendTrigger = 8;
    int32_t custo = uvria_CSeason_GetHealPlayerCredits(estado->lesao, estado->energia);
    if (custo < uvria_CMyProfile_GetCredits(uvria_MP_cMyProfile)) {
        uvria_CCredits_SubtractCredits(custo);
        uvria_CSeason_HealPlayer(jogador, estado);
        uvria_CSeason_Save(false, NULL);
        uvria_CLoadingScreen_atualiza_tabelas = true;
        uvria_CFESLineup_atualiza_tabelas = true;
    } else {
        const uvria_letra *titulo = uvria_FTSstring(0x5d);
        const uvria_letra *mensagem = uvria_FTSstring(0x63d);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CCredits_NotEnoughCreditsCallback, NULL, 4, titulo, mensagem, 0, NULL, 0, 128, false);
    }
    return false;
}

UVRIA_JOGO(_ZN10CFESLineup13ms_pRolesMenuE) extern uvria_CFEComponent *uvria_CFESLineup_menu_funcoes;
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_Texturas_uniforme_escalacao *texturas);
UVRIA_JOGO(_ZN8CGfxKits11EndBuildKitEv) extern void uvria_CGfxKits_EndBuildKit(void);

/* _ZN10CFESLineup4ExitEv @00271458
*/
void uvria_CFESLineup_Exit(uvria_CFESLineup *este)
{
    uvria_CFEPanelScreen_Exit(&este->tela);
    if (uvria_CFESLineup_campo) {
        uvria_CFEComponent *p = &uvria_CFESLineup_campo->peca;
        p->vt->destroi_e_apaga(p); uvria_CFESLineup_campo = NULL;
    }
    if (uvria_CFESLineup_tabela) {
        uvria_CFEComponent *p = &uvria_CFESLineup_tabela->peca;
        p->vt->destroi_e_apaga(p); uvria_CFESLineup_tabela = NULL;
    }
    if (uvria_CFESLineup_menu_tatico) {
        uvria_CFEComponent *p = &uvria_CFESLineup_menu_tatico->peca;
        p->vt->destroi_e_apaga(p); uvria_CFESLineup_menu_tatico = NULL;
    }
    if (uvria_CFESLineup_menu_funcoes) {
        uvria_CFEComponent *p = uvria_CFESLineup_menu_funcoes;
        p->vt->destroi_e_apaga(p); uvria_CFESLineup_menu_funcoes = NULL;
    }
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESLineup_texturas);
    uvria_CGfxKits_EndBuildKit();
    if (uvria_CFESLineup_dialogo) {
        uvria_CFEComponent *p = uvria_CFESLineup_dialogo;
        p->vt->destroi_e_apaga(p); uvria_CFESLineup_dialogo = NULL;
    }
    if (uvria_CFESLineup_painel_menu) {
        uvria_CFEComponent *p = &uvria_CFESLineup_painel_menu->peca;
        p->vt->destroi_e_apaga(p); uvria_CFESLineup_painel_menu = NULL;
    }
}

UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(uvria_CFEScreen *este);
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *este,int32_t grupo,bool final);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8Render3DEP5TRect) extern void uvria_CFEPlayerInfoDialog_Render3D(uvria_CFEComponent *este,uvria_TRect *area);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog13Render3DPropsEv) extern void uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFEComponent *este);

/* _ZN10CFESLineup8Render3DEv @00271684
*/
void uvria_CFESLineup_Render3D(uvria_CFESLineup *este)
{
    if (uvria_CFESLineup_modo_tecnico != 1 || !uvria_CFESLineup_dialogo) return;
    uvria_CFEScreen_SetupDefaultOrthoCamera(&este->tela.tela);
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_TRect area = uvria_CFEComponent_GetDrawRect(&painel->peca);
    uvria_CFEPlayerInfoDialog_Render3D(uvria_CFESLineup_dialogo, &area);
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch, -1, true);
    uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFESLineup_dialogo);
}
UVRIA_JOGO(_ZN23CFEPlayerContractDialog12GetWageOfferEv) extern int32_t uvria_CFEPlayerContractDialog_GetWageOffer(void);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog15GetRenewalYearsEv) extern int32_t uvria_CFEPlayerContractDialog_GetRenewalYears(void);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino,const uvria_letra *formato,...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_ZN10CFESLineup22RenewContractConfirmCBEiPv) extern bool uvria_CFESLineup_RenewContractConfirmCB(int32_t opcao,void *dados);
/* _ZN10CFESLineup15OfferContractCBEiPv @00270944
 * O título de cancelamento tem um nome; o de renovação usa nome, anos e salário.
 * Prova complementar da confirmação: opcao=0 ret(uvria_FTSstring)=texto:%s/%d/%s.
 * O caso 1 rejeita anos-1 em lugar de anos+1; os dois ramos usam formatos diferentes.
*/
bool uvria_CFESLineup_OfferContractCB(int32_t opcao,void *dados)
{
    (void)dados;
    uvria_letra temporario[512],mensagem[512];
    if (opcao==1) {
        const uvria_letra *formato=uvria_FTSstring(0x9bb);
        const uvria_letra *nome=uvria_FESU_GetPlayerName(temporario,uvria_CFESLineup_jogador,256.0f);
        uvria_xsprintf(mensagem,formato,nome);
        const uvria_letra *titulo=uvria_FTSstring(0x93b);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,mensagem,1,NULL,0,128,true);
    } else if (opcao==0) {
        int32_t salario=uvria_CFEPlayerContractDialog_GetWageOffer();
        int32_t anos=uvria_CFEPlayerContractDialog_GetRenewalYears();
        const uvria_letra *formato=uvria_FTSstring(0xa64);
        const uvria_Jogador_titulo *jogador=(const uvria_Jogador_titulo *)uvria_CFESLineup_jogador;
        const uvria_letra *valor=uvria_FESU_GetMoneyString(salario,-1,-1,-1,true);
        uvria_xsprintf(temporario,formato,jogador->nome,anos+1,valor);
        uvria_xsprintf_c(mensagem,"%s",temporario);
        const uvria_letra *titulo=uvria_FTSstring(0x7ed);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESLineup_RenewContractConfirmCB,NULL,1,titulo,mensagem,0,NULL,0,128,true);
    }
    return false;
}
