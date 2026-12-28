/* Carreira: os treinadores do clube (até cinco) e os cinco que aparecem para contratar a cada semana. */
#include "uvria_Contratados_11.h"
#include "uvria_CSeasonInfo.h"
#include "uvria_CXGSFile.h"

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z28XMATH_CreateRandomIndexArrayPii) extern void uvria_XMATH_CreateRandomIndexArray(int32_t *indices, int32_t total);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a, const uvria_letra *b);
UVRIA_JOGO(_ZN7CSeason16GetSimmingSeasonEv) extern int32_t uvria_CSeason_GetSimmingSeason(void);
UVRIA_JOGO(_ZN7CSeason14GetMonthlyInfoEv) extern uvria_CSeasonMonthlyInfo *uvria_CSeason_GetMonthlyInfo(void);
UVRIA_JOGO(_ZN18CSeasonMonthlyInfo15IncCoachesHiredEv) extern void uvria_CSeasonMonthlyInfo_IncCoachesHired(uvria_CSeasonMonthlyInfo *este);
UVRIA_JOGO(_ZN14CFEEmailReader25DeleteAllCoachOfferEmailsEv) extern void uvria_CFEEmailReader_DeleteAllCoachOfferEmails(void);
UVRIA_JOGO(_Z17FESU_GenerateName8ECountryPw) extern bool uvria_FESU_GenerateName(int32_t pais, uvria_letra *saida);
UVRIA_JOGO(g_CoachNationalities) extern const int32_t uvria_g_CoachNationalities[9];

enum { UVRIA_GASTO_COM_TREINADOR = 2, UVRIA_CONTRATO_NOVO = 5 };
enum { UVRIA_PRECO_DO_TREINADOR = 0x9a, UVRIA_DESCONTO_NA_RENOVACAO };   /* EConfigGameVariables */

/* _ZN12CCompCoachesC1Ev @0033fdc0 */
uvria_CCompCoaches *uvria_CCompCoaches_cria(uvria_CCompCoaches *este) { memset(este, 0, sizeof *este); return este; }
/* _ZN12CCompCoachesC2EPS_ @00340970 : Defeito original: o escolhido não é copiado e fica com o que estava na memória */
uvria_CCompCoaches *uvria_CCompCoaches_cria_copia(uvria_CCompCoaches *este, const uvria_CCompCoaches *outro)
{
    memcpy(este->meus, outro->meus, sizeof este->meus);
    memcpy(este->a_venda, outro->a_venda, sizeof este->a_venda);
    return este;
}
/* _ZN12CCompCoachesD1Ev @0033fddc */
uvria_CCompCoaches *uvria_CCompCoaches_destroi(uvria_CCompCoaches *este) { este->escolhido = NULL; return este; }

/* _ZN12CCompCoaches4LoadEP8CXGSFile @0033fde8 : limpa quem veio sem contrato, sem preço ou sem atributos
*/
void uvria_CCompCoaches_Load(uvria_CCompCoaches *este, uvria_CXGSFile *arquivo)
{
    arquivo->vt->Read(arquivo, este->meus, sizeof este->meus);
    arquivo->vt->Read(arquivo, este->a_venda, sizeof este->a_venda);
    for (int32_t i = 0; i < UVRIA_TREINADORES; i++) if (!este->meus[i].contrato) memset(este->meus + i, 0, sizeof este->meus[i]);
    for (int32_t i = 0; i < UVRIA_TREINADORES; i++) {
        uvria_Treinador_11 *treinador = este->a_venda + i;
        int32_t soma = 0;
        for (int32_t a = 0; a < UVRIA_ATRIBUTOS_DO_TREINADOR; a++) soma += treinador->atributos[a];
        if (!soma || !treinador->preco || !treinador->usado) memset(treinador, 0, sizeof *treinador);
    }
}
/* _ZN12CCompCoaches4SaveEP8CXGSFile @0033ff28
*/
bool uvria_CCompCoaches_Save(const uvria_CCompCoaches *este, uvria_CXGSFile *arquivo)
{
    int64_t meus = arquivo->vt->Write(arquivo, este->meus, sizeof este->meus), a_venda = arquivo->vt->Write(arquivo, este->a_venda, sizeof este->a_venda);
    return meus == sizeof este->meus && a_venda == sizeof este->a_venda;
}

