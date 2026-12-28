/* Textos das telas: nomes, dinheiro, contrato, objetivos da temporada e o que está sendo baixado. */
#include "uvria_CTeam.h"
#include "uvria_TPlayerInfo.h"
#include "uvria_CXGSFont2D.h"
#include "uvria_pontos.h"

typedef struct { uint8_t desconhecido_0[0x8be4 + UVRIA_PONTEIROS(6)]; int32_t idioma; } uvria_Perfil_idioma_15;
typedef struct {                /* jogador como vem no banco de dados */
    uint8_t desconhecido_0[2];
    uvria_letra nome[17], sobrenome[17];
    uint8_t desconhecido_46, pais;
    uint8_t desconhecido_48[0x63 - 0x48];
    bool inventado;
    uint8_t desconhecido_64[0x70 - 0x64];
} uvria_JogadorDoBanco_15;
UVRIA_LAYOUT_FIXO(uvria_JogadorDoBanco_15, pais, 0x47);
UVRIA_TAMANHO_FIXO(uvria_JogadorDoBanco_15, 0x70);
typedef struct { int32_t qual, valor; } uvria_TSeasonObjective_15;
typedef struct {                /* campeonatos de um ano, do ponto de vista de uma liga */
    int32_t desconhecido_0[5], liga;
    int32_t desconhecido_18[2], supercopa, copa, copa_da_liga;
    int32_t desconhecido_2c[3];
} uvria_CampeonatosDoAno_15;
UVRIA_TAMANHO_FIXO(uvria_CampeonatosDoAno_15, 0x38);
typedef struct { uvria_CampeonatosDoAno_15 ligas[3][4]; uint8_t desconhecido_2a0[0x2e4 - 0x2a0]; } uvria_TSeasonInfo_15;
UVRIA_TAMANHO_FIXO(uvria_TSeasonInfo_15, 0x2e4);
enum { INGLES = 0, AMERICANO = 5, IDIOMA_8 = 8 };
enum { EURO = 0x20ac };

UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_idioma_15 uvria_MP_cMyProfile;
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_TSeasonInfo_15 uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(sContractLength) extern uvria_letra uvria_sContractLength[64];
UVRIA_JOGO(sCurrency) extern uvria_letra uvria_sCurrency[2];
UVRIA_JOGO(sMoneyString) extern uvria_letra uvria_sMoneyString[256];
UVRIA_JOGO(_ZN9CDataBase20LoadPlayerROMByIndexEP10TPlayerROMi) extern void uvria_CDataBase_LoadPlayerROMByIndex(uvria_JogadorDoBanco_15 *saida, int32_t indice);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *formato, ...);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int i);
UVRIA_JOGO(_ZN7CSeason20GetNumWeeksRemainingEv) extern int32_t uvria_CSeason_GetNumWeeksRemaining(void);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int time, int tamanho, bool atual, int idioma);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int uvria_xsprintf_c(uvria_letra *saida, const char *formato, ...);
UVRIA_JOGO(_Z27XGSFont_GetUnicodeTextWidthPKwz) extern float uvria_XGSFont_GetUnicodeTextWidth(const uvria_letra *formato, ...);
UVRIA_JOGO(_Z7xstrlenPKw) extern int uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_ZN9CDataBase14GetPlayerCountEv) extern int uvria_CDataBase_GetPlayerCount(void);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Z28XMATH_CreateRandomIndexArrayPii) extern void uvria_XMATH_CreateRandomIndexArray(int32_t *indices, int32_t total);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a, const uvria_letra *b);
UVRIA_JOGO(_Z8xstrlcpyPwPKwj) extern int uvria_xstrlcpy(uvria_letra *destino, const uvria_letra *origem, unsigned limite);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *dados);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int uvria_xsnprintf(uvria_letra *destino, unsigned cabe, const uvria_letra *formato, ...);
UVRIA_JOGO(_Z18FESU_GetLeagueName13ECustomLeaguebb) extern const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga, bool a, bool b);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN12CCompFinance22GetConvertedMoneyValueEibi) extern int uvria_CCompFinance_GetConvertedMoneyValue(int32_t valor, bool para_libra, int32_t time);
UVRIA_JOGO(_ZN12CCompFinance5RoundERi) extern void uvria_CCompFinance_Round(int32_t *valor);
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int time);
UVRIA_JOGO(_Z8xstrlcatPwPKwj) extern int uvria_xstrlcat(uvria_letra *destino, const uvria_letra *origem, uint32_t cabe);
UVRIA_JOGO(_ZN7CSeason17GetCycleYearIndexEv) extern int32_t uvria_CSeason_GetCycleYearIndex(void);
UVRIA_JOGO(_ZN7CSeason19GetTeamLeagueInTreeE9ESeasonIDi) extern int32_t uvria_CSeason_GetTeamLeagueInTree(int32_t, int32_t);
UVRIA_JOGO(_ZN11CTournament23GetRoundStringFromRoundEib) extern const uvria_letra *uvria_CTournament_GetRoundStringFromRound(void *este, int32_t p1, bool p2);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id, bool curto);
UVRIA_JOGO(_ZN7CSeason18GetIsInternationalEv) extern bool uvria_CSeason_GetIsInternational(void);
UVRIA_JOGO(_ZN7CSeason16GetHasQualifiersEv) extern bool uvria_CSeason_GetHasQualifiers(void);
UVRIA_JOGO(_ZN7CSeason11GetSeasonIDEv) extern int32_t uvria_CSeason_GetSeasonID(void);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern void *uvria_CSeason_GetSpecificTournament_partida(int32_t qual);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *este);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern uvria_letra *uvria_FESU_GetTeamPositionText(uint16_t posicao, uvria_letra *sufixo);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern void *uvria_CSeason_GetSpecificTournament(int indice);

