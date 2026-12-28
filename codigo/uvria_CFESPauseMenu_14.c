/* Menu de pausa: monta a tela, as dicas ou os outros placares da rodada, e cuida das escolhas e da partida em rede. */
#include "uvria_CFEPanelScreen.h"
#include "uvria_CFEPanelMenu_3.h"
#include "uvria_CFEMenu.h"
#include "uvria_CFEStatsBox.h"
#include "uvria_CFETeamMatchStat.h"
#include "uvria_CFEMatchStats.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CMyProfile.h"
#include "uvria_CTeam.h"
#include "uvria_pontos.h"

enum { UVRIA_PAUSA_TIME, UVRIA_PAUSA_ESTATISTICAS, UVRIA_PAUSA_REPLAY, UVRIA_PAUSA_OPCOES, UVRIA_PAUSA_NADA, UVRIA_PAUSA_REINICIAR, UVRIA_PAUSA_COBRADORES, UVRIA_PAUSA_SAIR };   /* nomes prováveis */
enum { UVRIA_MODO_PENALTIS = 10, UVRIA_ESPERA_SAIDA = 30, UVRIA_PARTIDA_ENCERRADA = 2, UVRIA_SEM_TIME = 0xffff };
typedef struct {                        /* CFEPanelMenu, com os painéis pelo tipo certo */
    uvria_CFEComponent peca;
    int32_t total;
    uint8_t desconhecido_a8[12];
    int32_t pressionada;                /* 0xb4 */
    uint8_t desconhecido_b8[0xc8 - 0xb8 + UVRIA_PONTEIROS(1)];
    uvria_Opcao_painel_3 *opcoes;       /* 0xc8 */
    uvria_CFEPanel **paineis;
    int32_t selecionada;                /* 0xd0 */
    bool selecao_fixa;
} uvria_MenuPausa_14;
UVRIA_LAYOUT32(uvria_MenuPausa_14, pressionada, 0xb4);
UVRIA_LAYOUT32(uvria_MenuPausa_14, opcoes, 0xc8);
UVRIA_TAMANHO32(uvria_MenuPausa_14, 0xd8);
typedef struct { uint32_t dados[0xbfd + UVRIA_PONTEIROS(33) / 4]; } uvria_CopiaPartida_14;
typedef struct { uint32_t dados[0x39]; } uvria_CopiaBola_14;
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFETeamMatchStat *placar;     /* 0xec */
    uvria_CFEMatchStats *estatisticas;
    int32_t altura_anuncio, total_jogadores;
    uvria_MenuPausa_14 *menu, *treino;        /* 0xfc */
    uvria_CFEMenu *opcoes;              /* 0x104 */
    bool mudou_opcoes;
    const int32_t *ids;                 /* 0x10c: qual escolha cada linha do menu faz */
    int32_t selecao;
    bool pronto[2];                     /* 0x114 */
    uint8_t desconhecido_116[2];
    uvria_CopiaPartida_14 partida;      /* 0x118 */
    uvria_CopiaBola_14 bola;            /* 0x310c */
    uvria_CFEStatsBox **quadros;        /* 0x31f0 */
} uvria_CFESPauseMenu_14;
UVRIA_LAYOUT32(uvria_CFESPauseMenu_14, opcoes, 0x104);
UVRIA_LAYOUT32(uvria_CFESPauseMenu_14, pronto, 0x114);
UVRIA_LAYOUT32(uvria_CFESPauseMenu_14, bola, 0x310c);
UVRIA_LAYOUT32(uvria_CFESPauseMenu_14, quadros, 0x31f0);
typedef struct {
    uint8_t desconhecido_0[0x2840 + UVRIA_PONTEIROS(35)];
    uvria_CTeam times[2];               /* 0x2840 */
    uvria_CopiaPartida_14 partida;      /* 0x4a30: chega até 0x7a24 */
    uint8_t desconhecido_7a24[0x863c - 0x7a24];
    uint8_t lado_local;                 /* 0x863c */
    uint8_t desconhecido_863d[0x8a08 - 0x863d + UVRIA_PONTEIROS(19)];
    int32_t fase;                       /* 0x8a08 */
    uint8_t desconhecido_8a0c[0x8a38 - 0x8a0c];
    int32_t espera;                     /* 0x8a38 */
    uint8_t desconhecido_8a3c[0x8a91 - 0x8a3c];
    uint8_t situacao;                   /* 0x8a91 */
    uint8_t desconhecido_8a92[0x8aab - 0x8a92];
    uint8_t lado;                       /* 0x8aab */
    bool penaltis;
    uint8_t desconhecido_8aad[0x8ab4 - 0x8aad];
    uint8_t gols[2];                    /* 0x8ab4 */
    uint8_t desconhecido_8ab6[0x91e0 - 0x8ab6 + UVRIA_PONTEIROS(12)];
    int32_t minuto;                     /* 0x91e0 */
    uint8_t desconhecido_91e4[0x9204 - 0x91e4];
    uint8_t tempo;                      /* 0x9204: 4 = disputa de pênaltis */
    uint8_t desconhecido_9205[0x9350 - 0x9205];
    uint8_t gols_penaltis[2];           /* 0x9350 */
    uint8_t desconhecido_9352[0x9430 - 0x9352];
    bool sem_cobradores;                /* 0x9430; nome provável */
} uvria_TGame_pausa_14;
UVRIA_LAYOUT32(uvria_TGame_pausa_14, partida, 0x4a30);
UVRIA_LAYOUT32(uvria_TGame_pausa_14, espera, 0x8a38);
UVRIA_LAYOUT32(uvria_TGame_pausa_14, situacao, 0x8a91);
UVRIA_LAYOUT32(uvria_TGame_pausa_14, minuto, 0x91e0);
UVRIA_LAYOUT32(uvria_TGame_pausa_14, sem_cobradores, 0x9430);
UVRIA_JOGO(tGame) extern uvria_TGame_pausa_14 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_CopiaBola_14 uvria_cBall;
typedef struct { uint8_t desconhecido_0[0x84 + UVRIA_PONTEIROS(16)]; int32_t direcao; } uvria_CContext_pausa_14;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_CContext_pausa_14 *uvria_CContext_ms_pThis;

