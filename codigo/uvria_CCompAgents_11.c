/* Carreira: o agente do técnico, que traz ofertas de jogadores, e os oito que aparecem para contratar a cada semana. */
#include "uvria_Contratados_11.h"
#include "uvria_CXGSFile.h"

UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t variavel);
UVRIA_JOGO(_Z11XMATH_Clampiii) extern int32_t uvria_XMATH_Clamp(int32_t valor, int32_t minimo, int32_t maximo);
UVRIA_JOGO(_Z20XMATH_RoundToNearestii) extern int32_t uvria_XMATH_RoundToNearest(int32_t valor, int32_t passo);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int32_t uvria_XSYS_Random(int32_t limite);
UVRIA_JOGO(CREDITS_eSpendTrigger) extern int32_t uvria_CREDITS_eSpendTrigger;
UVRIA_JOGO(_ZN8CCredits15SubtractCreditsEi) extern void uvria_CCredits_SubtractCredits(int32_t quantidade);
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a, const uvria_letra *b);
UVRIA_JOGO(_ZN7CSeason16GetSimmingSeasonEv) extern int32_t uvria_CSeason_GetSimmingSeason(void);
UVRIA_JOGO(_Z17FESU_GenerateName8ECountryPw) extern bool uvria_FESU_GenerateName(int32_t pais, uvria_letra *saida);
UVRIA_JOGO(g_eAgentNationalitiesRegular) extern const int32_t uvria_g_eAgentNationalitiesRegular[9];
UVRIA_JOGO(g_eAgentNationalitiesNeutral) extern const int32_t uvria_g_eAgentNationalitiesNeutral[8];

enum { UVRIA_GASTO_COM_AGENTE = 5 };
enum { UVRIA_PRECO_DO_AGENTE = 0x94, UVRIA_PRECO_PAIS_CARO = 0x98, UVRIA_PRECO_PAIS_BARATO };       /* EConfigGameVariables; o primeiro é por nível */

static void esvazia(uvria_Agente_11 *agente)
{
    memset(agente, 0, sizeof *agente);
    agente->nivel = UVRIA_SEM_AGENTE;
    agente->pais = UVRIA_PAIS_NENHUM;
}

/* _ZN11CCompAgentsC1Ev @0033ec4c */
uvria_CCompAgents *uvria_CCompAgents_cria(uvria_CCompAgents *este)
{
    esvazia(&este->meu);
    for (int32_t i = 0; i < UVRIA_AGENTES_A_VENDA; i++) esvazia(este->a_venda + i);
    return este;
}
/* _ZN11CCompAgentsC2EPS_ @0033f4cc */
uvria_CCompAgents *uvria_CCompAgents_cria_copia(uvria_CCompAgents *este, const uvria_CCompAgents *outro)
{
    uvria_CCompAgents_cria(este);
    *este = *outro;
    return este;
}
/* _ZN11CCompAgentsD2Ev @0033ed38 */
uvria_CCompAgents *uvria_CCompAgents_destroi(uvria_CCompAgents *este) { return este; }

/* _ZN11CCompAgents4LoadEP8CXGSFile @0033ed3c */
void uvria_CCompAgents_Load(uvria_CCompAgents *este, uvria_CXGSFile *arquivo)
{
    arquivo->vt->Read(arquivo, &este->meu, sizeof este->meu);
    arquivo->vt->Read(arquivo, este->a_venda, sizeof este->a_venda);
}
/* _ZN11CCompAgents4SaveEP8CXGSFile @0033ed84
*/
bool uvria_CCompAgents_Save(const uvria_CCompAgents *este, uvria_CXGSFile *arquivo)
{
    int64_t meu = arquivo->vt->Write(arquivo, &este->meu, sizeof este->meu), a_venda = arquivo->vt->Write(arquivo, este->a_venda, sizeof este->a_venda);
    return meu == sizeof este->meu && a_venda == sizeof este->a_venda;
}

/* _ZN11CCompAgents21GetAvailableAgentInfoEi @0033edec
*/
uvria_Agente_11 *uvria_CCompAgents_GetAvailableAgentInfo(uvria_CCompAgents *este, int32_t indice)
{
    for (int32_t i = 0; i < UVRIA_AGENTES_A_VENDA; i++) if (este->a_venda[i].usado && !indice--) return este->a_venda + i;
    return NULL;
}
/* _ZN11CCompAgents21GetNumAvailableAgentsEv @0033eee4 */
int32_t uvria_CCompAgents_GetNumAvailableAgents(const uvria_CCompAgents *este)
{
    int32_t total = 0;
    for (int32_t i = 0; i < UVRIA_AGENTES_A_VENDA; i++) total += este->a_venda[i].usado;
    return total;
}