/* _Z28FESU_GetContractLengthStringi @001d471c
*/
const uvria_letra *uvria_FESU_GetContractLengthString(int32_t anos)
{
    uvria_sContractLength[0] = 0;
    if (anos >= 2) uvria_xsprintf(uvria_sContractLength, uvria_FTSstring(0x7de), anos);
    else {                                                  /* último ano: conta o que falta da temporada */
        const int32_t semanas = uvria_CSeason_GetNumWeeksRemaining();
        if (semanas >= 4) uvria_xsprintf(uvria_sContractLength, uvria_FTSstring(0x7df), semanas / 4);
        else uvria_xsprintf(uvria_sContractLength, uvria_FTSstring(0x7e0), semanas);
    }
    return uvria_sContractLength;
}

/* A original usa o texto como formato. Só com '%' no texto isso muda alguma coisa, e aí ele vai como argumento */
static float largura_de(const uvria_letra *texto)
{
    for (const uvria_letra *p = texto; *p; ++p)
        if (*p == '%') return uvria_XGSFont_GetUnicodeTextDimensionsf(u"%s", texto).x;
    return uvria_XGSFont_GetUnicodeTextDimensionsf(texto).x;
}

/* _Z24FESU_GetTeamNameForWidthiii @001d2f38 : o maior dos três tamanhos de nome que couber
*/
const uvria_letra *uvria_FESU_GetTeamNameForWidth(int32_t time, int32_t largura, int32_t idioma)
{
    const uvria_letra *nome = uvria_CDataBase_GetTeamName(time, 2, 1, idioma);
    if (largura_de(nome) <= (float)largura || largura == -1) return nome;
    nome = uvria_CDataBase_GetTeamName(time, 1, 1, idioma);
    if (largura_de(nome) <= (float)largura) return nome;
    return uvria_CDataBase_GetTeamName(time, 0, 1, idioma);
}