typedef struct {                        /* pacote que os dois aparelhos trocam na pausa */
    bool avancou[2];
    uint16_t temporizador;
    uint8_t ativo;
    bool saiu;                          /* 5; nome provável */
    int8_t encerrando;                  /* 6 */
    uint8_t desconhecido_7[0x87c - 7 + UVRIA_PONTEIROS(1)];
} uvria_PacotePausa_14;
UVRIA_TAMANHO32(uvria_PacotePausa_14, 0x87c);
UVRIA_JOGO(g_cPauseMenuLink) extern uvria_PacotePausa_14 uvria_g_cPauseMenuLink[2];
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket5ClearEv) extern void uvria_CXSyncPacket_Clear(uvria_PacotePausa_14 *este);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket15SetReadyForwardEib) extern void uvria_CXSyncPacket_SetReadyForward(uvria_PacotePausa_14 *este, int32_t jogador, bool pronto);
UVRIA_JOGO(_ZN17CXNetworkGameFlow27GameFlowSyncCheckAllForwardEPKvi) extern bool uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward(const void *pacotes, int32_t tamanho);
UVRIA_JOGO(_ZN17CXNetworkGameFlow19GameFlowIterateHashEv) extern void uvria_CXNetworkGameFlow_GameFlowIterateHash(void);
UVRIA_JOGO(_ZN17CXNetworkGameFlow31GameFlowDataShareNeedSendUpdateEv) extern bool uvria_CXNetworkGameFlow_GameFlowDataShareNeedSendUpdate(void);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket8TimerSetEiib) extern void uvria_CXSyncPacket_TimerSet(int32_t tempo, int32_t modo, bool ligado);
UVRIA_JOGO(_ZN17CXNetworkGameFlow12CXSyncPacket17TimerGetRemainingEv) extern int32_t uvria_CXSyncPacket_TimerGetRemaining(void);
UVRIA_JOGO(_ZN13CXNetworkGame17GameGetNumPlayersEv) extern int32_t uvria_CXNetworkGame_GameGetNumPlayers(void);
UVRIA_JOGO(_ZN13CXNetworkGame8SetErrorE13ENetErrorTypei) extern void uvria_CXNetworkGame_SetError(int32_t erro, int32_t detalhe);
UVRIA_JOGO(_ZN13CXGSBannerAds15HaveClosedModalEv) extern bool uvria_CXGSBannerAds_HaveClosedModal(void);
UVRIA_JOGO(iTrainingModeStrings) extern const uvria_letra *uvria_iTrainingModeStrings[6];
UVRIA_JOGO(IGM_iOnOffOps) extern const int32_t uvria_IGM_iOnOffOps[2];
UVRIA_JOGO(IGM_iModeOps) extern const int32_t uvria_IGM_iModeOps[2];
/* Tabelas sem nome na original. As escolhas de cada menu ficam em seguida: rede (0), textos do treino (2),
 * pênaltis (4), dois jogadores (7), treino (11) e um jogador (15). */
UVRIA_JOGO(dado_006c4c80) extern int32_t uvria_pausa_escolhas[20];
UVRIA_JOGO(dado_00608514) extern const int32_t uvria_pausa_textos[8];
UVRIA_JOGO(dado_00608534) extern const int32_t uvria_pausa_textos_treino[6];
UVRIA_JOGO(dado_0060854c) extern const int32_t uvria_pausa_modos_treino[6];
UVRIA_JOGO(_ZN12CFEPanelMenuC1EPP8CFEPanelPiiibi) extern uvria_MenuPausa_14 *uvria_CFEPanelMenu_cria(uvria_MenuPausa_14 *este, uvria_CFEPanel **paineis, const int32_t *titulos, int32_t total, int32_t tamanho, bool flag, int32_t inicial);
UVRIA_JOGO(_ZN12CFEPanelMenuD1Ev) extern void uvria_CFEPanelMenu_destroi(uvria_MenuPausa_14 *este);
UVRIA_JOGO(_ZN7CFEMenuC1EiPiii10EMenuStyle) extern uvria_CFEMenu *uvria_CFEMenu_cria(uvria_CFEMenu *este, int32_t total, int32_t *itens, int32_t a, int32_t b, int32_t estilo);
UVRIA_JOGO(_ZN7CFEMenu9SetOptionEi12EButtonStylebPiiiS1_fPPwi) extern void uvria_CFEMenu_SetOption(uvria_CFEMenu *este, int32_t indice, int32_t botao, bool trava, const int32_t *textos, int32_t inicio, int32_t total, const int32_t *valor, float escala, uvria_letra **nomes, int32_t extra);
UVRIA_JOGO(_ZN7CFEMenu13OptionChangedERii) extern bool uvria_CFEMenu_OptionChanged(uvria_CFEMenu *este, int32_t *valor, int32_t indice);
UVRIA_JOGO(_ZN16CFETeamMatchStatC2Ev) extern uvria_CFETeamMatchStat *uvria_CFETeamMatchStat_cria(uvria_CFETeamMatchStat *este);
UVRIA_JOGO(_ZN16CFETeamMatchStat4InitEfb) extern void uvria_CFETeamMatchStat_Init(uvria_CFETeamMatchStat *este, float posicao, bool margem);
UVRIA_JOGO(_ZN13CFEMatchStatsC1Ev) extern uvria_CFEMatchStats *uvria_CFEMatchStats_cria(uvria_CFEMatchStats *este);
UVRIA_JOGO(_ZN13CFEMatchStats4InitEb) extern void uvria_CFEMatchStats_Init(uvria_CFEMatchStats *este, bool compacto);
UVRIA_JOGO(_ZN11CFEStatsBoxC1E5TRectb) extern uvria_CFEStatsBox *uvria_CFEStatsBox_cria(uvria_CFEStatsBox *este, uvria_TRect area, bool margem);
UVRIA_JOGO(_ZN11CFEStatsBox5SetupE12EStatBoxTypeiP5CStat20EStatScrollDirection) extern void uvria_CFEStatsBox_Setup(uvria_CFEStatsBox *este, int32_t tipo, int32_t total, uvria_Estatistica_caixa *entrada, int32_t direcao);
UVRIA_JOGO(_ZN11CFEStatsBox7AddStatEP5CStat) extern void uvria_CFEStatsBox_AddStat(uvria_CFEStatsBox *este, void *dado);
UVRIA_JOGO(_ZN5CStatC1E9EStatType) extern void *uvria_CStat_cria_tipo(void *este, int32_t tipo);
UVRIA_JOGO(_ZN8CFEPanel12AddComponentEP12CFEComponentff7EOffsetbb) extern void uvria_CFEPanel_AddComponent(uvria_CFEPanel *este, uvria_CFEComponent *peca, float x, float y, int32_t ancora, bool a, bool b);
UVRIA_JOGO(_ZN13CFESPauseMenu14SetAdPanelSizeEv) extern void uvria_CFESPauseMenu_SetAdPanelSize(uvria_CFESPauseMenu_14 *este);
UVRIA_JOGO(_ZN13CFESPauseMenu19LocalDataSyncFinishEv) extern void uvria_CFESPauseMenu_LocalDataSyncFinish(void);
UVRIA_JOGO(_ZN14CPauseMenuLink6UpdateEv) extern void uvria_CPauseMenuLink_Update(void);
UVRIA_JOGO(_Z17PauseQuitCallbackiPv) extern bool uvria_PauseQuitCallback(int32_t resposta, void *dados);

