#include "uvria_CXGSRenderToTexture.h"
typedef struct {uvria_AlvoTextura *alvo;} uvria_RefRTT;
typedef struct {int32_t largura,altura,cor; uint32_t opcoes; int32_t amostras,profundidade; uvria_RefRTT *destino;} uvria_RegistroRTT;
UVRIA_TAMANHO32(uvria_RegistroRTT,28);
UVRIA_JOGO(_ZN16CResourceManager7s_tRTTsE) extern uvria_RegistroRTT uvria_registros_rtt[96];
UVRIA_JOGO(_ZN19CXGSRenderToTextureD1Ev) extern void *uvria_CXGSRenderToTexture_destroi(void *);
UVRIA_JOGO(_ZN19CXGSRenderToTextureC2Eiiiji15EXGSRTTZBufMode) extern uvria_AlvoTextura *uvria_CXGSRenderToTexture_cria(uvria_AlvoTextura *este,int32_t largura,int32_t altura,int32_t cor,uint32_t opcoes,int32_t amostras,int32_t profundidade);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN16CResourceManager10InitialiseEv @00189ef4 */
void uvria_CResourceManager_Initialise(void)
{
    memset(uvria_registros_rtt,0,sizeof uvria_registros_rtt);
}

/* _ZN16CResourceManager21DeleteRenderToTextureEP19CXGSRenderToTexture @00189fe8
*/
void uvria_CResourceManager_DeleteRenderToTexture(uvria_AlvoTextura *este)
{
    if(!este) return;
    for(unsigned i=0;i<sizeof uvria_registros_rtt/sizeof uvria_registros_rtt[0];i++){
        uvria_RegistroRTT *r=&uvria_registros_rtt[i];
        if(r->destino && r->destino->alvo==este){uvria_apaga(uvria_CXGSRenderToTexture_destroi(este)); r->destino->alvo=NULL; r->destino=NULL; return;}
    }
}

/* _ZN16CResourceManager21CreateRenderToTextureEPP19CXGSRenderToTextureiiiji15EXGSRTTZBufMode @00189f24 : cria a textura de desenho e anota no primeiro registro livre; ponteiro nulo em destino = livre
 * defeito da original: com os 96 ocupados ela escreve no registro -1. Aqui a textura é criada do mesmo jeito, só que sem registro.
*/
void uvria_CResourceManager_CreateRenderToTexture(uvria_RefRTT *destino,int32_t largura,int32_t altura,int32_t cor,uint32_t opcoes,int32_t amostras,int32_t profundidade)
{
    uvria_RegistroRTT *livre=NULL;
    for(int32_t i=0;i<96&&!livre;i++) if(!uvria_registros_rtt[i].destino) livre=&uvria_registros_rtt[i];
    if(livre) *livre=(uvria_RegistroRTT){largura,altura,cor,opcoes,amostras,profundidade,destino};
    destino->alvo=uvria_CXGSRenderToTexture_cria(uvria_novo(sizeof(uvria_AlvoTextura),0,0),largura,altura,cor,opcoes,amostras,profundidade);
}
