#include "uvria_fts15_tipos.h"
typedef struct uvria_ObjetoSL_3 uvria_ObjetoSL_3;
typedef struct {
    uint32_t (*realizar)(uvria_ObjetoSL_3 *, uint32_t assincrono);
    void *retomar, *estado;
    uint32_t (*interface)(uvria_ObjetoSL_3 *, const void *id, void *saida);
} uvria_ObjetoSL_vt_3;
struct uvria_ObjetoSL_3 { const uvria_ObjetoSL_vt_3 *vt; };
typedef struct uvria_MotorSL_3 uvria_MotorSL_3;
typedef struct {
    void *outros[7];
    uint32_t (*cria_mistura)(uvria_MotorSL_3 *, uvria_ObjetoSL_3 **saida, uint32_t total, const void *const *ids, const uint32_t *exigidos);
} uvria_MotorSL_vt_3;
struct uvria_MotorSL_3 { const uvria_MotorSL_vt_3 *vt; };
typedef struct {
    uint8_t ligado, desconhecido_01[3];
    void *dono, *nativo, *reproducao, *fila, *volume, *desconhecido_18, *efeito;
} uvria_CanalSL_3;
typedef struct {
    uvria_ObjetoSL_3 *mistura;
    uvria_MotorSL_3 *interface;
    uvria_ObjetoSL_3 *motor;
    uvria_CanalSL_3 canais[12];
} uvria_PlataformaSom_3;
typedef struct { uint32_t valor; } uvria_RecursoSom_3;
typedef struct {
    uint8_t desconhecido_00000[0x1403c + UVRIA_PONTEIROS(4)];
    uvria_RecursoSom_3 *recurso;
    bool usado;
    uint8_t desconhecido_14041[3];
} uvria_FluxoSom_3;
typedef struct {
    void *arquivo, *banco;
    int32_t formato;
    uint8_t canais, desconhecido_0d[3];
    int32_t frequencia;
} uvria_PatchSom_3;
typedef struct uvria_TocadorSom_3 {
    bool ativo;
    uint8_t desconhecido_01[3];
    float volume;
    uint32_t desconhecido_08, repetir;
    uvria_PatchSom_3 *patch;
    uvria_FluxoSom_3 *fluxo;
    uvria_CanalSL_3 *canal;
    struct uvria_TocadorSom_3 **dono;
    int32_t estado;
} uvria_TocadorSom_3;
UVRIA_LAYOUT32(uvria_ObjetoSL_vt_3, interface, 0xc);
UVRIA_LAYOUT32(uvria_MotorSL_vt_3, cria_mistura, 0x1c);
UVRIA_TAMANHO32(uvria_CanalSL_3, 0x20);
UVRIA_LAYOUT32(uvria_PlataformaSom_3, canais, 0xc);
UVRIA_TAMANHO32(uvria_FluxoSom_3, 0x14044);
UVRIA_LAYOUT32(uvria_TocadorSom_3, patch, 0x10);
UVRIA_TAMANHO32(uvria_TocadorSom_3, 0x24);
UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern bool uvria_CXGSAudio_iniciado;
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uint8_t uvria_CXGSAudio_mutex[];
UVRIA_JOGO(dado_00931e30) extern uvria_PlataformaSom_3 uvria_plataforma_audio;
UVRIA_JOGO(dado_00931fbc) extern int16_t uvria_ganhos[150];
UVRIA_JOGO(dado_00891af0) extern uvria_TocadorSom_3 uvria_canais_som[8];
UVRIA_JOGO(dado_00891c10) extern uvria_FluxoSom_3 uvria_audio_fluxos[8];
UVRIA_JOGO(SL_IID_ENGINE) extern const void *const uvria_SL_IID_ENGINE;
UVRIA_JOGO(SL_IID_ENVIRONMENTALREVERB) extern const void *const uvria_SL_IID_ENVIRONMENTALREVERB;
UVRIA_JOGO(slCreateEngine) extern uint32_t uvria_slCreateEngine(uvria_ObjetoSL_3 **saida, uint32_t opcoes, const void *lista, uint32_t interfaces, const void *ids, const uint32_t *exigidos);
UVRIA_JOGO(func_003a39dc) extern void uvria_CXGSAudio_CriaCanal(uvria_CanalSL_3 *canal, uint32_t frequencia_mhz, uint32_t bits);
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *mutex);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *mutex);
UVRIA_JOGO(_ZN9CXGSAudio16PlatformGetVoiceENS_7EFormatEibP21CXGSAudio_SoundPlayer) extern uintptr_t uvria_CXGSAudio_PlatformGetVoice(int32_t formato, int32_t frequencia, bool em_fluxo, uvria_TocadorSom_3 *tocador);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
extern double log10(double);

