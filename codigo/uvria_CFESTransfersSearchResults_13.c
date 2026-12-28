/* Resultado da busca de jogadores: comprar, pedir emprestado e navegar pela tabela. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFETable.h"
#include "uvria_CMyProfile.h"
#include "uvria_TPlayerInfo.h"
#include "uvria_CFEPlayerInfoDialog.h"

enum { NOME = 256, TEXTO = 256 };
enum { UVRIA_BUSCA_EMPRESTIMO = 2, UVRIA_BUSCA_PRONTA = 2 };
typedef struct {
    int32_t id, time;
    int32_t valor;
    uint8_t desconhecido_c[0x34 - 0xc];
} uvria_JogadorAchado_13;                                               /* TPlayerSearchInfo */
UVRIA_TAMANHO_FIXO(uvria_JogadorAchado_13, 0x34);
typedef struct { uvria_JogadorAchado_13 *lista; int32_t estado, total; } uvria_ListaBusca_13;
typedef struct { uvria_TPlayerInfo ficha; uvria_letra texto[TEXTO]; } uvria_AvisoContratacao_13;
UVRIA_LAYOUT_FIXO(uvria_AvisoContratacao_13, texto, 0x74);
typedef struct { uvria_letra nome[36]; int32_t valor; } uvria_RecordeTransferencia_13;                  /* THighStatInfoName */
UVRIA_LAYOUT_FIXO(uvria_RecordeTransferencia_13, valor, 0x48);
typedef struct { int32_t tipo, custo; bool confirmada; } uvria_TrocaBusca_13;
typedef struct { void (*destroi)(uvria_CFETable *); void (*destroi_e_apaga)(uvria_CFETable *); int32_t (*Process)(uvria_CFETable *); } uvria_VirtualBusca_13;     /* nas tabelas o Process diz se tocaram na coluna (1) ou na linha (2) */

