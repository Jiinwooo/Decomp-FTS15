/* Iluminação: máscaras de luzes ativas e atualização das constantes. */
#include "uvria_fts15_tipos.h"
#include "uvria_fts15_libc.h"
typedef struct {float x,y,z,w;} uvria_ConstanteLight_2;
typedef struct {
    uvria_ConstanteLight_2 cor1,cor2,cor3,posicao,direcao;
    float cone,atenuacao1,atenuacao2,atenuacao3;
} uvria_Luz_2;
UVRIA_TAMANHO_FIXO(uvria_Luz_2,96);
UVRIA_JOGO(_ZN12CXGSLighting10ms_tLightsE) extern uvria_Luz_2 uvria_CXGSLighting_ms_tLights[3];
UVRIA_JOGO(_ZN12CXGSLighting15ms_uDirtyLightsE) extern uint32_t uvria_CXGSLighting_ms_uDirtyLights;
UVRIA_JOGO(_ZN12CXGSLighting17ms_uEnabledLightsE) extern uint32_t uvria_CXGSLighting_ms_uEnabledLights;
UVRIA_JOGO(_ZN12CXGSLighting19ms_bLightingEnabledE) extern bool uvria_CXGSLighting_ms_bLightingEnabled;
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int,const uvria_ConstanteLight_2 *,unsigned);
/* _ZN12CXGSLighting7DisableEj @0016c104
*/
void uvria_CXGSLighting_Disable_luz(unsigned indice){
    unsigned k=indice&255u;
    uint32_t bit=k<32?(1u<<k):0;
    if(!(uvria_CXGSLighting_ms_uEnabledLights&bit))return;
    uvria_CXGSLighting_ms_uEnabledLights&=~bit;
    uvria_ConstanteLight_2 c={0,0,0,0};
    uvria_XGSSetShaderConstant((int)(indice+12),&c,1);
    uvria_XGSSetShaderConstant((int)(indice+15),&c,1);
    uvria_XGSSetShaderConstant((int)(indice+18),&c,1);
    uvria_XGSSetShaderConstant((int)(indice+9),&c,1);
    c.x=1.0f;c.w=-1.0f;
    uvria_XGSSetShaderConstant((int)(indice+21),&c,1);
    uvria_CXGSLighting_ms_uDirtyLights|=bit;
}
/* _ZN12CXGSLighting5FlushEv @0037f7c0
 * Sem caminho válido finito para fallback de sqrtf com NaN.
 * Provas individuais 200 casos: mutantes 10000.5 nos eixos x/y/z
 * reprovam; no w é equivalente pois a normalização só ocorre quando w=0.
*/
void uvria_CXGSLighting_Flush(void){
    if(!uvria_CXGSLighting_ms_bLightingEnabled)return;
    unsigned i;
    for(i=0;i<3;i++){
        uint32_t bit=1u<<i;
        if(!(uvria_CXGSLighting_ms_uEnabledLights&bit))break;
        if(!(uvria_CXGSLighting_ms_uDirtyLights&bit))continue;
        const uvria_Luz_2 *l=&uvria_CXGSLighting_ms_tLights[i];
        uvria_ConstanteLight_2 c=l->posicao;
        if(c.w==0.0f){
            float f=1.0f/sqrtf(c.w*c.w+((c.x*c.x+c.y*c.y)+c.z*c.z));
            c.x=(c.x*f)*10000.0f;c.y=(c.y*f)*10000.0f;c.z=(c.z*f)*10000.0f;c.w=(c.w*f)*10000.0f;
        }
        uvria_XGSSetShaderConstant(i+12,&l->cor1,1);
        uvria_XGSSetShaderConstant(i+15,&l->cor2,1);
        uvria_XGSSetShaderConstant(i+18,&l->cor3,1);
        uvria_XGSSetShaderConstant(i+6,&c,1);
        c=l->direcao;uvria_XGSSetShaderConstant(i+9,&c,1);
        c=(uvria_ConstanteLight_2){l->atenuacao1,l->atenuacao2,l->atenuacao3,cosf(l->cone)};
        uvria_XGSSetShaderConstant(i+21,&c,1);
    }
    uvria_ConstanteLight_2 c={(float)i,0,1,0};
    uvria_XGSSetShaderConstant(5,&c,1);
    uvria_CXGSLighting_ms_uDirtyLights&=~uvria_CXGSLighting_ms_uEnabledLights;
}
