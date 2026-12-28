/* Som da partida: torcida, narração, chuva, treino e efeitos avulsos. */
#include "uvria_Partida_12.h"

typedef struct { uint8_t desconhecido_0[32 + UVRIA_PONTEIROS(4)]; int estado; } uvria_CanalSom_12;
typedef struct { int trecho, prioridade; } uvria_Fala_12;
typedef struct { int ultima_reacao; uvria_Fala_12 fila[3]; int total, prioridade_atual; } uvria_FilaSom_12;
typedef struct uvria_BancoSom_12 uvria_BancoSom_12;
typedef struct uvria_EfeitoSom_12 uvria_EfeitoSom_12;
typedef struct { uint8_t desconhecido_0[0x8c3c + UVRIA_PONTEIROS(6)]; int32_t volume_treino; } uvria_PerfilSom_12;

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_Preparo_12 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(MP_cMyProfile) extern uvria_PerfilSom_12 uvria_MP_cMyProfile;
UVRIA_JOGO(GSND_tInfo) extern uvria_FilaSom_12 uvria_GSND_info;
UVRIA_JOGO(SNDGEN_fVolume) extern float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(SNDGEN_pPatchBank) extern uvria_BancoSom_12 *uvria_SNDGEN_pPatchBank;
UVRIA_JOGO(SNDGEN_bInitialised) extern uint8_t uvria_SNDGEN_bInitialised;
UVRIA_JOGO(SNDGAME_bInitialised) extern uint8_t uvria_SNDGAME_bInitialised;
UVRIA_JOGO(SNDGAME_bCommentaryEnabled) extern uint8_t uvria_SNDGAME_bCommentaryEnabled;
UVRIA_JOGO(SNDGAME_iSfxBeingPlayed) extern int uvria_SNDGAME_efeitos;
UVRIA_JOGO(SNDGAME_iCommSincePlayed) extern int uvria_SNDGAME_iCommSincePlayed;
UVRIA_JOGO(SNDGAME_pCommentaryBank) extern uvria_BancoSom_12 *uvria_SNDGAME_pCommentaryBank;
UVRIA_JOGO(SNDGAME_Crowd_fVolume) extern float uvria_SNDGAME_Crowd_fVolume;
UVRIA_JOGO(SNDGAME_Crowd_fVolumeTarget) extern float uvria_SNDGAME_Crowd_fVolumeTarget;
UVRIA_JOGO(SNDGAME_Anticipate_fVolume) extern float uvria_SNDGAME_Anticipate_fVolume;
UVRIA_JOGO(SNDGAME_Anticipate_fVolumeTarget) extern float uvria_SNDGAME_Anticipate_fVolumeTarget;
UVRIA_JOGO(SNDGAME_Crowd_pSourceIDs) extern uvria_CanalSom_12 *uvria_SNDGAME_Crowd_pSourceIDs;
UVRIA_JOGO(SNDGAME_Anticipate_pSource) extern uvria_CanalSom_12 *uvria_SNDGAME_Anticipate_pSource;
UVRIA_JOGO(SNDGAME_Commentary_pSource) extern uvria_CanalSom_12 *uvria_SNDGAME_Commentary_pSource;
UVRIA_JOGO(SNDGAME_pRainSound) extern uvria_CanalSom_12 *uvria_SNDGAME_pRainSound;
UVRIA_JOGO(SNDGAME_pTrainingSound) extern uvria_CanalSom_12 *uvria_SNDGAME_pTrainingSound;
UVRIA_JOGO(_ZN14CXGSAudio_Bank8GetPatchEj) extern uvria_EfeitoSom_12 *uvria_CXGSAudio_Bank_GetPatch(uvria_BancoSom_12 *este, unsigned indice);
UVRIA_JOGO(_ZN9CXGSAudio9GetPlayerEPP21CXGSAudio_SoundPlayerP15CXGSAudio_Patch) extern uvria_CanalSom_12 *uvria_CXGSAudio_GetPlayer(uvria_CanalSom_12 **destino, uvria_EfeitoSom_12 *efeito);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv) extern void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_CanalSom_12 *este);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer4PlayEfb) extern void uvria_CXGSAudio_SoundPlayer_Play(uvria_CanalSom_12 *este, float volume, bool repetir);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer9SetVolumeEf) extern void uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_CanalSom_12 *este, float volume);
UVRIA_JOGO(_Z27XMATH_InterpolateClampFloatfffff) extern float uvria_XMATH_InterpolateClampFloat(float x, float a, float b, float minimo, float maximo);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a, const uvria_TPoint *b);
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;

