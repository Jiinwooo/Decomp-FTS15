/* Cor constante branca para a moldura do gol. */
#include "uvria_fts15_tipos.h"
typedef struct { float rgba[4]; } uvria_Registro_trave;
/* _Z19GoalFrameConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv @0016cc08 */
void uvria_GoalFrameConstantCB(const void *material,const void *propriedade,uvria_Registro_trave *destino,void *dados)
{
    (void)material;(void)propriedade;(void)dados;
    for(int i=0;i<4;i++)destino->rgba[i]=1.0f;
}
