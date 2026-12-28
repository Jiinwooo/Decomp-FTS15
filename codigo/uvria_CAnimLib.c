#include "uvria_CAnimLib.h"
UVRIA_JOGO(_Z17SAT_FreeAnimationP12TSATAnim_TSX) extern void uvria_SAT_FreeAnimation(void *);

/* _ZN8CAnimLibD2Ev @0017a904 : os cinco últimos slots não são percorridos na original. */
uvria_BibAnim *uvria_CAnimLib_destroi(uvria_BibAnim *este)
{
    for(unsigned i=0;i<1531;i++){if(este->animacoes[i]) uvria_SAT_FreeAnimation(este->animacoes[i]); este->animacoes[i]=NULL; este->ativas[i]=0;}
    if(este->arquivo) este->arquivo->vt->apaga(este->arquivo); este->hospedeiro=NULL; return este;
}
