/* Forma a máscara de atributos do vértice até o descritor terminal. */
#include "uvria_fts15_tipos.h"
typedef struct {int formato,uso,indice,reservado[2];} uvria_AtributoFVF;
UVRIA_TAMANHO_FIXO(uvria_AtributoFVF,20);
/* _Z23XGSGetFVFFromDescriptorPK20TXGSVertexDescriptor @003885f8
*/
uint32_t uvria_XGSGetFVFFromDescriptor(const uvria_AtributoFVF *atributos)
{
    uint32_t fvf=0;
    for(const uvria_AtributoFVF *p=atributos;p->formato!=-1;p++){
        int f=p->formato;
        switch(p->uso){
        case 0:if(f==1)fvf|=4;else if(f==2)fvf|=1;else if(f==18)fvf|=3;else if(f==22)fvf|=5;else if(f==49)fvf|=2;break;
        case 3:case 6:{unsigned campo=f==2?1u:f==20?3u:f==26?2u:0u;fvf|=campo<<(p->uso==3?12:20);break;}
        case 5:if(f==21)fvf|=0x200;else if(f==1)fvf|=0x100;
            fvf=(fvf&0xffffffu)|(p->indice==1?0x02000000u:0x01000000u);break;
        case 10:fvf|=0x10;break;
        }
    }
    return fvf;
}
