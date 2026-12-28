/* Reconhecimento dos cinco formatos pelos campos lidos pelo jogo. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t a,b,c,d,resto[28]; } uvria_Prefixo_img;
typedef struct { uint32_t tamanho,descr[10],assinatura; } uvria_Pvr_img;
typedef struct { uint8_t id,paleta,tipo,descr[13],bits,fim; } uvria_Tga_img;
/* _Z5IsBmpPKvi @003ca268
*/
bool uvria_IsBmp(const uvria_Prefixo_img *p,int tamanho)
{
    return tamanho>54&&p->a=='B'&&p->b=='M';
}
/* _Z5IsJpgPKvi @003cd620
*/
bool uvria_IsJpg(const char *s,int tamanho)
{
    if(tamanho<=31)return false;
    for(int i=0;i<28;++i) if(!strncmp(&s[i],"JFIF",4)||!strncmp(&s[i],"Exif",4))return true;return false;
}
/* _Z5IsPvrPKvi @003cdb90
*/
bool uvria_IsPvr(const uvria_Pvr_img *p,unsigned tamanho)
{
    return tamanho>51&&(p->tamanho==52||p->tamanho==56)&&p->assinatura==0x21525650;
}
/* _Z5IsTgaPKvi @003cdef8
*/
bool uvria_IsTga(const uvria_Tga_img *p,unsigned tamanho)
{
    if(tamanho<18||p->paleta>1||p->tipo>15)return false;
    if((p->tipo&3)==3){if(p->bits!=8)return false;}else if(p->bits!=8&&p->bits!=16&&p->bits!=24&&p->bits!=32)return false;
    return p->tipo!=0;
}
/* _Z5IsPngPKvi @003ef5c4
*/
bool uvria_IsPng(const uvria_Prefixo_img *p,int tamanho)
{
    return tamanho>3&&p->a==0x89&&p->b=='P'&&p->c=='N'&&p->d=='G';
}
