/* Composição do canal alfa. */
#include "uvria_fts15_tipos.h"
/* _Z13XColCopyAlphajj @0018e74c */
uint32_t uvria_XColCopyAlpha(uint32_t cor,uint32_t alfa)
{
    return (cor&0x00ffffffu)|(alfa&0xff000000u);
}
