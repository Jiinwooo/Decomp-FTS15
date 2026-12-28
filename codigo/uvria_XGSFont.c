/* Seleção, estilo corrente e escrita das fontes 2D. */
#include "uvria_XGSFont.h"
#include <stdarg.h>
/* A faixa aceita por vsnprintf deixa o último byte, separado, para a terminação forçada. */
typedef struct { char dados[3071]; } uvria_FaixaFormatavelFonte;
typedef struct { uvria_FaixaFormatavelFonte faixa; char terminador; } uvria_BufferFormatadoFonte;
UVRIA_LAYOUT_FIXO(uvria_BufferFormatadoFonte,terminador,3071);
UVRIA_JOGO(dado_0089051c) extern uvria_EstadoFontes uvria_fontes;
UVRIA_JOGO(dado_006cff94) extern int32_t uvria_shaderFonte;
UVRIA_JOGO(_ZN10CXGSFont2D7NewFontEiPKciPPFiwwEPP12CXGSFontBaseRK18CXGSTexLoadOptions) extern int uvria_CXGSFont2D_NewFont(int,const char *,int,uvria_ComparadorFonte *,uvria_Fonte_texto **,const uvria_OpcoesTextura *);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern void uvria_UTF8ToUnicode(uvria_letra *destino,const char *origem,uint32_t cabe);

UVRIA_JOGO(_Z10xvsnprintfPwjPKwSt9__va_list) extern void uvria_xvsnprintf(uvria_letra *destino,unsigned limite,const uvria_letra *formato,va_list argumentos);
UVRIA_JOGO(vsnprintf) extern int uvria_vsnprintf(char *destino,size_t limite,const char *formato,va_list argumentos);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *memoria,int32_t modo);

/* _Z14XGSFont_IsInitv @00392578
*/
uint8_t uvria_XGSFont_IsInit(void) { return uvria_fontes.inicializado; }

/* _Z13XGSFont_Resetv @0039279c
*/
void uvria_XGSFont_Reset(void)
{
    if(uvria_fontes.inicializado!=1) return;
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte=uvria_fontes.catalogo[0]; e->alinhamento=0; e->cor=UINT32_MAX;
    e->escala_x=e->escala_y=e->escala_z=1.0f; e->shader=uvria_shaderFonte;
}

/* _Z15XGSFont_AddFonttPKcRK18CXGSTexLoadOptionsi @00392954
*/
int uvria_XGSFont_AddFont(uint16_t id,const char *nome,const uvria_OpcoesTextura *opcoes,int heap)
{
    if(uvria_fontes.inicializado!=1) return 2;
    if(id>=uvria_fontes.total) return 3;
    if(uvria_fontes.catalogo[id]) return 6;
    return uvria_CXGSFont2D_NewFont(id,nome,heap,&uvria_fontes.comparador,&uvria_fontes.catalogo[id],opcoes);
}

/* _Z15XGSFont_SetFontt @00392aac
*/
void uvria_XGSFont_SetFont(uint16_t id)
{
    if(uvria_fontes.inicializado==1 && id<uvria_fontes.total && uvria_fontes.catalogo[id])
        uvria_fontes.atual->fonte=uvria_fontes.catalogo[id];
}

/* _Z16XGSFont_SetAlign10EFontAlign @00392ba4
*/
void uvria_XGSFont_SetAlign(uint16_t alinhamento)
{
    if(uvria_fontes.inicializado==1)
        uvria_fontes.atual->alinhamento=alinhamento>2 ? 2 : alinhamento;
}

/* _Z17XGSFont_SetColourjj @00392bec
*/
void uvria_XGSFont_SetColour(uint32_t frente,uint32_t fundo)
{
    if(uvria_fontes.inicializado==1){uvria_fontes.atual->cor=frente; uvria_fontes.atual->cor2=fundo;}
}

/* _Z16XGSFont_SetScaleff @00392c30
*/
void uvria_XGSFont_SetScale(float x,float y)
{
    if(uvria_fontes.inicializado==1){uvria_fontes.atual->escala_x=x; uvria_fontes.atual->escala_y=y==-1.0f ? x : y;}
}

/* _Z20XGSFont_SetSDFShaderi @00392d1c */
void uvria_XGSFont_SetSDFShader(int shader)
{
    uvria_fontes.atual->shader=shader; uvria_shaderFonte=shader;
}

/* _Z17XGSFont_PrintWrapff13EFontWrapTypeffPKc @003930b8 */
void uvria_XGSFont_PrintWrap(float x,float y,int modo,float largura,float altura,const char *texto)
{
    uvria_letra convertido[3072]; uvria_UTF8ToUnicode(convertido,texto,3072);
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,modo,largura,altura,0,0,0,convertido);
}

