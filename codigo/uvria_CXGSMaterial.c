#include "uvria_CXGSMaterial.h"
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(_Z23XGSGetDescriptorFromFVFP20TXGSVertexDescriptorjjbb) extern void uvria_XGSGetDescriptorFromFVF(void *,unsigned,unsigned,bool,bool);

/* _ZN12CXGSMaterial21BuildVertexDescriptorEP20TXGSVertexDescriptori @0039932c */
void uvria_CXGSMaterial_BuildVertexDescriptor(uvria_Material *este,void *descritor,int formato)
{
    uvria_XGSGetDescriptorFromFVF(descritor,(unsigned)formato,este->formato,este->normal,este->cor);
}

/* _ZN12CXGSMaterialC2Ev @00397eb8 */
uvria_Material *uvria_CXGSMaterial_cria(uvria_Material *este)
{
    este->opcoes=0; este->tecnica=0; este->ativo=0;
    memset(este->camadas,0,sizeof este->camadas);
    este->cor=0; este->normal=0; este->formato=0; memset(este->marcas,0,sizeof este->marcas);
    este->indice[0]=este->indice[1]=-1; este->auxiliar=este->usuario=NULL;
    memcpy(este->nome,"unnamed",sizeof "unnamed"); este->chave=uvria_XGSHash(este->nome);
    memset(este->parametros,0,sizeof este->parametros);
    memset(este->unidades,255,sizeof este->unidades); return este;
}
/* _ZN12CXGSMaterialD2Ev @00398170 */
uvria_Material *uvria_CXGSMaterial_destroi(uvria_Material *este) { return este; }