typedef struct { uvria_CFEStatsBox *item; } uvria_ListaQuadros_14;      /* o new[] dos quadros */
typedef struct { uvria_CFEPanel *item; } uvria_ListaPaineis_14;         /* o new[] dos painéis */
typedef struct { uint16_t jogador; uint8_t minuto, tipo; } uvria_GolPausa_14;
typedef struct {                        /* TTournamentRoundInfo */
    uint8_t desconhecido_0[2];
    uint8_t total, grupos;
    uint16_t *times;                    /* dois a dois; 0xffff = folga */
    uint8_t *gols, *marcas, *por_grupo;
    uvria_GolPausa_14 **autores;
} uvria_RodadaPausa_14;
UVRIA_TAMANHO32(uvria_RodadaPausa_14, 0x18);
typedef struct { uvria_RodadaPausa_14 *rodada; void *tabela; } uvria_PlacaresPausa_14;
UVRIA_JOGO(STAT_tScores) extern uvria_PlacaresPausa_14 uvria_gols_stat;
typedef struct {                        /* CStat com o placar de outra partida */
    uvria_letra titulo[256];
    int32_t times[2], gols[2];          /* 0x200 */
    bool a, b, c;                       /* 0x210 */
    uint8_t resto[0x7c10 - 0x213];
} uvria_CStat_placar_14;
UVRIA_LAYOUT_FIXO(uvria_CStat_placar_14, a, 0x210);
UVRIA_TAMANHO_FIXO(uvria_CStat_placar_14, 0x7c10);
typedef struct {                        /* CStat com uma dica */
    int32_t estilo;
    uvria_letra titulo[512];
    uvria_letra texto[0x3c00];          /* 0x404 */
    uint8_t resto[0xc];
} uvria_CStat_dica_14;
UVRIA_LAYOUT_FIXO(uvria_CStat_dica_14, texto, 0x404);
UVRIA_TAMANHO_FIXO(uvria_CStat_dica_14, 0x7c10);

/* Só os gols marcados até agora: os placares da rodada andam junto com a partida. */
static int32_t conta_gols(const uvria_RodadaPausa_14 *rodada, int32_t time, int32_t minuto)
{
    int32_t total = 0;
    for (int32_t i = 0; i < rodada->gols[time]; ++i) total += rodada->autores[time][i].minuto <= minuto;
    return total;
}

static void mostra_placar(uvria_CFESPauseMenu_14 *este, int32_t casa)
{
    uvria_CStat_placar_14 dado;
    uvria_CStat_cria_tipo(&dado, 2);
    memset(dado.titulo, 0, sizeof dado.titulo);
    dado.times[0] = dado.times[1] = -2;
    dado.gols[0] = dado.gols[1] = -1;
    dado.a = dado.b = false;
    dado.c = true;
    const uvria_RodadaPausa_14 *rodada = uvria_gols_stat.rodada;
    int32_t fora = casa | 1;
    if (fora > rodada->total - 1 || rodada->times[casa] == UVRIA_SEM_TIME || rodada->times[fora] == UVRIA_SEM_TIME) return;
    dado.times[0] = rodada->times[casa];
    dado.times[1] = rodada->times[fora];
    if (dado.times[0] == uvria_tGame.times[0].id || dado.times[0] == uvria_tGame.times[1].id) {
        int32_t lado = uvria_tGame.lado == 1 ? 1 : 0;
        dado.gols[0] = uvria_tGame.gols[lado];
        dado.gols[1] = uvria_tGame.gols[lado ^ 1];
    } else {
        dado.gols[0] = conta_gols(rodada, casa, uvria_tGame.minuto);
        dado.gols[1] = conta_gols(rodada, fora, uvria_tGame.minuto);
    }
    uvria_CFEStatsBox_AddStat(este->quadros[0], &dado);
}

UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned limite, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
static void mostra_dicas(uvria_CFESPauseMenu_14 *este, const int32_t *textos, const int32_t *total)
{
    for (int32_t i = 0; i < *total; ++i) {
        uvria_CStat_dica_14 dica;
        uvria_CStat_cria_tipo(&dica, 0);
        memset(&dica, 0, 0x7c04);
        uvria_xsnprintf(dica.texto, 0x3c00, uvria_FTSstring(textos[i]));
        dica.estilo = 2;
        uvria_CFEStatsBox_AddStat(este->quadros[0], &dica);
    }
}

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN14CFEPanelScreen8GetPanelEii) extern uvria_CFEPanel *uvria_CFEPanelScreen_GetPanel(uvria_CFEPanelScreen *,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(iHintsAndTipsText_ManagerMode) extern int32_t uvria_iHintsAndTipsText_ManagerMode[26];
UVRIA_JOGO(g_iNumHintsAndTips_ManagerMode) extern int32_t uvria_g_iNumHintsAndTips_ManagerMode;
UVRIA_JOGO(iHintsAndTipsText_General) extern int32_t uvria_iHintsAndTipsText_General[21];
UVRIA_JOGO(g_iNumHintsAndTips_General) extern int32_t uvria_g_iNumHintsAndTips_General;
/* _ZN13CFESPauseMenu9InitStatsEv @00236d00
 * versão segura: a dica tem limite de letras.

 *        uvria_gols_stat.rodada.autores=[10] uvria_gols_stat.rodada.autores.minuto=0..90 uvria_tGame.minuto=0..90 uvria_tGame.times.id=4..12 uvria_g_iNumHintsAndTips_ManagerMode=0..4 uvria_g_iNumHintsAndTips_General=0..4
 *        ret(uvria_XSYS_RandomNoSync)=0,1 ret(uvria_FTSstring)=texto:Dica|Toque limite_passos=3000000 */
void uvria_CFESPauseMenu_InitStats(uvria_CFESPauseMenu_14 *este)
{
    este->quadros = (uvria_CFEStatsBox **)(uvria_ListaQuadros_14 *)uvria_novo_vetor(sizeof(uvria_ListaQuadros_14), 0, 0);
    este->quadros[0] = NULL;
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 0);
    uvria_CFEStatsBox *caixa = uvria_novo(sizeof(uvria_CFEStatsBox), 0, 0);
    uvria_TRect area = uvria_CFEComponent_GetDrawRect(&painel->peca);
    uvria_CFEStatsBox_cria(caixa, area, false);
    este->quadros[0] = caixa;
    uvria_CFEStatsBox_Setup(este->quadros[0], 1, 0, NULL, 1);
    if (uvria_CMatchSetup_IsAnyTournMode()) {
        for (int32_t i = 0; i < uvria_gols_stat.rodada->total; i += 2) mostra_placar(este, i);
    } else if (uvria_CMatchSetup_IsAnyTournMode() && uvria_XSYS_RandomNoSync(2)) {
        mostra_dicas(este, uvria_iHintsAndTipsText_ManagerMode, &uvria_g_iNumHintsAndTips_ManagerMode);
    } else mostra_dicas(este, uvria_iHintsAndTipsText_General, &uvria_g_iNumHintsAndTips_General);
    uvria_CFEPanel_AddComponent(painel, &este->quadros[0]->peca, 0.0f, -40.0f, 4, false, false);
}

