/* Constantes do sombreador dos personagens. */
#include "uvria_fts15_tipos.h"
typedef struct { const char *nome; } uvria_Uniforme_jogador;
typedef struct { float rgba[4]; } uvria_Registro_jogador;
UVRIA_JOGO(_ZN13CGfxCharacter20s_fAtlasDiscardAlphaE) extern float uvria_CGfxCharacter_s_fAtlasDiscardAlpha;
/* _Z16PlayerConstantCBPK12CXGSMatLibIDS1_R15CShaderRegisterPv @0017e7ec
*/
void uvria_PlayerConstantCB(const void *material,const uvria_Uniforme_jogador *propriedade,uvria_Registro_jogador *destino,void *dados)
{
    (void)material;(void)dados;
    if(strcmp(propriedade->nome,"DiscardAlpha")==0)destino->rgba[3]=uvria_CGfxCharacter_s_fAtlasDiscardAlpha;
    else {destino->rgba[0]=destino->rgba[1]=1.0f;destino->rgba[2]=destino->rgba[3]=0.0f;}
}
