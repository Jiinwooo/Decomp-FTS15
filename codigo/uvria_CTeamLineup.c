/* Escalação do time. */
#include "uvria_CTeamLineup.h"
#include "uvria_CTeam.h"
#include "uvria_CDataBase.h"

void uvria_CTeamLineup_SetSquad(uvria_CTeamLineup *este, uvria_CTeam *time);
UVRIA_JOGO(_ZN9CDataBase19GetPlayerInfoSimpleER11TPlayerInfoib) extern bool uvria_CDataBase_GetPlayerInfoSimple(uvria_TPlayerInfo *sai, int32_t jogador, bool nomes);
UVRIA_JOGO(_ZN9CDataBase11GetTeamLinkEiP15TTeamPlayerLinki) extern uvria_TTeamPlayerLink *uvria_CDataBase_GetTeamLink(int32_t time, uvria_TTeamPlayerLink *lista, int32_t total);
UVRIA_JOGO(_Z18PU_GetPlayerRatingP11TPlayerInfo) extern int32_t uvria_PU_GetPlayerRating_ficha(uvria_TPlayerInfo *jogador);
UVRIA_JOGO(_Z18PU_GetPlayerRatingi) extern int32_t uvria_PU_GetPlayerRating_id(int32_t jogador);
UVRIA_JOGO(_Z23PU_GetGeneralPosFromPosi) extern int32_t uvria_PU_GetGeneralPosFromPos(int32_t posicao);
UVRIA_JOGO(_Z27PU_InsertionSortTPlayerInfoP11TPlayerInfoiPFiS0_E) extern void uvria_PU_InsertionSortTPlayerInfo(uvria_TPlayerInfo *jogadores, int32_t quantos, int32_t (*nota)(uvria_TPlayerInfo *jogador));
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(FS_iFormationPlayerPos) extern int32_t uvria_FS_iFormationPlayerPos[20][11];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
enum { UVRIA_TITULARES = 11, UVRIA_NO_ELENCO = 32 };
bool uvria_CTeamLineup_IsValid(uvria_CTeamLineup *este, int32_t time);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai, int32_t jogador, int32_t time, bool completo, uvria_TPlayerROM *rom, int32_t indice);
UVRIA_JOGO(_Z23PU_IsPositionEquivalent15EPlayerPositionS_) extern bool uvria_PU_IsPositionEquivalent(int32_t a, int32_t b);

UVRIA_JOGO(_Z18PU_IsPlayerIDValidi) extern bool uvria_PU_IsPlayerIDValid(int32_t jogador);

/* _ZN11CTeamLineup7IsValidEi @00314978 : todos existem, sem repetir, e são do elenco do time
*/
bool uvria_CTeamLineup_IsValid(uvria_CTeamLineup *este, int32_t time)
{
    if ((uint16_t)este->total > UVRIA_NO_ELENCO) return false;
    for (int32_t i = 0; i < este->total; i++) {
        int32_t jogador = este->jogadores[i], vezes = 0, k = 0;
        if (uvria_PU_IsPlayerIDValid(jogador) != 1) return false;
        for (int32_t n = 0; n < este->total; n++) vezes += este->jogadores[n] == jogador;
        if (vezes > 1) return false;
        const uvria_TTeamPlayerLink *elenco = uvria_CDataBase_GetTeamLink(time, NULL, 0);
        while (k < elenco->total && elenco->ids[k] != jogador) k++;
        if (k >= elenco->total) return false;
    }
    return true;
}

/* _ZN11CTeamLineupC1Ev @0031463c */
uvria_CTeamLineup *uvria_CTeamLineup_cria(uvria_CTeamLineup *este)
{
    memset(este->jogadores, 0xff, sizeof este->jogadores);
    este->total = 0;
    este->ajuste = 0;
    return este;
}

/* _ZN11CTeamLineupD2Ev @00314664 */
uvria_CTeamLineup *uvria_CTeamLineup_destroi(uvria_CTeamLineup *este)
{
    return este;
}

