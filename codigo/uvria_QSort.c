/* Comparações usadas pelas listas, classificação e placar. */
#include "uvria_fts15_tipos.h"
typedef struct { float x,y; } uvria_Vertice_sort;
typedef struct { const void *secao; float altura; int32_t degrau; } uvria_Secao_sort;      /* a mesma de uvria_SecaoOrdenada_3 */
UVRIA_LAYOUT32(uvria_Secao_sort,altura,4);
typedef struct { uint8_t dados[16]; int preco; } uvria_Oferta_sort;
typedef struct { uint8_t dados[4]; int data; } uvria_Replay_sort;
typedef struct { uint8_t dados[8]; int tempo; } uvria_Gol_sort;
typedef struct { uint8_t dados[0x53]; int8_t posicao; } uvria_Atleta_sort;
UVRIA_JOGO(_Z7xstrcmpPKwS0_) extern int uvria_xstrcmp(const uvria_letra *a,const uvria_letra *b);
/* _Z14QSortTVertPosYPKvS0_ @001615e4 */
int uvria_QSortTVertPosY(const uvria_Vertice_sort *a,const uvria_Vertice_sort *b)
{
    return (int)(a->y - b->y);
}
/* _Z18QSortSectionHeightPKvS0_ @001625e0 */
int uvria_QSortSectionHeight(const uvria_Secao_sort *a,const uvria_Secao_sort *b)
{
    return (int)(a->altura - b->altura);
}
/* _Z19QSortTransfersPricePKvS0_ @001c0998
*/
int uvria_QSortTransfersPrice(const uvria_Oferta_sort *a,const uvria_Oferta_sort *b)
{
    if (b->preco == -1 && !a->preco) return 1;
    return (int)((uint32_t)b->preco - (uint32_t)a->preco);
}
/* _Z17QSortTeamNameInfoPKvS0_ @0021cc90 */
int uvria_QSortTeamNameInfo(const uvria_letra *a,const uvria_letra *b)
{
    return uvria_xstrcmp(a,b);
}
/* _Z15QSortReplayInfoPKvS0_ @0023e0d0 */
int uvria_QSortReplayInfo(const uvria_Replay_sort *a,const uvria_Replay_sort *b)
{
    return (int)((uint32_t)b->data - (uint32_t)a->data);
}
/* _Z24QSortScoreboardGoalTimesPKvS0_ @00293b68 */
int uvria_QSortScoreboardGoalTimes(const uvria_Gol_sort *a,const uvria_Gol_sort *b)
{
    return (int)((uint32_t)a->tempo - (uint32_t)b->tempo);
}
/* _Z13QSortPositionPKvS0_ @0031330c */
int uvria_QSortPosition(const uvria_Atleta_sort *a,const uvria_Atleta_sort *b)
{
    return (int)a->posicao - (int)b->posicao;
}
