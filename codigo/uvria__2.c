/* Somente apresentação do preço localizado, sem comprar nem conceder produtos. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_JNIPreco_2 uvria_JNIPreco_2;
typedef struct {
    void *antes_de_excluir[23];
    void (*DeleteLocalRef)(uvria_JNIPreco_2 *,void *);
    void *antes_de_nova_string[143];
    void *(*NewStringUTF)(uvria_JNIPreco_2 *,const char *);
    void *GetStringUTFLength;
    const char *(*GetStringUTFChars)(uvria_JNIPreco_2 *,void *,uint8_t *);
    void (*ReleaseStringUTFChars)(uvria_JNIPreco_2 *,void *,const char *);
} uvria_JNIPrecoVT_2;
struct uvria_JNIPreco_2 {const uvria_JNIPrecoVT_2 *vt;};
UVRIA_LAYOUT32(uvria_JNIPrecoVT_2,DeleteLocalRef,0x5c);
UVRIA_LAYOUT32(uvria_JNIPrecoVT_2,NewStringUTF,0x29c);
UVRIA_LAYOUT32(uvria_JNIPrecoVT_2,GetStringUTFChars,0x2a4);
UVRIA_LAYOUT32(uvria_JNIPrecoVT_2,ReleaseStringUTFChars,0x2a8);
typedef struct {
    char nome[36];
    uvria_letra preco[16];
} uvria_ProdutoPreco_2;
UVRIA_TAMANHO_FIXO(uvria_ProdutoPreco_2,0x44);
typedef struct {
    uvria_JNIPreco_2 *env;
    uvria_ProdutoPreco_2 *produtos;
    uint8_t desconhecido_8[0x24];
    void *metodo_preco;
} uvria_EstadoPreco_2;
UVRIA_LAYOUT32(uvria_EstadoPreco_2,metodo_preco,0x2c);
UVRIA_JOGO(dado_00843a20) extern uvria_EstadoPreco_2 uvria_estado_preco;
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv22CallStaticObjectMethodEP7_jclassP10_jmethodIDz) extern void *uvria__JNIEnv_CallStaticObjectMethod(uvria_JNIPreco_2 *,void *,void *,...);
UVRIA_JOGO(_Z13UTF8ToUnicodePwPKcj) extern void uvria_UTF8ToUnicode(uvria_letra *,const char *,uint32_t);

/* _Z30_GP_StoreProductLocalisedPricei @00371028
*/
void uvria__GP_StoreProductLocalisedPrice(int indice)
{
    uvria_JNIPreco_2 *env=uvria_estado_preco.env;
    void *nome=env->vt->NewStringUTF(env,uvria_estado_preco.produtos[indice].nome);
    void *classe=uvria_AndroidApp_FindJavaClass("IAP");
    void *preco=uvria__JNIEnv_CallStaticObjectMethod(uvria_estado_preco.env,classe,uvria_estado_preco.metodo_preco,nome);
    if(preco){
        env=uvria_estado_preco.env;
        const char *texto=env->vt->GetStringUTFChars(env,preco,NULL);
        uvria_UTF8ToUnicode(uvria_estado_preco.produtos[indice].preco,texto,16);
        env=uvria_estado_preco.env;
        env->vt->ReleaseStringUTFChars(env,preco,texto);
        env=uvria_estado_preco.env;
        env->vt->DeleteLocalRef(env,nome);
    }
    env=uvria_estado_preco.env;
    env->vt->DeleteLocalRef(env,classe);
}