UVRIA_JOGO(_ZN13CXGSBannerAds17GetIsBannerActiveEv) extern bool uvria_CXGSBannerAds_GetIsBannerActive(void);
UVRIA_JOGO(_ZN13CXGSBannerAds11GetAdHeightEbfb) extern int32_t uvria_CXGSBannerAds_GetAdHeight(bool a,float escala,bool b);
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_ZN14CFEPanelScreen8AddPanelEiif) extern void uvria_CFEPanelScreen_AddPanel(uvria_CFEPanelScreen *este,int32_t tipo,int32_t total,float peso);
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
void uvria_CFESPauseMenu_InitMenu(uvria_CFESPauseMenu_14 *este);

static void cria_paineis(uvria_CFESPauseMenu_14 *este)
{
    int32_t altura = 0;
    if (uvria_CXGSBannerAds_GetIsBannerActive()) {
        int32_t pixels = uvria_CXGSBannerAds_GetAdHeight(false, -1.0f, false);
        altura = (int32_t)((float)pixels * (uvria_CContext_s_fViewportHeight / uvria_CContext_s_fHardwareHeight) + 2.0f);
    }
    este->altura_anuncio = altura;
    float linhas = uvria_tGame.penaltis ? 3.0f : 5.0f, parte = altura - 22 < 20 ? 20.0f : (float)(altura - 22);
    float peso = 1.0f / ((uvria_CContext_s_fViewportHeight + -22.0f + -22.0f) / linhas / parte);
    bool torneio = uvria_CMatchSetup_IsAnyTournMode();
    uvria_CFEPanelScreen_AddPanel(&este->tela, 15, 1, peso);
    if (!torneio && uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO) {
        uvria_CFEPanelScreen_AddPanel(&este->tela, 1, 4, 1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela, 14, 1, 1.0f);
        for (int32_t tipo = 2; tipo <= 8; tipo *= 2) uvria_CFEPanelScreen_AddPanel(&este->tela, tipo, 2, 0.300000012f);
    } else {
        uvria_CFEPanelScreen_AddPanel(&este->tela, 1, uvria_tGame.penaltis ? 3 : 5, 1.0f);
        uvria_CFEPanelScreen_AddPanel(&este->tela, 14, 1, 1.0f);
    }
    uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 1)->opcoes = 1;
}

static void limpa_pacotes(void)
{
    for (int32_t i = 0; i < 2; ++i) {
        uvria_PacotePausa_14 *pacote = &uvria_g_cPauseMenuLink[i];
        pacote->saiu = false;
        pacote->encerrando = 0;
        uvria_CXSyncPacket_Clear(pacote);
    }
}

static void cria_placar(uvria_CFESPauseMenu_14 *este)
{
    uvria_CFETeamMatchStat *placar = uvria_novo(sizeof(uvria_CFETeamMatchStat), 0, 0);
    uvria_CFETeamMatchStat_cria(placar);
    este->placar = placar;
    uvria_CFEPanel_AddComponent(uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 1), &este->placar->peca, 0.0f, 0.0f, 0, true, true);
    uvria_CFETeamMatchStat_Init(este->placar, 0.0f, true);
    uvria_CFEMatchStats *estatisticas = uvria_novo(sizeof(uvria_CFEMatchStats), 0, 0);
    uvria_CFEMatchStats_cria(estatisticas);
    este->estatisticas = estatisticas;
    uvria_CFEPanel_AddComponent(uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 1), &este->estatisticas->peca, 0.0f, 0.0f, 0, true, true);
    uvria_CFEMatchStats_Init(este->estatisticas, true);
}

UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone) extern bool uvria_CConfig_GetShowAdvert(int32_t tipo, int32_t zona);
UVRIA_JOGO(_ZN13CXGSBannerAds9AddBannerEi) extern void uvria_CXGSBannerAds_AddBanner(int32_t);
UVRIA_JOGO(_ZN8CFETitle5SetupEii) extern void uvria_CFETitle_Setup_id(uvria_CFETitle *este,int32_t texto,int32_t opcao);
UVRIA_JOGO(_ZN13CFESPauseMenu19ms_bPauseMenuActiveE) extern bool uvria_CFESPauseMenu_ativo;
UVRIA_JOGO(_ZN13CFESPauseMenu14ms_bMPTimerSetE) extern bool uvria_CFESPauseMenu_tempo_definido;
UVRIA_JOGO(_Z13STAT_Validatev) extern void uvria_STAT_Validate(void);
/* _ZN13CFESPauseMenu4InitEPvS0_ @002366d4 : guarda uma cópia da partida e da bola para devolver na volta do jogo.
 * trecho morto: a cópia da bola só pula campos se os dois endereços forem iguais, e a tela nunca é a própria bola.

 *        uvria_XNET_bAreLinked=0,1 ret(uvria_CConfig_GetShowAdvert)=0,1 ret(uvria_CXGSBannerAds_GetIsBannerActive)=0,1 ret(uvria_CXGSBannerAds_GetAdHeight)=0,20,50,120 uvria_CContext_s_fViewportHeight=360,720
 *        uvria_CContext_s_fHardwareHeight=720,1080 uvria_tGame.penaltis=0,1 ret(uvria_CMatchSetup_IsAnyTournMode)=0,0,1 ret(uvria_CFEPanelScreen_GetPanel)=! trecho_morto=0x236aa8..0x236b00 */
void uvria_CFESPauseMenu_Init(uvria_CFESPauseMenu_14 *este, void *a, void *b)
{
    (void)a; (void)b;
    if (!uvria_XNET_bAreLinked && uvria_CConfig_GetShowAdvert(2, 2)) uvria_CXGSBannerAds_AddBanner(-1);
    if (uvria_CContext_ms_pThis->direcao == 2) {
        este->menu->selecionada = este->selecao;
        return;
    }
    este->quadros = NULL;
    cria_paineis(este);
    uvria_CFESPauseMenu_InitStats(este);
    uvria_CFETitle_Setup_id(este->tela.tela.titulo, 0x55, -1);
    este->partida = uvria_tGame.partida;
    este->bola = uvria_cBall;
    uvria_CXNetworkGameFlow_GameFlowIterateHash();
    uvria_CFESPauseMenu_ativo = true;
    uvria_CFESPauseMenu_tempo_definido = false;
    uvria_STAT_Validate();
    este->treino = NULL;
    uvria_CFESPauseMenu_InitMenu(este);
    este->selecao = 0;
    este->tela.tela.vt->InitHelpText(&este->tela.tela);
    limpa_pacotes();
    este->total_jogadores = uvria_XNET_bAreLinked ? uvria_CXNetworkGame_GameGetNumPlayers() : 1;
    este->pronto[0] = este->pronto[1] = false;
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO) {
        este->placar = NULL;
        este->estatisticas = NULL;
    } else cria_placar(este);
}

