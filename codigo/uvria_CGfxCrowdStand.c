/* Construção da arquibancada e constantes de animação do shader. */
#include "uvria_CGfxCrowd.h"
extern void uvria_CGfxCrowdStand_Shutdown(uvria_Arquibancada *);
typedef struct { float x,y,z,w; } uvria_ConstanteTorcida;

/* _ZN14CGfxCrowdStand19CrowdAnimConstantCBEPK12CXGSMatLibIDS2_R15CShaderRegisterPv @001629d8 */
void uvria_CGfxCrowdStand_CrowdAnimConstantCB(const void *material,const void *codigo,uvria_ConstanteTorcida *saida,const uvria_AnimacaoTorcida *anim)
{
    (void)material; (void)codigo; saida->x=0.03125f; saida->y=anim->fase+0.001f; saida->z=0; saida->w=0;
}

/* _ZN14CGfxCrowdStandC2Ev @00161490 */
uvria_Arquibancada *uvria_CGfxCrowdStand_cria(uvria_Arquibancada *este){ memset(este,0,sizeof(*este)); return este; }
/* _ZN14CGfxCrowdStandD1Ev @001614cc */
uvria_Arquibancada *uvria_CGfxCrowdStand_destroi(uvria_Arquibancada *este){ uvria_CGfxCrowdStand_Shutdown(este); return este; }

typedef struct {uint32_t passo,quantos; uint8_t itens[4];} uvria_SecoesTorcida;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* _ZN14CGfxCrowdStand8ShutdownEv @001614e0
*/
void uvria_CGfxCrowdStand_Shutdown(uvria_Arquibancada *este)
{
    if(este->bloco_secoes){uvria_apaga_vetor(UVRIA_DONO_DE(este->bloco_secoes,uvria_SecoesTorcida,itens));este->bloco_secoes=NULL;}
    if(este->lugares){uvria_apaga_vetor(este->lugares);este->lugares=NULL;}
    if(este->vertices){este->vertices->vt->destroi_e_apaga(este->vertices);este->vertices=NULL;}
    if(este->indices){este->indices->vt->destroi_e_apaga(este->indices);este->indices=NULL;}
    if(este->detalhe){este->detalhe->vt->destroi_e_apaga(este->detalhe);este->detalhe=NULL;}
}


