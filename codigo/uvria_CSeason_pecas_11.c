/* Peças pequenas da carreira: datas, suspensões, árvore de ligas, técnicos, agentes, e-mails e histórico de transferências. */
#include "uvria_CSeason_16.h"
#include "uvria_CXGSFile.h"

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(_Z10GetNumDaysi6EMonth) extern int32_t uvria_GetNumDays_mes(int32_t ano, int32_t mes);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_Z25MCU_IsTournamentDomLeague13ETournamentID) extern bool uvria_MCU_IsTournamentDomLeague(int32_t torneio);
UVRIA_JOGO(_Z26MCU_IsTournamentGroupStage13ETournamentID) extern bool uvria_MCU_IsTournamentGroupStage(int32_t torneio);
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *este);
UVRIA_JOGO(_ZN15CTeamManagementD1Ev) extern uvria_CTeamManagement *uvria_CTeamManagement_destroi(uvria_CTeamManagement *este);
UVRIA_JOGO(_ZN9CDataBase17GetFreeMarketLinkEv) extern uvria_ElencoLivre_16 *uvria_CDataBase_GetFreeMarketLink(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_Elenco_16 *uvria_CDataBase_GetTeamLink(int32_t time, uvria_Elenco_16 *lista, int32_t total);

/* _ZN9CDateInfo7IsEqualEPKS_ @003435cc
*/
bool uvria_CDateInfo_IsEqual(const uvria_CDateInfo *este, const uvria_CDateInfo *outra)
{
    return este->ano == outra->ano && este->mes == outra->mes && este->dia == outra->dia;
}

/* _ZN9CDateInfo7IsAfterEPKS_ @0034360c
*/
bool uvria_CDateInfo_IsAfter(const uvria_CDateInfo *este, const uvria_CDateInfo *outra)
{
    if (este->ano != outra->ano) return este->ano > outra->ano;
    if (este->mes != outra->mes) return este->mes > outra->mes;
    return este->dia > outra->dia;
}

/* _ZN9CDateInfo12GetDiffWeeksEPKS_ @003436cc : quantas semanas de este até a outra data
*/
int32_t uvria_CDateInfo_GetDiffWeeks(const uvria_CDateInfo *este, const uvria_CDateInfo *outra)
{
    int32_t dias;
    if (este->mes == outra->mes) dias = outra->dia - este->dia;
    else if (este->mes < outra->mes) {
        dias = uvria_GetNumDays_mes(este->ano, este->mes) - este->dia;
        for (int32_t mes = este->mes + 1; mes < outra->mes; mes++) dias += uvria_GetNumDays_mes(este->ano, mes);
        dias += outra->dia;
    } else {
        dias = -este->dia;
        for (int32_t mes = este->mes - 1; mes > outra->mes; mes--) dias -= uvria_GetNumDays_mes(este->ano, mes);
        dias += outra->dia - uvria_GetNumDays_mes(outra->ano, outra->mes);
    }
    return dias / 7 + (outra->ano - este->ano) * 52;
}

/* _ZN21CSeasonSuspensionInfo13GetTournIndexEv @0031f21c */
int32_t uvria_CSeasonSuspensionInfo_GetTournIndex(const uvria_SuspensoesTemporada *este) { return este->torneio; }

/* _ZN21CSeasonSuspensionInfo25GetYellowsUntilSuspensionEv @0031f224
*/
int32_t uvria_CSeasonSuspensionInfo_GetYellowsUntilSuspension(const uvria_SuspensoesTemporada *este)
{
    static const uint8_t lugar[UVRIA_TIPOS_DE_TORNEIO_16] = { 0, 1, 2, 3, 4, 5, 8, 9, 6, 7, 10, 11, 12, 13 };
    uvria_CTournament *torneio = NULL;
    if ((uint32_t)este->torneio < UVRIA_TIPOS_DE_TORNEIO_16) torneio = uvria_temporada->torneios[lugar[este->torneio]];
    int32_t id = uvria_CTournament_GetID(torneio);
    if (uvria_MCU_IsTournamentDomLeague(id)) return 5;
    return uvria_MCU_IsTournamentGroupStage(id) ? 3 : 2;
}

typedef struct { uint16_t *ids; } uvria_TimesDaLiga_11;
typedef struct { uint8_t quantas; int32_t *ligas; uint8_t *contagens; uvria_TimesDaLiga_11 *times; } uvria_ArvoreDeLigas_11;     /* TSeasonLeagueTreeInfo */
UVRIA_LAYOUT32(uvria_ArvoreDeLigas_11, times, 0xc);

/* _ZN21TSeasonLeagueTreeInfo4LoadEP8CXGSFile @0031e8f4
*/
bool uvria_TSeasonLeagueTreeInfo_Load(uvria_ArvoreDeLigas_11 *este, uvria_CXGSFile *arquivo)
{
    arquivo->vt->Read(arquivo, &este->quantas, 1);
    este->ligas = uvria_novo_vetor(este->quantas * sizeof *este->ligas, 0, 0);
    arquivo->vt->Read(arquivo, este->ligas, este->quantas * 4);
    este->contagens = uvria_novo_vetor(este->quantas, 0, 0);
    arquivo->vt->Read(arquivo, este->contagens, este->quantas);
    este->times = uvria_novo_vetor(este->quantas * sizeof *este->times, 0, 0);
    for (int32_t i = 0; i < este->quantas; i++) {
        este->times[i].ids = uvria_novo_vetor(este->contagens[i] * sizeof(uint16_t), 0, 0);
        arquivo->vt->Read(arquivo, este->times[i].ids, este->contagens[i] * 2);
    }
    return true;
}

/* _ZN21TSeasonLeagueTreeInfo4SaveEP8CXGSFile @0031e7cc
*/
bool uvria_TSeasonLeagueTreeInfo_Save(uvria_ArvoreDeLigas_11 *este, uvria_CXGSFile *arquivo)
{
    bool certo = arquivo->vt->Write(arquivo, &este->quantas, 1) == 1;
    certo &= arquivo->vt->Write(arquivo, este->ligas, este->quantas * 4) == este->quantas * 4;
    certo &= arquivo->vt->Write(arquivo, este->contagens, este->quantas) == este->quantas;
    for (int32_t i = 0; i < este->quantas; i++)
        certo &= arquivo->vt->Write(arquivo, este->times[i].ids, este->contagens[i] * 2) == este->contagens[i] * 2;
    return certo;
}

typedef struct { uint8_t desconhecido_0[0x106], notas[6], desconhecido_10c[4]; } uvria_Treinador_11;     /* TCoachInfo */
UVRIA_TAMANHO_FIXO(uvria_Treinador_11, 0x110);

/* _ZN10TCoachInfoC2Ev @0033fcf4 */
uvria_Treinador_11 *uvria_TCoachInfo_cria(uvria_Treinador_11 *este)
{
    memset(este, 0, sizeof *este);
    return este;
}

/* _ZN10TCoachInfo12GetBestStatsERiS0_S0_ @0033fd24 : as três maiores notas; no empate, ganha a que vem antes
*/
void uvria_TCoachInfo_GetBestStats(const uvria_Treinador_11 *este, int32_t *primeira, int32_t *segunda, int32_t *terceira)
{
    int32_t a = -1, b = -1, c = -1;
    for (int32_t i = 0; i < 6; i++) {
        int32_t nota = este->notas[i];
        if (nota > a) {
            *terceira = *segunda; *segunda = *primeira; *primeira = i;
            c = b; b = a; a = nota;
        } else if (nota > b) {
            *terceira = *segunda; *segunda = i;
            c = b; b = nota;
        } else if (nota > c) { *terceira = i; c = nota; }
    }
}

typedef struct { uint8_t desconhecido_0[0x10c]; uint32_t tipo; } uvria_Agente_11;     /* TAgentInfo */

/* _ZN10TAgentInfo9IsNeutralEv @0033ec24
*/
bool uvria_TAgentInfo_IsNeutral(const uvria_Agente_11 *este)
{
    return este->tipo >= 30 || 0x1eff9bf0u >> este->tipo & 1;
}

typedef struct { void *dados; } uvria_DadosDoEmail_11;                 /* TEmailInfoStruct */
/* _ZN16TEmailInfoStruct4FreeE10EEmailType @00340a4c
*/
void uvria_TEmailInfoStruct_Free(uvria_DadosDoEmail_11 *este, int32_t tipo)
{
    if (tipo < 1 || tipo > 18) return;
    if (este->dados) uvria_apaga(este->dados);
    este->dados = NULL;
}

typedef struct {
    uint8_t desconhecido_0[0x1120];
    uvria_CTeamManagement tecnicos[2];
    uint8_t desconhecido_21f8[0x4a38 - 0x21f8];
    uvria_CTeam times[2];
} uvria_PartidaSalva_11;                /* TSaveMatchStatus */
UVRIA_LAYOUT32(uvria_PartidaSalva_11, times, 0x4a38);

/* _ZN16TSaveMatchStatusD2Ev @0031927c */
uvria_PartidaSalva_11 *uvria_TSaveMatchStatus_destroi(uvria_PartidaSalva_11 *este)
{
    uvria_CTeam_destroi(&este->times[1]);
    uvria_CTeam_destroi(&este->times[0]);
    uvria_CTeamManagement_destroi(&este->tecnicos[1]);
    uvria_CTeamManagement_destroi(&este->tecnicos[0]);
    return este;
}

typedef struct { int32_t desconhecido_0, saiu_de, foi_para, jogador, desconhecido_10[2]; } uvria_Transferencia_11;    /* time -1 = livre no mercado */
UVRIA_TAMANHO_FIXO(uvria_Transferencia_11, 0x18);
typedef struct { int32_t total; uvria_Transferencia_11 *lista; } uvria_HistoricoTransf_11;
UVRIA_LAYOUT32(uvria_HistoricoTransf_11, lista, 4);

static bool esta_no_time(int32_t time, int32_t jogador)
{
    if (time == -1) {
        const uvria_ElencoLivre_16 *livres = uvria_CDataBase_GetFreeMarketLink();
        for (int32_t i = 0; i < livres->total; i++) if (livres->ids[i] == jogador) return true;
    } else {
        const uvria_Elenco_16 *elenco = uvria_CDataBase_GetTeamLink(time, NULL, 0);
        for (int32_t i = 0; i < elenco->total; i++) if (elenco->ids[i] == jogador) return true;
    }
    return false;
}

/* _ZN16CTransferHistory8ValidateEi @0035730c : tira o que envolve este time ou não bate mais com os elencos
 * Defeito original: se nada sobra, as duas listas ficam na memória.
*/
void uvria_CTransferHistory_Validate(uvria_HistoricoTransf_11 *este, int32_t time)
{
    if (!este->total) return;
    uvria_Transferencia_11 *ficam = uvria_novo_vetor(este->total * sizeof *ficam, 0, 0);
    int32_t quantas = 0;
    for (int32_t i = 0; i < este->total; i++) {
        const uvria_Transferencia_11 *t = este->lista + i;
        if (t->foi_para == time || t->saiu_de == time) continue;
        if (esta_no_time(t->foi_para, t->jogador) && !esta_no_time(t->saiu_de, t->jogador)) ficam[quantas++] = *t;
    }
    este->total = quantas;
    if (!quantas) return;
    uvria_Transferencia_11 *lista = uvria_novo_vetor(quantas * sizeof *lista, 0, 0);
    memcpy(lista, ficam, quantas * sizeof *lista);
    if (ficam) uvria_apaga_vetor(ficam);
    if (este->lista) uvria_apaga_vetor(este->lista);
    este->lista = lista;
}