UVRIA_JOGO(_ZN26CFESTransfersSearchResults17m_tSelectedPlayerE) extern uvria_TPlayerInfo uvria_CFESTransfersSearchResults_m_tSelectedPlayer;
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,...);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog8GetOfferEv) extern int32_t uvria_CFEPlayerOfferDialog_GetOffer(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Hide3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Hide3DPlayer(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog12Show3DPlayerEv) extern void uvria_CFEPlayerInfoDialog_Show3DPlayer(void);
UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults15InvestConfirmCBEiPv) extern bool uvria_CFESTransfersSearchResults_InvestConfirmCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN9CFEScreen23SetupDefaultOrthoCameraEv) extern void uvria_CFEScreen_SetupDefaultOrthoCamera(uvria_CFEScreen *este);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5BeginEv) extern void uvria_CXGSBatchModelManager_Begin(void *);
UVRIA_JOGO(GFXPLAYER_pBatch) extern void *uvria_GFXPLAYER_pBatch;
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog9GetActiveEv) extern bool uvria_CFEPlayerOfferDialog_GetActive(void);
UVRIA_JOGO(_ZN20CFEPlayerOfferDialog15Get3DPlayerRectEv) extern uvria_TRect uvria_CFEPlayerOfferDialog_Get3DPlayerRect(void);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(const uvria_CFEPanelScreen *este,int32_t coluna,int32_t ordem);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8Render3DEP5TRect) extern void uvria_CFEPlayerInfoDialog_Render3D(uvria_CFEComponent *este,uvria_TRect *area);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_pPlayerInfoDialogE) extern uvria_CFEComponent *uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog;
UVRIA_JOGO(_ZN21CXGSBatchModelManager3EndEv) extern void uvria_CXGSBatchModelManager_End(void *);
UVRIA_JOGO(_ZN21CXGSBatchModelManager5FlushEib) extern void uvria_CXGSBatchModelManager_Flush(void *este,int32_t grupo,bool final);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog13Render3DPropsEv) extern void uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults14ms_bSetupTableE) extern bool uvria_CFESTransfersSearchResults_ms_bSetupTable;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20PlayerSignedCallbackEiPv) extern bool uvria_CFESTransfersSearchResults_PlayerSignedCallback(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN8CFEPanel8SetTitleEPKw) extern void uvria_CFEPanel_SetTitle(uvria_CFEPanel *,const uvria_letra *);
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(uvria_TPlayerInfo *jogador,int32_t a,bool b);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog10ms_iTeamIDE) extern int32_t uvria_CFEPlayerInfoDialog_ms_iTeamID;
UVRIA_JOGO(_ZN10CGfxPlayer8FreeKitsEv) extern void uvria_CGfxPlayer_FreeKits(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este,int32_t time,uvria_TPlayerInfo *jogador,int32_t uniforme,void *texturas,void *stats,int32_t qual,int32_t modo);
UVRIA_JOGO(_ZN8CFETable15SetSortedColumnEib) extern void uvria_CFETable_SetSortedColumn(uvria_CFETable *este, int32_t coluna, bool crescente);
UVRIA_JOGO(_ZN10CTransfers9GetSortedEv) extern int32_t uvria_CTransfers_GetSorted(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_ZN12CFEComponent11SetScrollerEP11CFEScrollerP9CFEScreen) extern void uvria_CFEComponent_SetScroller(uvria_CFEComponent *este,uvria_CFEScroller *rolagem,uvria_CFEScreen *tela);
UVRIA_JOGO(_ZN9CFEScreen12Scroller_GetEj) extern uvria_CFEScroller *uvria_CFEScreen_Scroller_Get(uvria_CFEScreen *este,uint32_t indice);
UVRIA_JOGO(_ZN8CFETable12SetSelectionEii) extern void uvria_CFETable_SetSelection(uvria_CFETable *este,int32_t coluna,int32_t linha);
UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog8ms_eModeE) extern int32_t uvria_CFEPlayerInfoDialog_ms_eMode;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults21ms_iBuyPlayerCallbackE) extern int32_t uvria_CFESTransfersSearchResults_ms_iBuyPlayerCallback;
UVRIA_JOGO(_ZN7CSeason30CheckMonthlyObjectivesCompleteEbbb) extern void uvria_CSeason_CheckMonthlyObjectivesComplete(bool fim_do_mes, bool avisar, bool salvar);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults19CurrentPlayerBuyBidEPv) extern void uvria_CFESTransfersSearchResults_CurrentPlayerBuyBid(void *dados);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults14ms_eSearchTypeE) extern int32_t uvria_CFESTransfersSearchResults_ms_eSearchType;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20CurrentPlayerLoanBidEPv) extern void uvria_CFESTransfersSearchResults_CurrentPlayerLoanBid(void *dados);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults15ms_bSetupPlayerE) extern bool uvria_CFESTransfersSearchResults_ms_bSetupPlayer;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog7SetModeE17EPlayerDialogMode) extern void uvria_CFEPlayerInfoDialog_SetMode(uvria_CFEComponent *este, int32_t modo);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults9ms_pTableE) extern uvria_CFETable *uvria_CFESTransfersSearchResults_ms_pTable;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_pPlayerSearchInfoE) extern uvria_ListaBusca_13 *uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults26ms_tCreditExchangeTypeInfoE) extern uvria_TrocaBusca_13 uvria_CFESTransfersSearchResults_ms_tCreditExchangeTypeInfo;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults20ms_b3DPlayerRenderedE) extern bool uvria_CFESTransfersSearchResults_ms_b3DPlayerRendered;
UVRIA_JOGO(_ZN26CFESTransfersSearchResults10SetupTableEb) extern void uvria_CFESTransfersSearchResults_SetupTable(uvria_CFEPanelScreen *este, bool primeiro);
UVRIA_JOGO(_ZN26CFESTransfersSearchResults11SetupPlayerEv) extern void uvria_CFESTransfersSearchResults_SetupPlayer(uvria_CFEPanelScreen *este);
UVRIA_JOGO(g_pPlayerSearchSort) extern uvria_JogadorAchado_13 *uvria_g_pPlayerSearchSort;
UVRIA_JOGO(_ZN9CDataBase13GetSourceTeamEib) extern int32_t uvria_CDataBase_GetSourceTeam(int32_t jogador, bool selecao);
UVRIA_JOGO(_ZN10CTransfers17LoanPlayerAttemptEP11TPlayerInfoi) extern bool uvria_CTransfers_LoanPlayerAttempt(uvria_TPlayerInfo *jogador, int32_t oferta);
UVRIA_JOGO(_ZN10CTransfers17SignPlayerAttemptEP11TPlayerInfoi) extern bool uvria_CTransfers_SignPlayerAttempt(uvria_TPlayerInfo *jogador, int32_t oferta);
UVRIA_JOGO(_ZN10CTransfers4SortEP17TPlayerSearchInfoi9ESortType) extern void uvria_CTransfers_Sort(uvria_JogadorAchado_13 *lista, int32_t total, int32_t ordem);
UVRIA_JOGO(_ZN17CManagerModeStats32CheckForMostExpensiveTransactionEP17THighStatInfoName17EHighStatNameType) extern void uvria_CManagerModeStats_CheckForMostExpensiveTransaction(void *estatisticas, const uvria_RecordeTransferencia_13 *recorde, int32_t tipo);

