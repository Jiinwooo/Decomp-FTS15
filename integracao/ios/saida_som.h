#ifndef UVRIA_SAIDA_SOM
#define UVRIA_SAIDA_SOM
#include "headers/filas.h"
#include <string.h>
// Um produtor no ciclo do jogo e um consumidor de AudioToolbox. O callback
// não aloca memória, não usa locks e não acessa ponteiros do motor.
enum { TAXA=44100,BLOCO=TAXA/60,CAPACIDADE=8192 };
static struct {
    AudioQueueRef fila;
    int16_t pcm[CAPACIDADE];
    unsigned inicio,fim;
    int falhou,desligado,ativo;
    int erro_async;
    unsigned faltas,descartes;
} saida;
static unsigned ocupacao(void){
    unsigned pos=__atomic_load_n(&saida.inicio,__ATOMIC_ACQUIRE);
    return __atomic_load_n(&saida.fim,__ATOMIC_RELAXED)-pos;
}
static void inserir(const int16_t *amostras,unsigned n){
    if(!saida.fila||!saida.ativo)return;
    unsigned fim=__atomic_load_n(&saida.fim,__ATOMIC_RELAXED);
    if(n>CAPACIDADE-ocupacao()){saida.descartes++;return;}
    unsigned i=fim&(CAPACIDADE-1);
    unsigned k=CAPACIDADE-i<n?CAPACIDADE-i:n;
    memcpy(saida.pcm+i,amostras,k*sizeof *amostras);
    if(n>k)memcpy(saida.pcm,amostras+k,(n-k)*sizeof *amostras);
    __atomic_store_n(&saida.fim,fim+n,__ATOMIC_RELEASE);
}
static void consumir(void *ignorado,AudioQueueRef fila,AudioQueueBufferRef b){
    (void)ignorado;
    if(!fila||!b||b->mAudioDataBytesCapacity<2*BLOCO)return;
    unsigned pos=__atomic_load_n(&saida.inicio,__ATOMIC_RELAXED);
    unsigned n=__atomic_load_n(&saida.fim,__ATOMIC_ACQUIRE)-pos;
    if(n>BLOCO)n=BLOCO;
    int16_t *p=b->mAudioData;
    unsigned i=pos&(CAPACIDADE-1),k=CAPACIDADE-i<n?CAPACIDADE-i:n;
    memcpy(p,saida.pcm+i,k*sizeof *p);
    if(n>k)memcpy(p+k,saida.pcm,(n-k)*sizeof *p);
    if(n<BLOCO){
        memset(p+n,0,(BLOCO-n)*sizeof *p);
        __atomic_add_fetch(&saida.faltas,1,__ATOMIC_RELAXED);
    }
    __atomic_store_n(&saida.inicio,pos+n,__ATOMIC_RELEASE);
    b->mAudioDataByteSize=BLOCO*sizeof *p;
    OSStatus r=AudioQueueEnqueueBuffer(fila,b,0,NULL);
    if(r)__atomic_store_n(&saida.erro_async,r,__ATOMIC_RELAXED);
}
static void desligar_saida(void){
    if(saida.fila)AudioQueueDispose(saida.fila,1);
    saida.fila=NULL;saida.ativo=0;
}
static void saida_erro(int codigo){
    desligar_saida();saida.falhou=1;
    uvria_log("Efeitos indisponíveis no aparelho, AudioToolbox %d",codigo);
}
static void ligar_saida(void){
    if(saida.falhou || saida.desligado || saida.ativo)return;
    OSStatus r;
    if(!saida.fila){
        AudioStreamBasicDescription formato={.mSampleRate=TAXA,.mFormatID=kAudioFormatLinearPCM,
            .mFormatFlags=kAudioFormatFlagIsSignedInteger|kAudioFormatFlagIsPacked,
            .mBytesPerPacket=2,.mFramesPerPacket=1,.mBytesPerFrame=2,.mChannelsPerFrame=1,.mBitsPerChannel=16};
        r=AudioQueueNewOutput(&formato,consumir,NULL,NULL,NULL,0,&saida.fila);
        if(r || !saida.fila){saida_erro(r?r:-1);return;}
        for(int i=0;i<3;i++){
            AudioQueueBufferRef b=NULL;
            r=AudioQueueAllocateBuffer(saida.fila,2*BLOCO,&b);
            if(r||!b||b->mAudioDataBytesCapacity<2*BLOCO){saida_erro(r?r:-2);return;}
            b->mAudioDataByteSize=2*BLOCO;
            memset(b->mAudioData,0,2*BLOCO);
            r=AudioQueueEnqueueBuffer(saida.fila,b,0,NULL);
            if(r){saida_erro(r);return;}
        }
        uvria_log("Uvria • AudioToolbox PCM mono • %d Hz",TAXA);
    }
    r=AudioQueueStart(saida.fila,NULL);
    if(r){saida_erro(r);return;}
    saida.ativo=1;
}
static void pausar_saida(void){
    if(saida.fila&&saida.ativo){
        int r=AudioQueuePause(saida.fila);
        if(r)saida_erro(r);
    }
    saida.ativo=0;
}
#endif
