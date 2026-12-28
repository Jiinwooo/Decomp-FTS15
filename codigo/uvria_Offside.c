/* Cores das marcas de impedimento. O dado opaco que os chamadores entregam é um inteiro de alfa de 32 bits, não um endereço. */
#include "uvria_fts15_tipos.h"
typedef struct { const char *nome;int chave; } uvria_Material_imped;
typedef struct { float rgba[4]; } uvria_Registro_imped;
UVRIA_JOGO(_Z7XGSHashPKc) extern int uvria_XGSHash(const char *texto);
/* _Z21OffsideLineConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv @0036794c
*/
void uvria_OffsideLineConstantCB(const uvria_Material_imped *material,const void *parametro,uvria_Registro_imped *destino,int32_t alfa)
{
    (void)parametro;float a=(float)alfa/255.0f;
    if(material->chave==uvria_XGSHash("offsideline_yellow")){destino->rgba[0]=destino->rgba[1]=1;destino->rgba[2]=0;}
    else if(material->chave==uvria_XGSHash("offsideline_red")){destino->rgba[0]=1; destino->rgba[1]=destino->rgba[2]=0;}
    destino->rgba[3]=a;
}
/* _Z20OffsideBoxConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv @003679f0 */
void uvria_OffsideBoxConstantCB(const void *m,const void *p,uvria_Registro_imped *destino,int32_t alfa)
{
    (void)m;(void)p;*destino=(uvria_Registro_imped){{1,1,0,(float)alfa/255.0f}};
}
