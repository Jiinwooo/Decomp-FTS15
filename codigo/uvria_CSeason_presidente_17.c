/* Temporada: o presidente vende jogadores quando o clube fica no vermelho e avisa quem está em fim de contrato. */
#include "uvria_CSeason_16.h"
#include "uvria_CDataBase_16.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(MC_bSimmingAllSeasonsTesthook) extern bool uvria_MC_bSimmingAllSeasonsTesthook;
UVRIA_JOGO(_ZN12CCompFinance10GetBalanceEv) extern int32_t uvria_CCompFinance_GetBalance(uvria_CCompFinance *este);
UVRIA_JOGO(_ZN12CCompFinance14GetPlayerValueEP11TPlayerInfoib) extern int32_t uvria_CCompFinance_GetPlayerValue(const uvria_Ficha_16 *jogador, int32_t time, bool compra);
UVRIA_JOGO(_ZN15CTeamManagement22GetNumPermanentPlayersERi) extern int32_t uvria_CTeamManagement_GetNumPermanentPlayers(uvria_CTeamManagement *este, int32_t *quantos);
UVRIA_JOGO(_ZN15CTeamManagement12GetTeamValueERib) extern int32_t uvria_CTeamManagement_GetTeamValue(uvria_CTeamManagement *este, int32_t *mais_valioso, bool emprestados);
UVRIA_JOGO(_ZN15CTeamManagement9GetLineupEv) extern uvria_CTeamLineup *uvria_CTeamManagement_GetLineup(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN15CTeamManagement24GetSeasonPlayerStateByIDEi) extern uvria_TSeasonPlayerState *uvria_CTeamManagement_GetSeasonPlayerStateByID(uvria_CTeamManagement *este, int32_t id);
UVRIA_JOGO(_ZN11CTeamLineup13GetNumPlayersEv) extern int32_t uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este);
UVRIA_JOGO(_ZN11CTeamLineup5GetIDEi) extern int32_t uvria_CTeamLineup_GetID(uvria_CTeamLineup *lista, int32_t posicao);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_Ficha_16 *sai, int32_t id, int32_t time, bool evoluido, uvria_FichaGravada_16 *gravada, int32_t lado);
UVRIA_JOGO(_ZN10CTransfers12GetOfferInfoEP11TPlayerInfoP18TSeasonPlayerStateR18TTransferOfferInfo) extern bool uvria_CTransfers_GetOfferInfo(const uvria_Ficha_16 *jogador, const uvria_TSeasonPlayerState *estado, uvria_OfertaPeloJogador_16 *sai);
UVRIA_JOGO(_ZN7CSeason18ChairmanSellPlayerEP11TPlayerInfoP18TTransferOfferInfoibb) extern bool uvria_CSeason_ChairmanSellPlayer(uvria_Temporada_16 *este, uvria_Ficha_16 *jogador, const uvria_OfertaPeloJogador_16 *oferta, int32_t origem, bool pelo_presidente, bool sem_dinheiro);
UVRIA_JOGO(_ZN7CSeason19GetInTransferWindowERiS0_) extern bool uvria_CSeason_GetInTransferWindow(int32_t *janela, int32_t *semanas);
UVRIA_JOGO(_ZN15CSeasonSchedule14GetCurrentTurnEv) extern int32_t uvria_CSeasonSchedule_GetCurrentTurn(const uvria_CSeasonSchedule *este);
UVRIA_JOGO(_Z29MCU_InsertionSortPlayerRatingPiiPFiiE) extern void uvria_MCU_InsertionSortPlayerRating(int32_t *jogadores, int32_t quantos, int32_t (*nota)(int32_t));
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int32_t uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *saida, const uvria_Ficha_16 *jogador, float largura);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *assunto, ...);

#define T uvria_temporada
#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
enum { UVRIA_ELENCO_MINIMO = 16, UVRIA_ULTIMO_AVISO = 5, UVRIA_ELENCO = 32, UVRIA_TURNO_DOS_CONTRATOS = 103 };
typedef struct {
    uvria_Ficha_16 jogador;
    uint8_t temporadas, desconhecido_75[7];
    bool na_lista;                      /* 0x7c */
    uint8_t desconhecido_7d[3];
} uvria_EmailRenovacao_17;
UVRIA_LAYOUT_FIXO(uvria_EmailRenovacao_17, na_lista, 0x7c);
UVRIA_TAMANHO_FIXO(uvria_EmailRenovacao_17, 0x80);

