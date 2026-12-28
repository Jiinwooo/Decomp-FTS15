/* Índices, ligação do buffer e mapeamento. */
#include "uvria_CXGSIndexList.h"
UVRIA_JOGO(glBindBuffer) extern void uvria_glBindBuffer(uint32_t,uint32_t);
UVRIA_JOGO(glMapBufferOES) extern uint8_t *uvria_glMapBufferOES(uint32_t,uint32_t);

/* _ZN13CXGSIndexList27RestorePlatformRenderStatesEv @00389324 */
void uvria_CXGSIndexList_RestorePlatformRenderStates(uvria_CXGSIndexList *este)
{
    (void)este;
    uvria_glBindBuffer(0x8893,0);
}
/* _ZN13CXGSIndexList25SetUpPlatformRenderStatesEv @0038930c
*/
void uvria_CXGSIndexList_SetUpPlatformRenderStates(uvria_CXGSIndexList *este)
{
    if(este->modo!=3)uvria_glBindBuffer(0x8893,este->buffer_plataforma);
}
/* _ZN13CXGSIndexList4LockEv @0038920c
*/
void uvria_CXGSIndexList_Lock(uvria_CXGSIndexList *este)
{
    este->estado=1;
    if(este->modo!=3){
        uvria_glBindBuffer(0x8893,este->buffer_plataforma);
        if(este->modo!=4)este->dados=uvria_glMapBufferOES(0x8893,0x88b9);
    }
    este->cursor=este->dados+este->usados;
}

UVRIA_JOGO(glGenBuffers) extern void uvria_glGenBuffers(int,uint32_t *);
UVRIA_JOGO(glBufferData) extern void uvria_glBufferData(uint32_t,intptr_t,const void *,uint32_t);
UVRIA_JOGO(glUnmapBufferOES) extern uint8_t uvria_glUnmapBufferOES(uint32_t);
UVRIA_JOGO(glFlush) extern void uvria_glFlush(void);

/* _ZN13CXGSIndexList30InitialisePlatformRenderStatesE29EXGSVertexList_DataVolatility @00389180 : no fim ela solta o buffer de vértices (0x8892), não o de índices
*/
void uvria_CXGSIndexList_InitialisePlatformRenderStates(uvria_CXGSIndexList *este,int modo)
{
    if(modo==3)return;
    uvria_glGenBuffers(1,&este->buffer_plataforma);
    uvria_glBindBuffer(0x8893,este->buffer_plataforma);
    if(modo==0||modo==1||modo==2||modo==4)
        uvria_glBufferData(0x8893,(int32_t)(este->capacidade*sizeof(uint16_t)),este->dados,modo?0x88e8:0x88e4);
    uvria_glBindBuffer(0x8892,0);
    uvria_glFlush();
}
/* _ZN13CXGSIndexList6UnlockEv @00389264
*/
void uvria_CXGSIndexList_Unlock(uvria_CXGSIndexList *este)
{
    if(este->modo==4){
        int32_t bytes=(int32_t)(este->capacidade*sizeof(uint16_t));
        uvria_glBufferData(0x8893,bytes,NULL,0x88e8);
        uvria_glBufferData(0x8893,bytes,este->dados,0x88e8);
        uvria_glBindBuffer(0x8893,0);
        este->usados=(uint32_t)(este->cursor-este->dados);
    }else if(este->modo!=3){
        uvria_glUnmapBufferOES(0x8893);
        uvria_glBindBuffer(0x8893,0);
        este->usados=(uint32_t)(este->cursor-este->dados);
        este->dados=NULL;
        uvria_glFlush();
    }
    este->estado=0;
}