/* _ZN11CTeamLineup11SetDefaultsEP5CTeam @00314668 */
void uvria_CTeamLineup_SetDefaults(uvria_CTeamLineup *este, uvria_CTeam *time)
{
    memset(este->jogadores, 0xff, sizeof este->jogadores);
    este->total = time->total_jogadores;
    uvria_CTeamLineup_SetSquad(este, time);
    uvria_CTeamLineup_IsValid(este, time->id);
}

/* _ZN11CTeamLineup17SetCustomDefaultsEPi @00314aec */
void uvria_CTeamLineup_SetCustomDefaults(uvria_CTeamLineup *este, const int32_t *jogadores)
{
    memset(este->jogadores, 0xff, sizeof este->jogadores);
    este->total = 11;
    este->ajuste = 0;
    for (int i = 0; i < este->total; i++) este->jogadores[i] = jogadores[i];
}

/* _ZN11CTeamLineup9AddPlayerEi @00314b7c
*/
void uvria_CTeamLineup_AddPlayer(uvria_CTeamLineup *este, int32_t jogador)
{
    este->jogadores[este->total++] = jogador;
}

/* _ZN11CTeamLineup5GetIDEi @00314df4 */
int uvria_CTeamLineup_GetID(const uvria_CTeamLineup *este, int32_t lugar)
{
    return lugar >= 0 && lugar < 32 ? este->jogadores[lugar] : -1;
}

/* _ZN11CTeamLineup8GetIndexEi @00314e0c */
int uvria_CTeamLineup_GetIndex(const uvria_CTeamLineup *este, int32_t jogador)
{
    for (int i = 0; i < 32; i++)
        if (este->jogadores[i] == jogador) return i;
    return -1;
}

/* _ZN11CTeamLineup4SwapEiiP15CTeamManagement @00314e44
*/
void uvria_CTeamLineup_Swap(uvria_CTeamLineup *este, int32_t a, int32_t b, uvria_CTeamManagement *tecnico)
{
    int16_t j = este->jogadores[a];
    (void)tecnico;
    este->jogadores[a] = este->jogadores[b];
    este->jogadores[b] = j;
}

static int uvria_procura(const uvria_CTeamLineup *este, int32_t jogador)
{
    for (int i = 0; i < 32; i++)
        if (este->jogadores[i] == jogador) return i;
    return -1;
}

/* _ZN11CTeamLineup8SwapByIDEiiP15CTeamManagement @00314e60 : quem não está na lista vira lugar -1, defeito da original
*/
void uvria_CTeamLineup_SwapByID(uvria_CTeamLineup *este, int32_t a, int32_t b, uvria_CTeamManagement *tecnico)
{
    int16_t *ja = &este->jogadores[uvria_procura(este, a)], *jb = &este->jogadores[uvria_procura(este, b)], j = *ja;
    (void)tecnico;
    *ja = *jb;
    *jb = j;
}

/* _ZN11CTeamLineup13GetNumPlayersEv @003164c4 */
int uvria_CTeamLineup_GetNumPlayers(const uvria_CTeamLineup *este)
{
    return este->total > 32 ? 32 : este->total;
}

/* _ZN11CTeamLineup13GetNumPlayersE15EPlayerPosition @003164d4 : quantos jogam na posição
*/
int uvria_CTeamLineup_GetNumPlayers_posicao(uvria_CTeamLineup *este, int32_t posicao)
{
    uvria_TPlayerInfo jogador;
    int total = 0;
    for (int i = 0; i < este->total; i++)
        if (uvria_CDataBase_GetPlayerInfo(&jogador, este->jogadores[i], -2, true, NULL, -1) && uvria_PU_IsPositionEquivalent(posicao, jogador.posicao)) total++;
    return total;
}

/* troca um titular pelo reserva do setor mais próximo, para a escalação não ficar com um buraco */
static void uvria_poe_reserva(uvria_CTeamLineup *este, int32_t lugar)
{
    static const int8_t SETORES[4][4] = { { 0, 1, 2, 3 }, { 1, 2, 3, 0 }, { 2, 3, 1, 0 }, { 3, 2, 1, 0 } };
    uvria_TPlayerInfo sai, reserva;
    if (!uvria_CDataBase_GetPlayerInfo(&sai, este->jogadores[lugar], -2, true, NULL, -1)) return;
    if ((uint8_t)sai.setor > 3) return;
    for (int tentativa = 0; tentativa < 4; tentativa++)
        for (int i = UVRIA_TITULARES; i < este->total; i++) {
            uvria_CDataBase_GetPlayerInfo(&reserva, este->jogadores[i], -2, true, NULL, -1);
            if (reserva.setor != SETORES[(uint8_t)sai.setor][tentativa]) continue;
            int16_t id = este->jogadores[i];
            este->jogadores[i] = este->jogadores[lugar];
            este->jogadores[lugar] = id;
            return;
        }
}

