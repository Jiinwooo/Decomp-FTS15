/* Visualização do estádio e edição de setores. */
#include "uvria_CFE3DStadium.h"

typedef struct {
    uint8_t desconhecido_0[0x18];
    uint32_t cor;
} uvria_TTeamROM_estadio;
UVRIA_LAYOUT32(uvria_TTeamROM_estadio, cor, 0x18);

UVRIA_JOGO(_ZTV12CFE3DStadium) extern const void *const uvria_vt_CFE3DStadium[];
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN7CGfxEnv8ShutdownEv) extern void uvria_CGfxEnv_Shutdown(void);
UVRIA_JOGO(_ZN7CGfxEnv4InitERK10TEnvConfigib) extern void uvria_CGfxEnv_Init(const void *config, int32_t time, bool partida);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern const uvria_TTeamROM_estadio *uvria_CDataBase_GetTeamByID(int32_t time);

static void finaliza(uvria_CFE3DStadium *este)
{
    este->peca.vt = (const uvria_CFEComponent_vt *)(uvria_vt_CFE3DStadium + 2);
    uvria_CGfxEnv_Shutdown();
    uvria_CFEComponent_destroi(&este->peca);
}

/* _ZN12CFE3DStadiumD2Ev @001d8cbc */
uvria_CFE3DStadium *uvria_CFE3DStadium_destroi(uvria_CFE3DStadium *este)
{
    finaliza(este);
    return este;
}

/* _ZN12CFE3DStadiumD0Ev @001d8cf8 */
void uvria_CFE3DStadium_destroi_e_apaga(uvria_CFE3DStadium *este)
{
    finaliza(este);
    uvria_apaga(este);
}

/* _ZN12CFE3DStadium4InitERK10TEnvConfigiPFvvE @001d8d38
*/
void uvria_CFE3DStadium_Init(uvria_CFE3DStadium *este, const void *config, int32_t time, void (*ao_mudar)(void))
{
    uvria_CGfxEnv_Init(config, time, false);
    este->setor = -1;
    este->ao_mudar = ao_mudar;
    este->toque = false;
    este->arrasto = false;
    este->velocidade = 0.0f;
    este->giro = 0.0f;
    este->cor = uvria_CDataBase_GetTeamByID(time)->cor;
}

/* _ZN12CFE3DStadium17GetCurrentSectionEv @001d8d8c */
int32_t uvria_CFE3DStadium_GetCurrentSection(uvria_CFE3DStadium *este)
{
    return este->setor;
}

/* _ZN12CFE3DStadium11SetViewModeE16EStadiumViewMode @001d8d94
*/
void uvria_CFE3DStadium_SetViewMode(uvria_CFE3DStadium *este, int32_t modo)
{
    este->modo = modo;
    if (modo == 9) {
        este->alvo.x = este->posicao_x > 0.0f ? 5.0f : -5.0f;
        este->alvo.y = 136.0f;
        este->alvo.z = 0.0f;
    }
}

/* _ZN12CFE3DStadium19GetAnySectionEditedEv @001d8dd0
*/
bool uvria_CFE3DStadium_GetAnySectionEdited(uvria_CFE3DStadium *este)
{
    for (int i = 0; i < 8; ++i)
        if (este->editado[i]) return true;
    return false;
}

/* _ZN12CFE3DStadium16GetSectionEditedE15EStadiumSection @001d8e30
*/
bool uvria_CFE3DStadium_GetSectionEdited(uvria_CFE3DStadium *este, int32_t setor)
{
    return este->editado[setor];
}

/* _ZN12CFE3DStadium16SetSectionEditedE15EStadiumSectionb @001d8e3c
*/
void uvria_CFE3DStadium_SetSectionEdited(uvria_CFE3DStadium *este, int32_t setor, bool editado)
{
    este->editado[setor] = editado;
}