/* _Z20XGSFont_PrintUnicodeffPKw @00393420 */
void uvria_XGSFont_PrintUnicode(float x,float y,const uvria_letra *texto)
{
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,0,0,0,0,0,0,texto);
}

/* _Z21XGSFont_PrintfUnicodeffPKwz @0039348c
*/
void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *formato,...)
{
    uvria_letra buffer[3072]; va_list argumentos; va_start(argumentos,formato);
    uvria_xvsnprintf(buffer,3071,formato,argumentos); va_end(argumentos); buffer[3071]=0;
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,0,0,0,0,0,0,buffer);
}

/* _Z24XGSFont_PrintWrapUnicodeff13EFontWrapTypeffPKw @003935f0 */
void uvria_XGSFont_PrintWrapUnicode(float x,float y,int modo,float largura,float altura,const uvria_letra *texto)
{
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,modo,largura,altura,0,0,0,texto);
}

/* _Z25XGSFont_PrintWrapfUnicodeff13EFontWrapTypeffPKwz @00393660
*/
void uvria_XGSFont_PrintWrapfUnicode(float x,float y,int modo,float largura,float altura,const uvria_letra *formato,...)
{
    uvria_letra buffer[3072]; va_list argumentos; va_start(argumentos,formato);
    uvria_xvsnprintf(buffer,3071,formato,argumentos); va_end(argumentos); buffer[3071]=0;
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,modo,largura,altura,0,0,0,buffer);
}

/* _Z29XGSFont_GetTextDimensionsWrap13EFontWrapTypefPKc @00393fd0 */
uvria_MedidasFonte uvria_XGSFont_GetTextDimensionsWrap(int modo,float largura,const char *texto)
{
    uvria_letra convertido[3072]; uvria_UTF8ToUnicode(convertido,texto,3072);
    uvria_EstiloFonte *e=uvria_fontes.atual;
    return e->fonte->vt->medir(e->fonte,e,true,modo,largura,convertido);
}

/* _Z33XGSFont_GetUnicodeTextDimensionsfPKwz @003941a0
*/
uvria_MedidasFonte uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *formato,...)
{
    uvria_letra buffer[3072]; va_list argumentos; va_start(argumentos,formato);
    uvria_xvsnprintf(buffer,3071,formato,argumentos); va_end(argumentos); buffer[3071]=0;
    uvria_EstiloFonte *e=uvria_fontes.atual;
    return e->fonte->vt->medir(e->fonte,e,true,0,0,buffer);
}

/* _Z37XGSFont_GetUnicodeTextDimensionsWrapf13EFontWrapTypefPKwz @00394248
*/
uvria_MedidasFonte uvria_XGSFont_GetUnicodeTextDimensionsWrapf(int modo,float largura,const uvria_letra *formato,...)
{
    uvria_letra buffer[3072]; va_list argumentos; va_start(argumentos,formato);
    uvria_xvsnprintf(buffer,3071,formato,argumentos); va_end(argumentos); buffer[3071]=0;
    uvria_EstiloFonte *e=uvria_fontes.atual;
    return e->fonte->vt->medir(e->fonte,e,true,modo,largura,buffer);
}

/* _Z32XGSFont_GetUnicodeTextDimensionsPKw @003942dc */
uvria_MedidasFonte uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto)
{
    uvria_EstiloFonte *e=uvria_fontes.atual;
    return e->fonte->vt->medir(e->fonte,e,true,0,0,texto);
}

/* _Z36XGSFont_GetUnicodeTextDimensionsWrap13EFontWrapTypefPKw @00394330 */
uvria_MedidasFonte uvria_XGSFont_GetUnicodeTextDimensionsWrap(int modo,float largura,const uvria_letra *texto)
{
    uvria_EstiloFonte *e=uvria_fontes.atual;
    return e->fonte->vt->medir(e->fonte,e,true,modo,largura,texto);
}

/* _Z27XGSFont_GetUnicodeTextWidthPKwz @0039437c
*/
float uvria_XGSFont_GetUnicodeTextWidth(const uvria_letra *formato,...)
{
    uvria_letra buffer[3072]; va_list argumentos; va_start(argumentos,formato);
    uvria_xvsnprintf(buffer,3071,formato,argumentos); va_end(argumentos); buffer[3071]=0;
    uvria_EstiloFonte *e=uvria_fontes.atual;
    return e->fonte->vt->medir(e->fonte,e,false,0,0,buffer).largura;
}