/* _ZN11CTeamLineup12RemovePlayerEi @00314b98 : tira do elenco; se era titular, um reserva do setor (ou do mais próximo) entra no lugar
*/
void uvria_CTeamLineup_RemovePlayer(uvria_CTeamLineup *este, int32_t jogador)
{
    int16_t antes[UVRIA_NO_ELENCO];
    int lugar = 0;
    while (lugar < este->total && este->jogadores[lugar] != jogador) lugar++;
    if (lugar >= este->total) return;
    if (lugar < UVRIA_TITULARES) uvria_poe_reserva(este, lugar);
    memset(antes, 0xff, sizeof antes);
    memcpy(antes, este->jogadores, este->total * sizeof antes[0]);
    este->total--;
    int vaga = 0;
    for (int i = 0; i < UVRIA_NO_ELENCO; i++) {
        if (vaga >= este->total) este->jogadores[vaga++] = -1;
        else if (antes[i] != jogador) este->jogadores[vaga++] = antes[i];
    }
}

/* _ZN11CTeamLineup13GetBestPlayerER11TPlayerInfoiib @00316560 : o melhor na posição "indice" da lista por nota, ou um dos "sorteio" primeiros
*/
void uvria_CTeamLineup_GetBestPlayer(uvria_CTeamLineup *este, uvria_TPlayerInfo *sai, int32_t sorteio, int32_t indice, bool so_titulares)
{
    uvria_TPlayerInfo fichas[UVRIA_NO_ELENCO];
    memset(fichas, 0xff, sizeof fichas);
    int32_t total = so_titulares ? UVRIA_TITULARES : este->total;
    for (int i = 0; i < total; i++) uvria_CDataBase_GetPlayerInfoSimple(&fichas[i], este->jogadores[i], false);
    uvria_PU_InsertionSortTPlayerInfo(fichas, total, uvria_PU_GetPlayerRating_ficha);
    if (sorteio != -1) indice = uvria_XSYS_Random(sorteio);
    uvria_CDataBase_GetPlayerInfoSimple(sai, fichas[indice].id, false);
}

/* _ZN11CTeamLineup13GetBestPlayerER11TPlayerInfo10EPlayerPos @00316628 : o melhor do setor. A original insiste para sempre numa ficha que não existe; aqui passa para a próxima
*/
bool uvria_CTeamLineup_GetBestPlayer_setor(uvria_CTeamLineup *este, uvria_TPlayerInfo *sai, int32_t setor)
{
    uvria_TPlayerInfo fichas[UVRIA_NO_ELENCO], ficha;
    memset(fichas, 0xff, sizeof fichas);
    for (int i = 0; i < este->total; i++) uvria_CDataBase_GetPlayerInfoSimple(&fichas[i], este->jogadores[i], false);
    uvria_PU_InsertionSortTPlayerInfo(fichas, este->total, uvria_PU_GetPlayerRating_ficha);
    for (int i = 0; i < este->total; i++)
        if (uvria_CDataBase_GetPlayerInfoSimple(&ficha, fichas[i].id, false) && ficha.setor == setor) return uvria_CDataBase_GetPlayerInfoSimple(sai, fichas[i].id, false);
    return false;
}