bool uvria_CFESTransfersSearchResults_PlayerLoanOfferCallback(int32_t opcao, void *dados);
bool uvria_CFESTransfersSearchResults_PlayerBuyOfferCallback(int32_t opcao, void *dados);

static uvria_TPlayerInfo *escolhido(void) { return &uvria_CFESTransfersSearchResults_m_tSelectedPlayer; }

static void avisa(bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, int32_t titulo, const uvria_letra *texto)
{
    uvria_CMessageBoxHandler_NewMessageBox(resposta, dados, tipo, uvria_FTSstring(titulo), texto, 0, NULL, 0, 128, false);
}

/* _ZN26CFESTransfersSearchResults30PlayerLoanOfferConfirmCallbackEiPv @002627e8

 * ret(uvria_FTSstring)@0xa79=texto:%s~%s */
bool uvria_CFESTransfersSearchResults_PlayerLoanOfferConfirmCallback(int32_t opcao, void *dados)
{
    if (opcao) return false;
    uvria_letra nome[NOME], texto[TEXTO];
    uvria_FESU_GetPlayerName(nome, escolhido(), 256.0f);
    const uvria_letra *formato = uvria_FTSstring(0xa79);
    uvria_xsnprintf(texto, TEXTO, formato, nome, uvria_FESU_GetMoneyString(uvria_CFEPlayerOfferDialog_GetOffer(), -1, -1, -1, true));
    avisa(uvria_CFESTransfersSearchResults_PlayerLoanOfferCallback, dados, 1, 0x685, texto);
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    return false;
}

/* _ZN26CFESTransfersSearchResults29PlayerBuyOfferConfirmCallbackEiPv @002621f4

 * ret(uvria_FTSstring)@0x805,0x713=texto:%s ret(uvria_FTSstring)@0x993=texto:%s~%s */
bool uvria_CFESTransfersSearchResults_PlayerBuyOfferConfirmCallback(int32_t opcao, void *dados)
{
    uvria_letra nome[NOME], texto[TEXTO];
    if (opcao) {
        uvria_CFEPlayerInfoDialog_Show3DPlayer();
        return false;
    }
    int32_t oferta = uvria_CFEPlayerOfferDialog_GetOffer();
    if (oferta > 0 && oferta > uvria_CSeason_GetBalance()) {
        const uvria_letra *formato = uvria_FTSstring(0x805);
        uvria_xsnprintf(texto, TEXTO, formato, uvria_FESU_GetPlayerName(nome, escolhido(), 300.0f));
        uvria_CFEPlayerInfoDialog_Hide3DPlayer();
        avisa(uvria_CFESTransfersSearchResults_InvestConfirmCB, NULL, 1, 0x68d, texto);
        return false;
    }
    uvria_FESU_GetPlayerName(nome, escolhido(), uvria_CContext_s_fViewportWidth);
    const uvria_letra *formato = uvria_FTSstring(oferta ? 0x993 : 0x713);
    if (oferta) uvria_xsnprintf(texto, TEXTO, formato, uvria_FESU_GetMoneyString(oferta, -1, -1, -1, true), nome);
    else uvria_xsnprintf(texto, TEXTO, formato, nome);
    avisa(uvria_CFESTransfersSearchResults_PlayerBuyOfferCallback, dados, 1, 0x685, texto);
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    return false;
}

