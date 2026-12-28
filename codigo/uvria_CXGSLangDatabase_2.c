/* Banco de traduções: UTF-16 original e cache de índices de texto. */
#include "uvria_CXGSFile.h"
typedef struct {uint32_t bytes;int32_t idioma;} uvria_LangEntrada_2;
typedef struct {char *nome;} uvria_LangNome_2;
typedef struct {int32_t indice;} uvria_LangIndice_2;
typedef struct {
    uvria_CXGSFile *arquivo;
    uvria_letra *unicode,**textos;
    char *ascii,**textos_ascii;
    int32_t total_textos,total_idiomas;
    uvria_LangEntrada_2 *idiomas;
    int32_t idioma_atual;
    char *nome_extra;
    uint8_t pronto,desconhecido_29[3];
    int32_t indice_maior;
    uint8_t gerar_ascii,desconhecido_31[3];
    uint32_t desconhecido_34;
    char *dados_nomes;
    uvria_LangNome_2 *nomes;
    uvria_LangIndice_2 *indices;
} uvria_LangDatabase_2;
UVRIA_LAYOUT32(uvria_LangDatabase_2,pronto,0x28);
UVRIA_LAYOUT32(uvria_LangDatabase_2,nomes,0x3c);
UVRIA_TAMANHO32(uvria_LangDatabase_2,0x44);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN16CXGSLangDatabase20GetUnicodeTextByNameEPKc @004481e4
*/
uvria_letra *uvria_CXGSLangDatabase_GetUnicodeTextByName(uvria_LangDatabase_2 *este,const char *nome)
{
    if(!este->dados_nomes)return NULL;
    int a=0,b=este->total_textos;
    while(a<b){
        int meio=(a+b)>>1;
        if(strcmp(este->nomes[meio].nome,nome)<0)a=meio+1;
        else b=meio;
    }
    if(a>=este->total_textos||strcmp(este->nomes[a].nome,nome)!=0)return NULL;
    int indice=este->indices[a].indice;
    return indice==-1?NULL:este->textos[indice];
}

/* _ZN16CXGSLangDatabase8ShutdownEv @0044757c
*/
void uvria_CXGSLangDatabase_Shutdown(uvria_LangDatabase_2 *este)
{
    if(este->idioma_atual==-1)return;
    if(este->unicode){uvria_apaga_vetor(este->unicode);este->unicode=NULL;}
    if(este->textos){uvria_apaga_vetor(este->textos);este->textos=NULL;}
    if(este->ascii){uvria_apaga_vetor(este->ascii);este->ascii=NULL;}
    if(este->textos_ascii){uvria_apaga_vetor(este->textos_ascii);este->textos_ascii=NULL;}
    if(este->idiomas){uvria_apaga_vetor(este->idiomas);este->idiomas=NULL;}
    if(este->nome_extra){uvria_apaga_vetor(este->nome_extra);este->nome_extra=NULL;}
    if(este->nomes){uvria_apaga_vetor(este->nomes);este->nomes=NULL;}
    if(este->dados_nomes){uvria_apaga_vetor(este->dados_nomes);este->dados_nomes=NULL;}
    if(este->indices){uvria_apaga_vetor(este->indices);este->indices=NULL;}
    if(este->arquivo){
        este->arquivo->vt->fechar(este->arquivo);
        if(este->arquivo)este->arquivo->vt->destroi_e_apaga(este->arquivo);
        este->arquivo=NULL;
    }
    este->total_textos=este->total_idiomas=0;
    este->idioma_atual=-1;este->pronto=0;este->indice_maior=0;
    este->desconhecido_34=0;este->gerar_ascii=0;
}