static uvria_Treinador_11 *acha(uvria_Treinador_11 *lista, int32_t indice)
{
    for (int32_t i = 0; i < UVRIA_TREINADORES; i++) if (lista[i].usado && !indice--) return lista + i;
    return NULL;
}
static int32_t conta(const uvria_Treinador_11 *lista)
{
    int32_t total = 0;
    for (int32_t i = 0; i < UVRIA_TREINADORES; i++) total += lista[i].usado;
    return total;
}
/* _ZN12CCompCoaches19GetCurrentCoachInfoEi @0033ff90
*/
uvria_Treinador_11 *uvria_CCompCoaches_GetCurrentCoachInfo(uvria_CCompCoaches *este, int32_t indice) { return acha(este->meus, indice); }
/* _ZN12CCompCoaches21GetAvailableCoachInfoEi @00340034
*/
uvria_Treinador_11 *uvria_CCompCoaches_GetAvailableCoachInfo(uvria_CCompCoaches *este, int32_t indice) { return acha(este->a_venda, indice); }
/* _ZN12CCompCoaches35GetAvailableCoachInfoFromExactIndexEi @003400d8
*/
uvria_Treinador_11 *uvria_CCompCoaches_GetAvailableCoachInfoFromExactIndex(uvria_CCompCoaches *este, int32_t indice)
{
    return este->a_venda[indice].usado ? este->a_venda + indice : NULL;
}
/* _ZN12CCompCoaches16GetSelectedCoachEv @003400f0 */
uvria_Treinador_11 *uvria_CCompCoaches_GetSelectedCoach(const uvria_CCompCoaches *este) { return este->escolhido; }
/* _ZN12CCompCoaches16SetSelectedCoachEP10TCoachInfo @003400f8 */
void uvria_CCompCoaches_SetSelectedCoach(uvria_CCompCoaches *este, uvria_Treinador_11 *treinador) { este->escolhido = treinador; }
/* _ZN12CCompCoaches20GetNumCurrentCoachesEv @00340100 */
int32_t uvria_CCompCoaches_GetNumCurrentCoaches(const uvria_CCompCoaches *este) { return conta(este->meus); }
/* _ZN12CCompCoaches22GetNumAvailableCoachesEv @00340128 */
int32_t uvria_CCompCoaches_GetNumAvailableCoaches(const uvria_CCompCoaches *este) { return conta(este->a_venda); }

/* _ZN12CCompCoaches16GetBestAttributeEP10TCoachInfo @003408d4 : o primeiro, se empatar */
int32_t uvria_CCompCoaches_GetBestAttribute(const uvria_Treinador_11 *treinador)
{
    int32_t melhor = 0;
    for (int32_t a = 1; a < UVRIA_ATRIBUTOS_DO_TREINADOR; a++) if (treinador->atributos[a] > treinador->atributos[melhor]) melhor = a;
    return melhor;
}
/* o melhor atributo vale "preço"; cada ponto dos outros vale um */
static int32_t preco_do(const uvria_Treinador_11 *treinador, int32_t preco)
{
    int32_t soma = 0, melhor = 0;
    for (int32_t a = 0; a < UVRIA_ATRIBUTOS_DO_TREINADOR; a++) {
        soma += treinador->atributos[a];
        if (treinador->atributos[a] > melhor) melhor = treinador->atributos[a];
    }
    return melhor * preco + soma - melhor;
}
/* _ZN12CCompCoaches20GetCoachPriceCreditsEP10TCoachInfo @00340450 */
int32_t uvria_CCompCoaches_GetCoachPriceCredits(const uvria_Treinador_11 *treinador)
{
    int32_t preco = uvria_CConfig_GetVar(UVRIA_PRECO_DO_TREINADOR);
    return preco_do(treinador, preco);
}
/* _ZN12CCompCoaches27GetCoachRenewalPriceCreditsEP10TCoachInfo @00340934 */
int32_t uvria_CCompCoaches_GetCoachRenewalPriceCredits(const uvria_Treinador_11 *treinador)
{
    int32_t desconto = uvria_CConfig_GetVar(UVRIA_DESCONTO_NA_RENOVACAO);
    return treinador->preco - (int32_t)((uint32_t)treinador->preco * (uint32_t)desconto) / 100;
}

/* _ZN12CCompCoaches13RenewContractEP10TCoachInfo @003404c0 */
void uvria_CCompCoaches_RenewContract(uvria_CCompCoaches *este, uvria_Treinador_11 *treinador)
{
    (void)este;
    treinador->contrato = UVRIA_CONTRATO_NOVO;
    uvria_CSeasonMonthlyInfo_IncCoachesHired(uvria_CSeason_GetMonthlyInfo());
    int32_t preco = uvria_CConfig_GetVar(UVRIA_PRECO_DO_TREINADOR);
    treinador->preco = (uint16_t)preco_do(treinador, preco);
}
/* _ZN12CCompCoaches8AddCoachEP10TCoachInfo @00340548 : com os cinco lugares ocupados, não entra
*/
void uvria_CCompCoaches_AddCoach(uvria_CCompCoaches *este, const uvria_Treinador_11 *treinador)
{
    for (int32_t i = 0; i < UVRIA_TREINADORES; i++) {
        if (este->meus[i].usado) continue;
        este->meus[i] = *treinador;
        este->meus[i].usado = true;
        return;
    }
}

