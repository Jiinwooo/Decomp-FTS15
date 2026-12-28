#ifndef UVRIA_SOM
#define UVRIA_SOM
// Adaptador de filas PCM da Uvria para AudioToolbox. As notificações de fim
// voltam ao motor no passo do jogo, nunca no thread de saída de áudio.
#include "saida_som.h"
#include <math.h>
enum { S_MOTOR_OBJ, S_MOTOR, S_MIX_OBJ, S_TOCA_OBJ, S_TOCA, S_FILA, S_VOLUME, S_OUTRO, NUM_TIPOS };
enum { MAX_OBJ=20, MAX_BLOCOS=4, MAX_BYTES_BLOCO=4194304 };
typedef struct { uint8_t *pcm; uint32_t n; } Bloco;
typedef struct { void **vt; } Interface;
typedef struct {
    Interface obj,motor,toca,fila,volume,outro;
    unsigned usado,ativo,frequencia,bits;
    int ganho;
    Bloco blocos[MAX_BLOCOS];
    uint32_t primeiro,quantidade,contador;
    uint64_t pos;
    void (*volta)(void *,void *);
    void *ctx;
} Conj;
typedef struct { uint32_t tipo,canais,milhertz,bits,guardados,alto_falantes,ordem; } Formato;
typedef struct { const uint32_t *lugar; const Formato *formato; } Entrada;
static char ids[8][16];
static void *tabela_som[NUM_TIPOS][32];
static pthread_mutex_t trava_som;
static Conj grupos[MAX_OBJ];
static struct {unsigned canais,registrados,blocos8,blocos16,concluidos,com_sinal,recortes,descartados,pico;} som_ind;
#define DONO(p,n) ((Conj *)((char *)(p)-offsetof(Conj,n)))
#define TRAVAR() pthread_mutex_lock(&trava_som)
#define SOLTAR() pthread_mutex_unlock(&trava_som)
static int sl_ok(void){return 0;}
static void limpar_blocos(Conj *c){
    for(int j=0;j<MAX_BLOCOS;j++){free(c->blocos[j].pcm);c->blocos[j]=(Bloco){0};}
    c->quantidade=0;c->primeiro=0;c->pos=0;
}
static int sl_novo(int tipo,void **r,unsigned taxa,unsigned bits){
    *r=NULL;
    TRAVAR();
    for(int i=0;i<MAX_OBJ;i++)if(!grupos[i].usado){
        Conj *c=grupos+i;
        *c=(Conj){.obj={tabela_som[tipo]},.motor={tabela_som[S_MOTOR]},.toca={tabela_som[S_TOCA]},
            .fila={tabela_som[S_FILA]},.volume={tabela_som[S_VOLUME]},.outro={tabela_som[S_OUTRO]},
            .usado=1,.frequencia=taxa,.bits=bits,.ganho=32768};
        *r=c;if(taxa)som_ind.canais++;
        SOLTAR();return 0;
    }
    SOLTAR();return 3;
}
static int sl_interface(Conj *c,const void *id,void **r){
    *r=id==ids[0]?&c->motor:id==ids[1]?&c->fila:id==ids[2]?&c->toca:id==ids[3]?&c->volume:&c->outro;
    return 0;
}
static int sl_obj_estado(Conj *c,unsigned *estado){(void)c;*estado=2;return 0;}
static void sl_destroi(Conj *c){TRAVAR();limpar_blocos(c);*c=(Conj){0};SOLTAR();}
static int sl_cria_tocador(void *p,void **r,const Entrada *e,const void *destino,unsigned n,const void *itf,const void *obrig){
    (void)p;(void)destino;(void)n;(void)itf;(void)obrig;
    *r=NULL;
    if(!e||!e->lugar||e->lugar[0]!=0x800007bd||!e->formato)return 10;
    const Formato *f=e->formato;
    if(f->tipo!=2||f->canais!=1||f->ordem!=2||f->bits!=f->guardados||(f->bits!=8&&f->bits!=16))return 10;
    unsigned taxa=f->milhertz/1000;
    if(taxa<4000||taxa>96000)return 10;
    return sl_novo(S_TOCA_OBJ,r,taxa,f->bits);
}
static int sl_cria_mix(void *s,void **r,unsigned n,const void *i,const void *q){
    (void)s;(void)n;(void)i;(void)q;return sl_novo(S_MIX_OBJ,r,0,0);
}
static int sl_toca(Interface *s,unsigned estado){
    Conj *c=DONO(s,toca);TRAVAR();c->ativo=estado==3;SOLTAR();return 0;
}
static int sl_estado(Interface *s,unsigned *v){Conj *c=DONO(s,toca);TRAVAR();*v=c->ativo?3:1;SOLTAR();return 0;}
static int sl_zero(Interface *s,unsigned *v){(void)s;if(v)*v=0;return 0;}
static int sl_volume(Interface *s,int mb){
    // Milibéis relativos ao nível de referência do canal.
    int ganho=mb<=-9000?0:(mb>=0?32768:(int)(32768.0*pow(10.0,(double)mb/2000.0)+0.5));
    Conj *c=DONO(s,volume);TRAVAR();c->ganho=ganho;SOLTAR();return 0;
}
static int sl_consulta(Interface *s,unsigned *v){
    Conj *c=DONO(s,fila);TRAVAR();v[0]=c->quantidade;v[1]=c->contador;SOLTAR();return 0;
}
static int sl_limpa(Interface *s){Conj *c=DONO(s,fila);TRAVAR();limpar_blocos(c);SOLTAR();return 0;}
static int sl_volta(Interface *s,void (*notifica)(void *,void *),void *ctx){
    Conj *c=DONO(s,fila);TRAVAR();c->volta=notifica;c->ctx=ctx;som_ind.registrados++;SOLTAR();return 0;
}
static int sl_poe(Interface *s,const void *p,unsigned bytes){
    Conj *c=DONO(s,fila);
    if(!p||!bytes||bytes>MAX_BYTES_BLOCO)return 2;
    TRAVAR();
    if(!c->bits||c->quantidade>=MAX_BLOCOS){som_ind.descartados++;SOLTAR();return 7;}
    unsigned n=bytes/(c->bits/8);
    if(!n){SOLTAR();return 2;}
    uint8_t *copia=malloc(bytes);
    if(!copia){SOLTAR();return 3;}
    memcpy(copia,p,bytes);
    unsigned indice=(c->primeiro+c->quantidade)%MAX_BLOCOS;
    c->blocos[indice]=(Bloco){copia,n};c->quantidade++;
    if(c->bits==8)som_ind.blocos8++;else som_ind.blocos16++;
    SOLTAR();return 0;
}
static int b_slCreateEngine(void **r,...){
    for(int i=0;i<NUM_TIPOS;i++)for(int j=0;j<32;j++)tabela_som[i][j]=sl_ok;
    int obj[]={S_MOTOR_OBJ,S_MIX_OBJ,S_TOCA_OBJ};
    for(int i=0;i<3;i++){
        void **vt=tabela_som[obj[i]];
        vt[2]=sl_obj_estado;vt[3]=sl_interface;vt[6]=sl_destroi;
    }
    tabela_som[S_MOTOR][2]=sl_cria_tocador;tabela_som[S_MOTOR][7]=sl_cria_mix;
    tabela_som[S_TOCA][0]=sl_toca;tabela_som[S_TOCA][1]=sl_estado;
    tabela_som[S_TOCA][2]=sl_zero;tabela_som[S_TOCA][3]=sl_zero;
    tabela_som[S_VOLUME][0]=sl_volume;tabela_som[S_VOLUME][1]=sl_zero;
    tabela_som[S_FILA][0]=sl_poe;tabela_som[S_FILA][1]=sl_limpa;
    tabela_som[S_FILA][2]=sl_consulta;tabela_som[S_FILA][3]=sl_volta;
    return sl_novo(S_MOTOR_OBJ,r,0,0);
}
static int amostra(const Bloco *b,unsigned i,int bits){
    if(bits==8)return ((int)b->pcm[i]-128)*256;
    int16_t valor;memcpy(&valor,b->pcm+i*2,2);return valor;
}
static void misturar_bloco(int16_t *pcm){
    int32_t acumulado[BLOCO]={0};
    for(int i=0;i<MAX_OBJ;i++){
        unsigned q=0,retornos=0;
        TRAVAR();
        Conj *c=grupos+i;
        while(c->ativo&&c->quantidade&&q<BLOCO&&retornos<12){
            Bloco *b=&c->blocos[c->primeiro];
            uint64_t fim=(uint64_t)b->n*TAXA;
            while(q<BLOCO&&c->pos<fim){
                unsigned j=c->pos/TAXA;
                int f=(int)(c->pos%TAXA);
                int a=amostra(b,j,c->bits),z=j+1<b->n?amostra(b,j+1,c->bits):a;
                int valor=a+(int)((int64_t)(z-a)*f/TAXA);
                acumulado[q++]+=valor*c->ganho/32768;
                c->pos+=c->frequencia;
            }
            if(c->pos>=fim){
                c->pos-=fim;c->primeiro=(c->primeiro+1)%MAX_BLOCOS;c->quantidade--;c->contador++;
                free(b->pcm);*b=(Bloco){0};som_ind.concluidos++;retornos++;
                void (*cb)(void*,void*)=c->volta;void *ctx=c->ctx;
                if(cb){SOLTAR();cb(&c->fila,ctx);TRAVAR();}
                if(!c->quantidade)c->pos=0;
            }
        }
        SOLTAR();
    }
    unsigned pico=0;
    for(unsigned i=0;i<BLOCO;i++){
        int v=acumulado[i]/2;
        if(v>32767){v=32767;som_ind.recortes++;}
        if(v< -32768){v=-32768;som_ind.recortes++;}
        pcm[i]=(int16_t)v;
        unsigned nivel=v<0?-v:v;if(nivel>pico)pico=nivel;
    }
    if(pico)som_ind.com_sinal++;
    if(pico>som_ind.pico)som_ind.pico=pico;
}
static void diagnostico_som(void){
    TRAVAR();
    uvria_log("Efeitos • canais %u • 8 bits %u • 16 bits %u • blocos com sinal %u • pico %u • recortes %u • rejeitados %u • faltas %u • excesso %u",
        som_ind.canais,som_ind.blocos8,som_ind.blocos16,som_ind.com_sinal,som_ind.pico,som_ind.recortes,
        som_ind.descartados,__atomic_load_n(&saida.faltas,__ATOMIC_RELAXED),saida.descartes);
    SOLTAR();
}
static void anda_som(void){
    int falha=__atomic_load_n(&saida.erro_async,__ATOMIC_RELAXED);
    if(falha&&!saida.falhou)saida_erro(falha);
    int16_t pcm[BLOCO];
    unsigned repetir=(saida.ativo&&ocupacao()<BLOCO)?2:1;
    for(unsigned i=0;i<repetir;i++){
        misturar_bloco(pcm);
        if(som_ind.com_sinal&&!saida.ativo&&!saida.falhou&&!saida.desligado)ligar_saida();
        if(saida.ativo)inserir(pcm,BLOCO);
    }
}
static void finalizar_som(void){
    desligar_saida();
    diagnostico_som();
    TRAVAR();
    for(int i=0;i<MAX_OBJ;i++)limpar_blocos(grupos+i);
    SOLTAR();
}
#undef TRAVAR
#undef SOLTAR
#undef DONO
#endif
