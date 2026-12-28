/* Situação do elenco e seleção de jogadores da lista de transferências. */
#include "uvria_CFESTransfersSquadStatus.h"
#include "uvria_CFEPanelMenu.h"
#include "uvria_CTeam.h"
#include "uvria_CTeamManagement.h"


typedef struct {
    uint8_t desconhecido_0[9 + UVRIA_PONTEIROS(1)]; bool bloqueada;
    uint8_t desconhecido_a[0x30 - 0xa + UVRIA_PONTEIROS(3)]; const char *imagem; uint8_t desconhecido_34[4];
} uvria_Opcao_situacao;
typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xbc - 0xa4]; uint8_t *alteradas;
    uint8_t desconhecido_c0[8]; uvria_Opcao_situacao *opcoes;
    uvria_CFEPanel **paineis; uint8_t desconhecido_d0[8];
} uvria_Menu_situacao;
UVRIA_LAYOUT32(uvria_Menu_situacao, opcoes, 0xc8);
UVRIA_LAYOUT32(uvria_Menu_situacao, paineis, 0xcc);
UVRIA_TAMANHO32(uvria_Menu_situacao, 0xd8);
typedef struct {
    int32_t id; uint8_t lesao; uint8_t desconhecido_5[3]; int32_t energia;
    uint8_t moral; uint8_t desconhecido_d[0x2c - 0xd]; uint8_t duracao;
    uint8_t desconhecido_2d[0x34 - 0x2d]; uint8_t transferivel, emprestado;
    uint8_t desconhecido_36[0x40 - 0x36];
} uvria_Estado_situacao;
UVRIA_LAYOUT_FIXO(uvria_Estado_situacao, transferivel, 0x34);
UVRIA_TAMANHO_FIXO(uvria_Estado_situacao, 0x40);

typedef struct uvria_CFETeamTable_situacao uvria_CFETeamTable_situacao;
typedef struct {
    void (*destroi)(uvria_CFETeamTable_situacao *);
    void (*destroi_e_apaga)(uvria_CFETeamTable_situacao *);
    bool (*Process)(uvria_CFETeamTable_situacao *); void (*Render)(uvria_CFETeamTable_situacao *);
    void (*SetW)(uvria_CFETeamTable_situacao *,float); void (*SetH)(uvria_CFETeamTable_situacao *,float);
    float (*GetXOffset)(uvria_CFETeamTable_situacao *); float (*GetYOffset)(uvria_CFETeamTable_situacao *);
} uvria_CFETeamTable_vt_situacao;
struct uvria_CFETeamTable_situacao { const uvria_CFETeamTable_vt_situacao *vt; };

typedef struct { uint8_t desconhecido_0[0x24]; uvria_letra nome[16]; } uvria_Jogador_titulo;
typedef struct { uint8_t dados[0x1c + UVRIA_PONTEIROS(5)]; } uvria_Texturas_uniforme_situacao;
UVRIA_JOGO(_ZN14CFEPanelScreenC2Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_cria(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN14CFEPanelScreenD1Ev) extern uvria_CFEPanelScreen *uvria_CFEPanelScreen_destroi(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN14CFEPanelScreen6RenderEbbPFvPvES0_) extern void uvria_CFEPanelScreen_Render(uvria_CFEPanelScreen *este, bool fundo, bool sobreposto, void (*desenha)(void *), void *dados);
UVRIA_JOGO(_ZTV24CFESTransfersSquadStatus) extern const void *const uvria_vt_CFESTransfersSquadStatus[];
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESTransfersSquadStatus_dialogo;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus12m_pPanelMenuE) extern uvria_Menu_situacao *uvria_CFESTransfersSquadStatus_painel_menu;
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este, int32_t coluna, int32_t ordem);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(uvria_CFEScreen *este);
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *este,int32_t grupo,bool final);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8Render3DEP5TRect) extern void uvria_CFEPlayerInfoDialog_Render3D(uvria_CFEComponent *este,uvria_TRect *area);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog13Render3DPropsEv) extern void uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFEComponent *este);

