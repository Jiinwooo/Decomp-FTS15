/* Identifica o material da bola antes de escolher a textura da camada. */
#include "uvria_CXGSTextureManager.h"
typedef struct {const char *nome;uint32_t id;} uvria_IdMaterialBola;
typedef struct {uvria_EntradaTextura *entradas;int reservado,capacidade;} uvria_TabelaTexturaBola;
UVRIA_LAYOUT32(uvria_TabelaTexturaBola,capacidade,8);
UVRIA_JOGO(XGS_pTex) extern uvria_TabelaTexturaBola *uvria_XGS_pTex;
UVRIA_JOGO(dado_00706534) extern uint32_t uvria_travaMaterialBola;
UVRIA_JOGO(dado_00706530) extern uint32_t uvria_idMaterialBola;
UVRIA_JOGO(dado_006c342c) extern int uvria_texturaDifusaBola;
UVRIA_JOGO(dado_006c3430) extern int uvria_texturaBrilhoBola;
UVRIA_JOGO(__cxa_guard_acquire) extern int uvria_guard_acquire(uint32_t *);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uint32_t *);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
/* _Z14BallMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv @0017aba4
*/
void uvria_BallMaterialCB(const uvria_IdMaterialBola *id,int camada,uvria_CXGSTexture **saida,void *contexto)
{
    (void)contexto;
    if(!(__atomic_load_n(&uvria_travaMaterialBola,__ATOMIC_ACQUIRE)&1u) && uvria_guard_acquire(&uvria_travaMaterialBola)){
        uvria_idMaterialBola=uvria_XGSHash("ball");uvria_guard_release(&uvria_travaMaterialBola);
    }
    if(id->id!=uvria_idMaterialBola)return;
    int i=camada?uvria_texturaBrilhoBola:uvria_texturaDifusaBola;
    *saida=i>=0 && i<uvria_XGS_pTex->capacidade?uvria_XGS_pTex->entradas[i].textura:NULL;
}
