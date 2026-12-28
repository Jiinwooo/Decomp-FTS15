/* Animação e descarte dos 128 modelos temporários da interface. */
#include "uvria_CUI3D.h"
typedef struct {
    uint8_t desconhecido_0[0x12c];
    uvria_CXGSVector32 posicao;
    uint8_t desconhecido_138[0x10];
    uvria_CXGSVector32 passo;
    int32_t restante;
    uint8_t desconhecido_158[4];
    uvria_ModeloUI3D *modelo;
    uint8_t desconhecido_160[0x10];
} uvria_ItemUI3D_3;
UVRIA_LAYOUT32(uvria_ItemUI3D_3,posicao,0x12c);
UVRIA_LAYOUT32(uvria_ItemUI3D_3,passo,0x148);
UVRIA_LAYOUT32(uvria_ItemUI3D_3,restante,0x154);
UVRIA_LAYOUT32(uvria_ItemUI3D_3,modelo,0x15c);
UVRIA_TAMANHO32(uvria_ItemUI3D_3,0x170);
UVRIA_JOGO(_ZN5CUI3D7m_tItemE) extern uvria_ItemUI3D_3 uvria_CUI3D_itens[128];
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(uvria_ModeloUI3D *modelo);
/* _ZN5CUI3D6UpdateEf @0036ddd0
*/
void uvria_CUI3D_Update(float tempo)
{
    (void)tempo;
    for (size_t i=0;i<sizeof uvria_CUI3D_itens/sizeof *uvria_CUI3D_itens;i++) {
        uvria_ItemUI3D_3 *item=&uvria_CUI3D_itens[i];
        if (item->restante<=0) continue;
        --item->restante;
        item->posicao.x=item->passo.x+item->posicao.x;
        item->posicao.y=item->passo.y+item->posicao.y;
        item->posicao.z=item->passo.z+item->posicao.z;
        if (item->restante==0) {
            item->restante=0;
            if (item->modelo) uvria_CModelManager_FreeModel(item->modelo);
            item->modelo=NULL;
        }
    }
}