/* _ZN26CFESTransfersSearchResults8Render3DEv @00263518
 * Trechos mortos: a original põe a marca de desenhado e a confere logo depois; no caminho que não desenha ela é sempre falsa.
*/
void uvria_CFESTransfersSearchResults_Render3D(uvria_CFEPanelScreen *este)
{
    uvria_CFEScreen_SetupDefaultOrthoCamera(&este->tela);
    uvria_CXGSBatchModelManager_Begin(uvria_GFXPLAYER_pBatch);
    bool oferta = uvria_CFEPlayerOfferDialog_GetActive();
    bool desenha = oferta || uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->estado == UVRIA_BUSCA_PRONTA;
    if (desenha) {
        uvria_TRect area = oferta ? uvria_CFEPlayerOfferDialog_Get3DPlayerRect() : uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)uvria_CFEPanelScreen_GetPanel(este, 2, 0));
        uvria_CFEPlayerInfoDialog_Render3D(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog, &area);
    }
    uvria_CFESTransfersSearchResults_ms_b3DPlayerRendered = desenha;
    uvria_CXGSBatchModelManager_End(uvria_GFXPLAYER_pBatch);
    uvria_CXGSBatchModelManager_Flush(uvria_GFXPLAYER_pBatch, -1, true);
    if (desenha) uvria_CFEPlayerInfoDialog_Render3DProps(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog);
}

/* Refaz a lista da busca sem o jogador contratado. A original copia todos os outros sem olhar o tamanho da lista nova; aqui o limite é conferido. */
static void tira_da_lista(void)
{
    uvria_ListaBusca_13 *busca = uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo;
    int32_t novos = busca->total - 1;
    if (novos < 0) return;
    if (novos == 0) {
        busca->total = 0;
        if (!busca->lista) return;
        uvria_apaga_vetor(busca->lista);
        uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->lista = NULL;
        uvria_g_pPlayerSearchSort = NULL;
        return;
    }
    uvria_JogadorAchado_13 *lista = uvria_novo_vetor((uint32_t)novos * (uint32_t)sizeof *lista, 0, 0);
    int32_t copiados = 0;
    for (int32_t i = 0; i < busca->total; ++i)
        if (busca->lista[i].id != escolhido()->id && copiados < novos) lista[copiados++] = busca->lista[i];
    busca->total = novos;
    if (busca->lista) uvria_apaga_vetor(busca->lista);
    uvria_g_pPlayerSearchSort = lista;
    uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->lista = lista;
}

static void comemora(uvria_AvisoContratacao_13 *aviso, uvria_letra *texto, const uvria_letra *nome, int32_t mensagem, void *dados)
{
    uvria_CSeason_NewEmail(2, 16, 0, texto, aviso);
    uvria_CFESTransfersSearchResults_ms_bSetupTable = true;
    uvria_CFESTransfersSearchResults_ms_bSetupPlayer = true;
    uvria_CFEPlayerInfoDialog_Hide3DPlayer();
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(mensagem), nome);
    avisa(uvria_CFESTransfersSearchResults_PlayerSignedCallback, dados, 0, 0x68d, texto);
}

/* _ZN26CFESTransfersSearchResults23PlayerLoanOfferCallbackEiPv @002628c4
 * Trecho morto: com total maior que 1 a original confere outra vez se ele é menor que 1.

 * ret(uvria_FTSstring)@0xa80,0xa7a=texto:%s ret(uvria_FTSstring)@0xa7b=texto:%s~%s */
bool uvria_CFESTransfersSearchResults_PlayerLoanOfferCallback(int32_t opcao, void *dados)
{
    if (opcao) {
        uvria_CFEPlayerInfoDialog_Show3DPlayer();
        return false;
    }
    int32_t origem = uvria_CDataBase_GetSourceTeam(escolhido()->id, false);
    if (!uvria_CTransfers_LoanPlayerAttempt(escolhido(), uvria_CFEPlayerOfferDialog_GetOffer())) {
        uvria_CFEPlayerInfoDialog_Hide3DPlayer();
        return false;
    }
    tira_da_lista();
    uvria_letra nome[NOME], texto[TEXTO];
    uvria_FESU_GetPlayerName(nome, escolhido(), 300.0f);
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0xa7a), nome);
    uvria_AvisoContratacao_13 aviso;
    if (!uvria_CDataBase_GetPlayerInfo(&aviso.ficha, escolhido()->id, -2, true, NULL, -1)) return false;
    const uvria_letra *formato = uvria_FTSstring(0xa7b), *time = uvria_CDataBase_GetTeamName(origem, 2, true, -1);
    bool time_antes = uvria_MP_cMyProfile.opcoes.idioma == 8;
    uvria_xsnprintf(aviso.texto, TEXTO, formato, time_antes ? time : nome, time_antes ? nome : time);
    comemora(&aviso, texto, nome, 0xa80, dados);
    return false;
}