/* _ZN24CFESTransfersSquadStatusC2Ev @0026381c */
uvria_CFESTransfersSquadStatus *uvria_CFESTransfersSquadStatus_cria(uvria_CFESTransfersSquadStatus *este)
{
    uvria_CFEPanelScreen_cria(&este->tela);
    este->tela.tela.vt = (const uvria_CFEScreen_vt *)(uvria_vt_CFESTransfersSquadStatus + 2);
    uvria_CFESTransfersSquadStatus_dialogo = NULL;
    este->animacao_destaque = NULL;
    return este;
}

/* _ZN24CFESTransfersSquadStatus12InitHelpTextEv @00264494 */
void uvria_CFESTransfersSquadStatus_InitHelpText(uvria_CFESTransfersSquadStatus *este)
{
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    const uvria_letra *texto = uvria_FTSstring(0x34);
    uvria_CFEHelpTextManager_NewHelpText(ajuda, 1, texto, -1);
    uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 6, NULL, -1);
}

/* _ZN24CFESTransfersSquadStatus8Render3DEv @002645d4
 */
void uvria_CFESTransfersSquadStatus_Render3D(uvria_CFESTransfersSquadStatus *este)
{
    uvria_CFEScreen_SetupDefaultOrthoCamera(&este->tela.tela);
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_TRect area = uvria_CFEComponent_GetDrawRect(&painel->peca);
    uvria_CFEPlayerInfoDialog_Render3D(uvria_CFESTransfersSquadStatus_dialogo, &area);
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch, -1, true);
    uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFESTransfersSquadStatus_dialogo);
}

/* _ZN24CFESTransfersSquadStatus6RenderEv @00264664 */
void uvria_CFESTransfersSquadStatus_Render(uvria_CFESTransfersSquadStatus *este)
{
    uvria_CFEPanelScreen_Render(&este->tela, true, false, NULL, NULL);
    uvria_Menu_situacao *menu = uvria_CFESTransfersSquadStatus_painel_menu;
    menu->peca.vt->Render(&menu->peca);
}

/* _ZN24CFESTransfersSquadStatusD0Ev @00265e24 */
void uvria_CFESTransfersSquadStatus_destroi_e_apaga(uvria_CFESTransfersSquadStatus *este)
{
    uvria_CFEPanelScreen_destroi(&este->tela);
    uvria_apaga(este);
}

/* _ZN24CFESTransfersSquadStatus12IsFullscreenEv @00265e34 */
bool uvria_CFESTransfersSquadStatus_IsFullscreen(const uvria_CFESTransfersSquadStatus *este)
{
    (void)este;
    return true;
}

UVRIA_JOGO(_ZN24CFESTransfersSquadStatus8ms_pTeamE) extern uvria_CTeam *uvria_CFESTransfersSquadStatus_time;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus13ms_pTeamTableE) extern uvria_CFETeamTable_situacao *uvria_CFESTransfersSquadStatus_tabela;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus17ms_pCurrentPlayerE) extern uvria_TPlayerInfo *uvria_CFESTransfersSquadStatus_jogador;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus22ms_pCurrentPlayerStateE) extern uvria_Estado_situacao *uvria_CFESTransfersSquadStatus_estado;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus20ms_tBuildKitTexturesE) extern uvria_Texturas_uniforme_situacao uvria_CFESTransfersSquadStatus_texturas;
UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_Estado_situacao *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este,int32_t id);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este, int32_t time, uvria_TPlayerInfo *jogador, int32_t uniforme, uvria_Texturas_uniforme_situacao *texturas, void *estatisticas, int32_t indice, int32_t modo);
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *este,const uvria_letra *texto);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor,int32_t minimo,int32_t maximo);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus15ms_bSetupTablesE) extern bool uvria_CFESTransfersSquadStatus_atualiza_tabelas;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus17ms_bUpdateButtonsE) extern bool uvria_CFESTransfersSquadStatus_atualiza_botoes;
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool a,const char *nome);
UVRIA_JOGO(_ZN20CFESelectShirtNumber23ms_iSelectedShirtNumberE) extern int32_t uvria_CFESelectShirtNumber_numero;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog18UpdateAtlasTextureEv) extern void uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFETeamTable23UpdateSelectedPlayerRowEv) extern void uvria_CFETeamTable_UpdateSelectedPlayerRow(uvria_CFETeamTable_situacao *este);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern uint8_t *uvria_CDataBase_GetTeamSpecificData(int32_t time,int32_t id,void *ligacao,int32_t indice);
UVRIA_JOGO(_ZN9CDataBase4SaveEPKc) extern void uvria_CDataBase_Save(const char *nome);
UVRIA_JOGO(_ZN14CFEPanelScreen4ExitEv) extern void uvria_CFEPanelScreen_Exit(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN8CGfxKits19FreeKitTeamTexturesEP21TBuildKitTeamTextures) extern void uvria_CGfxKits_FreeKitTeamTextures(uvria_Texturas_uniforme_situacao *texturas);
UVRIA_JOGO(_ZN8CGfxKits11EndBuildKitEv) extern void uvria_CGfxKits_EndBuildKit(void);

