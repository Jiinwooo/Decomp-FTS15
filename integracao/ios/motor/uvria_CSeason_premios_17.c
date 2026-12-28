/* Temporada: os prêmios em dinheiro de fim de ano. */
#include "uvria_CSeason_16.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_Temporada_16 *uvria_temporada;
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament9GetWinnerEv) extern int32_t uvria_CTournament_GetWinner(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament16GetTeamLeaguePosEi) extern int32_t uvria_CTournament_GetTeamLeaguePos(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_ZN7CSeason8NewEmailE10EEmailType12EEmailSender14EEmailPriorityPwz) extern void uvria_CSeason_NewEmail(int32_t tipo, int32_t remetente, int32_t prioridade, const uvria_letra *assunto, ...);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t a, int32_t b, bool opcao);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_Z22FESU_GetTournamentName16ETournamentIndexb) extern const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t indice, bool curto);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern uvria_letra *uvria_FESU_GetTeamPositionText(uint16_t posicao, uvria_letra *sufixo);
UVRIA_JOGO(_ZN11CTournament19GetNumStartingTeamsEv) extern int32_t uvria_CTournament_GetNumStartingTeams(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament11GetCurRoundEv) extern int32_t uvria_CTournament_GetCurRound(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12GetCupFinishEi) extern int32_t uvria_CTournament_GetCupFinish(uvria_CTournament *este, int32_t rodada);
UVRIA_JOGO(_ZN11CTournament12DidUserEnterEv) extern bool uvria_CTournament_DidUserEnter(uvria_CTournament *este);
UVRIA_JOGO(_ZN11CTournament12DidTeamEnterEi) extern bool uvria_CTournament_DidTeamEnter(uvria_CTournament *este, int32_t time);
UVRIA_JOGO(_ZN12CCompFinance20GetDomLeagueWinningsE9ESeasonIDii) extern int32_t uvria_CCompFinance_GetDomLeagueWinnings(uvria_CCompFinance *financas, int32_t temporada, int32_t lugar, int32_t times);
UVRIA_JOGO(_ZN12CCompFinance17GetDomCupWinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetDomCupWinnings(uvria_CCompFinance *financas, int32_t fase);
UVRIA_JOGO(_ZN12CCompFinance19GetContCup1WinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetContCup1Winnings(uvria_CCompFinance *financas, int32_t fase);
UVRIA_JOGO(_ZN12CCompFinance19GetContCup2WinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetContCup2Winnings(uvria_CCompFinance *financas, int32_t fase);
UVRIA_JOGO(_ZN12CCompFinance22GetDomSuperCupWinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetDomSuperCupWinnings(uvria_CCompFinance *financas, int32_t fase);
UVRIA_JOGO(_ZN12CCompFinance23GetContSuperCupWinningsE10ECupFinish) extern int32_t uvria_CCompFinance_GetContSuperCupWinnings(uvria_CCompFinance *financas, int32_t fase);
UVRIA_JOGO(_ZN12CCompFinance8AddMoneyE11EIncomeTypeib) extern void uvria_CCompFinance_AddMoney(uvria_CCompFinance *este, int32_t tipo, int32_t valor, bool transacao);

#define T uvria_temporada
#define UVRIA_CABEM(texto) (sizeof(texto) / sizeof(*(texto)))
enum { UVRIA_CAMPEAO = 0, UVRIA_FINALISTA = 1, UVRIA_PRIMEIRA_FASE = 6, UVRIA_RENDA_DE_PREMIO = 4 };
enum { UVRIA_COPA = 3, UVRIA_CONTINENTAL = 4, UVRIA_CONTINENTAL_B = 5, UVRIA_SUPERCOPA = 6, UVRIA_SUPERCOPA_CONTINENTAL = 7 };       /* lugares em torneios */
typedef struct {
    uvria_letra titulo[64], texto[512]; /* 0, 0x80 */
    int32_t torneio, jogador;           /* 0x480 */
    uint8_t desconhecido_488[0x5e4 - 0x488];
} uvria_EmailDePremio_17;
UVRIA_LAYOUT_FIXO(uvria_EmailDePremio_17, torneio, 0x480);
UVRIA_TAMANHO_FIXO(uvria_EmailDePremio_17, 0x5e4);

static const uvria_letra *uvria_dinheiro(int32_t valor) { return uvria_FESU_GetMoneyString(valor, -1, -1, -1, true); }
/* em dois idiomas o nome do torneio vem antes do dinheiro */
static bool uvria_nome_primeiro(void) { return uvria_MP_cMyProfile.opcoes.idioma == 5 || uvria_MP_cMyProfile.opcoes.idioma == 8; }

static void uvria_texto_de_copa(uvria_letra texto[256], int32_t formato, int32_t copa, int32_t valor, bool nome_primeiro)
{
    const uvria_letra *f = uvria_FTSstring(formato), *nome, *dinheiro;
    if (nome_primeiro) {
        nome = uvria_FESU_GetTournamentName_indice(copa, false);
        dinheiro = uvria_dinheiro(valor);
        uvria_xsnprintf(texto, 256, f, nome, dinheiro);
    } else {
        dinheiro = uvria_dinheiro(valor);
        nome = uvria_FESU_GetTournamentName_indice(copa, false);
        uvria_xsnprintf(texto, 256, f, dinheiro, nome);
    }
}
static void uvria_texto_campeao(uvria_letra texto[256], int32_t copa, int32_t valor)
{
    uvria_texto_de_copa(texto, 0x823, copa, valor, uvria_MP_cMyProfile.opcoes.idioma == 8);
}
/* caiu antes da final: diz também em que fase */
static void uvria_texto_eliminado(uvria_letra texto[256], int32_t fase, int32_t copa, int32_t valor)
{
    const uvria_letra *f = uvria_FTSstring(0x821), *nome, *onde, *dinheiro;
    if (uvria_nome_primeiro()) {
        nome = uvria_FESU_GetTournamentName_indice(copa, false);
        onde = uvria_FTSstring(fase);
        dinheiro = uvria_dinheiro(valor);
        uvria_xsnprintf(texto, 256, f, nome, onde, dinheiro);
    } else {
        dinheiro = uvria_dinheiro(valor);
        onde = uvria_FTSstring(fase);
        nome = uvria_FESU_GetTournamentName_indice(copa, false);
        uvria_xsnprintf(texto, 256, f, dinheiro, onde, nome);
    }
}
static void uvria_texto_da_liga(uvria_letra texto[256], int32_t lugar, int32_t valor)
{
    uvria_letra sufixo[32];
    const uvria_letra *f = uvria_FTSstring(0x820), *posicao, *nome, *dinheiro;
    const uint16_t ordem = (uint16_t)(lugar + 1);
    if (uvria_MP_cMyProfile.opcoes.idioma == 5) {
        posicao = uvria_FESU_GetTeamPositionText(ordem, sufixo);
        nome = uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(T->torneios[0]), false);
        dinheiro = uvria_dinheiro(valor);
        uvria_xsnprintf(texto, 256, f, posicao, nome, dinheiro);
    } else if (uvria_MP_cMyProfile.opcoes.idioma == 8) {
        nome = uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(T->torneios[0]), false);
        posicao = uvria_FESU_GetTeamPositionText(ordem, sufixo);
        dinheiro = uvria_dinheiro(valor);
        uvria_xsnprintf(texto, 256, f, nome, posicao, dinheiro);
    } else {
        dinheiro = uvria_dinheiro(valor);
        posicao = uvria_FESU_GetTeamPositionText(ordem, sufixo);
        nome = uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(T->torneios[0]), false);
        uvria_xsnprintf(texto, 256, f, dinheiro, posicao, nome);
    }
}
static void uvria_avisa_premio(uvria_CTournament *torneio, int32_t titulo, int32_t remetente, const uvria_letra *texto)
{
    uvria_EmailDePremio_17 email = {0};
    email.torneio = uvria_CTournament_GetID(torneio);
    uvria_xsnprintf(email.titulo, UVRIA_CABEM(email.titulo), u"%s", uvria_FTSstring(titulo));
    uvria_xsnprintf(email.texto, UVRIA_CABEM(email.texto), u"%s", texto);
    email.jogador = -1;
    uvria_CSeason_NewEmail(0xe, remetente, 0, uvria_FTSstring(0x81f), &email);
}
static void uvria_paga(uvria_CTournament *torneio, int32_t remetente, const uvria_letra *texto, int32_t valor)
{
    uvria_avisa_premio(torneio, 0x72a, remetente, texto);
    uvria_CCompFinance_AddMoney(T->financas, UVRIA_RENDA_DE_PREMIO, valor, false);
}
static int32_t uvria_fase_final(uvria_CTournament *copa)
{
    return uvria_CTournament_GetCupFinish(copa, uvria_CTournament_GetCurRound(copa) - 1);
}
/* das continentais: quem cai em qualquer rodada da primeira fase recebe o mesmo */
static int32_t uvria_fase_continental(uvria_CTournament *copa)
{
    int32_t fase = uvria_fase_final(copa);
    return fase == 7 ? UVRIA_PRIMEIRA_FASE : fase;
}
static void uvria_texto_da_continental(uvria_letra texto[256], int32_t fase, int32_t copa, int32_t valor)
{
    static const int32_t fases[7] = {0, 0, 0x826, 0x825, 0x824, 0x827, 0x86e};
    if (fase == UVRIA_FINALISTA) uvria_texto_de_copa(texto, 0x822, copa, valor, uvria_nome_primeiro());
    else uvria_texto_eliminado(texto, fase >= 0 && fase < 7 ? fases[fase] : 0, copa, valor);
}

static void uvria_premio_da_liga(uvria_letra texto[256])
{
    uvria_CTournament *liga = T->torneios[0];
    if (!liga) return;
    int32_t times = uvria_CTournament_GetNumStartingTeams(liga), lugar = uvria_CTournament_GetTeamLeaguePos(liga, T->time_do_usuario);
    int32_t valor = T->financas ? uvria_CCompFinance_GetDomLeagueWinnings(T->financas, T->temporada, lugar, times) : 0;
    if (lugar >= uvria_CTournament_GetNumStartingTeams(liga)) return;
    uvria_texto_da_liga(texto, lugar, valor);
    uvria_avisa_premio(liga, 0x729, 1, texto);
    if (T->financas) uvria_CCompFinance_AddMoney(T->financas, UVRIA_RENDA_DE_PREMIO, valor, false);
}
static void uvria_premio_da_copa(uvria_letra texto[256])
{
    uvria_CTournament *copa = T->torneios[UVRIA_COPA];
    if (!copa) return;
    int32_t campeao = uvria_CTournament_GetWinner(copa), valor = 0;
    if (!T || !T->modo_tecnico) return;
    if (campeao == T->time_do_usuario) {
        valor = uvria_CCompFinance_GetDomCupWinnings(T->financas, UVRIA_CAMPEAO);
        uvria_texto_campeao(texto, UVRIA_COPA, valor);
    } else {
        int32_t fase = uvria_fase_final(copa);
        if (fase > 6) return;
        if (fase < 5) valor = uvria_CCompFinance_GetDomCupWinnings(T->financas, fase);
        if (fase == UVRIA_FINALISTA) uvria_texto_de_copa(texto, 0x822, UVRIA_COPA, valor, uvria_nome_primeiro());
        else if (fase == 2 || fase == 3) uvria_texto_eliminado(texto, fase == 3 ? 0x825 : 0x826, UVRIA_COPA, valor);
    }
    uvria_paga(copa, 4, texto, valor);
}
static void uvria_premio_da_continental(uvria_letra texto[256])
{
    uvria_CTournament *copa = T->torneios[UVRIA_CONTINENTAL];
    if (!copa) return;
    int32_t campeao = uvria_CTournament_GetWinner(copa), valor;
    if (!T || !T->modo_tecnico || uvria_CTournament_DidUserEnter(T->torneios[UVRIA_CONTINENTAL]) != 1) return;
    if (campeao == T->time_do_usuario) {
        valor = uvria_CCompFinance_GetContCup1Winnings(T->financas, UVRIA_CAMPEAO);
        uvria_texto_campeao(texto, UVRIA_CONTINENTAL, valor);
    } else {
        int32_t fase = uvria_fase_continental(copa);
        valor = uvria_CCompFinance_GetContCup1Winnings(T->financas, fase);
        uvria_texto_da_continental(texto, fase, UVRIA_CONTINENTAL, valor);
    }
    uvria_paga(copa, 5, texto, valor);
}
static void uvria_premio_da_continental_b(uvria_letra texto[256])
{
    uvria_CTournament *copa = T->torneios[UVRIA_CONTINENTAL_B];
    if (!copa) return;
    int32_t campeao = uvria_CTournament_GetWinner(copa), valor;
    if (!T || !T->modo_tecnico || uvria_CTournament_DidUserEnter(copa) != 1) return;
    if (campeao == T->time_do_usuario) {
        valor = uvria_CCompFinance_GetContCup2Winnings(T->financas, UVRIA_CAMPEAO);
        uvria_texto_campeao(texto, UVRIA_CONTINENTAL_B, valor);
    } else {
        int32_t fase = uvria_fase_continental(copa);
        valor = uvria_CCompFinance_GetContCup2Winnings(T->financas, fase);
        uvria_texto_da_continental(texto, fase, UVRIA_CONTINENTAL, valor);        /* Defeito original: a mensagem traz o nome da outra continental */
        if (fase == 5) return;
    }
    uvria_paga(copa, 6, texto, valor);
}
static void uvria_premio_da_supercopa(uvria_letra texto[256])
{
    uvria_CTournament *copa = T->torneios[UVRIA_SUPERCOPA];
    if (!copa) return;
    int32_t campeao = uvria_CTournament_GetWinner(copa);
    if (!T->modo_tecnico || campeao != T->time_do_usuario) return;
    int32_t valor = uvria_CCompFinance_GetDomSuperCupWinnings(T->financas, UVRIA_CAMPEAO);
    uvria_texto_campeao(texto, 8, valor);
    uvria_paga(copa, 9, texto, valor);
}
static void uvria_premio_da_supercopa_continental(uvria_letra texto[256])
{
    uvria_CTournament *copa = T->torneios[UVRIA_SUPERCOPA_CONTINENTAL];
    if (!copa || uvria_CTournament_DidTeamEnter(copa, T->time_do_usuario) != 1) return;
    uvria_CTournament_GetWinner(copa);
    if (!T || !T->modo_tecnico) return;
    int32_t valor;
    if (T->venceu_supercopa_continental) {
        valor = uvria_CCompFinance_GetContSuperCupWinnings(T->financas, UVRIA_CAMPEAO);
        uvria_texto_campeao(texto, 9, valor);
    } else {
        valor = uvria_CCompFinance_GetContSuperCupWinnings(T->financas, UVRIA_FINALISTA);
        uvria_texto_de_copa(texto, 0x822, 9, valor, uvria_nome_primeiro());
    }
    uvria_paga(copa, 10, texto, valor);
}

/* _ZN7CSeason22PayCompetitionWinningsEv @003265a8 : cada torneio do ano manda uma mensagem e o prêmio. Defeito original: na copa nacional, quem cai antes das quartas recebe o texto do prêmio anterior */
void uvria_CSeason_PayCompetitionWinnings(void)
{
    uvria_letra texto[256] = {0};
    uvria_premio_da_liga(texto);
    uvria_premio_da_copa(texto);
    uvria_premio_da_continental(texto);
    uvria_premio_da_continental_b(texto);
    uvria_premio_da_supercopa(texto);
    uvria_premio_da_supercopa_continental(texto);
}