/* _Z14XGSFont_PrintfffPKcz @00392eb8
*/
void uvria_XGSFont_Printf(float x,float y,const char *formato,...)
{
    uvria_BufferFormatadoFonte buffer; va_list argumentos; va_start(argumentos,formato);
    uvria_vsnprintf(buffer.faixa.dados,sizeof buffer.faixa,formato,argumentos); va_end(argumentos); buffer.terminador=0;
    uvria_letra convertido[3072]; uvria_UTF8ToUnicode(convertido,buffer.faixa.dados,3072);
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,0,0,0,0,0,0,convertido);
}

/* _Z18XGSFont_PrintWrapfff13EFontWrapTypeffPKcz @00393154
*/
void uvria_XGSFont_PrintWrapf(float x,float y,int modo,float largura,float altura,const char *formato,...)
{
    uvria_BufferFormatadoFonte buffer; va_list argumentos; va_start(argumentos,formato);
    uvria_vsnprintf(buffer.faixa.dados,sizeof buffer.faixa,formato,argumentos); va_end(argumentos); buffer.terminador=0;
    uvria_letra convertido[3072]; uvria_UTF8ToUnicode(convertido,buffer.faixa.dados,3072);
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,modo,largura,altura,0,0,0,convertido);
}

/* _Z24XGSFont_PrintRotfUnicodefffffPKwz @0039353c
*/
void uvria_XGSFont_PrintRotfUnicode(float x,float y,float angulo,float origem_x,float origem_y,const uvria_letra *formato,...)
{
    uvria_letra buffer[3072]; va_list argumentos; va_start(argumentos,formato);
    uvria_xvsnprintf(buffer,3071,formato,argumentos); va_end(argumentos); buffer[3071]=0;
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,0,0,0,angulo,origem_x,origem_y,buffer);
}

/* _Z28XGSFont_PrintWrapRotfUnicodeff13EFontWrapTypefffffPKwz @00393788
*/
void uvria_XGSFont_PrintWrapRotfUnicode(float x,float y,int modo,float largura,float altura,float angulo,float origem_x,float origem_y,const uvria_letra *formato,...)
{
    uvria_letra buffer[3072]; va_list argumentos; va_start(argumentos,formato);
    uvria_xvsnprintf(buffer,3071,formato,argumentos); va_end(argumentos); buffer[3071]=0;
    uvria_EstiloFonte *e=uvria_fontes.atual;
    e->fonte->vt->imprimir(e->fonte,e,x,y,modo,largura,altura,angulo,origem_x,origem_y,buffer);
}

/* _Z26XGSFont_GetTextDimensionsfPKcz @00393d94
*/
uvria_MedidasFonte uvria_XGSFont_GetTextDimensionsf(const char *formato,...)
{
    uvria_BufferFormatadoFonte buffer; va_list argumentos; va_start(argumentos,formato);
    uvria_vsnprintf(buffer.faixa.dados,sizeof buffer.faixa,formato,argumentos); va_end(argumentos); buffer.terminador=0;
    uvria_letra convertido[3072]; uvria_UTF8ToUnicode(convertido,buffer.faixa.dados,3072);
    uvria_EstiloFonte *e=uvria_fontes.atual;
    return e->fonte->vt->medir(e->fonte,e,true,0,0,convertido);
}

UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
/* _Z16XGSFont_Shutdownv @0039268c
*/
void uvria_XGSFont_Shutdown(void)
{
    if(uvria_fontes.inicializado!=1) return;
    for(unsigned i=0;i<uvria_fontes.total;++i){
        if(!(uvria_fontes.inicializado&1u)) continue;
        uvria_Fonte_texto *f=uvria_fontes.catalogo[i];
        if(!f) continue;
        if(f->proprio==1) f->vt->apagar(f);
        uvria_fontes.catalogo[i]=0;
    }
    uvria_CXGSMem_Free_Internal(uvria_fontes.catalogo,0);
    uvria_CXGSMem_Free_Internal(uvria_fontes.atual,0);
    uvria_fontes.inicializado=0;
}

/* Tabela latino-1 e latim estendido; "_" conserva o caractere original. */
static uvria_letra fonte_sem_acento(uvria_letra letra)
{
    static const char basicas[] =
        "AAAAAAACEEEEIIII"
        "DNOOOOO_OUUUUY__"
        "aaaaaaaceeeeiiii"
        "dnooooo_ouuuuy_y"
        "AaAaAaCcCcCcCcDd"
        "DdEeEeEeEeEeGgGg"
        "GgGgHhHhIiIiIiIi"
        "IiJjJjKkkLlLlLlL"
        "lLlNnNnNnnNnOoOo"
        "OoOoRrRrRrSsSsSs"
        "SsTtTtTtUuUuUuUu"
        "UuUuWwYyYZzZzZz"
        ;
    if(letra<0xc0 || letra>0x17e) return letra;
    char base=basicas[letra-0xc0]; return base=='_' ? letra : (uvria_letra)base;
}