static const uint32_t uvria_mistura_exige[1] = {0};

static inline void monta_canal(int i, uint32_t frequencia_mhz, uint32_t bits)
{
    uvria_CanalSL_3 *canal = &uvria_plataforma_audio.canais[i];
    canal->nativo = NULL;
    canal->reproducao = NULL;
    uvria_CXGSAudio_CriaCanal(canal, frequencia_mhz, bits);
}

/* _ZN9CXGSAudio12PlatformInitEv @003a36a0
*/
void uvria_CXGSAudio_PlatformInit(void)
{
    if (uvria_CXGSAudio_iniciado) return;
    uvria_PlataformaSom_3 *p = &uvria_plataforma_audio;
    if (!p->motor) {
        uvria_slCreateEngine(&p->motor, 0, NULL, 0, NULL, NULL);
        if (p->motor) {
            p->motor->vt->realizar(p->motor, 0);
            if (p->motor) p->motor->vt->interface(p->motor, uvria_SL_IID_ENGINE, &p->interface);
        }
        const void *ids[1] = {uvria_SL_IID_ENVIRONMENTALREVERB};
        if (p->interface) p->interface->vt->cria_mistura(p->interface, &p->mistura, 1, ids, uvria_mistura_exige);
        if (p->mistura) p->mistura->vt->realizar(p->mistura, 0);
        for (int i = 0; i < 150; i++) {
            float parte = (float)i * 0.01f;
            double db = parte < 0.01f ? -96.0 : log10((double)parte) * 20.0;
            uvria_ganhos[i] = (int16_t)(int32_t)((float)db * 100.0f);
        }
    }
    for (int i = 4; i < 12; i++) monta_canal(i, 22050000, 16);
    for (int i = 0; i < 4; i++) monta_canal(i, 8000000, 8);
    uvria_CXGSAudio_iniciado = true;
}

/* _ZN9CXGSAudio9GetPlayerEPP21CXGSAudio_SoundPlayerP15CXGSAudio_Patch @003a0fe0
*/
uvria_TocadorSom_3 *uvria_CXGSAudio_GetPlayer(uvria_TocadorSom_3 **saida, uvria_PatchSom_3 *patch)
{
    uvria_TocadorSom_3 *tocador = NULL;
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    if (patch && uvria_CXGSAudio_iniciado) {
        for (int i = 0; i < 8 && !tocador; i++)
            if (!uvria_canais_som[i].ativo) tocador = &uvria_canais_som[i];
        if (tocador) {
            uvria_FluxoSom_3 *fluxo = NULL;
            if (patch->arquivo)
                for (int i = 0; i < 8 && !fluxo; i++)
                    if (!uvria_audio_fluxos[i].usado) fluxo = &uvria_audio_fluxos[i];
            tocador->fluxo = fluxo;
            if ((patch->arquivo && !fluxo) || !uvria_CXGSAudio_PlatformGetVoice(patch->formato, patch->frequencia, fluxo != NULL, tocador)) tocador = NULL;
        }
        if (tocador) {
            uvria_FluxoSom_3 *fluxo = tocador->fluxo;
            if (fluxo && !fluxo->usado) {
                if (fluxo->recurso) {
                    uvria_apaga(fluxo->recurso);
                    fluxo->recurso = NULL;
                }
                fluxo->usado = true;
            }
            tocador->patch = patch;
            if (saida) *saida = tocador;
            tocador->dono = saida;
            tocador->ativo = true;
        } else if (saida) {
            *saida = NULL;
        }
    }
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
    return tocador;
}