/* _ZN24CFESTransfersSquadStatus4ExitEv @002644d4 */
void uvria_CFESTransfersSquadStatus_Exit(uvria_CFESTransfersSquadStatus *este)
{
    uvria_CGfxKits_FreeKitTeamTextures(&uvria_CFESTransfersSquadStatus_texturas);
    uvria_CGfxKits_EndBuildKit();
    uvria_CFEPanelScreen_Exit(&este->tela);
    uvria_CFEComponent *dialogo = uvria_CFESTransfersSquadStatus_dialogo;
    if (dialogo) { dialogo->vt->destroi_e_apaga(dialogo); uvria_CFESTransfersSquadStatus_dialogo = NULL; }
    uvria_Menu_situacao *menu = uvria_CFESTransfersSquadStatus_painel_menu;
    if (menu) { menu->peca.vt->destroi_e_apaga(&menu->peca); uvria_CFESTransfersSquadStatus_painel_menu = NULL; }
    uvria_CFETeamTable_situacao *tabela = uvria_CFESTransfersSquadStatus_tabela;
    if (tabela) { tabela->vt->destroi_e_apaga(tabela); uvria_CFESTransfersSquadStatus_tabela = NULL; }
}
static void uvria_bloqueio_situacao(uvria_Menu_situacao *menu, int indice, bool bloqueio)
{
    menu->opcoes[indice].bloqueada = bloqueio;
    /* O primeiro byte depois de vip é o bloqueio visual desse painel. */
    menu->paineis[indice]->desconhecido_155[0] = bloqueio;
}
static bool uvria_bloqueia_contrato(const uvria_Estado_situacao *estado)
{
    return estado->emprestado || estado->duracao >= 5 || estado->transferivel;
}


typedef struct { int32_t campos[5 + UVRIA_PONTEIROS(1) / 4]; } uvria_Selecao_situacao;
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus22ms_tTableSelectionInfoE) extern uvria_Selecao_situacao uvria_CFESTransfersSquadStatus_selecao;
UVRIA_JOGO(_ZN12CFETeamTable22GetSelectedPlayerIndexEi) extern int32_t uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFETeamTable_situacao *este,int32_t coluna);
UVRIA_JOGO(_ZN12CFETeamTable16GetSelectionInfoEi) extern const uvria_Selecao_situacao *uvria_CFETeamTable_GetSelectionInfo(uvria_CFETeamTable_situacao *este,int32_t coluna);
UVRIA_JOGO(_ZN5CTeam13GetPlayerInfoEi) extern uvria_TPlayerInfo *uvria_CTeam_GetPlayerInfo(const uvria_CTeam *este,int32_t lugar);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Show3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Show3DPlayer(void);
UVRIA_JOGO(_ZN9CDataBase19IsTeamInternationalEi) extern bool uvria_CDataBase_IsTeamInternational(int32_t time);