typedef struct { uint32_t tamanho, total; uvria_MenuPausa_14 itens[2]; } uvria_ListaMenus_14;
UVRIA_LAYOUT32(uvria_ListaMenus_14, itens, 8);

UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
/* defeito da original: apaga o menu como se fosse uma lista de new[], com a contagem antes do primeiro.
 * Na prática ele sempre está vazio aqui, porque Init só chama isto uma vez. */
static void apaga_menu(uvria_CFESPauseMenu_14 *este)
{
    if (!este->menu) return;
    uvria_ListaMenus_14 *lista = UVRIA_DONO_DE(este->menu, uvria_ListaMenus_14, itens);
    for (int32_t i = (int32_t)lista->total - 1; i >= 0; --i) uvria_CFEPanelMenu_destroi(&lista->itens[i]);
    uvria_apaga_vetor(lista);
    este->menu = NULL;
}

static uvria_MenuPausa_14 *cria_menu(uvria_CFEPanel **paineis, const int32_t *titulos, int32_t total)
{
    uvria_MenuPausa_14 *menu = uvria_novo(sizeof(uvria_MenuPausa_14), 0, 0);
    uvria_CFEPanelMenu_cria(menu, paineis, titulos, total, 90, false, -1);
    return menu;
}

static uvria_CFEPanel **nova_lista(int32_t total)
{
    return (uvria_CFEPanel **)(uvria_ListaPaineis_14 *)uvria_novo_vetor((uint32_t)total * sizeof(uvria_ListaPaineis_14), 0, 0);
}

/* Os seis exercícios ficam em duas linhas e três colunas. */
static void cria_menu_do_treino(uvria_CFESPauseMenu_14 *este)
{
    uvria_CFEPanel **paineis = nova_lista(6);
    for (int32_t i = 0; i < 6; ++i) paineis[i] = NULL;
    for (int32_t i = 0; i < 6; ++i) paineis[i] = uvria_CFEPanelScreen_GetPanel(&este->tela, i / 2 + 1, i % 2 + 2);
    este->treino = cria_menu(paineis, uvria_pausa_textos_treino, 6);
}

typedef struct { int32_t primeira, total; bool sem_replay, bloqueia; } uvria_TipoPausa_14;

UVRIA_JOGO(_ZN13CXNetworkGame12GameIsOnlineEv) extern bool uvria_CXNetworkGame_GameIsOnline(void);
UVRIA_JOGO(_ZN7CReplay9AvailableEv) extern bool uvria_CReplay_Available(void);
static uvria_TipoPausa_14 escolhe_tipo(uvria_CFESPauseMenu_14 *este)
{
    if (uvria_XNET_bAreLinked && uvria_CXNetworkGame_GameIsOnline()) return (uvria_TipoPausa_14){ 0, 2, false, uvria_tGame.penaltis };
    if (uvria_XNET_bAreLinked && !uvria_CXNetworkGame_GameIsOnline()) return (uvria_TipoPausa_14){ 7, 4, !uvria_CReplay_Available(), uvria_tGame.penaltis };
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO) {
        bool replay = uvria_CReplay_Available();
        cria_menu_do_treino(este);
        return (uvria_TipoPausa_14){ 11, 4, !replay, false };
    }
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_PENALTIS || uvria_tGame.penaltis) return (uvria_TipoPausa_14){ 4, 3, false, false };
    return (uvria_TipoPausa_14){ 15, 5, !uvria_CReplay_Available(), false };
}

static void trava_linha(uvria_MenuPausa_14 *menu, int32_t linha)
{
    menu->opcoes[linha].inativa = true;
    menu->paineis[linha]->desconhecido_155[0] = 1;
}

static void trava_escolha(uvria_CFESPauseMenu_14 *este, int32_t total, int32_t escolha)
{
    for (int32_t i = 0; i < total; ++i)
        if (este->ids[i] == escolha) trava_linha(este->menu, i);
}

UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *este);
/* No treino livre, em dupla ou de faltas dá para ligar as opções do exercício aqui mesmo. */
static void cria_opcoes(uvria_CFESPauseMenu_14 *este)
{
    uvria_CFEPanel *painel = uvria_CFEPanelScreen_GetPanel(&este->tela, 1, 1);
    uvria_CFEMenu *menu = uvria_novo(sizeof(uvria_CFEMenu), 0, 0);
    uvria_CFEMenu_cria(menu, 2, &uvria_pausa_escolhas[2], 1, 0, 0);
    este->opcoes = menu;
    uvria_CFEMenu_SetOption(menu, 0, 1, false, uvria_IGM_iOnOffOps, 0, 2, (const int32_t *)&uvria_MP_cMyProfile.opcoes.desconhecido_18, 1.0f, NULL, 0);
    uvria_CFEMenu_SetOption(este->opcoes, 1, 1, false, uvria_IGM_iModeOps, 0, 2, (const int32_t *)&uvria_MP_cMyProfile.opcoes.desconhecido_1c, 1.0f, NULL, 0);
    menu = este->opcoes;
    float largura = uvria_CFEComponent_GetDrawW(&painel->peca);
    menu->largura = largura + largura;
    uvria_CFEPanel_AddComponent(painel, &este->opcoes->peca, 0.0f, 0.0f, 0, false, false);
}

UVRIA_JOGO(_Z16TRAINING_GetModev) extern int32_t uvria_TRAINING_GetMode(void);
/* _ZN13CFESPauseMenu8InitMenuEv @00237468
 * defeito da original: para travar a troca do time nos pênaltis ela procura a linha numa tabela que é a do menu de um jogador, e trava a segunda linha.

 *        uvria_tGame.penaltis=0,1 ret(uvria_CReplay_Available)=0,1 novo=uvria_ListaPaineis_14|uvria_MenuPausa_14|uvria_CFEMenu uvria_tGame.sem_cobradores=0,1 ret(uvria_TRAINING_GetMode)=0..4 */
