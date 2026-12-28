/* Escalação: renovação e dispensa de jogador, menu das funções e o passo da tela a cada quadro. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_3.h"
#include "uvria_CFEMenu.h"
#include "uvria_CFETable.h"
#include "uvria_CMessageBox.h"
#include "uvria_CTeamManagement.h"
#include "uvria_CCompFinance.h"
#include "uvria_CSeasonInfo.h"
#include "uvria_CDataBase.h"
#include "uvria_CMyProfile.h"
#include "uvria_CBall.h"
#include "uvria_CGfxKits.h"
#include "uvria_pontos.h"

enum { UVRIA_ONZE = 11, UVRIA_FUNCOES = 5, UVRIA_FIXOS_NO_MINIMO = 16, UVRIA_ANOS_PARA_NAO_RENOVAR = 5, UVRIA_SEMANAS_FINAIS = 26, UVRIA_FAIXAS = 10, UVRIA_SAIU = 2 };
enum { UVRIA_BOTAO_CONFIRMA = 1, UVRIA_BOTAO_TROCA = 2, UVRIA_BOTAO_CURA = 3, UVRIA_BOTAO_MODO = 22 };
typedef struct {
    uvria_CFEPanelScreen tela;
    int32_t escolhidos[UVRIA_FUNCOES];  /* 0xec: a posição de quem faz cada função */
    bool inicializada;                  /* 0x100 */
    bool mudou[UVRIA_FUNCOES];
    uint8_t desconhecido_106[2];
    bool *contorno;                     /* 0x108: a animação em volta da ficha; o primeiro campo diz se está ativa */
} uvria_CFESLineup_14;
UVRIA_LAYOUT32(uvria_CFESLineup_14, mudou, 0x101);
UVRIA_LAYOUT32(uvria_CFESLineup_14, contorno, 0x108);
typedef struct {
    uvria_CFEComponent peca;
    uvria_CFEComponent *tabelas[4];     /* 0xa4: titulares, reservas, demais e funções */
    uint8_t desconhecido_b4[0xf1 - 0xb4 + UVRIA_PONTEIROS(4)];
    bool mostra_numeros;                /* 0xf1 */
    uint8_t desconhecido_f2[2];
} uvria_CFETeamTable_14;
UVRIA_LAYOUT32(uvria_CFETeamTable_14, mostra_numeros, 0xf1);
typedef struct {
    uvria_CFEComponent peca;
    int32_t total;
    uint8_t desconhecido_a8[12];
    int32_t pressionada;                /* 0xb4 */
    uint8_t desconhecido_b8[0xc8 - 0xb8 + UVRIA_PONTEIROS(1)];
    uvria_Opcao_painel_3 *opcoes;       /* 0xc8 */
    uvria_CFEPanel **paineis;
} uvria_MenuEscalacao_14;
UVRIA_LAYOUT32(uvria_MenuEscalacao_14, opcoes, 0xc8);
typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[0xb4 - 0xa4];
    float altura, largura;              /* 0xb4: de cada linha */
    uint8_t desconhecido_bc[0xe8 - 0xbc + UVRIA_PONTEIROS(2)];
    bool da_a_volta;                    /* 0xe8; nome provável */
    int32_t desconhecido_ec;
} uvria_MenuFuncoes_14;
UVRIA_LAYOUT32(uvria_MenuFuncoes_14, da_a_volta, 0xe8);
UVRIA_TAMANHO32(uvria_MenuFuncoes_14, 0xf0);
typedef struct { uvria_CFEComponent peca; uvria_CTeam *time; uvria_TPlayerInfo *jogadores; } uvria_CampoEscalacao_14;
UVRIA_LAYOUT32(uvria_CampoEscalacao_14, jogadores, 0xa8);
typedef struct {
    uint8_t desconhecido_0[0x863c + UVRIA_PONTEIROS(74)];
    uint8_t lado_local;                 /* 0x863c */
    uint8_t desconhecido_863d[0x8a00 - 0x863d + UVRIA_PONTEIROS(19)];
    int32_t fase, etapa;                /* 0x8a00 */
    uint8_t desconhecido_8a08[0x8a40 - 0x8a08];
    int32_t time_cobrador;              /* 0x8a40 */
    uint8_t desconhecido_8a44[0x8abe - 0x8a44];
    bool em_partida;                    /* 0x8abe */
} uvria_TGame_escalacao_14;
UVRIA_LAYOUT32(uvria_TGame_escalacao_14, time_cobrador, 0x8a40);
UVRIA_LAYOUT32(uvria_TGame_escalacao_14, em_partida, 0x8abe);
typedef struct { uint8_t desconhecido_0[0x880 + UVRIA_PONTEIROS(1)]; bool mudou; uint8_t desconhecido_881[3]; } uvria_PacotePreJogo_14;
UVRIA_TAMANHO32(uvria_PacotePreJogo_14, 0x884);
typedef struct { uint8_t dados[4]; } uvria_DadosNoTime_14;      /* TTeamSpecificPlayerData */