enum { UVRIA_MODO_TREINO_12 = 7, UVRIA_MODO_SEM_FALA_12 = 12, UVRIA_SOM_TORCIDA_12 = 0x18, UVRIA_SOM_SUSPENSE_12 = 0x19, UVRIA_SOM_CHUVA_12 = 0x23, UVRIA_SOM_TREINO_12 = 0x2e };
enum { UVRIA_VOLUME_FALA_12 = 1, UVRIA_VOLUME_EFEITO_12 = 2 };

/* _Z18SNDGAME_Crowd_Initv @00363298
 * Liga o fundo da torcida e o som de suspense, este ainda mudo. No treino não há torcida.
*/
void uvria_SNDGAME_Crowd_Init(void)
{
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO_12)
        return;
    uvria_SNDGAME_Crowd_fVolume = uvria_SNDGAME_Crowd_fVolumeTarget = 0.4f;
    if (uvria_SNDGAME_Crowd_pSourceIDs)
        uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_SNDGAME_Crowd_pSourceIDs);
    uvria_SNDGAME_Crowd_pSourceIDs = NULL;
    uvria_CXGSAudio_GetPlayer(&uvria_SNDGAME_Crowd_pSourceIDs, uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGEN_pPatchBank, UVRIA_SOM_TORCIDA_12));
    if (uvria_SNDGAME_Crowd_pSourceIDs)
        uvria_CXGSAudio_SoundPlayer_Play(uvria_SNDGAME_Crowd_pSourceIDs, 0.4f, true);
    uvria_SNDGAME_Anticipate_fVolume = uvria_SNDGAME_Anticipate_fVolumeTarget = 0.4f;
    uvria_CXGSAudio_GetPlayer(&uvria_SNDGAME_Anticipate_pSource, uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGEN_pPatchBank, UVRIA_SOM_SUSPENSE_12));
    if (uvria_SNDGAME_Anticipate_pSource)
        uvria_CXGSAudio_SoundPlayer_Play(uvria_SNDGAME_Anticipate_pSource, 0.0f, true);
}

/* Efeito que segue o anterior: meio volume, volume cheio, fração ou mudo. */
static float uvria_volume_prolongado(int efeito, float volume)
{
    switch (efeito) {
    case 11: case 12: case 13: case 14: case 15: case 16: case 29:
        return 0.5f;
    case 20: case 21: case 22: case 23: case 26: case 27: case 30:
        return volume;
    case 28: case 31: case 32:
        return volume * 0.1f;
    case 33: case 34:
        return volume * 0.3f;
    default:
        return 0.0f;
    }
}

/* Efeito avulso: os toques na bola soam conforme a força, os outros têm volume fixo. */
static float uvria_volume_avulso(int efeito, float rapidez, float volume)
{
    switch (efeito) {
    case 10: {
        const int mudanca = uvria_cBall.velocidade.z - uvria_cBall.velocidade_anterior.z;
        return uvria_XMATH_InterpolateClampFloat((float)(mudanca < 0 ? -mudanca : mudanca), 0.0f, 10680.0f, 0.0f, volume);
    }
    case 11: case 12: case 29:
        return uvria_XMATH_InterpolateClampFloat(rapidez, 0.0f, 18690.0f, 0.0f, volume);
    case 13: case 14: case 15: case 16:
        return uvria_XMATH_InterpolateClampFloat(rapidez, 0.0f, 10680.0f, 0.0f, volume);
    case 21:
        return uvria_XMATH_InterpolateClampFloat(rapidez, 0.0f, 13350.0f, 0.0f, volume);
    case 26: case 27: case 30:
        return uvria_XMATH_InterpolateClampFloat(rapidez, 0.0f, 16020.0f, 0.0f, volume);
    case 28: case 31: case 32:
        return volume * 0.1f;
    case 33: case 34:
        return volume * 0.3f;
    default:
        return volume;
    }
}

/* _Z15SNDGAME_PlaySFXib @00364d50
 * Toca um efeito da partida; a força vem da rapidez da bola ou do quanto ela mudou de velocidade.
*/
void uvria_SNDGAME_PlaySFX(int efeito, bool prolonga)
{
    if (!uvria_SNDGEN_bInitialised)
        return;
    const float volume = uvria_SNDGEN_fVolume[UVRIA_VOLUME_EFEITO_12];
    const int plana = uvria_cBall.rapidez_plana;
    const int mudanca = uvria_XMATH_Distance((const uvria_TPoint *)&uvria_cBall.velocidade, (const uvria_TPoint *)&uvria_cBall.velocidade_anterior);
    const float rapidez = (float)(plana > mudanca ? plana : mudanca);
    const float final = prolonga ? uvria_volume_prolongado(efeito, volume) : uvria_volume_avulso(efeito, rapidez, volume);
    uvria_CanalSom_12 *canal = uvria_CXGSAudio_GetPlayer(NULL, uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGEN_pPatchBank, (unsigned)efeito));
    if (canal)
        uvria_CXGSAudio_SoundPlayer_Play(canal, final, false);
}

