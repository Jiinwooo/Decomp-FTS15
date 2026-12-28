/* Formação e estilo de jogo (defensivo 0, equilibrado 50, ofensivo 100). */
#include "uvria_CTeam.h"


UVRIA_JOGO(_ZN12CTeamTactics17ms_FormationNamesE) extern const char *const uvria_CTeamTactics_ms_FormationNames[20];
UVRIA_JOGO(_ZN12CTeamTactics19ms_iPhilosophyNamesE) extern const int32_t uvria_CTeamTactics_ms_iPhilosophyNames[3];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);

/* _ZN12CTeamTacticsC2Ev @00316d7c */
uvria_CTeamTactics *uvria_CTeamTactics_cria(uvria_CTeamTactics *este)
{
    este->formacao = 0;
    return este;
}

/* _ZN12CTeamTacticsD2Ev @00316d88 */
uvria_CTeamTactics *uvria_CTeamTactics_destroi(uvria_CTeamTactics *este)
{
    return este;
}

/* _ZN12CTeamTactics17SetCustomDefaultsEi @00316d8c */
void uvria_CTeamTactics_SetCustomDefaults(uvria_CTeamTactics *este, int32_t formacao)
{
    este->formacao = formacao;
    este->estilo = 50;
}

/* _ZN12CTeamTactics11SetDefaultsEP5CTeam @00316d9c */
void uvria_CTeamTactics_SetDefaults(uvria_CTeamTactics *este, const uvria_CTeam *time)
{
    este->formacao = time->formacao;
    este->estilo = 50;
}

/* _ZN12CTeamTactics12SetFormationEi @00316db0 */
void uvria_CTeamTactics_SetFormation(uvria_CTeamTactics *este, int32_t formacao)
{
    este->formacao = formacao >= 0 && formacao < 20 ? formacao : 0;
}

/* _ZN12CTeamTactics13SetPhilosophyEi @00316dc0 */
void uvria_CTeamTactics_SetPhilosophy(uvria_CTeamTactics *este, int32_t estilo)
{
    este->estilo = estilo >= 0 && estilo <= 100 ? estilo : 0;
}

/* _ZN12CTeamTactics16GetFormationNameEi @00316de4
*/
const char *uvria_CTeamTactics_GetFormationName(int32_t formacao)
{
    return uvria_CTeamTactics_ms_FormationNames[formacao];
}

/* _ZN12CTeamTactics18GetPhilosopyOptionEi @00316e74 */
int uvria_CTeamTactics_GetPhilosopyOption(int32_t estilo)
{
    return estilo == 50 ? 1 : estilo == 100 ? 2 : 0;
}

/* _ZN12CTeamTactics31GetPhilosophyNameFromPhilosophyEi @00316e3c */
const uvria_letra *uvria_CTeamTactics_GetPhilosophyNameFromPhilosophy(int32_t estilo)
{
    return uvria_FTSstring(uvria_CTeamTactics_ms_iPhilosophyNames[estilo == 50 ? 1 : estilo == 100 ? 2 : 0]);
}

/* _ZN12CTeamTactics37GetPhilosophyNameFromPhilosophyOptionEi @00316e94
*/
const uvria_letra *uvria_CTeamTactics_GetPhilosophyNameFromPhilosophyOption(int32_t opcao)
{
    return uvria_FTSstring(uvria_CTeamTactics_ms_iPhilosophyNames[opcao]);
}

/* _ZN12CTeamTactics22GetPhilosopyFromOptionEi @00316eb4 */
int uvria_CTeamTactics_GetPhilosopyFromOption(int32_t opcao)
{
    return opcao == 1 ? 50 : opcao == 2 ? 100 : 0;
}
