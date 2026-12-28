/* Vínculos de navegação entre os oito componentes selecionáveis da tela. */
#include "uvria_CFEComponent.h"
typedef struct {
    uvria_CFEComponent *componente,*acima,*abaixo,*esquerda,*direita;
} uvria_VinculoControle;
UVRIA_TAMANHO32(uvria_VinculoControle,0x14);
UVRIA_JOGO(_ZN14CFECompControl17m_tComponentLinksE) extern uvria_VinculoControle uvria_CFECompControl_vinculos[8];
UVRIA_JOGO(_ZN14CFECompControl17m_iComponentCountE) extern int32_t uvria_CFECompControl_total;
UVRIA_JOGO(_ZN14CFECompControl18m_iActiveComponentE) extern int32_t uvria_CFECompControl_ativo;
/* _ZN14CFECompControl16ProcessComponentEv @001cfde4 */
void uvria_CFECompControl_ProcessComponent(void){}
/* _ZN14CFECompControl5ClearEv @001cfde8 */
void uvria_CFECompControl_Clear(void)
{
    memset(uvria_CFECompControl_vinculos,0,sizeof uvria_CFECompControl_vinculos);
    uvria_CFECompControl_ativo=0;
}
/* _ZN14CFECompControl12AddComponentEiP12CFEComponentS1_S1_S1_S1_ @001cfd00
*/
void uvria_CFECompControl_AddComponent(int32_t id,uvria_CFEComponent *componente,uvria_CFEComponent *acima,uvria_CFEComponent *abaixo,uvria_CFEComponent *esquerda,uvria_CFEComponent *direita)
{
    if(id == 0){
        memset(uvria_CFECompControl_vinculos,0,sizeof uvria_CFECompControl_vinculos);
        uvria_CFECompControl_total=0; /* O índice zero deixa o total final em um. */
        uvria_CFECompControl_ativo=0;
    }
    uvria_VinculoControle *v=&uvria_CFECompControl_vinculos[id];
    v->componente=componente;v->acima=acima;v->abaixo=abaixo;v->esquerda=esquerda;v->direita=direita;
    if(uvria_CFECompControl_total<=id)uvria_CFECompControl_total=id + 1;
}