/* _Z18FESU_GetPlayerNamePwP11TPlayerInfof @001d2dd8 : nome inteiro, com a inicial ou só o sobrenome, encurtado com ponto até caber
*/
uvria_letra *uvria_FESU_GetPlayerName(uvria_letra *nome, const uvria_TPlayerInfo *jogador, float largura)
{
    const uvria_letra *primeiro = jogador->nomes[0], *sobrenome = jogador->nomes[1];
    if (primeiro[0]) {
        uvria_letra inicial[256];
        uvria_xsprintf_c(nome, "%s %s", primeiro, sobrenome);
        if (uvria_XGSFont_GetUnicodeTextWidth(u"%s", nome) <= largura) return nome;
        uvria_xsprintf_c(inicial, "%s", primeiro);
        inicial[1] = 0;
        uvria_xsprintf_c(nome, "%s. %s", inicial, sobrenome);
        if (uvria_XGSFont_GetUnicodeTextWidth(u"%s", nome) <= largura) return nome;
    }
    uvria_xsprintf_c(nome, "%s", sobrenome);
    if (uvria_XGSFont_GetUnicodeTextWidth(u"%s", nome) <= largura) return nome;
    int32_t fim = uvria_xstrlen(nome);
    if (fim < 1) return nome;                               /* guarda: nome vazio não tem o que encurtar */
    nome[fim - 1] = '.';
    while (uvria_XGSFont_GetUnicodeTextWidth(u"%s", nome) > largura && fim > 1) {
        nome[--fim] = 0;
        nome[fim - 1] = '.';
    }
    return nome;
}

/* _Z17FESU_GenerateName8ECountryPw @001d55e8 : sobrenome sorteado entre os jogadores do país

 * uvria_CDataBase_LoadPlayerROMByIndex.saida.nome=0,65,66 uvria_CDataBase_LoadPlayerROMByIndex.saida.sobrenome=0,65,66 */
bool uvria_FESU_GenerateName(int32_t pais, uvria_letra *saida)
{
    const int32_t total = uvria_CDataBase_GetPlayerCount();
    int32_t *ordem = uvria_novo_vetor((uint32_t)total * sizeof *ordem, 0, 0);
    uvria_XMATH_CreateRandomIndexArray(ordem, total);
    for (int32_t i = 0; i < total; ++i) {
        uvria_JogadorDoBanco_15 sem_uso, jogador;
        uvria_CDataBase_LoadPlayerROMByIndex(&sem_uso, ordem[i]);       /* a original lê um segundo jogador e não usa */
        uvria_CDataBase_LoadPlayerROMByIndex(&jogador, ordem[total - 1 - i]);
        const int32_t letras = uvria_xstrlen(jogador.sobrenome);
        if (letras < 1 || letras > 63 || jogador.pais != pais) continue;
        const bool classico = !uvria_xstrcmp(jogador.nome, u"Classic"), falso = !uvria_xstrcmp(jogador.nome, u"Fakeplayer");
        if (jogador.inventado || classico || falso) continue;
        uvria_letra nome[256];
        uvria_xstrlcpy(nome, jogador.sobrenome, 256);
        uvria_apaga_vetor(ordem);
        if ((uint32_t)uvria_xstrlen(nome) + 1 <= 129) uvria_xsprintf_c(saida, "%s", nome);
        return true;
    }
    if (ordem) uvria_apaga_vetor(ordem);
    return false;
}

