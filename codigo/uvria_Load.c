/* Adaptadores de carregamento de texturas. */
#include "uvria_fts15_tipos.h"
typedef struct {uint8_t desc[16 + UVRIA_PONTEIROS(1)];uint8_t usa_mips;} uvria_Opcoes_img;
typedef struct {uint8_t desc[16];int niveis;} uvria_Textura_img;
UVRIA_JOGO(_Z12LoadBmpData2PKviRK18CXGSTexLoadOptionsb) extern uvria_Textura_img *uvria_LoadBmpData2(const void *dados,int n,const uvria_Opcoes_img *o,bool extra);
UVRIA_JOGO(_Z12LoadJpgData2PKviRK18CXGSTexLoadOptionsb) extern uvria_Textura_img *uvria_LoadJpgData2(const void *dados,int n,const uvria_Opcoes_img *o,bool extra);
UVRIA_JOGO(_Z12LoadTgaData2PKviRK18CXGSTexLoadOptionsb) extern uvria_Textura_img *uvria_LoadTgaData2(const void *dados,int n,const uvria_Opcoes_img *o,bool extra);
UVRIA_JOGO(_ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter) extern void uvria_CXGSTexture_RebuildMipMaps(uvria_Textura_img *textura,int filtro);
/* _Z7LoadBmpPKviRK18CXGSTexLoadOptionsb @003ca904
*/
uvria_Textura_img * uvria_LoadBmp(const void *dados,int n,const uvria_Opcoes_img *o,bool ignorado)
{
    (void)ignorado;uvria_Textura_img *t=uvria_LoadBmpData2(dados,n,o,false);
    if(!o->usa_mips)t->niveis=1;uvria_CXGSTexture_RebuildMipMaps(t,-1);return t;
}
/* _Z7LoadJpgPKviRK18CXGSTexLoadOptionsb @003cd8e4 */
uvria_Textura_img * uvria_LoadJpg(const void *dados,int n,const uvria_Opcoes_img *o,bool ignorado)
{
    (void)ignorado;return uvria_LoadJpgData2(dados,n,o,false);
}
/* _Z7LoadTgaPKviRK18CXGSTexLoadOptionsb @003ce518 */
uvria_Textura_img * uvria_LoadTga(const void *dados,int n,const uvria_Opcoes_img *o,bool ignorado)
{
    (void)ignorado;return uvria_LoadTgaData2(dados,n,o,false);
}
