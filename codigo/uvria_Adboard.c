/* Parâmetros do sombreador das placas do estádio. */
#include "uvria_fts15_tipos.h"
typedef struct { uint32_t canal[4]; } uvria_Registro_placa;
typedef struct { uint32_t primeiro,segundo; } uvria_Animacao_placa;
/* _Z17AdboardConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv @0015bc10 */
void uvria_AdboardConstantCB(const void *material,const void *propriedade,uvria_Registro_placa *destino,const uvria_Animacao_placa *animacao)
{
    (void)material;(void)propriedade;
    destino->canal[0]=0;destino->canal[1]=animacao->segundo;destino->canal[2]=destino->canal[3]=0;
}