/* Som de fundo contínuo: ajusta o volume do que já toca ou começa um novo. */
static void uvria_liga_fundo(uvria_CanalSom_12 **canal, unsigned som, float volume)
{
    if (!*canal) {
        uvria_CXGSAudio_GetPlayer(canal, uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGEN_pPatchBank, som));
        if (!*canal)
            return;
        uvria_CXGSAudio_SoundPlayer_Play(*canal, volume, true);
    }
    uvria_CXGSAudio_SoundPlayer_SetVolume(*canal, volume);
}

/* _Z12SNDGAME_Initv @00362f74
 * Prepara o som da partida: fila de falas vazia, narração conforme o modo, torcida, chuva e fundo do treino.
*/
void uvria_SNDGAME_Init(void)
{
    uvria_GSND_info = (uvria_FilaSom_12){0};
    uvria_SNDGAME_bCommentaryEnabled = 1;
    const int modo = uvria_CMatchSetup_ms_tInfo.modo;
    if (modo == UVRIA_MODO_SEM_FALA_12 || (modo == UVRIA_MODO_TREINO_12 && uvria_CMatchSetup_ms_tInfo.tipo_jogo != 6))
        uvria_SNDGAME_bCommentaryEnabled = 0;
    uvria_SNDGAME_Crowd_Init();
    if (uvria_CMatchSetup_ms_tInfo.clima == 1)
        uvria_liga_fundo(&uvria_SNDGAME_pRainSound, UVRIA_SOM_CHUVA_12, uvria_SNDGEN_fVolume[UVRIA_VOLUME_EFEITO_12] * 0.2f);
    if (uvria_CMatchSetup_ms_tInfo.modo == UVRIA_MODO_TREINO_12)
        uvria_liga_fundo(&uvria_SNDGAME_pTrainingSound, UVRIA_SOM_TREINO_12, (float)uvria_MP_cMyProfile.volume_treino * 0.1f);
    uvria_SNDGAME_bInitialised = 1;
    uvria_SNDGAME_efeitos = 0;
}

static void uvria_cala_narrador(void)
{
    uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_SNDGAME_Commentary_pSource);
    uvria_SNDGAME_Commentary_pSource = NULL;
}

/* _Z26SNDGAME_Commentary_Processv @0036349c
 * Narração: solta a fala esquecida, deixa a mais importante terminar e passa para a próxima da fila.
*/
void uvria_SNDGAME_Commentary_Process(void)
{
    if (!uvria_SNDGAME_bCommentaryEnabled)
        return;
    if (++uvria_SNDGAME_iCommSincePlayed == 0x4b0 && uvria_SNDGAME_Commentary_pSource && uvria_SNDGAME_Commentary_pSource->estado == 1)
        uvria_cala_narrador();
    if (uvria_GSND_info.total < 1)
        return;
    if (uvria_SNDGAME_Commentary_pSource) {
        if (uvria_SNDGAME_Commentary_pSource->estado == 1 && uvria_GSND_info.fila[0].prioridade <= uvria_GSND_info.prioridade_atual) {
            const float altura = uvria_XMATH_InterpolateClampFloat(uvria_SNDGAME_Crowd_fVolume, 0.4f, 0.8f, 0.85f, 1.0f);
            uvria_CXGSAudio_SoundPlayer_SetVolume(uvria_SNDGAME_Commentary_pSource, altura * uvria_SNDGEN_fVolume[UVRIA_VOLUME_FALA_12]);
            return;
        }
        uvria_cala_narrador();
    }
    const int trecho = uvria_GSND_info.fila[0].trecho;
    uvria_GSND_info.prioridade_atual = uvria_GSND_info.fila[0].prioridade;
    for (int i = 1; i < uvria_GSND_info.total; i++)
        uvria_GSND_info.fila[i - 1] = uvria_GSND_info.fila[i];
    uvria_GSND_info.total--;
    const float altura = uvria_XMATH_InterpolateClampFloat(uvria_SNDGAME_Anticipate_fVolumeTarget, 0.0f, 0.8f, 0.85f, 1.0f);
    uvria_CXGSAudio_GetPlayer(&uvria_SNDGAME_Commentary_pSource, uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGAME_pCommentaryBank, (unsigned)trecho));
    if (uvria_SNDGAME_Commentary_pSource) {
        uvria_CXGSAudio_SoundPlayer_Play(uvria_SNDGAME_Commentary_pSource, altura * uvria_SNDGEN_fVolume[UVRIA_VOLUME_FALA_12], false);
        uvria_SNDGAME_iCommSincePlayed = 0;
    }
}