void uvria_CFESPauseMenu_InitMenu(uvria_CFESPauseMenu_14 *este)
{
    uvria_TipoPausa_14 tipo = escolhe_tipo(este);
    int32_t titulos[5];
    este->ids = &uvria_pausa_escolhas[tipo.primeira];
    for (int32_t i = 0; i < tipo.total; ++i) titulos[i] = uvria_pausa_textos[este->ids[i] & 7];
    apaga_menu(este);
    uvria_CFEPanel **paineis = nova_lista(tipo.total);
    for (int32_t i = 0; i < tipo.total; ++i) paineis[i] = NULL;
    for (int32_t i = 0; i < tipo.total; ++i) paineis[i] = uvria_CFEPanelScreen_GetPanel(&este->tela, 0, i + 1);
    este->menu = cria_menu(paineis, titulos, tipo.total);
    if (uvria_tGame.sem_cobradores) trava_escolha(este, tipo.total, UVRIA_PAUSA_COBRADORES);
    if (tipo.sem_replay) trava_escolha(este, tipo.total, UVRIA_PAUSA_REPLAY);
    if (tipo.bloqueia) {
        for (int32_t i = 0; i < tipo.total; ++i)
            if (este->ids[i] == UVRIA_PAUSA_TIME) trava_linha(este->menu, uvria_pausa_escolhas[15 + i]);
    }
    este->opcoes = NULL;
    este->mudou_opcoes = false;
    int32_t exercicio = uvria_TRAINING_GetMode();
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO && exercicio >= 1 && exercicio <= 3) cria_opcoes(este);
}

UVRIA_JOGO(_ZN13CFESPauseMenu11ms_bShownAdE) extern bool uvria_CFESPauseMenu_ms_bShownAd;
UVRIA_JOGO(XNET_iLinkNumber) extern int32_t uvria_XNET_iLinkNumber;
UVRIA_JOGO(_ZN18CXGSRewardedVideos15AreAdsAvailableEii) extern bool uvria_CXGSRewardedVideos_AreAdsAvailable(int32_t zona, int32_t modo);
UVRIA_JOGO(_Z17SNDFE_Music_Pausev) extern void uvria_SNDFE_Music_Pause(void);
UVRIA_JOGO(_Z13SNDGAME_Pauseb) extern void uvria_SNDGAME_Pause(bool narracao);
UVRIA_JOGO(_ZN8CContext14DisplayVideoAdEb13EVideoAdZones) extern void uvria_CContext_DisplayVideoAd(bool opcao, int32_t zona);
UVRIA_JOGO(_ZN8CContext30AttemptToDisplayInterstitialAdEv) extern void uvria_CContext_AttemptToDisplayInterstitialAd(void);
/* Um anúncio por pausa, e só no intervalo: vídeo premiado ou tela cheia, meio a meio quando os dois servem. */
static void mostra_anuncio(uvria_CFESPauseMenu_14 *este)
{
    if (uvria_CFESPauseMenu_ms_bShownAd || uvria_tGame.fase != 9 || uvria_tGame.espera != 0 || uvria_XNET_bAreLinked) return;
    if (este->pronto[uvria_XNET_iLinkNumber & 1] || uvria_tGame.situacao == UVRIA_PARTIDA_ENCERRADA) return;
    bool video = uvria_CConfig_GetShowAdvert(0, 1) && uvria_CXGSRewardedVideos_AreAdsAvailable(-1, 0);
    bool tela_cheia = uvria_CConfig_GetShowAdvert(1, 1);
    if (video && tela_cheia) video = uvria_XSYS_RandomNoSync(100) < 50;
    if (video) {
        uvria_SNDFE_Music_Pause();
        uvria_SNDGAME_Pause(true);
        uvria_CContext_DisplayVideoAd(true, 6);
    } else if (tela_cheia) uvria_CContext_AttemptToDisplayInterstitialAd();
    uvria_CFESPauseMenu_ms_bShownAd = true;
}

static uvria_PacotePausa_14 *meu_pacote(void)
{
    return &uvria_g_cPauseMenuLink[uvria_XNET_iLinkNumber & 1];
}

UVRIA_JOGO(_ZN18CFEHelpTextManager11NewHelpTextE15EHelpTextButtonPKwi) extern void uvria_CFEHelpTextManager_NewHelpText(uvria_CFEHelpTextManager *este, int32_t tipo, const uvria_letra *texto, int32_t id);
static void cuida_da_rede(uvria_CFESPauseMenu_14 *este)
{
    if (!uvria_XNET_bAreLinked) return;
    if (!uvria_CFESPauseMenu_tempo_definido && !uvria_CXNetworkGameFlow_GameFlowDataShareNeedSendUpdate()) {
        if (uvria_CXNetworkGame_GameIsOnline()) {
            uvria_CXSyncPacket_TimerSet(40, 23, true);
            uvria_CFEHelpTextManager_NewHelpText(este->tela.tela.ajuda, 14, NULL, -1);
        }
        uvria_CFESPauseMenu_tempo_definido = true;
    }
    if (!uvria_CFESPauseMenu_ativo) return;
    uvria_CPauseMenuLink_Update();
    if (uvria_g_cPauseMenuLink[1 - (uvria_XNET_iLinkNumber & 1)].saiu) uvria_CXNetworkGame_SetError(0x69, -1);
    else if (uvria_CXNetworkGame_GameIsOnline()) uvria_CXSyncPacket_TimerGetRemaining();
}

UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_Z12GL_SwapTeamsb) extern void uvria_GL_SwapTeams(bool replay);
UVRIA_JOGO(_Z22GL_ForfeitGameSetScorei) extern void uvria_GL_ForfeitGameSetScore(int time);
UVRIA_JOGO(_ZN9CGameLoop11SetToFinishEb) extern void uvria_CGameLoop_SetToFinish(bool ja);
UVRIA_JOGO(_ZN13CXNetworkGame8GameKillEv) extern void uvria_CXNetworkGame_GameKill(void);
UVRIA_JOGO(_Z11SYSIGM_Backv) extern void uvria_SYSIGM_Back(void);
/* Alguém desistiu: em rede espera um pouco, dá a vitória ao outro e fecha a partida. */
static void encerra_partida(void)
{
    if (uvria_XNET_bAreLinked) {
        int8_t antes = meu_pacote()->encerrando;
        meu_pacote()->encerrando = (int8_t)(antes + 1);
        if (antes < UVRIA_ESPERA_SAIDA) return;
    }
    int32_t lado = uvria_tGame.lado_local;
    if (uvria_FE_eMode == 6) {
        uvria_tGame.gols_penaltis[lado & 1] = 0;
        uvria_tGame.gols_penaltis[(lado ^ 1) & 1] = 3;
    } else if (uvria_FE_eMode != 7) {
        if (uvria_tGame.tempo & 1) {
            uvria_GL_SwapTeams(true);
            lado ^= 1;
        }
        uvria_GL_ForfeitGameSetScore(lado);
    }
    uvria_CGameLoop_SetToFinish(true);
    if (uvria_XNET_bAreLinked) uvria_CXNetworkGame_GameKill();
    uvria_SYSIGM_Back();
}

UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo,int lado,bool novo);
UVRIA_JOGO(TRAINING_bTrainingInitiated) extern bool uvria_TRAINING_bTrainingInitiated;
UVRIA_JOGO(TRAINING_bFaded) extern bool uvria_TRAINING_bFaded;
static void refaz_treino(void)
{
    uvria_GL_NewPlayMode(1, uvria_tGame.lado_local, false);
    uvria_TRAINING_bTrainingInitiated = false;
    uvria_TRAINING_bFaded = true;
}

UVRIA_JOGO(_ZN13CXNetworkGame21GameSetWaitingMessageEb) extern void uvria_CXNetworkGame_GameSetWaitingMessage(bool ativo);
UVRIA_JOGO(TRAINING_bForceFreeTraining) extern bool uvria_TRAINING_bForceFreeTraining;
UVRIA_JOGO(_Z13TRAINING_Initb) extern void uvria_TRAINING_Init(bool novo);
UVRIA_JOGO(_Z14SNDGAME_Resumev) extern void uvria_SNDGAME_Resume(void);
static void volta_ao_jogo(uvria_CFESPauseMenu_14 *este)
{
    uvria_CXNetworkGame_GameSetWaitingMessage(false);
    uvria_tGame.partida = este->partida;
    uvria_cBall = este->bola;
    if (este->mudou_opcoes) {
        refaz_treino();
        uvria_TRAINING_bForceFreeTraining = false;
        uvria_TRAINING_Init(false);
    }
    uvria_SYSIGM_Back();
    uvria_SNDGAME_Resume();
    if (uvria_XNET_bAreLinked) uvria_CFESPauseMenu_LocalDataSyncFinish();
}

static void cuida_das_opcoes(uvria_CFESPauseMenu_14 *este)
{
    if (!este->opcoes) return;
    int32_t valor;
    este->opcoes->peca.vt->Process(&este->opcoes->peca);
    if (uvria_CFEMenu_OptionChanged(este->opcoes, &valor, -1)) {
        este->mudou_opcoes = true;
        if (uvria_MP_cMyProfile.opcoes.desconhecido_1c) uvria_MP_cMyProfile.opcoes.desconhecido_18 = 1;
    }
    este->opcoes->opcoes[0].desconhecido_0[9] = uvria_MP_cMyProfile.opcoes.desconhecido_1c != 0;
}

static void avisa_pronto(void)
{
    uvria_CXNetworkGame_GameSetWaitingMessage(true);
    uvria_CXSyncPacket_SetReadyForward(meu_pacote(), uvria_XNET_iLinkNumber, true);
}

UVRIA_JOGO(_Z25GL_ShootTakersHaveBeenSetv) extern bool uvria_GL_ShootTakersHaveBeenSet(void);
UVRIA_JOGO(_Z27GL_ShootoutSetTakersDefaultv) extern void uvria_GL_ShootoutSetTakersDefault(void);
/* Sozinho, marca que está pronto e, se ainda faltarem os cobradores da disputa, usa os de costume. */
static void continua_sozinho(uvria_CFESPauseMenu_14 *este)
{
    este->pronto[uvria_XNET_iLinkNumber & 1] = true;
    avisa_pronto();
    if (uvria_GL_ShootTakersHaveBeenSet()) return;
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_PENALTIS || uvria_tGame.tempo == 4) uvria_GL_ShootoutSetTakersDefault();
}

static void continua(uvria_CFESPauseMenu_14 *este)
{
    if (uvria_XNET_bAreLinked) avisa_pronto();
    else {
        uvria_CFESPauseMenu_ms_bShownAd = false;
        continua_sozinho(este);
    }
}

UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t som, float volume);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*resposta)(int32_t,void *),void *dados,int32_t tipo,const uvria_letra *titulo,const uvria_letra *mensagem,int32_t opcao,uvria_letra *entrada,int32_t limite,int32_t largura,bool modal);
static void confirma_saida(void)
{
    uvria_letra texto[128];
    const uvria_letra *titulo, *mensagem = texto;
    uvria_SNDFE_PlaySFX(0, 1.0f);
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_PENALTIS) {
        titulo = uvria_FTSstring(0x81);
        mensagem = uvria_FTSstring(0xaa);
    } else if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO) {
        titulo = uvria_FTSstring(0x229);
        mensagem = uvria_FTSstring(0x302);
    } else {
        uvria_xsnprintf(texto, 128, uvria_FTSstring(0x110), 3, 0);
        titulo = uvria_FTSstring(0x81);
    }
    uvria_CMessageBoxHandler_NewMessageBox(uvria_PauseQuitCallback, NULL, 1, titulo, mensagem, 0, NULL, 0, 128, false);
}

UVRIA_JOGO(G_iTutorialMessageMode) extern int32_t uvria_G_iTutorialMessageMode;
UVRIA_JOGO(_Z16TRAINING_SetMode13ETrainingType) extern void uvria_TRAINING_SetMode(int32_t modo);
UVRIA_JOGO(_Z29TRAINING_SetForceFreeTrainingv) extern void uvria_TRAINING_SetForceFreeTraining(void);
UVRIA_JOGO(_Z29SNDGAME_Commentary_SetEnabledb) extern void uvria_SNDGAME_Commentary_SetEnabled(bool);
static void reinicia_treino(uvria_CFESPauseMenu_14 *este)
{
    uvria_CMatchSetup_ms_tInfo.tipo_jogo = 6;
    uvria_G_iTutorialMessageMode = 0;
    uvria_TRAINING_SetMode(0);
    uvria_TRAINING_SetForceFreeTraining();
    uvria_SNDGAME_Commentary_SetEnabled(true);
    if (uvria_XNET_bAreLinked) avisa_pronto();
    else continua_sozinho(este);
}

