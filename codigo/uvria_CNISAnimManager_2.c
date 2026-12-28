/* Seleção de uma variante de animação de cena e consulta à animação comum. */
#include "uvria_fts15_tipos.h"
typedef struct {uint32_t id; void *animacoes; uint8_t variantes;} uvria_AnimNISCache_2;
typedef struct {uvria_AnimNISCache_2 **lista;uint8_t total;} uvria_CNISAnimManager_2;
UVRIA_LAYOUT32(uvria_CNISAnimManager_2,total,4);
UVRIA_LAYOUT32(uvria_AnimNISCache_2,variantes,8);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_ZN12CAnimManager9GetAnimIDEj) extern int uvria_CAnimManager_GetAnimID(uint32_t id);

/* _ZNK15CNISAnimManager9CacheAnimEji @002df130
*/
int uvria_CNISAnimManager_CacheAnim(const uvria_CNISAnimManager_2 *este,uint32_t id,int indice)
{
    for(int i=0;i<este->total;i++){
        uvria_AnimNISCache_2 *a=este->lista[i];
        if(a->id==id){
            if(indice<0&&a->variantes)indice=uvria_XSYS_Random(a->variantes);
            break;
        }
    }
    for(int i=0;i<este->total;i++){
        uvria_AnimNISCache_2 *a=este->lista[i];
        if(a->id==id){
            if(indice==-1)uvria_XSYS_Random(a->variantes);
            return indice;
        }
    }
    uvria_CAnimManager_GetAnimID(id);
    return indice;
}