/* _ZN11CTeamLineup16GetPlayerRankingEP11TPlayerInfob @00316724 : quantos do elenco têm nota maior, na mesma posição ou no time todo
*/
int32_t uvria_CTeamLineup_GetPlayerRanking(uvria_CTeamLineup *este, uvria_TPlayerInfo *jogador, bool mesma_posicao)
{
    uvria_TPlayerInfo outro;
    int32_t nota = uvria_PU_GetPlayerRating_id(jogador->id), melhores = 0;
    for (int i = 0; i < este->total; i++) {
        if (!uvria_CDataBase_GetPlayerInfo(&outro, este->jogadores[i], -2, true, NULL, -1) || outro.id == jogador->id) continue;
        if (mesma_posicao && !uvria_PU_IsPositionEquivalent(jogador->posicao, outro.posicao)) continue;
        if (uvria_PU_GetPlayerRating_id(outro.id) > nota) melhores++;
    }
    return melhores;
}

/* de 1 (serve bem) a 10 (não serve): linha = posição pedida, coluna = posição do jogador */
static const uint8_t uvria_adaptacao[23][23] = {
    { 1, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 },
    { 10, 10, 10, 1, 3, 2, 4, 4, 10, 10, 10, 10, 5, 10, 5, 10, 10, 5, 10, 10, 10, 10, 10 },
    { 10, 10, 10, 3, 1, 4, 4, 2, 10, 10, 10, 10, 10, 5, 10, 5, 5, 10, 10, 10, 10, 10, 10 },
    { 10, 1, 10, 10, 2, 3, 4, 4, 10, 10, 10, 10, 5, 10, 5, 10, 10, 5, 10, 10, 10, 10, 10 },
    { 10, 10, 1, 2, 10, 4, 4, 3, 10, 10, 10, 10, 10, 5, 10, 5, 5, 10, 10, 10, 10, 10, 10 },
    { 10, 2, 10, 2, 10, 10, 1, 1, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 },
    { 10, 2, 2, 2, 2, 1, 10, 1, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 },
    { 10, 10, 2, 10, 2, 1, 1, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 1, 2, 2, 10, 10, 10, 10, 3, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 1, 10, 2, 2, 10, 10, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 1, 10, 2, 10, 10, 2, 10, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 1, 10, 10, 10, 3, 3, 10, 10, 10, 10, 2, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 2, 10, 1, 2, 10, 10, 1, 10, 10, 1, 2, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 2, 1, 10, 2, 10, 10, 10, 1, 1, 10, 2, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 3, 10, 2, 10, 10, 10, 10, 1, 10, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 3, 10, 10, 10, 2, 10, 10, 1, 10, 10, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 4, 3, 10, 4, 10, 2, 10, 1, 10, 10, 4, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 4, 10, 3, 4, 2, 10, 1, 10, 10, 10, 4, 10, 10, 10, 10 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 2, 10, 10, 10, 10, 10, 10, 10, 3, 3, 3, 1 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 2, 2, 1 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 1, 10, 3, 2 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 1, 10, 3, 2 },
    { 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 10, 1, 2, 2, 10 },
};

/* _ZN11CTeamLineup25PlayerPositionSuitabilityE15EPlayerPositionS0_ @003152ec
*/
int32_t uvria_CTeamLineup_PlayerPositionSuitability(uvria_CTeamLineup *este, int32_t pedida, int32_t dele)
{
    (void)este;
    if ((uint32_t)pedida > 22 || (uint32_t)dele > 22) return 10;
    return uvria_adaptacao[pedida][dele];
}

typedef struct { uvria_TPlayerInfo ficha; int32_t posicao, indice; } uvria_Titular;