UVRIA_JOGO(_ZN10CFESLineup14ms_eLineupModeE) extern int32_t uvria_CFESLineup_modo;
UVRIA_JOGO(_ZN10CFESLineup10ms_eTMModeE) extern int32_t uvria_CFESLineup_modo_tecnico;
UVRIA_JOGO(_Z18FE_ForwardToScreenibPvS_) extern void uvria_FE_ForwardToScreen(int32_t tela,bool animar,void *a,void *b);
UVRIA_JOGO(_ZN14CFESMatchStats8ms_eModeE) extern int32_t uvria_CFESMatchStats_ms_eMode;
static void faz_escolha(uvria_CFESPauseMenu_14 *este, int32_t escolha)
{
    uvria_CTeam *meu_time = &uvria_tGame.times[uvria_tGame.lado_local & 1];
    switch (escolha) {
    case UVRIA_PAUSA_TIME:
        uvria_CFESLineup_modo = 2;
        uvria_CFESLineup_modo_tecnico = 0;
        uvria_FE_ForwardToScreen(4, true, meu_time, NULL);
        break;
    case UVRIA_PAUSA_ESTATISTICAS:
        uvria_CFESMatchStats_ms_eMode = 0;
        uvria_FE_ForwardToScreen(16, true, NULL, NULL);
        break;
    case UVRIA_PAUSA_REPLAY:
        uvria_SNDGAME_Resume();
        uvria_FE_ForwardToScreen(24, true, NULL, NULL);
        break;
    case UVRIA_PAUSA_OPCOES: uvria_FE_ForwardToScreen(2, true, NULL, NULL); break;
    case UVRIA_PAUSA_REINICIAR: reinicia_treino(este); break;
    case UVRIA_PAUSA_COBRADORES: uvria_FE_ForwardToScreen(32, true, meu_time, NULL); break;
    case UVRIA_PAUSA_SAIR: confirma_saida(); break;
    default: break;
    }
}

UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t evento, bool cronometra, const uvria_letra *valor, const uvria_letra *nome);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
static void cuida_do_treino(uvria_CFESPauseMenu_14 *este)
{
    uvria_letra texto[128];
    if (!este->treino || !este->treino->peca.vt->Process(&este->treino->peca)) return;
    int32_t qual = este->treino->pressionada;
    uvria_TRAINING_SetMode(uvria_pausa_modos_treino[qual]);
    if (uvria_TRAINING_GetMode() == 2 || uvria_TRAINING_GetMode() == 3) refaz_treino();
    uvria_xsnprintf(texto, 128, uvria_iTrainingModeStrings[qual]);
    uvria_FootballAnalytics_LogEvent_valor(72, false, texto, uvria_aEvents[72]);
    uvria_SYSIGM_Back();
    uvria_SNDGAME_Resume();
}

UVRIA_JOGO(_Z18XCTRL_TouchResetHWv) extern void uvria_XCTRL_TouchResetHW(void);
UVRIA_JOGO(_ZN14CFEPanelScreen7ProcessEv) extern void uvria_CFEPanelScreen_Process(uvria_CFEPanelScreen *este);
UVRIA_JOGO(FE_bBackButtonPressed) extern bool uvria_FE_bBackButtonPressed;
UVRIA_JOGO(_ZN13CXGSBannerAds12RemoveBannerEv) extern void uvria_CXGSBannerAds_RemoveBanner(void);
UVRIA_JOGO(_ZN18CFEHelpTextManager7ProcessEv) extern int32_t uvria_CFEHelpTextManager_Process(uvria_CFEHelpTextManager *este);

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
/* _ZN13CFESPauseMenu7ProcessEv @00237c04
 * versão segura: textos com limite de 128 letras.
 * trecho morto: ao devolver a bola, o caminho que pula campos só vale se os dois endereços forem iguais, o que nunca acontece.

 *        este.pronto=0,0,0,1 uvria_tGame.situacao=0,0,1,2 ret(uvria_CConfig_GetShowAdvert)=0,1 ret(uvria_CXGSRewardedVideos_AreAdsAvailable)=0,1 ret(uvria_XSYS_RandomNoSync)=0,49,50,99 uvria_CFESPauseMenu_tempo_definido=0,1
 *        ret(uvria_CXNetworkGameFlow_GameFlowDataShareNeedSendUpdate)=0,1 ret(uvria_CXNetworkGame_GameIsOnline)=0,1 uvria_CFESPauseMenu_ativo=0,1 uvria_g_cPauseMenuLink.saiu=0,1 uvria_g_cPauseMenuLink.encerrando=0,29,30,31,127
 *        uvria_g_cPauseMenuLink.avancou=0,0,0,1 uvria_FE_eMode=5,6,7,8 uvria_tGame.lado_local=0,1 uvria_tGame.tempo=0,1,2,3,4,4,4 ret(uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward)=0,0,0,1 este.mudou_opcoes=0,1 este.opcoes=0,0,1
 *        este.opcoes.opcoes=! ret(uvria_CFEMenu_OptionChanged)=0,1 uvria_MP_cMyProfile.opcoes.desconhecido_1c=0,1 uvria_FE_bBackButtonPressed=0,0,1 este.ids=&uvria_pausa_escolhas uvria_pausa_escolhas=0,1,2,3,4,5,5,6,7,7,7,8 este.menu=! este.menu.pressionada=0 uvria_CMatchSetup_ms_tInfo.modo=1,7,10,10
 *        ret(uvria_GL_ShootTakersHaveBeenSet)=0,0,1 ret(uvria_CFEHelpTextManager_Process)=0,0,1 este.treino=0,1 este.treino.pressionada=0..5 ret(uvria_TRAINING_GetMode)=0..4 uvria_iTrainingModeStrings=! uvria_iTrainingModeStrings=texto:Faltas|Livre
 *        ret(uvria_FTSstring)=texto:Sair ret(uvria_FTSstring)@0x110=texto:Perde~%d~a~%d tam=uvria_PacotePausa_14 trecho_morto=0x238150..0x2381ac */
void uvria_CFESPauseMenu_Process(uvria_CFESPauseMenu_14 *este)
{
    if (uvria_CXGSBannerAds_HaveClosedModal()) uvria_XCTRL_TouchResetHW();
    mostra_anuncio(este);
    uvria_CFESPauseMenu_SetAdPanelSize(este);
    uvria_CFEPanelScreen_Process(&este->tela);
    if (este->quadros && este->quadros[0]) este->quadros[0]->peca.vt->Process(&este->quadros[0]->peca);
    cuida_da_rede(este);
    if (uvria_tGame.situacao == UVRIA_PARTIDA_ENCERRADA) {
        encerra_partida();
        return;
    }
    if (uvria_CXNetworkGameFlow_GameFlowSyncCheckAllForward(uvria_g_cPauseMenuLink, sizeof(uvria_PacotePausa_14))) {
        volta_ao_jogo(este);
        return;
    }
    if (este->pronto[uvria_XNET_iLinkNumber & 1]) return;
    cuida_das_opcoes(este);
    if (!meu_pacote()->avancou[uvria_XNET_iLinkNumber & 1]) {
        if (uvria_FE_bBackButtonPressed) {
            continua(este);
            uvria_FE_bBackButtonPressed = false;
            return;
        }
        if (este->menu && este->ids && este->menu->peca.vt->Process(&este->menu->peca)) {
            uvria_CXGSBannerAds_RemoveBanner();
            faz_escolha(este, este->ids[este->menu->pressionada]);
        }
        if (uvria_CFEHelpTextManager_Process(este->tela.tela.ajuda) == 0) continua(este);
    }
    cuida_do_treino(este);
}