UVRIA_JOGO(tGame) extern uvria_TGame_escalacao_14 uvria_tGame;
UVRIA_JOGO(g_cPreGameLink) extern uvria_PacotePreJogo_14 uvria_g_cPreGameLink[2];
UVRIA_JOGO(_ZN10CFESLineup22ms_pCurrentPlayerStateE) extern uvria_TSeasonPlayerState *uvria_CFESLineup_estado;
UVRIA_JOGO(_ZN10CFESLineup17ms_pCurrentPlayerE) extern uvria_TPlayerInfo *uvria_CFESLineup_jogador;
UVRIA_JOGO(_ZN10CFESLineup12m_pPanelMenuE) extern uvria_MenuEscalacao_14 *uvria_CFESLineup_painel_menu;
UVRIA_JOGO(_ZN10CFESLineup13ms_pTeamTableE) extern uvria_CFETeamTable_14 *uvria_CFESLineup_tabela;
UVRIA_JOGO(_ZN10CFESLineup13ms_pRolesMenuE) extern uvria_MenuFuncoes_14 *uvria_CFESLineup_menu_funcoes;
UVRIA_JOGO(_ZN10CFESLineup15ms_pTacticsMenuE) extern uvria_MenuFuncoes_14 *uvria_CFESLineup_menu_tatico;
UVRIA_JOGO(_ZN10CFESLineup9ms_pPitchE) extern uvria_CampoEscalacao_14 *uvria_CFESLineup_campo;
UVRIA_JOGO(_ZN10CFESLineup16ms_bReInitScreenE) extern bool uvria_CFESLineup_ms_bReInitScreen;
UVRIA_JOGO(_ZN10CFESLineup20ms_tBuildKitTexturesE) extern uvria_TexturasUniforme uvria_CFESLineup_texturas;
UVRIA_JOGO(iLineupRolesMenuText) extern int32_t uvria_iLineupRolesMenuText[5];
UVRIA_JOGO(dado_006a1370) extern const uvria_letra *uvria_faixas_de_preco[UVRIA_FAIXAS];        /* sem nome na original: "< 0.1M", "0.1M - 0.2M"... */
UVRIA_JOGO(_ZN12CCompFinance20RenewContractAttemptEP11TPlayerInfoiii) extern bool uvria_CCompFinance_RenewContractAttempt(uvria_TPlayerInfo *jogador, int32_t salario, int32_t anos, int32_t recusas);
UVRIA_JOGO(_ZN9CDataBase9AddPlayerEP11TPlayerInfoii23TTeamSpecificPlayerDatabbbib) extern bool uvria_CDataBase_AddPlayer(uvria_TPlayerInfo *jogador, int32_t para, int32_t de, uvria_DadosNoTime_14 dados, bool a, bool b, bool c, int32_t indice, bool d);
UVRIA_JOGO(_ZN9CDataBase12RemovePlayerEP11TPlayerInfoi23TTeamSpecificPlayerDatabbb) extern int32_t uvria_CDataBase_RemovePlayer(uvria_TPlayerInfo *jogador, int32_t time, uvria_DadosNoTime_14 dados, bool a, bool b, bool c);
UVRIA_JOGO(_ZN9CDataBase19GetTeamSpecificDataEiiP15TTeamPlayerLinki) extern uvria_DadosNoTime_14 *uvria_CDataBase_GetTeamSpecificData(int32_t time, int32_t jogador, void *ligacao, int32_t indice);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN12CCompFinance27GetPlayerBuyoutReleasePriceEP21TPlayerContractStatus) extern int32_t uvria_CCompFinance_GetPlayerBuyoutReleasePrice(const void *contrato);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern uvria_CSeasonMonthlyInfo *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_MenuFuncoes_14 *uvria_CFEMenu_cria(uvria_MenuFuncoes_14 *este, int32_t total, int32_t *itens, int32_t a, int32_t b, int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_MenuFuncoes_14 *este, int32_t indice, int32_t botao, bool trava, const int32_t *textos, int32_t inicio, int32_t total, const int32_t *valor, float escala, uvria_letra **nomes, int32_t extra);
UVRIA_JOGO(_ZN7CFEMenu13OptionChangedERii) extern bool uvria_CFEMenu_OptionChanged(uvria_MenuFuncoes_14 *este, int32_t *valor, int32_t indice);
UVRIA_JOGO(_ZN12CFEPanelMenu9SetTextIDEii) extern void uvria_CFEPanelMenu_SetTextID(uvria_MenuEscalacao_14 *este, int32_t indice, int32_t id);
UVRIA_JOGO(_ZN12CFETeamTable19SwapSelectedPlayersEv) extern void uvria_CFETeamTable_SwapSelectedPlayers(uvria_CFETeamTable_14 *este);
UVRIA_JOGO(_ZN12CFETeamTable10FillTablesEv) extern void uvria_CFETeamTable_FillTables(uvria_CFETeamTable_14 *este);
UVRIA_JOGO(_ZN12CFETeamTable17SetShowStatsTableEb) extern void uvria_CFETeamTable_SetShowStatsTable(uvria_CFETeamTable_14 *este, bool mostrar);
UVRIA_JOGO(_ZN12CFETeamTable17GetSelectedPlayerEi) extern uvria_TPlayerInfo *uvria_CFETeamTable_GetSelectedPlayer(uvria_CFETeamTable_14 *este, int32_t qual);
UVRIA_JOGO(_ZN12CFETeamTable22GetSelectedPlayerIndexEi) extern int32_t uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFETeamTable_14 *este, int32_t qual);
UVRIA_JOGO(_ZN12CFETeamTable22CanSwapSelectedPlayersEv) extern bool uvria_CFETeamTable_CanSwapSelectedPlayers(uvria_CFETeamTable_14 *este);
UVRIA_JOGO(_ZN8CFEPitch17SetHighlightIndexEib) extern void uvria_CFEPitch_SetHighlightIndex(uvria_CampoEscalacao_14 *este, int32_t indice, bool ativo);
UVRIA_JOGO(_ZN10CFEEffects18InitRectTracerAnimEP5TRectbbfib) extern bool *uvria_CFEEffects_InitRectTracerAnim(uvria_TRect *area, bool horizontal, bool inverter, float tempo, int32_t cor, bool repetir);
UVRIA_JOGO(_ZN10CFEEffects23StopRectTracerAnimationEP19TRectangleTraceAnim) extern void uvria_CFEEffects_StopRectTracerAnimation(void *contorno);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog9SetPlayerEP11TPlayerInfoP18TSeasonPlayerState) extern void uvria_CFEPlayerContractDialog_SetPlayer(uvria_TPlayerInfo *jogador, uvria_TSeasonPlayerState *estado);
UVRIA_JOGO(_ZN20CFESelectShirtNumber9SetPlayerEP11TPlayerInfoP15TTeamPlayerLink) extern void uvria_CFESelectShirtNumber_SetPlayer(uvria_TPlayerInfo *jogador, uvria_TTeamPlayerLink *ligacao);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog4InitEP11CMessageBox) extern void uvria_CFEPlayerContractDialog_Init(void *caixa);
UVRIA_JOGO(_ZN20CFESelectShirtNumber4InitEP11CMessageBox) extern void uvria_CFESelectShirtNumber_Init(void *caixa);
UVRIA_JOGO(_ZN10CFESLineup14UnlistPlayerCBEiPv) extern bool uvria_CFESLineup_UnlistPlayerCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN10CFESLineup20TransferListPlayerCBEiPv) extern bool uvria_CFESLineup_TransferListPlayerCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN10CFESLineup14EditShirtNumCBEiPv) extern bool uvria_CFESLineup_EditShirtNumCB(int32_t resposta, void *dados);
UVRIA_JOGO(_ZN10CFESLineup18HealPlayerCallbackEiPv) extern bool uvria_CFESLineup_HealPlayerCallback(int32_t resposta, void *dados);

UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
static void abre_caixa(bool (*resposta)(int32_t, void *), void *dados, int32_t tipo, const uvria_letra *titulo, const uvria_letra *mensagem, bool modal)
{
    uvria_CMessageBoxHandler_NewMessageBox(resposta, dados, tipo, titulo, mensagem, 0, NULL, 0, 128, modal);
}

typedef struct {                        /* o que vai no e-mail da renovação */
    uvria_TPlayerInfo jogador;
    uint8_t anos, desconhecido_75[7];
    bool desconhecido_7c;
} uvria_EmailRenovacao_14;
UVRIA_LAYOUT_FIXO(uvria_EmailRenovacao_14, anos, 0x74);
UVRIA_LAYOUT_FIXO(uvria_EmailRenovacao_14, desconhecido_7c, 0x7c);

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida,uvria_TPlayerInfo *jogador,float largura);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,void *rom,int32_t indice);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, uvria_letra *texto, ...);
/* Em dois dos idiomas o salário vem antes dos anos na frase. */
static void avisa_renovacao(int32_t salario, int32_t idioma)
{
    uvria_letra nome[256], mensagem[256], titulo[256];
    const uvria_letra *formato = uvria_FTSstring(0xa63), *quem = uvria_FESU_GetPlayerName(nome, uvria_CFESLineup_jogador, 300.0f);
    int32_t anos = uvria_CFESLineup_estado->contrato.temporadas;
    const uvria_letra *valor = uvria_FESU_GetMoneyString(salario, -1, -1, -1, true);
    if (idioma == 5 || idioma == 8) uvria_xsnprintf(mensagem, 256, formato, quem, valor, anos);
    else uvria_xsnprintf(mensagem, 256, formato, quem, anos, valor);
    uvria_xsnprintf(titulo, 256, uvria_FTSstring(0x813), nome);
    uvria_EmailRenovacao_14 email;
    if (!uvria_CDataBase_GetPlayerInfo(&email.jogador, uvria_CFESLineup_jogador->id, -2, true, NULL, -1)) return;
    email.anos = uvria_CFESLineup_estado->contrato.temporadas;
    email.desconhecido_7c = false;
    uvria_CSeason_NewEmail(11, 16, 0, titulo, &email);
    abre_caixa(NULL, NULL, 0, uvria_FTSstring(0x23d), mensagem, true);
}

UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN23CFEPlayerContractDialog15GetRenewalYearsEv) extern int32_t uvria_CFEPlayerContractDialog_GetRenewalYears(void);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog12GetWageOfferEv) extern int32_t uvria_CFEPlayerContractDialog_GetWageOffer(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo24SetRenewedPlayerContractEv) extern void uvria_CSeasonMonthlyInfo_SetRenewedPlayerContract(uvria_CSeasonMonthlyInfo *este);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN10CFESLineup15ms_bSetupTablesE) extern bool uvria_CFESLineup_atualiza_tabelas;
UVRIA_JOGO(_ZN7CSeason20GetNumWeeksRemainingEv) extern int32_t uvria_CSeason_GetNumWeeksRemaining(void);
/* _ZN10CFESLineup22RenewContractConfirmCBEiPv @00271894
 * versão segura: textos com limite de 256 letras.
 * guarda: sem o estado do jogador nada acontece.

 *        ret(uvria_CCompFinance_RenewContractAttempt)=0,1,1,1 ret(uvria_CDataBase_GetPlayerInfo)=0,1,1 uvria_CFESLineup_painel_menu=0,1,1 ret(uvria_CSeason_GetNumWeeksRemaining)=0,25,26,27,40
 *        ret(uvria_CFEPlayerContractDialog_GetRenewalYears)=0..5 ret(uvria_FTSstring)=texto:Fechado ret(uvria_FTSstring)@0xa63=texto:Assina~%s ret(uvria_FTSstring)@0x813=texto:Sobre~%s */
bool uvria_CFESLineup_RenewContractConfirmCB(int32_t resposta, void *dados)
{
    (void)dados;
    if (resposta != 0 || !uvria_CFESLineup_estado) return false;
    int32_t idioma = uvria_MP_cMyProfile.opcoes.idioma;
    int32_t anos = uvria_CFEPlayerContractDialog_GetRenewalYears() + 1, salario = uvria_CFEPlayerContractDialog_GetWageOffer();
    if (!uvria_CCompFinance_RenewContractAttempt(uvria_CFESLineup_jogador, salario, anos, uvria_CFESLineup_estado->contrato.recusas)) return false;
    uvria_CSeasonMonthlyInfo_SetRenewedPlayerContract(uvria_CSeason_GetMonthlyInfo());
    uvria_TPlayerContractStatus *contrato = (uvria_TPlayerContractStatus *)&uvria_CFESLineup_estado->contrato;
    contrato->anos = (uint8_t)anos;
    contrato->salario = salario;
    if (uvria_CFESLineup_jogador) avisa_renovacao(salario, idioma);
    uvria_CSeason_Save(false, NULL);
    uvria_CFESLineup_atualiza_tabelas = true;
    uvria_TSeasonPlayerState *estado = uvria_CFESLineup_estado;
    const uvria_ContratoDoJogador *atual = &estado->contrato;
    bool trava = atual->emprestado || atual->temporadas >= UVRIA_ANOS_PARA_NAO_RENOVAR || atual->a_venda;
    uvria_MenuEscalacao_14 *menu = uvria_CFESLineup_painel_menu;
    if (menu) {
        menu->opcoes[0].inativa = trava;
        menu->paineis[0]->desconhecido_155[0] = trava;
    }
    if (uvria_CSeason_GetNumWeeksRemaining() <= UVRIA_SEMANAS_FINAIS) ++uvria_CFESLineup_estado->contrato.temporadas;
    return false;
}

static bool esta_emprestado(const uvria_TSeasonPlayerState *estado)
{
    return estado->contrato.emprestado != 0;
}

UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TTeamPlayerLink *uvria_CDataBase_GetTeamLink(int32_t time, uvria_TTeamPlayerLink *lista, int32_t total);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
/* O emprestado volta ao dono; os outros saem do time de vez. 0 e 1 são recusas, cada uma com seu aviso. */
static int32_t tira_do_time(uvria_TPlayerInfo *jogador, int32_t id, const uvria_TSeasonPlayerState *estado)
{
    if (esta_emprestado(estado)) {
        uvria_TPlayerInfo copia;
        if (!uvria_CDataBase_GetPlayerInfo(&copia, id, -2, true, NULL, -1)) return UVRIA_SAIU;
        uvria_DadosNoTime_14 dados = *uvria_CDataBase_GetTeamSpecificData(uvria_CSeason_GetUserTeamID(), id, NULL, 0);
        int32_t dono = estado->contrato.clube;
        uvria_CDataBase_AddPlayer(&copia, dono, uvria_CSeason_GetUserTeamID(), dados, true, true, false, -1, true);
        return UVRIA_SAIU;
    }
    int32_t time = uvria_CSeason_GetUserTeamID();
    uvria_CDataBase_GetTeamLink(time, NULL, 0);
    return uvria_CDataBase_RemovePlayer(jogador, time, *uvria_CDataBase_GetTeamSpecificData(time, jogador->id, NULL, 0), false, true, false);
}

UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int32_t uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor,bool converter,int32_t time);
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
static void registra_dispensa(const uvria_TPlayerInfo *jogador, int32_t preco)
{
    static const int32_t limites[UVRIA_FAIXAS - 1] = { 100000, 200000, 400000, 800000, 1500000, 2500000, 5000000, 10000000, 20000000 };
    uvria_letra texto[256];
    int32_t valor = uvria_CCompFinance_GetConvertedMoneyValue(preco, true, -1), faixa = 0;
    while (faixa < UVRIA_FAIXAS - 1 && valor >= limites[faixa]) ++faixa;
    uvria_FootballAnalytics_LogEvent_valor(0x5b, false, uvria_faixas_de_preco[faixa], uvria_aEvents[0x5b]);
    uvria_xsnprintf(texto, 256, u"%i", jogador->id);
    uvria_FootballAnalytics_LogEvent_valor(0x50, false, texto, uvria_aEvents[0x50]);
}

typedef struct {                        /* o que vai no e-mail da dispensa */
    int32_t desconhecido_0, jogador, valor;
    uint8_t desconhecido_c[5];
    bool a, b, c;                       /* 0x11 */
} uvria_EmailDispensa_14;
UVRIA_LAYOUT_FIXO(uvria_EmailDispensa_14, a, 0x11);

UVRIA_JOGO(_ZN5CTeam10GetTeamManEv) extern uvria_CTeamManagement *uvria_CTeam_GetTeamMan(const uvria_CTeam *este);
UVRIA_JOGO(_ZN10CFESLineup8ms_pTeamE) extern uvria_CTeam *uvria_CFESLineup_time;
UVRIA_JOGO(_ZN9CDataBase4SaveEPKc) extern void uvria_CDataBase_Save(const char *nome);
UVRIA_JOGO(_ZN7CSeason13SubtractMoneyE12EExpenseTypei) extern void uvria_CSeason_SubtractMoney(int32_t despesa, int32_t valor);
UVRIA_JOGO(_ZN9CDataBase10ExpandTeamEP5CTeamP11TPlayerInfoS3_iP15CTeamManagementibi) extern void uvria_CDataBase_ExpandTeam(uvria_CTeam *time,uvria_TPlayerInfo *jogadores,uvria_TPlayerInfo *fixo,int32_t id,uvria_CTeamManagement *tecnico,int32_t lado,bool a,int32_t b);
UVRIA_JOGO(_ZN14CFEEmailReader23DeletePlayerOfferEmailsEii) extern void uvria_CFEEmailReader_DeletePlayerOfferEmails(int32_t jogador,int32_t equipe);
UVRIA_JOGO(_ZN14CFEEmailReader26DeletePlayerContractEmailsEi) extern void uvria_CFEEmailReader_DeletePlayerContractEmails(int32_t);
/* _ZN10CFESLineup15ReleasePlayerCBEiPv @00270dfc
 * versão segura: textos com limite e o nome fora do formato.

 *        ret(uvria_CDataBase_GetPlayerInfo)=0,1 ret(uvria_CDataBase_GetTeamSpecificData)=! ret(uvria_CDataBase_RemovePlayer)=0,1,2,2,3 ret(uvria_FTSstring)=texto:Fora~%s
 *        ret(uvria_CCompFinance_GetConvertedMoneyValue)=0,99999,100000,200000,399999,400000,800000,1499999,1500000,2500000,5000000,9999999,10000000,19999999,20000000,90000000 */
