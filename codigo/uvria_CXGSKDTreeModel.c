#include "uvria_CXGSModel.h"

#include "uvria_CXGSKDTree.h"
typedef struct {uvria_CXGSModel base;uint8_t desconhecido_60[0x11c];uvria_ArvoreKD *arvore;} uvria_ModeloKD;
typedef struct {uint32_t passo,quantos;uvria_TrianguloKD itens[4];} uvria_TriangulosModeloKD;
UVRIA_LAYOUT32(uvria_ModeloKD,arvore,0x17c);
UVRIA_JOGO(_ZTV15CXGSKDTreeModel) extern const void *const uvria_vt_CXGSKDTreeModel[];
UVRIA_JOGO(_ZN9CXGSModelD1Ev) extern uvria_CXGSModel *uvria_CXGSModel_destroi(uvria_CXGSModel *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static uvria_ModeloKD *encerrar(uvria_ModeloKD *este)
{
    este->base.vt=(const uvria_ModeloVT *)(uvria_vt_CXGSKDTreeModel+2);
    uvria_ArvoreKD *a=este->arvore;
    if(a){if(a->nos)uvria_apaga_vetor(a->nos);if(a->indices)uvria_apaga_vetor(a->indices);
        if(a->triangulos)uvria_apaga_vetor(UVRIA_DONO_DE(a->triangulos,uvria_TriangulosModeloKD,itens));
        if(a->vertices)uvria_apaga_vetor(a->vertices);uvria_apaga(a);}
    return (uvria_ModeloKD *)uvria_CXGSModel_destroi(&este->base);
}
/* _ZN15CXGSKDTreeModelD2Ev @0043d9c8
*/
uvria_ModeloKD *uvria_CXGSKDTreeModel_destroi(uvria_ModeloKD *este) { return encerrar(este); }
/* _ZN15CXGSKDTreeModelD0Ev @0043da54 */
void uvria_CXGSKDTreeModel_destroi_e_apaga(uvria_ModeloKD *este)
{ uvria_apaga(uvria_CXGSKDTreeModel_destroi(este)); }