/* _ZN24CFESTransfersSquadStatus13ProcessTablesEP14CFEPanelScreenb @002646b4
*/
bool uvria_CFESTransfersSquadStatus_ProcessTables(uvria_CFEPanelScreen *tela,bool forcar)
{
    int32_t antes = uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESTransfersSquadStatus_tabela,0);
    uvria_CFETeamTable_situacao *tabela = uvria_CFESTransfersSquadStatus_tabela;
    bool mudou = tabela->vt->Process(tabela);
    int32_t atual = uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESTransfersSquadStatus_tabela,0);
    uvria_CFESTransfersSquadStatus_selecao = *uvria_CFETeamTable_GetSelectionInfo(uvria_CFESTransfersSquadStatus_tabela,0);
    if ((atual != antes && atual != -1) || forcar) {
        uvria_CFESTransfersSquadStatus_jogador = uvria_CTeam_GetPlayerInfo(uvria_CFESTransfersSquadStatus_time,atual);
        uvria_CTeamManagement *tecnico = uvria_CTeam_GetTeamMan(uvria_CFESTransfersSquadStatus_time);
        uvria_CFESTransfersSquadStatus_estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico,uvria_CFESTransfersSquadStatus_jogador->id);
        uvria_CFEPlayerInfoDialog_Show3DPlayer();
        uvria_CFEComponent *dialogo = uvria_CFESTransfersSquadStatus_dialogo;
        int32_t id = uvria_CSeason_GetUserTeamID();
        uvria_CFEPlayerInfoDialog_SetupPlayer(dialogo,id,uvria_CFESTransfersSquadStatus_jogador,0,&uvria_CFESTransfersSquadStatus_texturas,NULL,-1,0);
        const uvria_Estado_situacao *estado = uvria_CFESTransfersSquadStatus_estado;
        uvria_bloqueio_situacao(uvria_CFESTransfersSquadStatus_painel_menu,0,uvria_bloqueia_contrato(estado));
        uvria_bloqueio_situacao(uvria_CFESTransfersSquadStatus_painel_menu,1,estado->emprestado != 0);
        if (uvria_CDataBase_IsTeamInternational(uvria_CFESTransfersSquadStatus_time->id))
            uvria_bloqueio_situacao(uvria_CFESTransfersSquadStatus_painel_menu,2,true);
        uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(tela,1,0);
        uvria_CFEPanel_SetTitle(painel,((const uvria_Jogador_titulo *)uvria_CFESTransfersSquadStatus_jogador)->nome);
    }
    return mudou;
}
static bool uvria_muda_lista_transferencias(int32_t escolha, uvria_TPlayerInfo *jogador, bool listar)
{
    uvria_CTeamManagement *tecnico = uvria_CTeam_GetTeamMan(uvria_CFESTransfersSquadStatus_time);
    uvria_Estado_situacao *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, jogador->id);
    if (escolha) return false;
    estado->transferivel = listar;
    if (listar) estado->moral = estado->moral > 24 ? estado->moral - 25 : 0;
    else estado->moral = (uint8_t)(estado->moral + 15); /* A soma original volta a zero antes do clamp. */
    estado->moral = (uint8_t)uvria_XMATH_Clamp(estado->moral, 0, 100);
    uvria_CFEComponent *dialogo = uvria_CFESTransfersSquadStatus_dialogo;
    int32_t time = uvria_CSeason_GetUserTeamID();
    uvria_CFEPlayerInfoDialog_SetupPlayer(dialogo, time, jogador, 0, &uvria_CFESTransfersSquadStatus_texturas, NULL, -1, 0);
    uvria_CFESTransfersSquadStatus_atualiza_tabelas = true;
    uvria_CFESTransfersSquadStatus_atualiza_botoes = true;
    bool trava = uvria_bloqueia_contrato(uvria_CFESTransfersSquadStatus_estado);
    uvria_bloqueio_situacao(uvria_CFESTransfersSquadStatus_painel_menu, 0, trava);
    uvria_CSeason_Save(false, NULL);
    return false;
}

/* _ZN24CFESTransfersSquadStatus14UnlistPlayerCBEiPv @00265250
*/
bool uvria_CFESTransfersSquadStatus_UnlistPlayerCB(int32_t escolha, uvria_TPlayerInfo *jogador)
{
    return uvria_muda_lista_transferencias(escolha, jogador, false);
}