bool uvria_CFESLineup_ReleasePlayerCB(int32_t resposta, void *dados)
{
    (void)dados;
    uvria_letra nome[256], mensagem[256];
    uvria_TPlayerInfo *jogador = uvria_CFESLineup_jogador;
    int32_t id = jogador->id;
    uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeam_GetTeamMan(uvria_CFESLineup_time), id);
    int32_t preco = uvria_CCompFinance_GetPlayerBuyoutReleasePrice(&estado->contrato);
    uvria_xsnprintf(nome, 256, u"%s", jogador->nomes[1]);
    uvria_xsnprintf(mensagem, 256, uvria_FTSstring(0x98f), nome);
    if (resposta != 0) return false;
    int32_t saida = tira_do_time(jogador, id, estado);
    if (saida == 0 || saida == 1) {
        const uvria_letra *titulo = uvria_FTSstring(0x93b);
        abre_caixa(NULL, NULL, 0, titulo, uvria_FTSstring(saida == 1 ? 0xa8a : 0xa89), true);
        return false;
    }
    uvria_CDataBase_Save(NULL);
    uvria_CSeason_SubtractMoney(2, preco);
    uvria_CTeam *time = uvria_CFESLineup_time;
    uvria_CDataBase_ExpandTeam(time, time->jogadores, NULL, time->id, uvria_CTeam_GetTeamMan(time), -1, false, 0);
    uvria_EmailDispensa_14 email;
    email.desconhecido_0 = -1;
    email.jogador = id;
    email.valor = preco;
    email.a = email.b = false;
    email.c = true;
    uvria_CSeason_NewEmail(12, 16, 0, mensagem, &email);
    uvria_CFESLineup_atualiza_tabelas = true;
    if (!esta_emprestado(estado)) registra_dispensa(jogador, preco);
    uvria_CFEEmailReader_DeletePlayerOfferEmails(id, -1);
    uvria_CFEEmailReader_DeletePlayerContractEmails(id);
    uvria_CTeamManagement *tecnico = uvria_CTeam_GetTeamMan(uvria_CFESLineup_time);
    uvria_CFESLineup_estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, uvria_CFESLineup_jogador->id);
    uvria_CFESLineup_ms_bReInitScreen = true;
    return false;
}

typedef struct { uvria_letra letras[256]; } uvria_NomeFuncao_14;
typedef struct { uvria_NomeFuncao_14 *nomes[UVRIA_ONZE]; } uvria_NomesFuncoes_14;

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
static uvria_NomesFuncoes_14 *cria_nomes(uvria_CTeamLineup *escalacao)
{
    (void)escalacao;
    uvria_NomesFuncoes_14 *lista = uvria_novo_vetor(sizeof(uvria_NomesFuncoes_14), 0, 0);
    for (int32_t i = 0; i < UVRIA_ONZE; ++i) lista->nomes[i] = uvria_novo_vetor(sizeof(uvria_NomeFuncao_14), 0, 0);
    return lista;
}

UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
static void escreve_nomes(uvria_NomesFuncoes_14 *lista, uvria_CTeamLineup *escalacao)
{
    for (int32_t i = 0; i < UVRIA_ONZE; ++i) {
        uvria_TPlayerInfo jogador;
        uvria_letra nome[256];
        if (!uvria_CDataBase_GetPlayerInfo(&jogador, uvria_CTeamLineup_GetID(escalacao, i), -2, true, NULL, -1)) continue;
        uvria_FESU_GetPlayerName(nome, &jogador, 256.0f);
        uvria_xsnprintf(lista->nomes[i]->letras, 256, u"%s", nome);
    }
}

UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
/* O último ponteiro fica como estava: a lista inteira some logo em seguida. */
static void apaga_nomes(uvria_NomesFuncoes_14 *lista)
{
    if (!lista) return;
    for (int32_t i = 0; i < UVRIA_ONZE; ++i) {
        if (lista->nomes[i]) uvria_apaga_vetor(lista->nomes[i]);
        if (i < UVRIA_ONZE - 1) lista->nomes[i] = NULL;
    }
    uvria_apaga_vetor(lista);
}

UVRIA_JOGO(_ZN10CTeamRoles13GetPlayerRoleE12ETeamManRole) extern int32_t uvria_CTeamRoles_GetPlayerRole(const uvria_CTeamRoles *este,int32_t papel);
static void acha_escolhidos(uvria_CFESLineup_14 *este, uvria_CTeamRoles *funcoes, uvria_CTeamLineup *escalacao)
{
    for (int32_t f = 0; f < UVRIA_FUNCOES; ++f) {
        int32_t id = uvria_CTeamRoles_GetPlayerRole(funcoes, f);
        for (int32_t i = 0; i < UVRIA_ONZE; ++i) {
            if (uvria_CTeamLineup_GetID(escalacao, i) != id) continue;
            este->escolhidos[f] = i;
            break;
        }
    }
}

UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement8GetRolesEv) extern uvria_CTeamRoles *uvria_CTeamManagement_GetRoles(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *este);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *,uvria_CFEComponent *,float,float,int32_t,bool,bool);
/* _ZN10CFESLineup14SetupRolesMenuEv @0026dd04
 * versão segura: nomes com limite de 256 letras e fora do formato.

 *        ret(uvria_CTeamRoles_GetPlayerRole)=0..12 ret(uvria_CTeamLineup_GetID)=0..12 uvria_FESU_GetPlayerName.saida=texto:Bola|Gol */
void uvria_CFESLineup_SetupRolesMenu(uvria_CFESLineup_14 *este)
{
    static const uint8_t ordem[UVRIA_FUNCOES] = { 0, 2, 1, 3, 4 };
    uvria_NomesFuncoes_14 *lista = cria_nomes(NULL);
    uvria_CTeamLineup *escalacao = uvria_CTeamManagement_GetLineup(uvria_CTeam_GetTeamMan(uvria_CFESLineup_time));
    uvria_CTeamRoles *funcoes = uvria_CTeamManagement_GetRoles(uvria_CTeam_GetTeamMan(uvria_CFESLineup_time));
    escreve_nomes(lista, escalacao);
    acha_escolhidos(este, funcoes, escalacao);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 1);
    if (uvria_CFESLineup_menu_funcoes) uvria_CFESLineup_menu_funcoes->peca.vt->destroi_e_apaga(&uvria_CFESLineup_menu_funcoes->peca);
    uvria_MenuFuncoes_14 *menu = uvria_novo(sizeof(uvria_MenuFuncoes_14), 0, 0);
    uvria_CFEMenu_cria(menu, UVRIA_FUNCOES, uvria_iLineupRolesMenuText, 1, UVRIA_FUNCOES, 1);
    uvria_CFESLineup_menu_funcoes = menu;
    menu->da_a_volta = true;
    menu->desconhecido_ec = 1;
    menu->largura = uvria_CFEComponent_GetDrawW(&painel->peca);
    menu = uvria_CFESLineup_menu_funcoes;
    menu->altura = uvria_CFEComponent_GetDrawH(&painel->peca) / 5.0f;
    for (int32_t i = 0; i < UVRIA_FUNCOES; ++i) {
        int32_t f = ordem[i];
        uvria_CFEMenu_SetOption(uvria_CFESLineup_menu_funcoes, f, 1, false, NULL, 0, UVRIA_ONZE, &este->escolhidos[f], 1.0f, (uvria_letra **)lista->nomes, 0);
    }
    uvria_CFEPanel_AddComponent(painel, &uvria_CFESLineup_menu_funcoes->peca, 0.0f, 0.0f, 0, false, false);
    uvria_CFESLineup_menu_funcoes->peca.desconhecido_1c[0] = 1;
    apaga_nomes(lista);
}

