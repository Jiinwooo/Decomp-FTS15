/* Materiais das linhas e do gramado, e parâmetros personalizados de iluminação. */
#include "uvria_CXGSTextureManager.h"
#include "uvria_CXGSColour.h"
typedef struct {uvria_EntradaTextura *entradas;int reservado,capacidade;} uvria_TabelaCampo;
typedef struct {const char *nome;uint32_t id;} uvria_IdCampo;
typedef struct {float x,y,z,w;} uvria_ConstanteCampo;
UVRIA_LAYOUT32(uvria_TabelaCampo,capacidade,8);
UVRIA_JOGO(XGS_pTex) extern uvria_TabelaCampo *uvria_XGS_pTex;
UVRIA_JOGO(GFXPITCH_iMudIndex) extern int uvria_GFXPITCH_iMudIndex;
UVRIA_JOGO(GFXPITCH_iCloudIndex) extern int uvria_GFXPITCH_iCloudIndex;
UVRIA_JOGO(GFXPITCH_iGrassIndex) extern int uvria_GFXPITCH_iGrassIndex;
UVRIA_JOGO(GFXPITCH_iLineIndex) extern int uvria_GFXPITCH_iLineIndex;
UVRIA_JOGO(GFXPITCH_pPitchLinesVertexList) extern void *uvria_GFXPITCH_pPitchLinesVertexList;
UVRIA_JOGO(GFXPITCH_pPatternTex) extern uvria_CXGSTexture *uvria_GFXPITCH_pPatternTex;
UVRIA_JOGO(dado_00704bd4) extern uint32_t uvria_travaCampo0;
UVRIA_JOGO(dado_00704bdc) extern uint32_t uvria_travaCampo1;
UVRIA_JOGO(dado_00704bd0) extern uint32_t uvria_idCampo0;
UVRIA_JOGO(dado_00704bd8) extern uint32_t uvria_idCampo1;
UVRIA_JOGO(dado_00704be0) extern float uvria_pitch_relogios;
UVRIA_JOGO(dado_006c3354) extern uvria_CXGSColour uvria_corCampo;
UVRIA_JOGO(__cxa_guard_acquire) extern int uvria_guard_acquire(uint32_t *);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uint32_t *);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
static void prepara_id(uint32_t *guarda,uint32_t *id,const char *nome)
{if(!(__atomic_load_n(guarda,__ATOMIC_ACQUIRE)&1u) && uvria_guard_acquire(guarda)){*id=uvria_XGSHash(nome);uvria_guard_release(guarda);}}

/* _Z15PitchMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv @00174574
*/
void uvria_PitchMaterialCB(const uvria_IdCampo *id,int camada,uvria_CXGSTexture **saida,void *contexto)
{
    (void)id;int indice;
    switch(camada){
        case 0:indice=contexto==uvria_GFXPITCH_pPitchLinesVertexList?uvria_GFXPITCH_iLineIndex:uvria_GFXPITCH_iGrassIndex;break;
        case 1:*saida=uvria_GFXPITCH_pPatternTex;return;
        case 2:indice=uvria_GFXPITCH_iMudIndex;break;
        case 3:indice=uvria_GFXPITCH_iCloudIndex;break;
        default:return;
    }
    *saida=indice>=0 && indice<uvria_XGS_pTex->capacidade?uvria_XGS_pTex->entradas[indice].textura:NULL;
}

/* _Z15PitchConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv @001746f4
*/
void uvria_PitchConstantCB(const uvria_IdCampo *material,const uvria_IdCampo *id,uvria_ConstanteCampo *valor,void *contexto)
{
    (void)material;(void)contexto;prepara_id(&uvria_travaCampo0,&uvria_idCampo0,"Custom0");prepara_id(&uvria_travaCampo1,&uvria_idCampo1,"Custom1");
    if(id->id==uvria_idCampo0)*valor=(uvria_ConstanteCampo){0,0,0,uvria_pitch_relogios};
    else if(id->id==uvria_idCampo1)*valor=(uvria_ConstanteCampo){uvria_corCampo.vermelho,uvria_corCampo.verde,uvria_corCampo.azul,1};
}