/* _Z20XGSFont_RemoveAccentwb @00394f94
*/
uvria_letra uvria_XGSFont_RemoveAccent(uvria_letra letra,bool maiusculas)
{
    (void)maiusculas; return fonte_sem_acento(letra);
}

/* _Z31XGSFont_RemoveSpecialCharactersPwb @00394ab4
*/
bool uvria_XGSFont_RemoveSpecialCharacters(uvria_letra *texto,bool maiusculas)
{
    int tamanho=uvria_xstrlen(texto);
    bool mudou=false;
    for(int i=0;i<tamanho;++i){
        uvria_letra antes=texto[i],nova=fonte_sem_acento(antes);
        if(antes!=nova){
            mudou=true;
            if(maiusculas && nova>='a' && nova<='z') nova-='a'-'A';
        }
        texto[i]=nova;
    }
    return mudou;
}

typedef struct uvria_Jni_dispositivo uvria_Jni_dispositivo;
typedef struct {
    void *reservados_0[23]; void (*DeleteLocalRef)(uvria_Jni_dispositivo *,void *);
    void *reservados_18[89]; void *(*GetStaticMethodID)(uvria_Jni_dispositivo *,void *,const char *,const char *);
    void *reservados_72[55]; const char *(*GetStringUTFChars)(uvria_Jni_dispositivo *,void *,uint8_t *copia);
} uvria_VtJni_dispositivo;
struct uvria_Jni_dispositivo {const uvria_VtJni_dispositivo *vt;};
UVRIA_LAYOUT32(uvria_VtJni_dispositivo,GetStringUTFChars,0x2a4);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_Jni_dispositivo *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void *uvria__JNIEnv_CallStaticObjectMethod(uvria_Jni_dispositivo *,void *,void *,...);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_Z7xstrcatPwPKw) extern void uvria_xstrcat(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_Z8xstrlcatPwPKwj) extern int uvria_xstrlcat(uvria_letra *destino,const uvria_letra *origem,uint32_t cabe);
/* A loja dispõe de 256 letras no destino; a área de trabalho original só comporta 64. */
static bool cabe_moeda(const uvria_letra *destino,const uvria_letra *trecho)
{
    unsigned d=0; while(d<64 && destino[d]) ++d;
    unsigned n=0; while(d+n<64 && trecho[n]) ++n;
    return d+n<64;
}

/* _Z29XGSFont_ConvertCurrencySymbolPw @00394788
*/
void uvria_XGSFont_ConvertCurrencySymbol(uvria_letra *texto)
{
    static const uvria_letra espaco[]={32,0};
    uvria_letra *rascunho=uvria_novo_vetor(64*sizeof *rascunho,0,0);
    if(!rascunho) return;
    memset(rascunho,0,64*sizeof *rascunho);
    bool trocou=false,inteiro=true;
    for(unsigned i=0;i<64 && inteiro;++i){
        if(trocou){
            inteiro=cabe_moeda(rascunho,texto+i);
            if(inteiro) uvria_xstrcat(rascunho,texto+i);
            break;
        }
        uvria_letra c=texto[i];
        if(c==' ' || c==',' || c=='.' || (c>='0' && c<='9') ||
           ((c&0xffdf)>='A' && (c&0xffdf)<='Z')){
            if(i+1>=64){inteiro=false;break;}
            uvria_xstrlcat(rascunho+i,texto+i,2);
            continue;
        }
        uvria_Jni_dispositivo *jni=uvria_AndroidApp_GetJNI();
        void *classe=uvria_AndroidApp_FindJavaClass("DeviceManager");
        void *metodo=jni->vt->GetStaticMethodID(jni,classe,"GetCurrencyCode","()Ljava/lang/String;");
        void *resposta=uvria__JNIEnv_CallStaticObjectMethod(jni,classe,metodo);
        const char *sigla=jni->vt->GetStringUTFChars(jni,resposta,0);
        uvria_letra codigo[64]={0}; size_t n=strlen(sigla);
        if(n>=4) inteiro=false;
        else{
            memset(codigo,0,n);
            uvria_UTF8ToUnicode(codigo,sigla,(uint32_t)n+1);
            const uvria_letra *primeiro=i ? espaco : codigo;
            const uvria_letra *segundo=i ? codigo : espaco;
            inteiro=cabe_moeda(rascunho,primeiro);
            if(inteiro){
                uvria_xstrcat(rascunho,primeiro);
                inteiro=cabe_moeda(rascunho,segundo);
                if(inteiro) uvria_xstrcat(rascunho,segundo);
            }
        }
        jni->vt->DeleteLocalRef(jni,resposta); trocou=true;
    }
    if(inteiro) uvria_xstrcpy(texto,rascunho);
    uvria_apaga_vetor(rascunho);
}