static void avisa_oferta(void)
{
    const uvria_letra *titulo = uvria_FTSstring(0x93b);
    abre_caixa(NULL, NULL, 0, titulo, uvria_FTSstring(0x98b), false);
}

UVRIA_JOGO(_ZN12CCompFinance20GetDefaultPlayerWageEii) extern int32_t uvria_CCompFinance_GetDefaultPlayerWage(int32_t jogador, int32_t time);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog19SetDefaultWageOfferEi) extern void uvria_CFEPlayerContractDialog_SetDefaultWageOffer(int32_t salario);
UVRIA_JOGO(_ZN18CMessageBoxHandler19NewCustomMessageBoxEPFbiPvES0_PFvP11CMessageBoxEPFvvEPFvS0_EPFivEPKwib) extern void uvria_CMessageBoxHandler_NewCustomMessageBox( bool (*resposta)(int32_t, void *), void *dados, void (*abre)(void *), void (*fecha)(void), void (*desenha)(void *), int32_t (*processa)(void), const uvria_letra *titulo, int32_t tipo, bool pausa);
UVRIA_JOGO(_ZN10CFESLineup15OfferContractCBEiPv) extern bool uvria_CFESLineup_OfferContractCB(int32_t opcao, void *dado);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog8ShutdownEv) extern void uvria_CFEPlayerContractDialog_Shutdown(void);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog6RenderEPv) extern void uvria_CFEPlayerContractDialog_Render(void *dado);
UVRIA_JOGO(_ZN23CFEPlayerContractDialog7ProcessEv) extern int32_t uvria_CFEPlayerContractDialog_Process(void);
static void abre_contrato(void)
{
    uvria_CFEPlayerContractDialog_SetPlayer(uvria_CFESLineup_jogador, uvria_CFESLineup_estado);
    int32_t atual = ((const uvria_TPlayerContractStatus *)&uvria_CFESLineup_estado->contrato)->salario, id = uvria_CFESLineup_jogador->id;
    int32_t padrao = uvria_CCompFinance_GetDefaultPlayerWage(id, uvria_CSeason_GetUserTeamID());
    uvria_CFEPlayerContractDialog_SetDefaultWageOffer(atual >= padrao ? atual : padrao);
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESLineup_OfferContractCB, NULL, uvria_CFEPlayerContractDialog_Init, uvria_CFEPlayerContractDialog_Shutdown,
                                                 uvria_CFEPlayerContractDialog_Render, uvria_CFEPlayerContractDialog_Process, NULL, 0, true);
}

UVRIA_JOGO(_ZN7CSeason22GetNumPermanentPlayersERi) extern int32_t uvria_CSeason_GetNumPermanentPlayers(int32_t *quantos);
static void abre_lista_de_transferencias(void)
{
    uvria_letra nome[256], mensagem[256];
    if (uvria_CFESLineup_estado->contrato.a_venda) {
        const uvria_letra *formato = uvria_FTSstring(0x7d8);
        uvria_xsnprintf(mensagem, 256, formato, uvria_FESU_GetPlayerName(nome, uvria_CFESLineup_jogador, 512.0f));
        abre_caixa(uvria_CFESLineup_UnlistPlayerCB, uvria_CFESLineup_jogador, 1, uvria_FTSstring(0x7d7), mensagem, true);
        return;
    }
    int32_t quantos;
    bool no_minimo = uvria_CSeason_GetNumPermanentPlayers(&quantos) == UVRIA_FIXOS_NO_MINIMO;
    const uvria_letra *formato = uvria_FTSstring(no_minimo ? 0xa83 : 0x7d9);
    const uvria_letra *quem = uvria_FESU_GetPlayerName(nome, uvria_CFESLineup_jogador, 512.0f);
    if (no_minimo) uvria_xsnprintf(mensagem, 256, formato, UVRIA_FIXOS_NO_MINIMO, quem);
    else uvria_xsnprintf(mensagem, 256, formato, quem);
    abre_caixa(uvria_CFESLineup_TransferListPlayerCB, uvria_CFESLineup_jogador, 1, uvria_FTSstring(0x7d3), mensagem, true);
}

UVRIA_JOGO(_ZN7CSeason10GetBalanceEv) extern int32_t uvria_CSeason_GetBalance(void);
static void abre_dispensa(uvria_CFESLineup_14 *este)
{
    uvria_letra saldo[256], pergunta[256], nome[128], mensagem[512];
    uvria_FTSstring(0x6d8);
    const uvria_letra *rotulo = uvria_FTSstring(0x8b3);
    uvria_xsnprintf(saldo, 256, u"%s: %s", rotulo, uvria_FESU_GetMoneyString(uvria_CSeason_GetBalance(), -1, -1, -1, true));
    int32_t preco = uvria_CCompFinance_GetPlayerBuyoutReleasePrice(&uvria_CFESLineup_estado->contrato);
    const uvria_letra *formato = uvria_FTSstring(0x7e1), *quem = uvria_FESU_GetPlayerName(nome, uvria_CFESLineup_jogador, 512.0f);
    uvria_xsnprintf(pergunta, 256, formato, quem, uvria_FESU_GetMoneyString(preco, 3, 2, -1, true));
    uvria_xsnprintf(mensagem, 512, u"%s\n%s", saldo, pergunta);
    abre_caixa(uvria_CFESLineup_ReleasePlayerCB, este, 1, uvria_FTSstring(0x6d8), mensagem, true);
}

UVRIA_JOGO(_ZN20CFESelectShirtNumber8ShutdownEv) extern void uvria_CFESelectShirtNumber_Shutdown(void);
UVRIA_JOGO(_ZN20CFESelectShirtNumber6RenderEPv) extern void uvria_CFESelectShirtNumber_Render(void *dados);
UVRIA_JOGO(_ZN20CFESelectShirtNumber7ProcessEv) extern int32_t uvria_CFESelectShirtNumber_Process(void);
static void abre_numero_da_camisa(void)
{
    uvria_TPlayerInfo *jogador = uvria_CFESLineup_jogador;
    uvria_CFESelectShirtNumber_SetPlayer(jogador, uvria_CDataBase_GetTeamLink(uvria_CFESLineup_time->id, NULL, 0));
    uvria_CMessageBoxHandler_NewCustomMessageBox(uvria_CFESLineup_EditShirtNumCB, NULL, uvria_CFESelectShirtNumber_Init, uvria_CFESelectShirtNumber_Shutdown,
                                                 uvria_CFESelectShirtNumber_Render, uvria_CFESelectShirtNumber_Process, NULL, 0, true);
}

UVRIA_JOGO(_ZN7CSeason17PlayerOfferExistsEi) extern bool uvria_CSeason_PlayerOfferExists(int32_t jogador);
/* Contrato, transferência e dispensa ficam fechados enquanto houver uma proposta pelo jogador. */
static void cuida_do_menu(uvria_CFESLineup_14 *este)
{
    if (!uvria_CFESLineup_painel_menu || !uvria_CFESLineup_painel_menu->peca.vt->Process(&uvria_CFESLineup_painel_menu->peca)) return;
    int32_t escolha = uvria_CFESLineup_painel_menu->pressionada;
    bool oferta = uvria_CSeason_PlayerOfferExists(uvria_CFESLineup_jogador->id);
    if (escolha == 3) abre_numero_da_camisa();
    else if (escolha >= 0 && escolha < 3 && oferta) avisa_oferta();
    else if (escolha == 0) abre_contrato();
    else if (escolha == 1) abre_lista_de_transferencias();
    else if (escolha == 2) abre_dispensa(este);
}