/* _ZN11CCompAgents20GetAgentPriceCreditsEP10TAgentInfo @0033f2a0 : pelo nível; nos três primeiros, o país encarece ou barateia
*/
int32_t uvria_CCompAgents_GetAgentPriceCredits(const uvria_Agente_11 *agente)
{
    int32_t preco = uvria_CConfig_GetVar(UVRIA_PRECO_DO_AGENTE + agente->nivel);
    if (agente->nivel < UVRIA_AGENTE_ESPECIAL) {
        switch (agente->pais) {
        case 0: case 1: case 2: case 10: case 13: preco += uvria_CConfig_GetVar(UVRIA_PRECO_PAIS_CARO); break;
        case 14: case 24: case 29: preco -= uvria_CConfig_GetVar(UVRIA_PRECO_PAIS_BARATO); break;
        }
    }
    return uvria_XMATH_RoundToNearest(uvria_XMATH_Clamp(preco, 50, 50000), 50);
}

/* o par mais caro na frente, na ordem em que a tela mostra */
static void caro_primeiro(uvria_Agente_11 *par)
{
    int32_t primeiro = uvria_CCompAgents_GetAgentPriceCredits(par);
    if (primeiro >= uvria_CCompAgents_GetAgentPriceCredits(par + 1)) return;
    uvria_Agente_11 guarda = par[0];
    par[0] = par[1];
    par[1] = guarda;
}

/* _ZN11CCompAgents11ProcessWeekEb @0033ef28 : oito agentes novos, dois de cada nível, sem repetir país
*/
void uvria_CCompAgents_ProcessWeek(uvria_CCompAgents *este, bool forca)
{
    bool usados[9] = {false}, usados_neutros[8] = {false};
    int32_t simulando = uvria_CSeason_GetSimmingSeason();
    if (!forca && simulando) return;
    for (int32_t i = 0; i < UVRIA_AGENTES_A_VENDA; i++) {
        uvria_Agente_11 *agente = este->a_venda + i;
        int32_t falta = UVRIA_AGENTES_A_VENDA - 1 - i;
        do {
            bool neutro = falta >= 6;
            bool *usado = neutro ? usados_neutros : usados;
            int32_t sorteio;
            do sorteio = uvria_XSYS_Random(neutro ? 8 : 9); while (usado[sorteio]);
            usado[sorteio] = true;
            agente->usado = true;
            agente->nivel = falta / 2;
            agente->pais = neutro ? uvria_g_eAgentNationalitiesNeutral[sorteio] : uvria_g_eAgentNationalitiesRegular[sorteio];
        } while (!uvria_FESU_GenerateName(agente->pais, agente->nome));
    }
    for (int32_t i = 0; i < UVRIA_AGENTES_A_VENDA; i += 2) caro_primeiro(este->a_venda + i);
}

/* _ZN11CCompAgents9HireAgentEP10TAgentInfo @0033f328
*/
void uvria_CCompAgents_HireAgent(uvria_CCompAgents *este, const uvria_Agente_11 *agente)
{
    uvria_CREDITS_eSpendTrigger = UVRIA_GASTO_COM_AGENTE;
    if (agente->nivel != UVRIA_AGENTE_ESPECIAL) uvria_CCredits_SubtractCredits(uvria_CCompAgents_GetAgentPriceCredits(agente));
    este->meu = *agente;
    for (int32_t i = 0; i < UVRIA_AGENTES_A_VENDA; i++) {
        uvria_Agente_11 *outro = este->a_venda + i;
        if (outro->usado != agente->usado || outro->nivel != agente->nivel || outro->pais != agente->pais || uvria_xstrcmp(outro->nome, agente->nome)) continue;
        memset(outro, 0, sizeof *outro);
        return;
    }
}

/* _ZN11CCompAgents11GetCurAgentEv @0033f5e4 */
uvria_Agente_11 *uvria_CCompAgents_GetCurAgent(uvria_CCompAgents *este) { return &este->meu; }
/* _ZN11CCompAgents8HasAgentEv @0033f5e8 */
bool uvria_CCompAgents_HasAgent(const uvria_CCompAgents *este) { return este->meu.usado; }
/* _ZN11CCompAgents8UseAgentEv @0033f5f0 : o agente trabalha uma vez e vai embora */
void uvria_CCompAgents_UseAgent(uvria_CCompAgents *este) { esvazia(&este->meu); }
/* _ZN11CCompAgents19SetAgentRandomOfferEv @0033f618 */
void uvria_CCompAgents_SetAgentRandomOffer(uvria_CCompAgents *este) { este->meu.nivel = UVRIA_SEM_AGENTE; }
/* _ZN11CCompAgents14SetAgentSackedEv @0033f624 */
void uvria_CCompAgents_SetAgentSacked(uvria_CCompAgents *este) { este->meu.nivel = UVRIA_AGENTE_DISPENSADO; }
