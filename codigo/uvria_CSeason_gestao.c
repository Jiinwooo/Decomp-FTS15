/* Carreira: gestao. */
#include "uvria_CSeason.h"

UVRIA_JOGO(_ZN7CSeason12ms_pInstanceE) extern uvria_CSeason *uvria_temporada;
UVRIA_JOGO(_ZN11CCompAgents11GetCurAgentEv) extern void *uvria_CCompAgents_GetCurAgent(void *agentes);
UVRIA_JOGO(_ZN11CCompAgents8HasAgentEv) extern uint8_t uvria_CCompAgents_HasAgent(void *agentes);
UVRIA_JOGO(_ZN11CCompAgents8UseAgentEv) extern void uvria_CCompAgents_UseAgent(void *agentes);
UVRIA_JOGO(_ZN16CTransferHistory8ValidateEi) extern void uvria_CTransferHistory_Validate(void *historico, int32_t time);
UVRIA_JOGO(_ZN7CSeason4SaveEbPKc) extern void uvria_CSeason_Save(bool partida, const char *nome);
UVRIA_JOGO(_ZN12CCompCoaches20GetNumCurrentCoachesEv) extern int32_t uvria_CCompCoaches_GetNumCurrentCoaches(void *treinadores);
UVRIA_JOGO(_ZN11CCompEmails19GetUnreadEmailCountEv) extern int32_t uvria_CCompEmails_GetUnreadEmailCount(uvria_CCompEmails *emails);
UVRIA_JOGO(_ZN12CCompCoaches9FireCoachEP10TCoachInfo) extern void uvria_CCompCoaches_FireCoach(void *treinadores, void *treinador);
UVRIA_JOGO(_ZN12CCompCoaches13RenewContractEP10TCoachInfo) extern void uvria_CCompCoaches_RenewContract(void *treinadores, void *treinador);
UVRIA_JOGO(_ZN7CSeason4LoadE9ESaveSlotb) extern bool uvria_CSeason_Load(int32_t slot, bool recarrega);
UVRIA_JOGO(_ZN7CXGSJobD2Ev) extern void *uvria_CXGSJob_destroi(void *tarefa);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *tarefa);

/* _ZN7CSeason10GetCoachesEv @00322de0
*/
void * uvria_CSeason_GetCoaches(void)
{
    return (uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->treinadores : NULL);
}

/* _ZN7CSeason18GetTransferHistoryEv @00334540
*/
void * uvria_CSeason_GetTransferHistory(void)
{
    return (uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->historico_transferencias : NULL);
}

/* _ZN7CSeason9GetAgentsEv @0033457c
*/
void * uvria_CSeason_GetAgents(void)
{
    return (uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->agentes : NULL);
}

/* _ZN7CSeason11GetCurAgentEv @00339cdc
*/
void * uvria_CSeason_GetCurAgent(void)
{
    return uvria_CCompAgents_GetCurAgent((uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->agentes : NULL));
}

/* _ZN7CSeason11GetHasAgentEv @00339d18
*/
uint8_t uvria_CSeason_GetHasAgent(void)
{
    return uvria_CCompAgents_HasAgent((uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->agentes : NULL));
}

/* _ZN7CSeason8UseAgentEv @0033a02c
*/
void uvria_CSeason_UseAgent(void)
{
    uvria_CCompAgents_UseAgent((uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->agentes : NULL));
}

/* _ZN7CSeason23ValidateTransferHistoryEv @003344f8
*/
void uvria_CSeason_ValidateTransferHistory(void)
{
    if (uvria_temporada->historico_transferencias) uvria_CTransferHistory_Validate(uvria_temporada->historico_transferencias, uvria_temporada->time_do_usuario);
    uvria_CSeason_Save(false, NULL);
}

/* _ZN7CSeason11HaveCoachesEv @0033bd18
*/
bool uvria_CSeason_HaveCoaches(void)
{
    return uvria_CCompCoaches_GetNumCurrentCoaches((uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->treinadores : NULL)) != 0;
}

/* _ZN7CSeason19GetUnreadEmailCountEv @003342ac
*/
int32_t uvria_CSeason_GetUnreadEmailCount(void)
{
    return uvria_temporada && uvria_temporada->modo_tecnico ? uvria_CCompEmails_GetUnreadEmailCount(uvria_temporada->emails) : 0;
}

/* _ZN7CSeason9FireCoachEP10TCoachInfo @0033460c
*/
void uvria_CSeason_FireCoach(void *treinador)
{
    uvria_CCompCoaches_FireCoach((uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->treinadores : NULL), treinador);
    uvria_CSeason_Save(false, NULL);
}

/* _ZN7CSeason18RenewCoachContractEP10TCoachInfo @003345b8
*/
void uvria_CSeason_RenewCoachContract(void *treinador)
{
    uvria_CCompCoaches_RenewContract((uvria_temporada && uvria_temporada->modo_tecnico ? uvria_temporada->treinadores : NULL), treinador);
    uvria_CSeason_Save(false, NULL);
}

/* _ZN7CSeason14StartAsyncLoadEP7CXGSJobPv @00323328
*/
void uvria_CSeason_StartAsyncLoad(void *tarefa, const uvria_TCargaTemporada *carga)
{
    uvria_CSeason_Load(carga->vaga, carga->recarrega);
    uvria_temporada->carga.etapa = 2;
    if (tarefa) {
        uvria_CXGSJob_destroi(tarefa);
        uvria_apaga(tarefa);
    }
}