UVRIA_JOGO(_ZN10CFESLineup16ms_pPlayerDialogE) extern uvria_CFEComponent *uvria_CFESLineup_dialogo;
UVRIA_JOGO(_ZN19CFEPlayerInfoDialog11SetupPlayerEiP11TPlayerInfo12EPlayerKitIDP21TBuildKitTeamTexturesP23TPlayerStatsResultsInfoi13E3DPlayerMode) extern void uvria_CFEPlayerInfoDialog_SetupPlayer(uvria_CFEComponent *este,int32_t time,uvria_TPlayerInfo *jogador,int32_t uniforme,void *texturas,void *stats,int32_t qual,int32_t modo);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
static void mostra_ficha(uvria_CFESLineup_14 *este)
{
    if (uvria_CFESLineup_dialogo) {
        uvria_CFEComponent *dialogo = uvria_CFESLineup_dialogo;
        int32_t time = uvria_CSeason_GetUserTeamID();
        uvria_CFEPlayerInfoDialog_SetupPlayer(dialogo, time, uvria_CFESLineup_jogador, 0, &uvria_CFESLineup_texturas, NULL, -1, 0);
    }
    uvria_TRect area = uvria_CFEComponent_GetDrawRect(&uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0)->peca);
    if (!este->contorno || !*este->contorno) este->contorno = uvria_CFEEffects_InitRectTracerAnim(&area, true, false, 8.0f, 0x60, false);
    if (uvria_CFESLineup_painel_menu) uvria_CFEPanelMenu_SetTextID(uvria_CFESLineup_painel_menu, 1, uvria_CFESLineup_estado->contrato.a_venda ? 0x7d7 : 0x7d3);
}

UVRIA_JOGO(_ZN10CFESLineup17ms_bUpdateButtonsE) extern bool uvria_CFESLineup_atualiza_botoes;
UVRIA_JOGO(_ZN12CFEComponent11IsScrollingEv) extern bool uvria_CFEComponent_IsScrolling(uvria_CFEComponent *este);
/* defeito da original: repete a mesma atualização quatro vezes. */
static void atualiza_ficha(uvria_CFESLineup_14 *este, bool mudou)
{
    for (int32_t vez = 0; vez < 4; ++vez) {
        if ((!mudou && !uvria_CFESLineup_atualiza_botoes) || !uvria_CFESLineup_jogador) continue;
        uvria_CFEComponent *demais = uvria_CFESLineup_tabela->tabelas[2];
        if (!demais || !uvria_CFEComponent_IsScrolling(demais)) mostra_ficha(este);
        uvria_CFESLineup_atualiza_botoes = false;
    }
}

static uvria_TPlayerInfo *escolhido(void)
{
    uvria_TPlayerInfo *jogador = uvria_CFETeamTable_GetSelectedPlayer(uvria_CFESLineup_tabela, 0);
    return jogador ? jogador : uvria_CFETeamTable_GetSelectedPlayer(uvria_CFESLineup_tabela, 1);
}

UVRIA_JOGO(_ZN7CSeason17GetTeamManagementEv) extern uvria_CTeamManagement *uvria_CSeason_GetTeamManagement(void);
static const uvria_TSeasonPlayerState *estado_de(const uvria_TPlayerInfo *jogador)
{
    uvria_CTeamManagement *tecnico = uvria_CSeason_GetTeamManagement();
    return uvria_CTeamManagement_GetSeasonPlayerStateByID(tecnico, jogador->id);
}

UVRIA_JOGO(_ZN7CSeason20GetHealPlayerCreditsEii) extern int32_t uvria_CSeason_GetHealPlayerCredits(int32_t lesao,int32_t energia);
static void oferece_cura(void)
{
    uvria_letra nome[256], mensagem[256];
    uvria_TPlayerInfo *jogador = escolhido();
    const uvria_TSeasonPlayerState *estado = estado_de(jogador);
    int32_t custo = uvria_CSeason_GetHealPlayerCredits(estado->lesao, estado->energia);
    const uvria_letra *formato = uvria_FTSstring(estado->lesao == 0 ? 0xa87 : estado->lesao == 1 ? 0xa68 : 0xa67);
    const uvria_letra *quem = uvria_FESU_GetPlayerName(nome, jogador, 512.0f);
    if (estado->lesao == 0) uvria_xsnprintf(mensagem, 256, formato, quem, custo);
    else uvria_xsnprintf(mensagem, 256, formato, quem, estado->lesao, custo);
    abre_caixa(uvria_CFESLineup_HealPlayerCallback, jogador, 1, uvria_FTSstring(0x8b5), mensagem, true);
}

UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
UVRIA_JOGO(_ZN8CFEPanel13NullComponentEP12CFEComponent) extern void uvria_CFEPanel_NullComponent(uvria_CFEPanel *este,uvria_CFEComponent *peca);
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN14CLoadingScreen15ms_bSetupTablesE) extern bool uvria_CLoadingScreen_atualiza_tabelas;
static void troca_jogadores(uvria_CFESLineup_14 *este)
{
    uvria_SNDFE_PlaySFX(1, 1.0f);
    uvria_CFETeamTable_SwapSelectedPlayers(uvria_CFESLineup_tabela);
    uvria_CFETeamTable_FillTables(uvria_CFESLineup_tabela);
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 1);
    uvria_CFEPanel_NullComponent(painel, &uvria_CFESLineup_menu_funcoes->peca);
    if (uvria_CFESLineup_menu_funcoes) uvria_CFESLineup_menu_funcoes->peca.vt->destroi_e_apaga(&uvria_CFESLineup_menu_funcoes->peca);
    uvria_CFESLineup_menu_funcoes = NULL;
    uvria_CFESLineup_SetupRolesMenu(este);
    if (uvria_XNET_bAreLinked) uvria_g_cPreGameLink[uvria_XNET_iLinkNumber & 1].mudou = true;
    else uvria_CLoadingScreen_atualiza_tabelas = true;
    if (uvria_CFESLineup_tabela) uvria_CFETeamTable_SetShowStatsTable(uvria_CFESLineup_tabela, false);
    if (uvria_CFESLineup_menu_funcoes) uvria_CFESLineup_menu_funcoes->peca.desconhecido_1c[0] = 1;
}

UVRIA_JOGO(cBall) extern uvria_CBall uvria_cBall;
UVRIA_JOGO(_Z19GL_NewPlayModeState14EPlayModeState) extern void uvria_GL_NewPlayModeState(int estado);
/* Mudou o cobrador bem na hora da cobrança: a bola parada recomeça com o novo. */
static void refaz_cobranca(const uvria_CFESLineup_14 *este)
{
    int32_t fase = uvria_tGame.fase;
    bool mesmo_lado = uvria_cBall.posicao.x >> 31 == uvria_cBall.posicao.y >> 31;
    for (int32_t f = 0; f < UVRIA_FUNCOES; ++f) {
        if (!este->mudou[f] || uvria_tGame.etapa != 1) continue;
        if ((f == 1 && fase == 5) || (f == 2 && fase == 4) || (fase == 7 && f == (mesmo_lado ? 3 : 4))) uvria_GL_NewPlayModeState(0);
    }
}