/* _Z27FESU_GetImageDownloadStringPwiii19ECustomDownloadType @001d58e4 : "baixando escudo do time 2 de 5", ou sem a contagem quando atual é -1
*/
uvria_letra *uvria_FESU_GetImageDownloadString(uvria_letra *saida, int32_t time, int32_t atual, int32_t total, int32_t tipo)
{
    enum { DE_LIGA = 5, SEM_NOME };
    static const int16_t com_contagem[5] = { 0x5f4, 0x608, 0x60a, 0x663, 0x664 }, sem_contagem[5] = { 0x5ea, 0x607, 0x609, 0x65f, 0x660 };
    uvria_letra nome[256] = { 0 };
    if (time != -1) uvria_xsnprintf(nome, 256, u"%s", uvria_CDataBase_GetTeamName(time, 2, 1, -1));
    if ((uint32_t)tipo > SEM_NOME) {
        if (atual == -1) saida[0] = 0;
    } else if (tipo == SEM_NOME) uvria_xsprintf(saida, uvria_FTSstring(0x847));
    else if (tipo == DE_LIGA) {
        const uvria_letra *texto = uvria_FTSstring(atual == -1 ? 0x5ea : 0x666);
        if (atual == -1) uvria_xsprintf(saida, texto, uvria_FESU_GetLeagueName(time, 1, 1));
        else uvria_xsprintf(saida, texto, uvria_FESU_GetLeagueName(time, 0, 1), atual + 1, total);
    } else if (atual == -1) uvria_xsprintf(saida, uvria_FTSstring(sem_contagem[tipo]), nome);
    else uvria_xsprintf(saida, uvria_FTSstring(com_contagem[tipo]), nome, atual + 1, total);
    return saida;
}

/* ECurrencyDivisor; fora da tabela, escolhe pelo tamanho do valor */
static const int32_t divisores[4] = { 1000, 10000, 100000, 1000000 };
enum { TEXTO_MILHAO = 0x7cc, TEXTO_MIL };

/* _Z19FESU_GetMoneyStringi16ECurrencyDivisoriib @001d4064 : casas -1 = valor inteiro com vírgulas; senão "1.5" e a abreviação de mil ou milhão.
 * 0x1d43e8: sem texto de abreviação (-1), que nenhuma linha da tabela tem. 0x1d41f8: o iene, que a tabela de ligas também não tem.
*/
const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor, int32_t divisor, int32_t casas, int32_t time, bool converte)
{
    const bool negativo = valor < 0;
    if (time == -1) time = uvria_CSeason_GetUserTeamID();
    if (converte) {
        valor = uvria_CCompFinance_GetConvertedMoneyValue(valor, 0, time);
        if (valor < 0) valor = -valor;
    }
    uvria_CCompFinance_Round(&valor);
    int32_t por, abreviacao = TEXTO_MIL;
    if ((uint32_t)divisor < 4) {
        por = divisores[divisor];
        if (divisor == 3) abreviacao = TEXTO_MILHAO;
    } else if (casas != -1 && valor > 999999) {
        por = 1000000;
        abreviacao = TEXTO_MILHAO;
    } else por = valor >= 1000 ? 1000 : casas == -1 ? 1 : -1;

    int32_t moeda;
    if (uvria_CDataBase_IsTeamIDValid(time)) {
        static const uvria_letra das_ligas[9] = { 0xa3, 0xa3, EURO, EURO, EURO, EURO, '$', 0xa3, '$' };
        const uint32_t liga = (uint32_t)(int32_t)uvria_CDataBase_GetTeamByID(time)->liga;
        moeda = liga < 9 ? das_ligas[liga] : EURO;
    } else moeda = uvria_MP_cMyProfile.idioma == INGLES ? 0xa3 : uvria_MP_cMyProfile.idioma == AMERICANO ? '$' : EURO;
    uvria_sCurrency[0] = moeda;
    uvria_sCurrency[1] = 0;

    uvria_letra numero[256] = { 0 };
    __builtin_memset(uvria_sMoneyString, 0, sizeof uvria_sMoneyString);
    if (casas != -1 && valor >= 1000) {
        uvria_xsnprintf(numero, 256, u"%i.", valor / por);
        int32_t resto_de = por;
        for (int32_t i = 0; i < casas && resto_de > 9; ++i) {
            const int32_t casa = resto_de / 10;
            uvria_xsprintf_c(numero, "%s%i", numero, valor % resto_de / casa);
            resto_de = casa;
        }
        const uvria_letra *letra = uvria_FTSstring(abreviacao);
        if (negativo) uvria_xsnprintf(uvria_sMoneyString, 256, u"-%s%s%s", uvria_sCurrency, numero, letra);
        else uvria_xsnprintf(uvria_sMoneyString, 256, u"%s%s%s", uvria_sCurrency, numero, letra);
        return uvria_sMoneyString;
    }
    if (valor < 1000) {
        uvria_xsnprintf(numero, 256, u"%i", valor);
        if (negativo && casas == -1) {
            uvria_xsnprintf(uvria_sMoneyString, 256, u"-%s%i", uvria_sCurrency, valor < 0 ? -valor : valor);
            return uvria_sMoneyString;
        }
    } else {                                                /* de três em três algarismos, de trás para a frente */
        const int32_t fim = valor % por;
        if (!fim) uvria_xsnprintf(numero, 256, u"000");
        else if (fim < 10) uvria_xsnprintf(numero, 256, u"00%i", fim);
        else if (fim < 100) uvria_xsnprintf(numero, 256, u"0%i", fim);
        else uvria_xsnprintf(numero, 256, u"%i", fim);
        while (valor /= por) {
            const int32_t grupo = valor % por;
            if (!grupo) uvria_xsnprintf(uvria_sMoneyString, 256, u"000,");
            else if (valor <= 100 || grupo > 99) uvria_xsnprintf(uvria_sMoneyString, 256, u"%i,", grupo);
            else if (grupo < 10) uvria_xsnprintf(uvria_sMoneyString, 256, u"00%i,", grupo);
            else uvria_xsnprintf(uvria_sMoneyString, 256, u"0%i,", grupo);
            uvria_xstrlcat(uvria_sMoneyString, numero, 256);
            uvria_xstrlcpy(numero, uvria_sMoneyString, 256);
        }
    }
    if (negativo) uvria_xsnprintf(uvria_sMoneyString, 256, u"-%s%s", uvria_sCurrency, numero);
    else uvria_xsnprintf(uvria_sMoneyString, 256, u"%s%s", uvria_sCurrency, numero);
    return uvria_sMoneyString;
}

