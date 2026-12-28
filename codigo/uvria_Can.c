/* O validador PNG aceita qualquer textura sem alterar dimensões ou nome. */
#include "uvria_CXGSTexture.h"
/* _Z10CanSavePngP11CXGSTexturePiS1_Pc @003f0378 */
int uvria_CanSavePng(uvria_CXGSTexture *textura,int *largura,int *altura,char *nome)
{
    (void)textura;(void)largura;(void)altura;(void)nome;return 1;
}