/* _ZN16CXGSLangDatabase12LoadLanguageE9ELangType @00447c6c
*/
bool uvria_CXGSLangDatabase_LoadLanguage(uvria_LangDatabase_2 *este,int idioma)
{
    if(!este->pronto)return false;
    uint32_t deslocamento=0;
    for(int i=0;i<este->total_idiomas;i++){
        uvria_LangEntrada_2 *entrada=&este->idiomas[i];
        if(entrada->idioma!=idioma){deslocamento+=entrada->bytes;continue;}
        este->idioma_atual=idioma;
        uvria_CXGSFile *f=este->arquivo;
        f->vt->buscar(f,24,0);
        f->vt->buscar(f,(uint32_t)este->total_idiomas*8u,1);
        f->vt->buscar(f,(int32_t)deslocamento,1);
        f->vt->Read(f,este->unicode,entrada->bytes&~1u);
        uvria_letra *u=este->unicode;
        este->textos[0]=u;
        for(int j=1;j<este->total_textos;j++){
            while(*u++){}
            este->textos[j]=u;
        }
        if(!este->gerar_ascii){este->ascii=NULL;return true;}
        uint32_t n=este->idiomas[este->indice_maior].bytes>>1;
        for(uint32_t j=0;j<n;j++)este->ascii[j]=(char)este->unicode[j];
        char *a=este->ascii;
        este->textos_ascii[0]=a;
        for(int j=1;j<este->total_textos;j++){
            while(*a++){}
            este->textos_ascii[j]=a;
        }
        return true;
    }
    return false;
}

typedef struct {uint32_t marca,desconhecido_04,desconhecido_08;uint32_t total_idiomas,total_textos,versao;} uvria_LangCabecalho_2;
typedef struct {int32_t idioma;} uvria_LangNumero_2;
typedef struct {char letra;} uvria_LangLetra_2;      /* só para a prova */
UVRIA_TAMANHO32(uvria_LangCabecalho_2,24);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN16CXGSLangDatabase17LoadStringIdsFromE9ELangType) extern bool uvria_CXGSLangDatabase_LoadStringIdsFrom(uvria_LangDatabase_2 *,int);

static uint32_t bytes_de(uint32_t total,uint32_t cada)
{
    uint64_t n=(uint64_t)total*cada;
    return n>UINT32_MAX?UINT32_MAX:(uint32_t)n;
}

/* _ZN16CXGSLangDatabase4InitEP8CXGSFilebPKc @004476c8
 * Sem nenhum idioma a original lê fora da lista vazia (trecho morto); aqui o texto fica com zero letras.
*/
bool uvria_CXGSLangDatabase_Init_arquivo(uvria_LangDatabase_2 *este,uvria_CXGSFile *arquivo,bool gerar_ascii,const char *nome_extra)
{
    este->gerar_ascii=gerar_ascii;
    este->arquivo=arquivo;
    if(nome_extra){
        este->nome_extra=uvria_novo_vetor((uint32_t)strlen(nome_extra)+1u,0,0);
        strcpy(este->nome_extra,nome_extra);
    }
    uvria_LangCabecalho_2 c;
    arquivo->vt->Read(arquivo,&c,sizeof c);
    if(c.marca!=0x4c534758u){       /* "XGSL" */
        if(este->arquivo)este->arquivo->vt->destroi_e_apaga(este->arquivo);
        este->arquivo=NULL;
        return false;
    }
    este->idiomas=uvria_novo_vetor(bytes_de(c.total_idiomas,sizeof *este->idiomas),0,0);
    este->total_idiomas=(int32_t)c.total_idiomas;
    este->total_textos=(int32_t)c.total_textos;
    este->desconhecido_34=c.versao;
    este->textos=uvria_novo_vetor(bytes_de(c.total_textos,sizeof *este->textos),0,0);
    if(este->gerar_ascii)este->textos_ascii=uvria_novo_vetor(bytes_de((uint32_t)este->total_textos,sizeof *este->textos_ascii),0,0);
    uvria_LangNumero_2 idioma={0};
    bool tem_nomes=false;
    for(uint32_t i=0;i<c.total_idiomas;i++){
        este->idiomas[i].bytes=0;
        arquivo->vt->Read(arquivo,&este->idiomas[i].bytes,4);
        arquivo->vt->Read(arquivo,&idioma,4);
        este->idiomas[i].idioma=idioma.idioma;
        if((int32_t)este->idiomas[i].bytes>(int32_t)este->idiomas[este->indice_maior].bytes)este->indice_maior=(int32_t)i;
        tem_nomes|=idioma.idioma==6;
    }
    uint32_t letras=c.total_idiomas?este->idiomas[este->indice_maior].bytes>>1:0;
    este->unicode=uvria_novo_vetor(letras*2u,0,0);
    if(este->gerar_ascii)este->ascii=uvria_novo_vetor(letras,0,0);
    este->pronto=1;
    if(tem_nomes)uvria_CXGSLangDatabase_LoadStringIdsFrom(este,6);
    uvria_CXGSLangDatabase_LoadLanguage(este,0);
    return true;
}