/* os campeonatos deste ano na liga do usuário */
static const uvria_CampeonatosDoAno_15 *campeonatos(int32_t temporada)
{
    const int32_t ano = uvria_CSeason_GetCycleYearIndex();
    return &uvria_MC_tSeasonInfo[temporada].ligas[uvria_CSeason_GetTeamLeagueInTree(temporada, uvria_CSeason_GetUserTeamID())][ano];
}

enum { TEXTO_VENCER = 0x6ef, TEXTO_CHEGAR = 0x83e };

/* "chegue à fase tal da copa tal". Em dois idiomas o nome da copa vem antes da fase */
static void chegar_na_fase(uvria_letra *saida, void *torneio, int32_t fase, int32_t temporada, int32_t qual, bool copa_antes)
{
    const uvria_letra *texto = uvria_FTSstring(TEXTO_CHEGAR), *nome_fase = NULL;
    if (!copa_antes) nome_fase = uvria_CTournament_GetRoundStringFromRound(torneio, fase, 0);
    const uvria_CampeonatosDoAno_15 *c = campeonatos(temporada);
    const uvria_letra *copa = uvria_FESU_GetTournamentName_id(qual == 9 ? c->supercopa : qual == 1 ? c->copa : c->copa_da_liga, 0);
    if (copa_antes) uvria_xsprintf(saida, texto, copa, uvria_CTournament_GetRoundStringFromRound(torneio, fase, 0));
    else uvria_xsprintf(saida, texto, nome_fase, copa);
}

/* _Z29FESU_GetSeasonObjectiveStringP16TSeasonObjectivePw @001d4980

 * uvria_MP_cMyProfile.idioma=0,5,8 ret(uvria_CTournament_GetID)=0..2 ret(uvria_FTSstring)@0x6ee,0x6e7,0x6ea,0x6eb,0x6ec,0x83e=texto:%i~%i */