static bool uvria_acha_jogador(uvria_Ficha_16 *sai, int32_t id)
{
    return uvria_CDataBase_GetPlayerInfo(sai, id, -2, true, NULL, -1) == 1;
}
/* vende quem cobre a dívida sozinho; se ninguém cobre, tenta o mais caro. Devolve se a dívida foi coberta */
static bool uvria_vende_pela_divida(uvria_Temporada_16 *este, int32_t divida)
{
    uvria_Ficha_16 ficha;
    uvria_OfertaPeloJogador_16 oferta;
    int32_t mais_caro;
    uvria_CTeamManagement_GetTeamValue(&este->gestao, &mais_caro, false);
    uvria_CTeamLineup *lista = uvria_CTeamManagement_GetLineup(&este->gestao);
    for (int i = 0; i < uvria_CTeamLineup_GetNumPlayers(lista); i++) {
        if (!uvria_acha_jogador(&ficha, uvria_CTeamLineup_GetID(lista, i))) continue;
        int32_t valor = uvria_CCompFinance_GetPlayerValue(&ficha, -1, false);
        uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(&este->gestao, uvria_CTeamLineup_GetID(lista, i));
        if (estado->contrato.emprestado) continue;
        bool a_venda = estado->contrato.a_venda;
        estado->contrato.a_venda = true;
        if (uvria_CTransfers_GetOfferInfo(&ficha, estado, &oferta) == 1 && valor > divida
            && uvria_CSeason_ChairmanSellPlayer(este, &ficha, &oferta, T->time_do_usuario, true, false)) return true;
        estado->contrato.a_venda = a_venda;
    }
    if (!uvria_acha_jogador(&ficha, mais_caro)) return false;
    uvria_CCompFinance_GetPlayerValue(&ficha, -1, false);
    uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(&este->gestao, mais_caro);
    bool a_venda = estado->contrato.a_venda;
    estado->contrato.a_venda = true;
    if (uvria_CTransfers_GetOfferInfo(&ficha, estado, &oferta) == 1) uvria_CSeason_ChairmanSellPlayer(este, &ficha, &oferta, T->time_do_usuario, true, false);
    estado->contrato.a_venda = a_venda;
    return false;
}
/* sai com true quando o contador de semanas no vermelho volta a zero */
static bool uvria_cobra_divida(uvria_Temporada_16 *este)
{
    if (!T->financas) return true;
    int32_t saldo = uvria_CCompFinance_GetBalance(este->financas), quantos;
    if (saldo >= 0) return true;
    if (++este->janela.semanas_no_vermelho < 2) return false;
    int32_t elenco = uvria_CTeamManagement_GetNumPermanentPlayers(&T->gestao, &quantos);
    uint8_t semanas = este->janela.semanas_no_vermelho;
    if (elenco == UVRIA_ELENCO_MINIMO) return false;
    if (semanas > UVRIA_ULTIMO_AVISO) return uvria_vende_pela_divida(este, -saldo);
    uvria_letra texto[256];
    uvria_xsnprintf(texto, UVRIA_CABEM(texto), uvria_FTSstring(semanas < UVRIA_ULTIMO_AVISO ? 0x806 : 0x807), este->janela.semanas_no_vermelho);
    uvria_CSeason_NewEmail(0, 0xf, 1, uvria_FTSstring(0x80d), texto);
    return false;
}
/* quem está no fim do contrato sai de graça se aparece um clube, do pior para o melhor; quem sobra renova por um ano */
static void uvria_resolve_contratos(uvria_Temporada_16 *este, uvria_CTeamLineup *lista, int32_t elenco)
{
    int32_t ids[UVRIA_ELENCO];
    uvria_OfertaPeloJogador_16 oferta;
    for (int i = 0; i < elenco; i++) ids[i] = uvria_CTeamLineup_GetID(lista, i);
    uvria_MCU_InsertionSortPlayerRating(ids, elenco, uvria_PU_GetPlayerRating_id);
    for (int i = elenco - 1; i >= 0; i--) {
        uvria_Ficha_16 ficha;
        if (ids[i] == -1) continue;
        uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(&este->gestao, ids[i]);
        if (estado->contrato.emprestado || estado->contrato.temporadas || !uvria_acha_jogador(&ficha, ids[i])) continue;
        estado->contrato.a_venda = true;
        if (uvria_CTransfers_GetOfferInfo(&ficha, estado, &oferta) == 1) uvria_CSeason_ChairmanSellPlayer(este, &ficha, &oferta, T->time_do_usuario, false, true);
    }
    elenco = uvria_CTeamLineup_GetNumPlayers(lista);
    for (int i = 0; i < elenco; i++) {
        int32_t id = uvria_CTeamLineup_GetID(lista, i);
        uvria_Ficha_16 ficha;
        if (!uvria_acha_jogador(&ficha, id)) continue;
        uvria_TSeasonPlayerState *estado = uvria_CTeamManagement_GetSeasonPlayerStateByID(&este->gestao, id);
        if (estado->contrato.emprestado || estado->contrato.temporadas) continue;
        estado->contrato.a_venda = false;
        estado->contrato.temporadas = 1;
        uvria_EmailRenovacao_17 email = {0};
        if (!uvria_acha_jogador(&email.jogador, ficha.id)) continue;
        uvria_letra nome[256], assunto[256];
        email.temporadas = 1;
        email.na_lista = true;
        uvria_FESU_GetPlayerName(nome, &ficha, 300.0f);
        uvria_xsnprintf(assunto, UVRIA_CABEM(assunto), uvria_FTSstring(0x813), nome);
        uvria_CSeason_NewEmail(0xb, 0x10, 1, assunto, &email);
    }
}

/* _ZN7CSeason20ProcessChairmanLogicEv @0032caec : a cada semana no vermelho o presidente avisa; da sexta em diante, vende. No turno 103, resolve os contratos que acabam
*/
void uvria_CSeason_ProcessChairmanLogic(uvria_Temporada_16 *este)
{
    if (uvria_MC_bSimmingAllSeasonsTesthook || !T || !T->modo_tecnico || (T->temporada >= 9 && T->temporada <= 18) || !T->achou_primeiro_turno) return;
    if (uvria_cobra_divida(este)) este->janela.semanas_no_vermelho = 0;
    uvria_CTeamLineup *lista = uvria_CTeamManagement_GetLineup(&este->gestao);
    int32_t elenco = uvria_CTeamLineup_GetNumPlayers(lista), janela = -1, semanas = -1;
    uvria_CSeason_GetInTransferWindow(&janela, &semanas);
    if (uvria_CSeasonSchedule_GetCurrentTurn(&T->calendario) == UVRIA_TURNO_DOS_CONTRATOS) uvria_resolve_contratos(este, lista, elenco);
}
