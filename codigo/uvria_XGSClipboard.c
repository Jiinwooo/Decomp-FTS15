/* Área de transferência Android. Na prova, os métodos Java são simulados. */
#include "uvria_XGSClipboard.h"
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIArea *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void *uvria__JNIEnv_CallStaticObjectMethod(uvria_JNIArea *,void *,void *,...);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern void uvria_UTF8ToUnicode(uvria_letra *,const char *,uint32_t);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_Z23base64_init_decodestateP18base64_decodestate) extern void uvria_base64_init_decodestate(uvria_EstadoBase64 *);
UVRIA_JOGO(_Z19base64_decode_blockPKciPcP18base64_decodestate) extern int uvria_base64_decode_block(const char *,int,char *,uvria_EstadoBase64 *);
static const char *le_java(const char *metodo)
{
    uvria_JNIArea *jni=uvria_AndroidApp_GetJNI();
    void *classe=uvria_AndroidApp_FindJavaClass("ClipboardMngr");
    void *id=jni->vt->GetStaticMethodID(jni,classe,metodo,"()Ljava/lang/String;");
    void *valor=uvria__JNIEnv_CallStaticObjectMethod(jni,classe,id);
    return jni->vt->GetStringUTFChars(jni,valor,NULL);
}

/* _Z31XGSClipboard_AddTextToClipboardPw @003ac360 */
uvria_letra *uvria_XGSClipboard_AddTextToClipboard(uvria_letra *texto){return texto;}

/* _Z32XGSClipboard_GetPngFromClipboardR17CXGSClipboardData @003ac138
 * No sorteio normal, a ponte Java nem sempre fornece uma URI PNG; caso dirigido cobre a leitura completa.
*/
int uvria_XGSClipboard_GetPngFromClipboard(uvria_AreaPng *area)
{
    const char *prefixo="data:image/png;base64",*texto=le_java("getPngData");
    if(!texto)return 2;
    const char *dados=strstr(texto,prefixo);if(!dados)return 2;
    dados+=sizeof("data:image/png;base64")-1;if(!*dados)return 2;++dados;
    uint32_t qtd=(uint32_t)strlen(dados);
    if(area->dados){if(!area->externo)uvria_apaga_vetor(area->dados);area->dados=NULL;}
    area->tamanho=0;area->externo=0;
    area->dados=uvria_novo_vetor(qtd,0,0);area->tamanho=qtd;
    uvria_EstadoBase64 estado;uvria_base64_init_decodestate(&estado);
    uvria_base64_decode_block(dados,(int)qtd,area->dados,&estado);return 0;
}

/* _Z33XGSClipboard_GetTextFromClipboardPwi @003ac29c
*/
int uvria_XGSClipboard_GetTextFromClipboard(uvria_letra *texto,int limite)
{
    const char *entrada=le_java("getText");
    if(entrada)uvria_UTF8ToUnicode(texto,entrada,(unsigned)limite);
    else if(limite>0)__builtin_memset(texto,0,(size_t)(unsigned)limite*sizeof *texto);
    return 2;
}