/* _ZN26CFESTransfersSearchResults22PlayerBuyOfferCallbackEiPv @002623c4
 * Trecho morto: o mesmo do empréstimo.

 * ret(uvria_FTSstring)@0x683,0x808,0x915=texto:%s ret(uvria_FTSstring)@0x809=texto:%s~%s~%s */
bool uvria_CFESTransfersSearchResults_PlayerBuyOfferCallback(int32_t opcao, void *dados)
{
    if (opcao) {
        uvria_CFEPlayerInfoDialog_Show3DPlayer();
        return false;
    }
    int32_t origem = uvria_CDataBase_GetSourceTeam(escolhido()->id, false);
    int32_t oferta = uvria_CFEPlayerOfferDialog_GetOffer();
    if (!uvria_CTransfers_SignPlayerAttempt(escolhido(), oferta)) {
        uvria_CFEPlayerInfoDialog_Hide3DPlayer();
        return false;
    }
    uvria_RecordeTransferencia_13 recorde;
    uvria_FESU_GetPlayerName(recorde.nome, escolhido(), 256.0f);
    recorde.valor = oferta;
    uvria_CManagerModeStats_CheckForMostExpensiveTransaction(&uvria_MP_cMyProfile.estatisticas.treinador, &recorde, 0);
    tira_da_lista();
    uvria_letra nome[NOME], texto[TEXTO];
    uvria_FESU_GetPlayerName(nome, escolhido(), 300.0f);
    uvria_xsnprintf(texto, TEXTO, uvria_FTSstring(0x808), nome);
    uvria_AvisoContratacao_13 aviso;
    if (!uvria_CDataBase_GetPlayerInfo(&aviso.ficha, escolhido()->id, -2, true, NULL, -1)) return false;
    const uvria_letra *formato = uvria_FTSstring(origem == -1 ? 0x915 : 0x809);
    if (origem == -1) uvria_xsnprintf(aviso.texto, TEXTO, formato, nome);                               /* estava sem clube */
    else {
        const uvria_letra *time = uvria_CDataBase_GetTeamName(origem, 2, true, -1);
        uvria_xsnprintf(aviso.texto, TEXTO, formato, nome, time, uvria_FESU_GetMoneyString(oferta, -1, -1, -1, true));
    }
    comemora(&aviso, texto, nome, 0x683, dados);
    return false;
}

static void escolhe_jogador(uvria_CFEPanelScreen *este)
{
    uvria_CFETable *tabela = uvria_CFESTransfersSearchResults_ms_pTable;
    const uvria_JogadorAchado_13 *achado = &uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->lista[tabela->selecao.y];
    if (achado->id == escolhido()->id || !uvria_CDataBase_GetPlayerInfo(escolhido(), achado->id, achado->time, true, NULL, -1)) return;
    uvria_CFEPanel_SetTitle(uvria_CFEPanelScreen_GetPanel(este, 2, 0), escolhido()->nomes[1]);
    uvria_CCompFinance_GetPlayerValue(escolhido(), -1, true);
    achado = &uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo->lista[uvria_CFESTransfersSearchResults_ms_pTable->selecao.y];
    if (uvria_CFEPlayerInfoDialog_ms_iTeamID != achado->time) uvria_CGfxPlayer_FreeKits();
    uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog, achado->time, escolhido(), 0, NULL, NULL, -1, 0);
    uvria_CFEPanel_SetTitle(uvria_CFEPanelScreen_GetPanel(este, 2, 0), escolhido()->nomes[1]);
}

static void ordena(void)
{
    static const int32_t ordens[5] = { 1, 2, 4, 3, 5 };                 /* ESortType de cada coluna */
    uvria_ListaBusca_13 *busca = uvria_CFESTransfersSearchResults_ms_pPlayerSearchInfo;
    int32_t coluna = uvria_CFESTransfersSearchResults_ms_pTable->selecao.x;
    if (coluna >= 0 && coluna < 5) uvria_CTransfers_Sort(busca->lista, busca->total, ordens[coluna]);
    uvria_CFESTransfersSearchResults_ms_bSetupPlayer = true;
    uvria_CFETable *tabela = uvria_CFESTransfersSearchResults_ms_pTable;
    uvria_CFETable_SetSortedColumn(tabela, coluna, uvria_CTransfers_GetSorted() != -1);
}