void uvria_FESU_GetSeasonObjectiveString(const uvria_TSeasonObjective_15 *objetivo, uvria_letra *saida)
{
    enum { VENCER_COPA, FASE_COPA, VENCER_COPA_DA_LIGA, FASE_COPA_DA_LIGA, VENCER_LIGA, POSICAO_LIGA, NAO_CAIR, SUBIR,
           VENCER_SUPERCOPA, FASE_SUPERCOPA, PONTOS_TORNEIO, POSICAO_TORNEIO };
    int32_t selecoes = 0;
    if (uvria_CSeason_GetIsInternational()) selecoes = uvria_CSeason_GetHasQualifiers() ? 13 : 1;
    const int32_t temporada = uvria_CSeason_GetSeasonID(), qual = objetivo->qual, valor = objetivo->valor;
    const int32_t idioma = uvria_MP_cMyProfile.idioma;
    const bool nome_antes = idioma == AMERICANO || idioma == IDIOMA_8;
    const uvria_letra *texto, *nome;
    switch (qual) {
    case VENCER_COPA: case VENCER_COPA_DA_LIGA: case VENCER_LIGA: case VENCER_SUPERCOPA: {
        texto = uvria_FTSstring(TEXTO_VENCER);
        const uvria_CampeonatosDoAno_15 *c = campeonatos(temporada);
        const int32_t id = qual == VENCER_COPA ? c->copa : qual == VENCER_COPA_DA_LIGA ? c->copa_da_liga : qual == VENCER_LIGA ? c->liga : c->supercopa;
        uvria_xsprintf(saida, texto, uvria_FESU_GetTournamentName_id(id, 0));
        return;
    }
    case FASE_COPA:
        chegar_na_fase(saida, uvria_CSeason_GetSpecificTournament_partida(16), valor, temporada, qual, nome_antes);
        return;
    case FASE_COPA_DA_LIGA:
        chegar_na_fase(saida, uvria_CSeason_GetSpecificTournament_partida(2), valor, temporada, qual, nome_antes);
        return;
    case FASE_SUPERCOPA: {
        void *torneio = uvria_CSeason_GetSpecificTournament_partida(2);
        if (uvria_CTournament_GetID(torneio) != 1 || valor != 1) {
            chegar_na_fase(saida, torneio, valor, temporada, qual, nome_antes);
            return;
        }
        texto = uvria_FTSstring(0x6ee);
        nome = uvria_FESU_GetTournamentName_id(campeonatos(temporada)->supercopa, 0);
        if (idioma == IDIOMA_8) uvria_xsprintf(saida, texto, nome, valor + 1);
        else uvria_xsprintf(saida, texto, valor + 1, nome);
        return;
    }
    case POSICAO_LIGA: {
        uvria_letra posicao[256];
        uvria_FESU_GetTeamPositionText(valor + 1, posicao);
        uvria_xsprintf(saida, uvria_FTSstring(0x6e0), posicao);
        return;
    }
    case NAO_CAIR: case SUBIR:
        uvria_xsprintf(saida, uvria_FTSstring(qual == NAO_CAIR ? 0x6e1 : 0x6e2));
        return;
    case PONTOS_TORNEIO: case POSICAO_TORNEIO: case POSICAO_TORNEIO + 1: case POSICAO_TORNEIO + 2: {
        static const int16_t textos[4] = { 0x6e7, 0x6ea, 0x6eb, 0x6ec };
        texto = uvria_FTSstring(textos[qual - PONTOS_TORNEIO]);
        nome = uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(selecoes)), 0);
        const int32_t numero = qual == PONTOS_TORNEIO ? valor : valor + 1;
        if (qual == POSICAO_TORNEIO ? idioma == IDIOMA_8 : nome_antes) uvria_xsprintf(saida, texto, nome, numero);
        else uvria_xsprintf(saida, texto, numero, nome);
        return;
    }
    }
}