UVRIA_JOGO(_ZN10CFESLineup18m_iLineupFormationE) extern int32_t uvria_CFESLineup_formacao;
UVRIA_JOGO(_ZN10CFESLineup19m_iInitialFormationE) extern int32_t uvria_CFESLineup_formacao_inicial;
UVRIA_JOGO(_ZN12CTeamTactics16GetFormationNameEi) extern const uvria_letra *uvria_CTeamTactics_GetFormationName(int32_t formacao);
UVRIA_JOGO(_ZN10CFESLineup19m_iLineupPhilosophyE) extern int32_t uvria_CFESLineup_estilo;
UVRIA_JOGO(_ZN10CFESLineup20m_iInitialPhilosophyE) extern int32_t uvria_CFESLineup_estilo_inicial;
UVRIA_JOGO(_ZN12CTeamTactics37GetPhilosophyNameFromPhilosophyOptionEi) extern const uvria_letra *uvria_CTeamTactics_GetPhilosophyNameFromPhilosophyOption(int32_t opcao);
UVRIA_JOGO(_ZN12CTeamTactics12SetFormationEi) extern void uvria_CTeamTactics_SetFormation(uvria_CTeamTactics *este, int32_t formacao);
UVRIA_JOGO(_ZN15CTeamManagement10GetTacticsEv) extern uvria_CTeamTactics *uvria_CTeamManagement_GetTactics(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN12CTeamTactics13SetPhilosophyEi) extern void uvria_CTeamTactics_SetPhilosophy(uvria_CTeamTactics *este, int32_t estilo);
UVRIA_JOGO(_ZN10CTeamRoles13SetPlayerRoleE12ETeamManRolei) extern void uvria_CTeamRoles_SetPlayerRole(uvria_CTeamRoles *,int32_t,int32_t);
UVRIA_JOGO(_ZN15CTeamManagement4SaveEv) extern void uvria_CTeamManagement_Save(uvria_CTeamManagement *este);
static void grava_time(const uvria_CFESLineup_14 *este)
{
    if (uvria_CFESLineup_formacao != uvria_CFESLineup_formacao_inicial)
        uvria_FootballAnalytics_LogEvent_valor(0x13, false, uvria_CTeamTactics_GetFormationName(uvria_CFESLineup_formacao), uvria_aEvents[0x13]);
    if (uvria_CFESLineup_estilo != uvria_CFESLineup_estilo_inicial)
        uvria_FootballAnalytics_LogEvent_valor(0x14, false, uvria_CTeamTactics_GetPhilosophyNameFromPhilosophyOption(uvria_CFESLineup_estilo), uvria_aEvents[0x14]);
    uvria_CTeamManagement *tecnico = uvria_CTeam_GetTeamMan(uvria_CFESLineup_time);
    uvria_CTeamTactics_SetFormation(uvria_CTeamManagement_GetTactics(tecnico), uvria_CFESLineup_formacao);
    uvria_CTeamTactics_SetPhilosophy(uvria_CTeamManagement_GetTactics(tecnico), uvria_CFESLineup_time->estilo);
    uvria_CTeamRoles *funcoes = uvria_CTeamManagement_GetRoles(tecnico);
    uvria_CTeamLineup *escalacao = uvria_CTeamManagement_GetLineup(tecnico);
    for (int32_t f = 0; f < UVRIA_FUNCOES; ++f) {
        int32_t id = uvria_CTeamLineup_GetID(escalacao, este->escolhidos[f]);
        if (id >= 0) uvria_CTeamRoles_SetPlayerRole(funcoes, f, id);
    }
    uvria_CTeamManagement_Save(tecnico);
}

UVRIA_JOGO(_Z17FE_ReturnToScreenib) extern void uvria_FE_ReturnToScreen(int32_t tela,bool animar);
UVRIA_JOGO(_Z15FE_BackToScreenbbb) extern void uvria_FE_BackToScreen(bool a,bool b,bool c);
static void confirma(const uvria_CFESLineup_14 *este)
{
    grava_time(este);
    if (uvria_XNET_bAreLinked && !uvria_tGame.em_partida) {
        uvria_FE_ReturnToScreen(0x22, true);
        return;
    }
    if (!uvria_XNET_bAreLinked && uvria_tGame.em_partida && uvria_tGame.time_cobrador == uvria_tGame.lado_local) refaz_cobranca(este);
    uvria_FE_BackToScreen(true, false, true);
}

UVRIA_JOGO(_ZN10CFESLineup10ms_eTMModeE) extern int32_t uvria_CFESLineup_modo_tecnico;
UVRIA_JOGO(_ZN18CFEHelpTextManager10UpdateTextE15EHelpTextButtonPKw) extern void uvria_CFEHelpTextManager_UpdateText(uvria_CFEHelpTextManager *,int32_t,const uvria_letra *);
static void troca_modo(uvria_CFESLineup_14 *este)
{
    uvria_CFESLineup_modo_tecnico = uvria_CFESLineup_modo_tecnico == 0 ? 1 : 0;
    uvria_CFEHelpTextManager *ajuda = este->tela.tela.ajuda;
    uvria_CFEHelpTextManager_UpdateText(ajuda, UVRIA_BOTAO_MODO, uvria_FTSstring(uvria_CFESLineup_modo_tecnico ? 0xac2 : 0xac3));
    uvria_CFESLineup_ms_bReInitScreen = true;
}

/* A tabela dos números e o menu das funções dividem o mesmo painel. */
static void cuida_das_funcoes(uvria_CFESLineup_14 *este)
{
    uvria_MenuFuncoes_14 *menu = uvria_CFESLineup_menu_funcoes;
    bool numeros = uvria_CFESLineup_tabela->mostra_numeros;
    if (menu) menu->peca.desconhecido_1c[0] = !numeros;
    if (menu && !numeros) {
        int32_t valor;
        menu->peca.vt->Process(&menu->peca);
        for (int32_t f = 0; f < UVRIA_FUNCOES; ++f)
            if (uvria_CFEMenu_OptionChanged(uvria_CFESLineup_menu_funcoes, &valor, f)) este->mudou[f] = true;
    }
    uvria_CFEComponent *tabela = uvria_CFESLineup_tabela->tabelas[3];
    if (tabela) tabela->desconhecido_1c[0] = numeros;
}

UVRIA_JOGO(_ZN12CTeamTactics22GetPhilosopyFromOptionEi) extern int uvria_CTeamTactics_GetPhilosopyFromOption(int32_t opcao);
static void cuida_da_tatica(void)
{
    int32_t valor;
    if (!uvria_CFESLineup_menu_tatico) return;
    uvria_CFESLineup_menu_tatico->peca.vt->Process(&uvria_CFESLineup_menu_tatico->peca);
    if (!uvria_CFEMenu_OptionChanged(uvria_CFESLineup_menu_tatico, &valor, -1)) return;
    uvria_CFESLineup_time->formacao = (uint8_t)uvria_CFESLineup_formacao;
    uvria_CFESLineup_time->estilo = (uint8_t)uvria_CTeamTactics_GetPhilosopyFromOption(uvria_CFESLineup_estilo);
    uvria_CFESLineup_campo->time = uvria_CFESLineup_time;
    uvria_CFESLineup_campo->jogadores = uvria_CFESLineup_time->jogadores;
    uvria_CFETeamTable_FillTables(uvria_CFESLineup_tabela);
    uvria_CLoadingScreen_atualiza_tabelas = true;
}

static bool esta_escolhido(int32_t indice)
{
    return indice == uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESLineup_tabela, 0) || indice == uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESLineup_tabela, 1);
}

static void cuida_do_campo(void)
{
    if (!uvria_CFESLineup_campo) return;
    uvria_CFESLineup_campo->peca.vt->Process(&uvria_CFESLineup_campo->peca);
    for (int32_t i = 0; i < UVRIA_ONZE; ++i) uvria_CFEPitch_SetHighlightIndex(uvria_CFESLineup_campo, i, esta_escolhido(i));
}