static void navega(uvria_CFEPanelScreen *este)
{
    uvria_CFEPanelScreen_Process(este);
    uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog->vt->Process(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog);
    uvria_CFETable *tabela = uvria_CFESTransfersSearchResults_ms_pTable;
    if (!tabela) return;
    uvria_CFEComponent_SetScroller(&tabela->peca, uvria_CFEScreen_Scroller_Get(&este->tela, 0), &este->tela);
    tabela = uvria_CFESTransfersSearchResults_ms_pTable;
    const uvria_VirtualBusca_13 *vt = (const uvria_VirtualBusca_13 *)(const void *)tabela->peca.vt;
    int32_t toque = vt->Process(tabela);
    tabela = uvria_CFESTransfersSearchResults_ms_pTable;
    if (tabela->selecao.y < 0) uvria_CFETable_SetSelection(tabela, tabela->selecao.x, 0);
    if (toque == 2) escolhe_jogador(este);
    else if (toque == 1) ordena();
}

/* _ZN26CFESTransfersSearchResults7ProcessEv @00262f3c
*/
void uvria_CFESTransfersSearchResults_Process(uvria_CFEPanelScreen *este)
{
    uvria_CFEHelpTextManager **ajuda = &este->tela.ajuda;
    if (uvria_CFESTransfersSearchResults_ms_bSetupTable) {
        uvria_CFESTransfersSearchResults_SetupTable(este, false);
        uvria_CFESTransfersSearchResults_ms_bSetupTable = false;
    }
    if (uvria_CFESTransfersSearchResults_ms_bSetupPlayer) {
        uvria_CFESTransfersSearchResults_SetupPlayer(este);
        uvria_CFESTransfersSearchResults_ms_bSetupPlayer = false;
    }
    uvria_CFEHelpTextManager_SetActive(*ajuda, 0, true);
    if (!uvria_CMessageBoxHandler_GetActive()) {
        uvria_CFEPlayerInfoDialog_Show3DPlayer();
        if ((uint32_t)uvria_CFEPlayerInfoDialog_ms_eMode > 1) uvria_CFEPlayerInfoDialog_SetMode(uvria_CFESTransfersSearchResults_ms_pPlayerInfoDialog, 0);
    }
    if (uvria_CFESTransfersSearchResults_ms_iBuyPlayerCallback != -1 && !uvria_CMessageBoxHandler_GetActive()) {
        uvria_CSeason_CheckMonthlyObjectivesComplete(false, true, true);
        uvria_CFESTransfersSearchResults_ms_iBuyPlayerCallback = -1;
    }
    if (uvria_CFESTransfersSearchResults_ms_tCreditExchangeTypeInfo.confirmada) {                       /* trocou moedas: volta à compra */
        uvria_CFESTransfersSearchResults_CurrentPlayerBuyBid(este);
        uvria_CFEHelpTextManager_SetActive(*ajuda, 0, false);
        uvria_CFESTransfersSearchResults_ms_tCreditExchangeTypeInfo.confirmada = false;
    }
    int32_t botao = uvria_CFEHelpTextManager_Process(*ajuda);
    if (botao == 1) uvria_FE_BackToScreen(true, false, true);
    else if (botao == 6) {
        uvria_CFEPlayerInfoDialog_Hide3DPlayer();
        const uvria_letra *titulo = uvria_FTSstring(0x68d);
        uvria_CMessageBoxHandler_NewMessageBox(NULL, NULL, 0, titulo, uvria_FTSstring(0x720), 0, NULL, 0, 128, false);
    } else if (botao == 0) {
        if (uvria_CFESTransfersSearchResults_ms_eSearchType == UVRIA_BUSCA_EMPRESTIMO) uvria_CFESTransfersSearchResults_CurrentPlayerLoanBid(este);
        else uvria_CFESTransfersSearchResults_CurrentPlayerBuyBid(este);
        uvria_CFEHelpTextManager_SetActive(*ajuda, 0, false);
    } else navega(este);
}