/* _ZN11CTeamLineup20SelectStartingElevenEP5CTeamP11TPlayerInfoPb @00314eec : põe os titulares do banco de dados nos 11 lugares da formação; quem não tem o seu entra onde se adapta melhor
*/
void uvria_CTeamLineup_SelectStartingEleven(uvria_CTeamLineup *este, uvria_CTeam *time, uvria_TPlayerInfo *fichas, bool *usados)
{
    const uvria_TTeamPlayerLink *elenco = uvria_CDataBase_GetTeamLink(time->id, NULL, 0);
    uvria_Titular titulares[UVRIA_TITULARES];
    int total = 0;
    (void)este;
    for (int i = 0; i < elenco->total && total < UVRIA_TITULARES; i++) {
        if (!(elenco->jogadores[i].marcas & 1)) continue;
        for (int j = 0; j < elenco->total; j++)
            if (fichas[j].id == elenco->ids[i]) {
                titulares[total].ficha = fichas[j];
                titulares[total].indice = j;
                titulares[total++].posicao = elenco->jogadores[i].posicao;
                break;
            }
    }
    for (int lugar = 0; lugar < UVRIA_TITULARES; lugar++) {
        int32_t pedida = uvria_FS_iFormationPlayerPos[time->formacao][lugar], menor = INT32_MAX;
        const uvria_Titular *escolhido = NULL;
        for (int i = 0; i < total && !escolhido; i++)
            if (titulares[i].posicao == pedida && !usados[titulares[i].indice]) escolhido = &titulares[i];
        if (escolhido) {
            usados[escolhido->indice] = true;
            time->jogadores[lugar] = fichas[escolhido->indice];
            continue;
        }
        for (int i = 0; i < total; i++) {
            if (usados[titulares[i].indice]) continue;
            int32_t nota = uvria_CTeamLineup_PlayerPositionSuitability(NULL, pedida, titulares[i].posicao);
            if (nota < menor) {
                escolhido = &titulares[i];
                menor = nota;
            }
        }
        if (!escolhido) return;
        usados[escolhido->indice] = true;
        time->jogadores[lugar] = escolhido->ficha;
    }
}

/* _ZN11CTeamLineup8SetSquadEP5CTeam @003146a4 : titulares, sete reservas (um goleiro e dois de cada setor, os de maior nota) e depois o resto
*/
void uvria_CTeamLineup_SetSquad(uvria_CTeamLineup *este, uvria_CTeam *time)
{
    static const int32_t BANCO[7] = { 0, 1, 1, 2, 2, 3, 3 };
    bool usados[UVRIA_NO_ELENCO] = { false };
    int32_t total = time->total_jogadores, lugar = UVRIA_TITULARES;
    uvria_TPlayerInfo *fichas = uvria_novo_vetor(total * sizeof *fichas, 0, 0);
    memcpy(fichas, time->jogadores, este->total * sizeof *fichas);
    uvria_CTeamLineup_SelectStartingEleven(este, time, fichas, usados);
    for (int r = 0; r < 7; r++) {
        int32_t melhor = -1, do_setor = -1, qualquer = -1;
        for (int i = 0; i < total; i++) {
            int32_t nota = uvria_PU_GetPlayerRating_ficha(&fichas[i]);
            if (usados[i]) continue;
            if (fichas[i].setor == BANCO[r] && nota > melhor) {
                melhor = nota;
                do_setor = i;
            } else if (qualquer == -1) {
                qualquer = i;
            }
        }
        int32_t escolhido = do_setor != -1 ? do_setor : qualquer;
        if (escolhido == -1) continue;
        usados[escolhido] = true;
        time->jogadores[lugar++] = fichas[escolhido];
    }
    for (int i = 0; i < total; i++) {
        if (usados[i]) continue;
        usados[i] = true;
        time->jogadores[lugar++] = fichas[i];
        if (lugar >= total) break;
    }
    for (int i = 0; i < este->total; i++) este->jogadores[i] = time->jogadores[i].id;
    if (fichas) uvria_apaga_vetor(fichas);
}

/* os titulares de um setor que podem descansar */
typedef struct { uvria_TPlayerInfo ficha; int32_t lugar; } uvria_Poupado;
typedef struct { uvria_Poupado *lista; int32_t limite, total, trocados; } uvria_SetorPoupado;
enum { UVRIA_GOLEIROS, UVRIA_DEFESA, UVRIA_MEIO, UVRIA_ATAQUE };

static void uvria_reserva_setor(uvria_SetorPoupado *setor)
{
    if (setor->limite) setor->lista = uvria_novo_vetor(setor->limite * sizeof *setor->lista, 0, 0);
}

/* maior nota primeiro */
static void uvria_ordena_setor(uvria_SetorPoupado *setor)
{
    if (!setor->lista) return;
    for (int i = 1; i < setor->total; i++) {
        uvria_Poupado este = setor->lista[i];
        int j = i;
        for (; j > 0; j--) {
            int32_t antes = uvria_PU_GetPlayerRating_ficha(&setor->lista[j - 1].ficha);
            if (uvria_PU_GetPlayerRating_ficha(&este.ficha) <= antes) break;
            setor->lista[j] = setor->lista[j - 1];
        }
        setor->lista[j] = este;
    }
}

