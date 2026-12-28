/* Música dos menus: troca de faixa, pausa para a música do aparelho e hino. */
#include "uvria_fts15_tipos.h"

typedef struct { uint8_t desconhecido_0[0x8abe + UVRIA_PONTEIROS(93)]; bool comecou; } uvria_Jogo_da_musica_15;
typedef struct { uint8_t desconhecido_0[0x8c40 + UVRIA_PONTEIROS(6)]; int32_t volume_da_musica; } uvria_Perfil_da_musica_15;
enum { MUSICA_TOCANDO = 1, MUSICA_PAUSADA = 2 };

UVRIA_JOGO(SNDGEN_bInitialised) extern bool uvria_SNDGEN_bInitialised;
UVRIA_JOGO(SNDGEN_fVolume) extern float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(SNDFE_Music_bShouldPlay) extern bool uvria_SNDFE_Music_bShouldPlay;
UVRIA_JOGO(SNDFE_Music_bLoadedMusicList) extern bool uvria_SNDFE_Music_bLoadedMusicList;
UVRIA_JOGO(SNDFE_Music_bAnthemTriggered) extern bool uvria_SNDFE_Music_bAnthemTriggered;
UVRIA_JOGO(SNDFE_Music_eMode) extern int32_t uvria_SNDFE_Music_eMode;
UVRIA_JOGO(SNDFE_Music_iCurrentPlaying) extern int32_t uvria_SNDFE_Music_iCurrentPlaying;
UVRIA_JOGO(SNDFE_Music_iPlaylistCount) extern int32_t uvria_SNDFE_Music_iPlaylistCount;
UVRIA_JOGO(SNDFE_Music_pSource) extern void *uvria_SNDFE_Music_pSource;
UVRIA_JOGO(SNDFE_Music_spFileNames) extern char **uvria_SNDFE_Music_spFileNames;
UVRIA_JOGO(SNDFE_Music_spPlaylist_Anthems) extern char uvria_SNDFE_Music_spPlaylist_Anthems[256];
UVRIA_JOGO(_ZN14CFEMusicPlayer14m_bChangeTrackE) extern bool uvria_CFEMusicPlayer_trocar;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_da_musica_15 uvria_MP_cMyProfile;
UVRIA_JOGO(tGame) extern uvria_Jogo_da_musica_15 uvria_tGame;
UVRIA_JOGO(_ZN15CXGSMusicPlayer4StopEb) extern void uvria_CXGSMusicPlayer_Stop(void *este, bool imediato);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *dados);
UVRIA_JOGO(_ZN15CXGSMusicPlayerD1Ev) extern void *uvria_CXGSMusicPlayer_destroi(void *este);
UVRIA_JOGO(_ZN15CXGSMusicPlayer6CreateEPKc) extern void *uvria_CXGSMusicPlayer_Create(const char *nome);
UVRIA_JOGO(_ZN15CXGSMusicPlayer9SetVolumeEf) extern void uvria_CXGSMusicPlayer_SetVolume(void *este, float volume);
UVRIA_JOGO(_ZN15CXGSMusicPlayer4PlayEv) extern void uvria_CXGSMusicPlayer_Play(void *este);
UVRIA_JOGO(_ZN15CXGSMusicPlayer19GetUserMusicPlayingEv) extern bool uvria_CXGSMusicPlayer_GetUserMusicPlaying(void);
UVRIA_JOGO(_ZN15CXGSMusicPlayer8GetStateEv) extern int uvria_CXGSMusicPlayer_GetState(void *este);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);

static void solta_musica(void)
{
    if (!uvria_SNDFE_Music_pSource) return;
    uvria_CXGSMusicPlayer_Stop(uvria_SNDFE_Music_pSource, 0);
    if (uvria_SNDFE_Music_pSource) uvria_apaga(uvria_CXGSMusicPlayer_destroi(uvria_SNDFE_Music_pSource));
    uvria_SNDFE_Music_pSource = NULL;
}

static int32_t faixa_seguinte(void)
{
    return (int32_t)((uint32_t)(uvria_SNDFE_Music_iCurrentPlaying + 1) % (uint32_t)uvria_SNDFE_Music_iPlaylistCount);
}

/* tenta as faixas em roda até uma abrir; se nenhuma abrir, desiste da música */
static void toca_proxima(void)
{
    const int32_t primeira = uvria_SNDFE_Music_iCurrentPlaying < 0 ? 0 : faixa_seguinte();
    uvria_SNDFE_Music_iCurrentPlaying = primeira;
    while (!uvria_SNDFE_Music_pSource) {
        uvria_SNDFE_Music_pSource = uvria_CXGSMusicPlayer_Create(uvria_SNDFE_Music_spFileNames[uvria_SNDFE_Music_iCurrentPlaying]);
        if (uvria_SNDFE_Music_pSource) break;
        uvria_SNDFE_Music_iCurrentPlaying = faixa_seguinte();
        if (uvria_SNDFE_Music_iCurrentPlaying == primeira) {
            uvria_SNDFE_Music_bShouldPlay = false;
            return;
        }
    }
    uvria_CXGSMusicPlayer_SetVolume(uvria_SNDFE_Music_pSource, uvria_SNDGEN_fVolume[0]);
    uvria_CXGSMusicPlayer_Play(uvria_SNDFE_Music_pSource);
    uvria_CFEMusicPlayer_trocar = true;
}

/* _Z19SNDFE_Music_Processv @00362360

 * ret(uvria_CXGSMusicPlayer_GetState)=0,0,3,1,2 uvria_SNDFE_Music_eMode=0,0,0,1 ret(uvria_CReplay_Playing)=0,0,0,1 uvria_SNDFE_Music_iCurrentPlaying=-1..3 uvria_SNDFE_Music_iPlaylistCount=1..4 uvria_SNDFE_Music_spFileNames=! ret(uvria_CXGSMusicPlayer_Create)=0,1 */
void uvria_SNDFE_Music_Process(void)
{
    if (!uvria_SNDGEN_bInitialised || !uvria_SNDFE_Music_bShouldPlay || !uvria_SNDFE_Music_bLoadedMusicList) return;
    if (uvria_CXGSMusicPlayer_GetUserMusicPlaying()) {      /* a pessoa está ouvindo a música dela */
        solta_musica();
        return;
    }
    if (uvria_SNDFE_Music_pSource) {
        if (uvria_CXGSMusicPlayer_GetState(uvria_SNDFE_Music_pSource) == MUSICA_TOCANDO || uvria_CXGSMusicPlayer_GetState(uvria_SNDFE_Music_pSource) == MUSICA_PAUSADA) return;
        solta_musica();
    }
    if (!uvria_SNDFE_Music_eMode && !uvria_CReplay_Playing() && (!uvria_tGame.comecou || uvria_CGameLoop_IsPaused())) {
        toca_proxima();
        return;
    }
    if (!uvria_SNDFE_Music_bAnthemTriggered) return;
    uvria_SNDFE_Music_pSource = uvria_CXGSMusicPlayer_Create(uvria_SNDFE_Music_spPlaylist_Anthems);
    uvria_SNDFE_Music_bAnthemTriggered = false;
    if (!uvria_SNDFE_Music_pSource) return;
    uvria_CXGSMusicPlayer_SetVolume(uvria_SNDFE_Music_pSource, (float)uvria_MP_cMyProfile.volume_da_musica * 0.15f);
    uvria_CXGSMusicPlayer_Play(uvria_SNDFE_Music_pSource);
}
