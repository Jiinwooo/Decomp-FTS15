#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "identidade.h"
extern const char uvria_identidade_motor[];
#include <stdarg.h>
#include <dirent.h>
#include <pthread.h>
#include <jni.h>
#include "ponte.h"
#if UVRIA_NORMAL
int uvria_largura=1280;
#endif
#if UVRIA_CONTATOS
float uvria_rodape_ios=0.f;
#endif

static const char *pasta_save, *caminho_obb;
static FILE *diario;
void uvria_log(const char *msg,...){
    if(!diario)return;
    va_list v;va_start(v,msg);
    vfprintf(diario,msg,v);va_end(v);
    fputc('\n',diario);fflush(diario);
}
int __android_log_print(int nivel,const char *tag,const char *msg,...){
    if(nivel<5)return 0;
    char s[512];va_list v;va_start(v,msg);
    vsnprintf(s,sizeof s,msg,v);va_end(v);
    uvria_log("%.60s %s",tag,s);return 0;
}
#define REG(...) ((void)0)
#define PCS
#include "interface.inc"
#if UVRIA_EFEITOS
void uvria_silenciar(int sem_som){saida.desligado=sem_som;}
#endif
const void *uvria_SL_IID_ENGINE=ids[0],*uvria_SL_IID_BUFFERQUEUE=ids[1],*uvria_SL_IID_PLAY=ids[2];
const void *uvria_SL_IID_SEEK=ids[4],*uvria_SL_IID_ENVIRONMENTALREVERB=ids[5],*uvria_SL_IID_EFFECTSEND=ids[4];
const void *uvria_SL_IID_MUTESOLO=ids[4],*uvria_SL_IID_VOLUME=ids[3];
int uvria_slCreateEngine(void **motor){return b_slCreateEngine(motor);}

extern void uvria_arranque(void);
extern int uvria_recursos(const char *,const char *,int);
extern void uvria_Java_getJNIEnv(void *,void *,void *);
extern void uvria_Java_setDeviceModel(void *,void *,void *);
extern void uvria_Java_setExpansionRequired(void *,void *,int);
extern void uvria_Java_JNI_getAssetManager(void *,void *,void *);
extern void uvria_Java_setExternalFilesDir(void *,void *,void *);
extern void uvria_Java_setExpansionPath(void *,void *,void *);
extern void uvria_Java_setExpansionProgress(void *,void *,int);
extern void uvria_Java_SetScreen(void *,void *,int,int);
extern void uvria_Java_SetScreenSize(void *,void *,float);
extern void uvria_Java_AddTouch(void *,void *,float,float,int);
extern void uvria_Java_appPaused(void *,void *);
extern void uvria_Java_appResumed(void *,void *);
extern void uvria_Java_appDestroyed(void *,void *);
extern void uvria_Java_backButtonPressed(void *,void *);
extern void uvria_Java_step(void *,void *);
static char expansao[1024],pasta[1024];
static int iniciado,ativo;
static unsigned quadro;
int uvria_abrir(const char *bundle,const char *destino,unsigned tela,int teste){
    if(iniciado)return -1;
    if(strlcpy(pasta,destino,sizeof pasta)>=sizeof pasta)return -2;
    if(snprintf(expansao,sizeof expansao,"%s/expansao.zip",bundle)>=(int)sizeof expansao)return -3;
    pasta_save=pasta;caminho_obb=expansao;
    int r=uvria_recursos(bundle,pasta,teste);
    if(r)return r;
    char log[1060];snprintf(log,sizeof log,"%s/uvria.log",pasta);
#if UVRIA_CONTATOS
    char anterior[1060];snprintf(anterior,sizeof anterior,"%s/uvria-anterior.log",pasta);
#if UVRIA_HISTORICO
    char penultimo[1060];snprintf(penultimo,sizeof penultimo,"%s/uvria-anterior-2.log",pasta);
    (void)rename(anterior,penultimo);
#endif
    (void)rename(log,anterior);
#endif
    diario=fopen(log,"wb");
    uvria_log("%s • arm64 • perfil %d • alvo %u",uvria_identidade_motor,teste,tela);
    uvria_log("Resolução do motor %d x %d • pasta %s",LARGURA,ALTURA,pasta);
#if UVRIA_CONTATOS
    uvria_log("Uvria • modos locais • 2 contatos • margem do rodapé %.0f",uvria_rodape_ios);
#endif
    if(pthread_mutex_init(&trava_som,NULL))return -4;
    uvria_destino(tela);
    uvria_arranque();
    prepara_java();
    nat_expansao=uvria_Java_setExpansionPath;
    void *e=&env_;
    Obj *ctx=novo_obj(2,"contexto");
    uvria_Java_getJNIEnv(e,NULL,ctx);
    uvria_Java_setDeviceModel(e,NULL,novo_obj(3,"iPhone"));
    uvria_Java_setExpansionRequired(e,NULL,1);
    uvria_Java_JNI_getAssetManager(e,NULL,ctx);
    uvria_Java_setExternalFilesDir(e,NULL,novo_obj(3,pasta));
    uvria_Java_setExpansionPath(e,NULL,novo_obj(3,expansao));
    uvria_Java_setExpansionProgress(e,NULL,100);
    uvria_Java_SetScreen(e,NULL,LARGURA,ALTURA);
    uvria_Java_SetScreenSize(e,NULL,5.5f);
    iniciado=1;uvria_ativo(1);
    uvria_log("Início da simulação");
    return 0;
}
void uvria_quadro(void){
    if(!iniciado||!ativo)return;
    uvria_video_inicio();
    uvria_Java_step(&env_,NULL);
    anda_som();
    uvria_video_fim();
#if UVRIA_EFEITOS
    if((quadro+1)%300==0||quadro==59)diagnostico_som();
#endif
    if(++quadro<=3 || quadro%300==0)uvria_log("Quadro %u",quadro);
}
void uvria_toque(float x,float y,int acao){
    if(!iniciado||!ativo||x<0||y<0||x>=LARGURA||y>=ALTURA||acao<0||acao>(UVRIA_CONTATOS?7:3))return;
    uvria_Java_AddTouch(&env_,NULL,x,y,acao);
}
void uvria_voltar(void){if(iniciado&&ativo)uvria_Java_backButtonPressed(&env_,NULL);}
void uvria_ativo(int a){
    if(!iniciado||a==ativo)return;
    ativo=a;
    if(ativo)uvria_Java_appResumed(&env_,NULL);else uvria_Java_appPaused(&env_,NULL);
#if UVRIA_EFEITOS
    if(!ativo)pausar_saida();else if(saida.fila)ligar_saida();
#endif
    uvria_log("Ativo %d no quadro %u",ativo,quadro);
}
// A única chamada de uvria_exit ocorre após Soccer_Kill e CXGSMem_Shutdown.
// No iOS, o callback deve voltar ao UIKit para concluir o encerramento.
void uvria_exit(int codigo){uvria_log("Motor encerrado com código %d",codigo);}
void uvria_fechar(void){
    if(!iniciado)return;
    uvria_Java_appDestroyed(&env_,NULL);
#if UVRIA_EFEITOS
    finalizar_som();
#endif
    uvria_log("Fim no quadro %u",quadro);
    if(diario)fclose(diario);
    diario=NULL;iniciado=ativo=0;
}