/* _ZN12CCompCoaches7IsEqualEP10TCoachInfoS1_ @003407f4
*/
bool uvria_CCompCoaches_IsEqual(const uvria_Treinador_11 *a, const uvria_Treinador_11 *b)
{
    return a->usado == b->usado && a->preco == b->preco && a->contrato == b->contrato && a->ja_treinou == b->ja_treinou
        && !uvria_xstrcmp(a->nome, b->nome) && !memcmp(a->atributos, b->atributos, sizeof a->atributos);
}
/* _ZN12CCompCoaches14RemoveFromListEbP10TCoachInfo @00340670 */
void uvria_CCompCoaches_RemoveFromList(uvria_CCompCoaches *este, bool dos_meus, const uvria_Treinador_11 *treinador)
{
    uvria_Treinador_11 *lista = dos_meus ? este->meus : este->a_venda;
    for (int32_t i = 0; i < UVRIA_TREINADORES; i++) if (uvria_CCompCoaches_IsEqual(lista + i, treinador)) memset(lista + i, 0, sizeof *lista);
}
/* _ZN12CCompCoaches9FireCoachEP10TCoachInfo @003408c8 */
void uvria_CCompCoaches_FireCoach(uvria_CCompCoaches *este, const uvria_Treinador_11 *treinador) { uvria_CCompCoaches_RemoveFromList(este, true, treinador); }
/* _ZN12CCompCoaches9HireCoachEP10TCoachInfo @003405b4
*/
void uvria_CCompCoaches_HireCoach(uvria_CCompCoaches *este, const uvria_Treinador_11 *treinador)
{
    uvria_CREDITS_eSpendTrigger = UVRIA_GASTO_COM_TREINADOR;
    uvria_CCredits_SubtractCredits(treinador->preco);
    uvria_CSeasonMonthlyInfo_IncCoachesHired(uvria_CSeason_GetMonthlyInfo());
    uvria_CCompCoaches_AddCoach(este, treinador);
    uvria_CCompCoaches_RemoveFromList(este, false, treinador);
}

/* os pontos do treinador: metade dos sorteados tem de 10 a 19; quatro em dez, de 20 a 29; um em dez, de 30 a 49 */
static int32_t sorteia_pontos(void)
{
    int32_t sorte = uvria_XSYS_Random(10);
    int32_t minimo = sorte < 5 ? 10 : sorte < 9 ? 20 : 30, espaco = sorte < 9 ? 10 : 20;
    int32_t pontos = uvria_XSYS_Random(espaco);
    return uvria_XMATH_Clamp(pontos + minimo, sorte < 5 ? 0 : minimo, minimo + espaco);
}

/* _ZN12CCompCoaches13GenerateCoachEP10TCoachInfob @003401d0 : o iniciante tem 10 pontos, no máximo 4 por vez
*/
void uvria_CCompCoaches_GenerateCoach(uvria_CCompCoaches *este, uvria_Treinador_11 *treinador, bool iniciante)
{
    bool usados[9] = {false};
    int32_t sorteio;
    (void)este;
    memset(treinador, 0, sizeof *treinador);
    do {
        do sorteio = uvria_XSYS_Random(9); while (usados[sorteio]);
        usados[sorteio] = true;
    } while (!uvria_FESU_GenerateName(uvria_g_CoachNationalities[sorteio], treinador->nome));
    treinador->usado = true;
    treinador->ja_treinou = false;
    treinador->contrato = UVRIA_CONTRATO_NOVO;
    int32_t pontos = 10;
    if (iniciante) uvria_XSYS_Random(10);       /* sobra da original */
    else pontos = sorteia_pontos();
    while (pontos > 0) {
        int32_t *ordem = uvria_novo_vetor(UVRIA_ATRIBUTOS_DO_TREINADOR * sizeof *ordem, 0, 0);
        uvria_XMATH_CreateRandomIndexArray(ordem, UVRIA_ATRIBUTOS_DO_TREINADOR);
        for (int32_t i = 0; i < UVRIA_ATRIBUTOS_DO_TREINADOR && pontos > 0; i++) {
            int32_t ganha = uvria_XSYS_Random(iniciante ? 5 : 10);
            uint8_t *atributo = treinador->atributos + ordem[i];
            if (ganha > pontos) ganha = pontos;
            pontos -= ganha;
            *atributo = (uint8_t)uvria_XMATH_Clamp((uint8_t)(*atributo + ganha), 0, 10);
        }
        uvria_apaga_vetor(ordem);
    }
    int32_t preco = uvria_CConfig_GetVar(UVRIA_PRECO_DO_TREINADOR);
    treinador->preco = (uint16_t)preco_do(treinador, preco);
}

/* _ZN12CCompCoaches11ProcessWeekEb @00340150
*/
void uvria_CCompCoaches_ProcessWeek(uvria_CCompCoaches *este, bool forca)
{
    int32_t simulando = uvria_CSeason_GetSimmingSeason();
    if (!forca && simulando) return;
    for (int32_t i = 0; i < UVRIA_TREINADORES; i++) este->meus[i].ja_treinou = false;
    for (int32_t i = 0; i < UVRIA_TREINADORES; i++) uvria_CCompCoaches_GenerateCoach(este, este->a_venda + i, false);
    uvria_CFEEmailReader_DeleteAllCoachOfferEmails();
}