/* _ZN11CTeamLineup12AdjustLineupEP5CTeam @0031593c : poupa titulares: conforme o ajuste, 3, 5 ou 7 dos melhores trocam com reservas do mesmo setor. No ataque, a original compara o limite com a conta do meio; fica igual
*/
void uvria_CTeamLineup_AdjustLineup(uvria_CTeamLineup *este, uvria_CTeam *time)
{
    int32_t banco[4] = { 0 };
    uvria_TPlayerInfo titulares[UVRIA_TITULARES];
    uvria_SetorPoupado setores[4] = { { 0 } };
    for (int i = UVRIA_TITULARES; i < time->total_jogadores; i++)
        if ((uint8_t)time->jogadores[i].setor < 4) banco[time->jogadores[i].setor]++;
    memcpy(titulares, time->jogadores, sizeof titulares);
    uvria_PU_InsertionSortTPlayerInfo(titulares, UVRIA_TITULARES, uvria_PU_GetPlayerRating_ficha);
    if (este->ajuste == 0) return;
    int32_t quantos = (uint32_t)este->ajuste <= 3 ? este->ajuste * 2 + 1 : 1;
    for (int i = 0; i < quantos; i++) {
        int32_t setor = (uint8_t)titulares[i].setor;
        if (setor > UVRIA_ATAQUE) continue;
        int32_t ja_tem = setores[setor == UVRIA_ATAQUE ? UVRIA_MEIO : setor].limite;
        if (ja_tem < banco[setor]) setores[setor].limite++;
    }
    uvria_reserva_setor(&setores[UVRIA_ATAQUE]);
    uvria_reserva_setor(&setores[UVRIA_DEFESA]);
    uvria_reserva_setor(&setores[UVRIA_MEIO]);
    uvria_reserva_setor(&setores[UVRIA_GOLEIROS]);
    for (int i = 0; i < UVRIA_TITULARES; i++) {
        int32_t lugar = 0, setor = (uint8_t)titulares[i].setor;
        while (lugar < UVRIA_TITULARES && time->jogadores[lugar].id != titulares[i].id) lugar++;
        if (setor > UVRIA_ATAQUE || !setores[setor].lista || setores[setor].total >= setores[setor].limite) continue;
        uvria_Poupado *vaga = &setores[setor].lista[setores[setor].total++];
        vaga->lugar = lugar < UVRIA_TITULARES ? lugar : -1;
        vaga->ficha = titulares[i];
    }
    uvria_ordena_setor(&setores[UVRIA_ATAQUE]);
    uvria_ordena_setor(&setores[UVRIA_MEIO]);
    uvria_ordena_setor(&setores[UVRIA_DEFESA]);
    for (int i = UVRIA_TITULARES; i < time->total_jogadores; i++) {
        uint32_t qual = uvria_PU_GetGeneralPosFromPos(time->jogadores[i].desconhecido_54[0]);
        if (qual > UVRIA_ATAQUE || !setores[qual].lista || setores[qual].trocados >= setores[qual].limite) continue;
        const uvria_Poupado *sai = &setores[qual].lista[setores[qual].trocados++];
        uvria_TPlayerInfo entra = time->jogadores[i];
        time->jogadores[i] = sai->ficha;
        time->jogadores[sai->lugar] = entra;
        int16_t id = este->jogadores[i];
        este->jogadores[i] = este->jogadores[sai->lugar];
        este->jogadores[sai->lugar] = id;
    }
    if (setores[UVRIA_ATAQUE].lista) uvria_apaga_vetor(setores[UVRIA_ATAQUE].lista);
    if (setores[UVRIA_DEFESA].lista) uvria_apaga_vetor(setores[UVRIA_DEFESA].lista);
    if (setores[UVRIA_MEIO].lista) uvria_apaga_vetor(setores[UVRIA_MEIO].lista);
    if (setores[UVRIA_GOLEIROS].lista) uvria_apaga_vetor(setores[UVRIA_GOLEIROS].lista);
    uvria_CTeamLineup_SetSquad(este, time);
}
