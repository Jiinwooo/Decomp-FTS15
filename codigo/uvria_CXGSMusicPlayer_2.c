#include "uvria_OpenSL.h"
typedef struct uvria_MotorSL_musica uvria_MotorSL_musica;
typedef struct {
    void *cria_led,*cria_vibra;
    uint32_t (*cria_tocador)(uvria_MotorSL_musica *,uvria_ObjetoSL **,const uvria_DadosSL *origem,const uvria_DadosSL *destino,uint32_t total,const void *const *interfaces,const uint32_t *exige);
} uvria_MotorSL_musica_vt;
struct uvria_MotorSL_musica {const uvria_MotorSL_musica_vt *vt;};
typedef struct {uvria_ObjetoSL *mix;uvria_MotorSL_musica *motor;} uvria_PlataformaMusica;
typedef struct uvria_TransporteSL uvria_TransporteSL;
typedef struct {
    void *definir,*consultar,*duracao,*posicao;
    uint32_t (*registrar)(uvria_TransporteSL *,void (*aviso)(const void *,void *,uint32_t),void *dono);
    uint32_t (*eventos)(uvria_TransporteSL *,uint32_t quais);
} uvria_TransporteSL_vt;
struct uvria_TransporteSL {const uvria_TransporteSL_vt *vt;};
typedef struct uvria_BuscaSL uvria_BuscaSL;
typedef struct {void *posicao;uint32_t (*repetir)(uvria_BuscaSL *,uint32_t liga,uint32_t inicio,uint32_t fim);} uvria_BuscaSL_vt;
struct uvria_BuscaSL {const uvria_BuscaSL_vt *vt;};
typedef struct {
    int estado;
    float volume_base;
    uvria_ObjetoSL *nativo;
    uvria_TransporteSL *transporte;
    uvria_BuscaSL *busca;
    void *canais;
    uvria_ControleSom *volume;
} uvria_MusicPlayer_2;
UVRIA_LAYOUT32(uvria_MusicPlayer_2,volume,0x18);
UVRIA_TAMANHO32(uvria_MusicPlayer_2,28);
UVRIA_JOGO(_ZN9CXGSAudio10ms_bIsInitE) extern bool uvria_CXGSAudio_iniciado;
UVRIA_JOGO(_ZN9CXGSAudio9ms_tMutexE) extern uint8_t uvria_CXGSAudio_mutex[];
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
bool uvria_CXGSMusicPlayer_OpenAudioFile(uvria_MusicPlayer_2 *,const char *);
UVRIA_JOGO(_ZN15CXGSMusicPlayer10FreeNativeEv) extern void uvria_CXGSMusicPlayer_FreeNative(uvria_MusicPlayer_2 *);

/* _ZN15CXGSMusicPlayer6CreateEPKc @003a2350
*/
uvria_MusicPlayer_2 *uvria_CXGSMusicPlayer_Create(const char *nome)
{
    uvria_XGSMutex_Lock(uvria_CXGSAudio_mutex);
    uvria_MusicPlayer_2 *p=NULL;
    if(uvria_CXGSAudio_iniciado){
        p=uvria_novo(sizeof *p,0,0);
        p->estado=0;p->volume_base=1;
        p->nativo=NULL;p->transporte=NULL;p->busca=NULL;p->canais=NULL;p->volume=NULL;
        if(!uvria_CXGSMusicPlayer_OpenAudioFile(p,nome)){
            if(p){uvria_CXGSMusicPlayer_FreeNative(p);uvria_apaga(p);}
            p=NULL;
        }
    }
    uvria_XGSMutex_Unlock(uvria_CXGSAudio_mutex);
    return p;
}

UVRIA_JOGO(dado_00931e30) extern uvria_PlataformaMusica uvria_plataforma_audio;
UVRIA_JOGO(g_pXGSFileSystem) extern void *uvria_g_pXGSFileSystem;
UVRIA_JOGO(_ZN22CXGSFileSystem_Android9OpenAssetEPKc) extern void *uvria_CXGSFileSystem_Android_OpenAsset(void *fs,const char *nome);
UVRIA_JOGO(_ZN22CXGSFileSystem_Android10CloseAssetEP6AAsset) extern void uvria_CXGSFileSystem_Android_CloseAsset(void *fs,void *asset);
UVRIA_JOGO(AAsset_openFileDescriptor) extern int uvria_AAsset_openFileDescriptor(void *,intptr_t *inicio,intptr_t *bytes);
UVRIA_JOGO(_Z19musicPlayerCallbackPKPK10SLPlayItf_Pvm) extern void uvria_musicPlayerCallback(const void *origem,void *dono,uint32_t evento);
UVRIA_JOGO(SL_IID_PLAY) extern const void *const uvria_SL_IID_PLAY;
UVRIA_JOGO(SL_IID_SEEK) extern const void *const uvria_SL_IID_SEEK;
UVRIA_JOGO(SL_IID_MUTESOLO) extern const void *const uvria_SL_IID_MUTESOLO;
UVRIA_JOGO(SL_IID_VOLUME) extern const void *const uvria_SL_IID_VOLUME;

/* _ZN15CXGSMusicPlayer13OpenAudioFileEPKc @003a4674 : a música sai direto do APK, pelo descritor do arquivo
*/
bool uvria_CXGSMusicPlayer_OpenAudioFile(uvria_MusicPlayer_2 *este,const char *nome)
{
    void *fs=uvria_g_pXGSFileSystem;
    void *asset=uvria_CXGSFileSystem_Android_OpenAsset(fs,nome);
    if(!asset)return false;
    intptr_t inicio=0,bytes=0;
    int fd=uvria_AAsset_openFileDescriptor(asset,&inicio,&bytes);
    uvria_CXGSFileSystem_Android_CloseAsset(fs,asset);
    uvria_ArquivoSL arquivo={0x800007bc,fd,inicio,bytes};
    uvria_MimeSL formato={1,NULL,1};
    uvria_SaidaSL saida={4,uvria_plataforma_audio.mix};
    uvria_DadosSL origem={&arquivo,&formato},destino={&saida,NULL};
    const void *interfaces[3]={uvria_SL_IID_SEEK,uvria_SL_IID_MUTESOLO,uvria_SL_IID_VOLUME};
    static const uint32_t exige[3]={1,1,1};
    uvria_MotorSL_musica *motor=uvria_plataforma_audio.motor;
    if(motor&&motor->vt->cria_tocador(motor,&este->nativo,&origem,&destino,3,interfaces,exige)!=0){este->nativo=NULL;return false;}
    if(este->nativo)este->nativo->vt->realizar(este->nativo,0);
    if(este->nativo)este->nativo->vt->interface(este->nativo,uvria_SL_IID_PLAY,&este->transporte);
    if(este->transporte){
        este->transporte->vt->registrar(este->transporte,uvria_musicPlayerCallback,este);
        este->transporte->vt->eventos(este->transporte,1);
    }
    if(este->nativo){
        este->nativo->vt->interface(este->nativo,interfaces[0],&este->busca);
        este->nativo->vt->interface(este->nativo,interfaces[1],&este->canais);
        este->nativo->vt->interface(este->nativo,interfaces[2],&este->volume);
    }
    if(este->busca)este->busca->vt->repetir(este->busca,0,0,UINT32_MAX);
    return true;
}
