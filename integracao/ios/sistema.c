// Compatibilidade com as estruturas compactadas da reescrita em C.
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdint.h>
#include <errno.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>
#include <sys/stat.h>
#include <sys/mman.h>
#include <setjmp.h>
#include "ponte.h"

#undef fileno
#undef feof
_Static_assert(sizeof(void *)==8 && sizeof(jmp_buf)<=256,"ABI ARM64");
typedef struct { char reservado[20]; int fd; FILE *arquivo; } Arquivo;
static Arquivo *guardar(FILE *p) {
    if(!p)return NULL;
    Arquivo *a=calloc(1,sizeof *a);
    if(!a){fclose(p);return NULL;}
    a->fd=fileno(p);a->arquivo=p;return a;
}
Arquivo *uvria_fopen(const char *path,const char *modo){return guardar(fopen(path,modo));}
Arquivo *uvria_fdopen(int fd,const char *modo){return guardar(fdopen(fd,modo));}
int uvria_fclose(Arquivo *p){if(!p)return -1;int r=fclose(p->arquivo);free(p);return r;}
uint32_t uvria_fread(void *buf,uint32_t n,uint32_t qtd,Arquivo *p){return fread(buf,n,qtd,p->arquivo);}
uint32_t uvria_fwrite(const void *buf,uint32_t n,uint32_t qtd,Arquivo *p){return fwrite(buf,n,qtd,p->arquivo);}
int uvria_fseek(Arquivo *p,int off,int de){return fseek(p->arquivo,off,de);}
int uvria_ftell(Arquivo *p){return ftell(p->arquivo);}
int uvria_feof(Arquivo *p){return feof(p->arquivo);}
static int estado(int ret,const struct stat *s,void *out){
    if(ret==0){
        int64_t dados[16]={0};
        dados[6]=s->st_size;
        dados[11]=s->st_mtimespec.tv_sec;
        dados[12]=s->st_mtimespec.tv_nsec;
        memcpy(out,dados,sizeof dados);
    }
    return ret;
}
int uvria_stat(const char *n,void *out){struct stat s;return estado(stat(n,&s),&s,out);}
int uvria_fstat(int fd,void *out){struct stat s;return estado(fstat(fd,&s),&s,out);}
void *uvria_memalign(size_t alinhamento,size_t n){
    void *p=NULL;
    if(alinhamento<sizeof(void*))alinhamento=sizeof(void*);
    if(posix_memalign(&p,alinhamento,n))return NULL;
    return p;
}
long uvria_sysconf(int n){return n==40?getpagesize():-1;}
int *uvria_errno(void){return &errno;}
int uvria_clock_gettime(int id,struct timespec *t){return clock_gettime(id?CLOCK_MONOTONIC:CLOCK_REALTIME,t);}
void *uvria_mmap(void *p,size_t n,int pr,int flags,int fd,intptr_t off){
    (void)flags;
    return mmap(p,n,pr,MAP_PRIVATE,fd,off);
}
// Os campos do motor são de 4 em 4 bytes, inclusive ponteiros no meio de estruturas.
static void *le(void *campo){void *p;memcpy(&p,campo,sizeof p);return p;}
static void poe(void *campo,void *p){memcpy(campo,&p,sizeof p);}
int uvria_pthread_mutexattr_init(int *tipo){*tipo=0;return 0;}
int uvria_pthread_mutexattr_settype(int *tipo,int t){*tipo=t;return 0;}
int uvria_pthread_mutex_init(void *campo,const int *tipo){
    pthread_mutex_t *m=calloc(1,sizeof *m);
    if(!m)return ENOMEM;
    pthread_mutexattr_t a;
    int r=pthread_mutexattr_init(&a);
    if(!r){
        if(tipo&&*tipo==1)r=pthread_mutexattr_settype(&a,PTHREAD_MUTEX_RECURSIVE);
        if(!r)r=pthread_mutex_init(m,&a);
        pthread_mutexattr_destroy(&a);
    }
    if(r)free(m);else poe(campo,m);
    return r;
}
int uvria_pthread_mutex_lock(void *campo){
    if(!le(campo)){int r=uvria_pthread_mutex_init(campo,NULL);if(r)return r;}
    return pthread_mutex_lock(le(campo));
}
int uvria_pthread_mutex_unlock(void *campo){return pthread_mutex_unlock(le(campo));}
int uvria_pthread_mutex_destroy(void *campo){
    pthread_mutex_t *m=le(campo);
    if(!m)return 0;
    int r=pthread_mutex_destroy(m);
    if(!r){free(m);poe(campo,NULL);}
    return r;
}
int uvria_pthread_attr_init(uint32_t *n){*n=0;return 0;}
int uvria_pthread_attr_setstacksize(uint32_t *n,uint32_t tam){*n=tam;return 0;}
int uvria_pthread_create(void *p,const uint32_t *attr,void *(*f)(void *),void *x){
    size_t n=attr?*attr:0;
    if(n<1048576)n=1048576;
    pthread_attr_t a;pthread_t t;
    int r=pthread_attr_init(&a);if(r)return r;
    r=pthread_attr_setstacksize(&a,(n+16383)&~(size_t)16383);
    if(!r)r=pthread_create(&t,&a,f,x);
    pthread_attr_destroy(&a);
    if(!r)poe(p,t);
    return r;
}
// iOS não implementa sem_init para semáforos anônimos. Mantemos o prazo absoluto.
typedef struct {pthread_mutex_t m;pthread_cond_t c;unsigned n;} Sem;
int uvria_sem_init(void *campo,int compartilhado,unsigned n){
    (void)compartilhado;
    Sem *s=calloc(1,sizeof *s);if(!s)return -1;
    s->n=n;
    int r=pthread_mutex_init(&s->m,NULL);
    if(!r){r=pthread_cond_init(&s->c,NULL);if(r)pthread_mutex_destroy(&s->m);}
    if(r){free(s);errno=r;return -1;}
    poe(campo,s);return 0;
}
int uvria_sem_post(void *campo){
    Sem *s=le(campo);pthread_mutex_lock(&s->m);++s->n;
    pthread_cond_signal(&s->c);pthread_mutex_unlock(&s->m);return 0;
}
int uvria_sem_timedwait(void *campo,const struct timespec *prazo){
    struct timespec t;
    if(prazo)memcpy(&t,prazo,sizeof t);
    Sem *s=le(campo);pthread_mutex_lock(&s->m);
    int r=0;
    while(!s->n && !r)r=prazo?pthread_cond_timedwait(&s->c,&s->m,&t):pthread_cond_wait(&s->c,&s->m);
    if(s->n){--s->n;r=0;}
    pthread_mutex_unlock(&s->m);
    if(r){errno=r;return -1;}
    return 0;
}
int uvria_sem_wait(void *campo){return uvria_sem_timedwait(campo,NULL);}
int uvria_sem_destroy(void *campo){
    Sem *s=le(campo);
    if(s){pthread_cond_destroy(&s->c);pthread_mutex_destroy(&s->m);free(s);poe(campo,NULL);}
    return 0;
}
