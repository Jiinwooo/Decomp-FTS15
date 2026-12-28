/* Textura selecionada pelo nome do efeito; sem acesso real a arquivo durante o teste. */
#include "uvria_fts15_tipos.h"
typedef struct uvria_Textura_particula uvria_Textura_particula;
typedef struct { uint8_t dados[0x58 + UVRIA_PONTEIROS(1)]; } uvria_Opcoes_particula;
typedef struct { uint32_t cabecalho;uvria_Opcoes_particula opcoes; } uvria_Opcoes_globais_particula;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_Opcoes_globais_particula uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN16CXGSTextureCache10GetTextureEPKcRK18CXGSTexLoadOptionsj) extern uvria_Textura_particula *uvria_CXGSTextureCache_GetTexture(const char *nome,const uvria_Opcoes_particula *opcoes,unsigned modo);
/* _Z18ParticleMaterialCBPK12CXGSMatLibIDiRP11CXGSTexturePv @0036af90 */
void uvria_ParticleMaterialCB(const void *material,int unidade,uvria_Textura_particula **destino,const char *nome)
{
    (void)material;(void)unidade;if(nome)*destino=uvria_CXGSTextureCache_GetTexture(nome,&uvria_g_tGlobalTexLoadOptions.opcoes,1);
}