/* _ZN24CFESTransfersSquadStatus20TransferListPlayerCBEiPv @002653e0
*/
bool uvria_CFESTransfersSquadStatus_TransferListPlayerCB(int32_t escolha, uvria_TPlayerInfo *jogador)
{
    return uvria_muda_lista_transferencias(escolha, jogador, true);
}

/* _ZN24CFESTransfersSquadStatus14EditShirtNumCBEiPv @00265954
*/
bool uvria_CFESTransfersSquadStatus_EditShirtNumCB(int32_t escolha,void *dado)
{
    (void)dado;
    if (escolha == 1) {
        uvria_CFESTransfersSquadStatus_atualiza_tabelas = true;
        uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFESTransfersSquadStatus_dialogo);
        uvria_CFETeamTable_UpdateSelectedPlayerRow(uvria_CFESTransfersSquadStatus_tabela);
    } else if (!escolha) {
        uint8_t numero = (uint8_t)uvria_CFESelectShirtNumber_numero;
        int32_t time = uvria_CSeason_GetUserTeamID();
        uint8_t *numero_no_time = uvria_CDataBase_GetTeamSpecificData(time, uvria_CFESTransfersSquadStatus_jogador->id, NULL, 0);
        *numero_no_time = numero;
        uvria_CFESTransfersSquadStatus_jogador->desconhecido_54[1] = numero;
        uvria_CFESTransfersSquadStatus_atualiza_tabelas = true;
        uvria_CDataBase_Save(NULL);
        uvria_CFEPlayerInfoDialog_UpdateAtlasTexture(uvria_CFESTransfersSquadStatus_dialogo);
    }
    return false;
}

UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog12GetWageOfferEv) extern int32_t uvria_CFEPlayerContractDialog_GetWageOffer(void);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog15GetRenewalYearsEv) extern int32_t uvria_CFEPlayerContractDialog_GetRenewalYears(void);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino,const uvria_letra *formato,...);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_ZN24CFESTransfersSquadStatus22RenewContractConfirmCBEiPv) extern bool uvria_CFESTransfersSquadStatus_RenewContractConfirmCB(int32_t opcao,void *dados);
/* _ZN24CFESTransfersSquadStatus15OfferContractCBEiPv @002650c4
 * O título de cancelamento tem um nome; o de renovação usa nome, anos e salário.
 * Prova complementar da confirmação: opcao=0 ret(uvria_FTSstring)=texto:%s/%d/%s.
 * O caso 1 rejeita anos-1 em lugar de anos+1; os dois ramos usam formatos diferentes.
*/
bool uvria_CFESTransfersSquadStatus_OfferContractCB(int32_t opcao,void *dados)
{
    (void)dados;
    uvria_letra temporario[512];
    uvria_letra mensagem[512];
    if (opcao==1) {
        const uvria_letra *formato=uvria_FTSstring(0x9bb);
        const uvria_letra *nome=uvria_FESU_GetPlayerName(temporario,uvria_CFESTransfersSquadStatus_jogador,256.0f);
        uvria_xsprintf(mensagem,formato,nome);
        const uvria_letra *titulo=uvria_FTSstring(0x93b);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,mensagem,1,NULL,0,128,false);
    } else if (opcao==0) {
        int32_t salario=uvria_CFEPlayerContractDialog_GetWageOffer();
        int32_t anos=uvria_CFEPlayerContractDialog_GetRenewalYears();
        const uvria_letra *formato=uvria_FTSstring(0xa64);
        const uvria_Jogador_titulo *jogador=(const uvria_Jogador_titulo *)uvria_CFESTransfersSquadStatus_jogador;
        const uvria_letra *valor=uvria_FESU_GetMoneyString(salario,-1,-1,-1,true);
        uvria_xsprintf(temporario,formato,jogador->nome,anos+1,valor);
        uvria_xsprintf_c(mensagem,"%s",temporario);
        const uvria_letra *titulo=uvria_FTSstring(0x7ed);
        uvria_CMessageBoxHandler_NewMessageBox(uvria_CFESTransfersSquadStatus_RenewContractConfirmCB,NULL,1,titulo,mensagem,0,NULL,0,128,false);
    }
    return false;
}
