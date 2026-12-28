// Índice dos recursos no bundle. A API do motor inspeciona a grafia sem diferenciar maiúsculas.
#include <strings.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>
#include <errno.h>
#include <sys/stat.h>
#include "ponte.h"
#undef fileno
typedef struct { FILE *f; int tam; } Recurso;
typedef struct { char prefixo[384]; int indice; } Diretorio;
static char raiz[1024], chaves[2048][384];
static int total;
static int caminho(char out[1536],const char *nome){
    int n=snprintf(out,1536,"%s/%s",raiz,nome);
    return n>0 && n<1536;
}
static int ler_nome(FILE *in,char *nome,int limite){
    if(!fgets(nome,limite,in))return 0;
    nome[strcspn(nome,"\r\n")]=0;
    return *nome && *nome!='/' && !strstr(nome,"..");
}
int uvria_recursos(const char *bundle,const char *pasta,int teste){
    if(strlcpy(raiz,bundle,sizeof raiz)>=sizeof raiz)return 1;
    char arq[1536],nome[384],destino[1536];
    if(mkdir(pasta,0700)&&errno!=EEXIST)return 2;
    if(!caminho(arq,"indice.txt"))return 3;
    FILE *lista=fopen(arq,"rb");if(!lista)return 4;
    total=0;
    while(total<2048 && ler_nome(lista,chaves[total],sizeof chaves[0]))++total;
    fclose(lista);
    if(total==0 || total==2048)return 5;
    if(!caminho(arq,"inicio.txt") || !(lista=fopen(arq,"rb")))return 6;
    // Uma instalação nova recebe as tabelas offline. O perfil pessoal nunca é substituído.
    int erro=0;
    while(ler_nome(lista,nome,sizeof nome)){
#if UVRIA_NORMAL
        if(strncmp(nome,"base/",5))continue;
#else
        if(strncmp(nome,"base/",5) && (!teste || strncmp(nome,"teste/",6)))continue;
#endif
        const char *id=strchr(nome,'/')+1;
        if(strchr(id,'/')||!caminho(arq,nome)||snprintf(destino,sizeof destino,"%s/%s",pasta,id)>=(int)sizeof destino){erro=7;break;}
        if(!access(destino,F_OK))continue;
        FILE *in=fopen(arq,"rb");if(!in){erro=8;break;}
        char tmp[1550];
        snprintf(tmp,sizeof tmp,"%s.tmp",destino);
        FILE *out=fopen(tmp,"wb");
        if(!out){fclose(in);erro=9;break;}
        unsigned char buf[16384];size_t n;
        while((n=fread(buf,1,sizeof buf,in)))if(fwrite(buf,1,n,out)!=n){erro=10;break;}
        if(ferror(in))erro=11;
        fclose(in);if(fclose(out))erro=12;
        if(erro || rename(tmp,destino)){remove(tmp);erro=13;break;}
    }
    fclose(lista);
    return erro;
}
void *uvria_AAssetManager_fromJava(void *a,void *b){return raiz;}
Recurso *uvria_AAssetManager_open(void *m,const char *nome,int modo){
    while(*nome=='/')nome++;
    for(int i=0;i<total;i++)if(!strcasecmp(chaves[i],nome)){
        char arq[1536];
        if(!caminho(arq,chaves[i]))return NULL;
        FILE *f=fopen(arq,"rb");if(!f)return NULL;
        fseek(f,0,SEEK_END);
        long n=ftell(f);rewind(f);
        if(n<0 || n>0x7fffffff){fclose(f);return NULL;}
        Recurso *r=malloc(sizeof *r);r->f=f;r->tam=n;return r;
    }
    return NULL;
}
void uvria_AAsset_close(Recurso *r){if(r){fclose(r->f);free(r);}}
int uvria_AAsset_read(Recurso *r,void *p,uint32_t n){return fread(p,1,n,r->f);}
int uvria_AAsset_seek(Recurso *r,int off,int de){return fseek(r->f,off,de)?-1:(int)ftell(r->f);}
int uvria_AAsset_getLength(Recurso *r){return r->tam;}
int uvria_AAsset_openFileDescriptor(Recurso *r,long *ini,long *tam){
    int fd=dup(fileno(r->f));if(fd<0)return -1;
    *ini=0;*tam=r->tam;lseek(fd,0,SEEK_SET);return fd;
}
Diretorio *uvria_AAssetManager_openDir(void *m,const char *nome){
    Diretorio *d=calloc(1,sizeof *d);
    snprintf(d->prefixo,sizeof d->prefixo,"%s%s",nome,*nome && nome[strlen(nome)-1]!='/'?"/":"");
    return d;
}
const char *uvria_AAssetDir_getNextFileName(Diretorio *d){
    size_t n=strlen(d->prefixo);
    while(d->indice<total){
        const char *p=chaves[d->indice++];
        if(!strncasecmp(p,d->prefixo,n)&&!strchr(p+n,'/'))return p+n;
    }
    return NULL;
}
void uvria_AAssetDir_rewind(Diretorio *d){d->indice=0;}
void uvria_AAssetDir_close(Diretorio *d){free(d);}