static int32_t conta_escolhidos(void)
{
    if (!uvria_CFESLineup_tabela) return 0;
    int32_t total = uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESLineup_tabela, 0) != -1;
    return total + (uvria_CFETeamTable_GetSelectedPlayerIndex(uvria_CFESLineup_tabela, 1) != -1);
}

UVRIA_JOGO(_ZN18CFEHelpTextManager9SetActiveEib) extern void uvria_CFEHelpTextManager_SetActive(uvria_CFEHelpTextManager *este, int32_t botao, bool ativo);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
/* Dois escolhidos podem trocar de lugar; um só, na carreira, pode ser curado. */
static void acerta_botoes(uvria_CFESLineup_14 *este)
{
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, UVRIA_BOTAO_TROCA, false);
    uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, UVRIA_BOTAO_CURA, false);
    int32_t total = conta_escolhidos(), modo = uvria_FE_eMode;
    bool carreira = modo == 3 || modo == 4 || modo == 5 || modo == 12;
    if (total == 1 && uvria_CFESLineup_modo_tecnico == 0 && carreira) {
        const uvria_TSeasonPlayerState *estado = estado_de(escolhido());
        if (uvria_CSeason_GetHealPlayerCredits(estado->lesao, estado->energia) >= 1) uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, UVRIA_BOTAO_CURA, true);
    } else if (total == 2 && uvria_CFETeamTable_CanSwapSelectedPlayers(uvria_CFESLineup_tabela)) {
        uvria_CFEHelpTextManager_SetActive(este->tela.tela.ajuda, UVRIA_BOTAO_TROCA, true);
    }
}

UVRIA_JOGO(_ZN10CFESLineup13ReSetupTablesEP14CFEPanelScreenb) extern void uvria_CFESLineup_ReSetupTables(uvria_CFEPanelScreen *tela,bool reinicia);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(_Z21IGM_MPPauseUpdateLinkv) extern bool uvria_IGM_MPPauseUpdateLink(void);
UVRIA_JOGO(_ZN10CFESLineup13ProcessTablesEP14CFEPanelScreenb) extern bool uvria_CFESLineup_ProcessTables(uvria_CFEPanelScreen *tela,bool forcar);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);
UVRIA_JOGO(_ZN18CMessageBoxHandler9GetActiveEv) extern bool uvria_CMessageBoxHandler_GetActive(void);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN10CFESLineup7ProcessEv @0026e8a8
 * versão segura: textos com limite; a cópia do título que ninguém lê não é feita.
 * guarda: a tela sempre tem a tabela, o time e o estado do jogador.

 *        uvria_CFESLineup_painel_menu.pressionada=0,1,1,2,3,4 uvria_CFESLineup_jogador=! uvria_CFESLineup_estado=! uvria_CFESLineup_estado.contrato.emprestado=0,1 uvria_CFESLineup_estado.contrato.a_venda=0,1 uvria_CFESLineup_time=! uvria_CFESLineup_tabela=!
 *        ret(uvria_CSeason_PlayerOfferExists)=0,0,1 ret(uvria_CSeason_GetNumPermanentPlayers)=16,17 ret(uvria_CFESLineup_ProcessTables)=0,1 uvria_CFESLineup_atualiza_botoes=0,1 ret(uvria_CFEComponent_IsScrolling)=0,0,1
 *        este.contorno=0,1 ret(uvria_CFEHelpTextManager_Process)=0,0,1,1,1,1,2,3,21,22,22,23 uvria_CFESLineup_modo_tecnico=0,0,1 uvria_CFESLineup_formacao=0,1 uvria_CFESLineup_formacao_inicial=0,1 uvria_CFESLineup_estilo=0,1
 *        uvria_CFESLineup_estilo_inicial=0,1 ret(uvria_CTeamLineup_GetID)=-1,0,5 uvria_XNET_bAreLinked=0,0,1 uvria_XNET_iLinkNumber=0,1 uvria_tGame.em_partida=0,1,1 uvria_tGame.time_cobrador=0,1 uvria_tGame.lado_local=0,1
 *        uvria_tGame.etapa=1,1,1,2 uvria_tGame.fase=4,5,7,7,7,8 este.mudou=0,1,1 uvria_CFESLineup_menu_funcoes=0,1,1 uvria_CFESLineup_menu_tatico=0,1 uvria_CFESLineup_campo=0,1 uvria_CFESLineup_campo=!
 *        uvria_CFESLineup_tabela.mostra_numeros=0,1 ret(uvria_CFEMenu_OptionChanged)=0,1 ret(uvria_CFETeamTable_GetSelectedPlayerIndex)=-1,-1,0,5,10 ret(uvria_CFETeamTable_GetSelectedPlayer)=0,1,1
 *        ret(uvria_CTeamManagement_GetSeasonPlayerStateByID)=! ret(uvria_CTeamManagement_GetSeasonPlayerStateByID.lesao)=0,1,2,9 ret(uvria_CSeason_GetHealPlayerCredits)=0,1,5 uvria_FE_eMode=3,4,5,6,12,13
 *        ret(uvria_CFETeamTable_CanSwapSelectedPlayers)=0,1 ret(uvria_CMessageBoxHandler_GetActive)=0,1 ret(uvria_FTSstring)=texto:Sim|Nao ret(uvria_FTSstring)@0x7d8,0x7d9=texto:Vende~%s ret(uvria_FTSstring)@0xa83=texto:So~%d~e~%s
 *        ret(uvria_FTSstring)@0x7e1=texto:Fora~%s~por~%s ret(uvria_FTSstring)@0xa87=texto:Cura~%s~por~%d ret(uvria_FTSstring)@0xa67,0xa68=texto:Cura~%s~%d~por~%d */
void uvria_CFESLineup_Process(uvria_CFESLineup_14 *este)
{
    uvria_CFEScreen *tela = &este->tela.tela;
    if (uvria_CFESLineup_ms_bReInitScreen) {
        tela->vt->Exit(tela);
        /* A tela derivada recebe também o time e o contexto. */
        void (*inicia)(uvria_CFESLineup_14 *, uvria_CTeam *, void *);
        memcpy(&inicia, &tela->vt->Init, sizeof inicia);
        inicia(este, NULL, NULL);
        uvria_CFESLineup_ms_bReInitScreen = false;
        return;
    }
    if (uvria_CFESLineup_atualiza_tabelas) {
        uvria_CFESLineup_ReSetupTables(&este->tela, true);
        uvria_CFESLineup_atualiza_tabelas = false;
        return;
    }
    uvria_CFEPanelScreen_Process(&este->tela);
    if (uvria_XNET_bAreLinked) uvria_IGM_MPPauseUpdateLink();
    if (uvria_CFESLineup_dialogo) uvria_CFESLineup_dialogo->vt->Process(uvria_CFESLineup_dialogo);
    bool mudou = uvria_CFESLineup_ProcessTables(&este->tela, false);
    cuida_do_menu(este);
    atualiza_ficha(este, mudou);
    int32_t botao = uvria_CFEHelpTextManager_Process(tela->ajuda);
    if (botao == UVRIA_BOTAO_CONFIRMA) {
        confirma(este);
        return;
    }
    if (botao == UVRIA_BOTAO_TROCA) {
        troca_jogadores(este);
        return;
    }
    if (botao == UVRIA_BOTAO_CURA) oferece_cura();
    else if (botao == UVRIA_BOTAO_MODO) troca_modo(este);
    cuida_das_funcoes(este);
    cuida_da_tatica();
    cuida_do_campo();
    acerta_botoes(este);
    if (uvria_CMessageBoxHandler_GetActive()) uvria_CFEEffects_StopRectTracerAnimation(este->contorno);
}
