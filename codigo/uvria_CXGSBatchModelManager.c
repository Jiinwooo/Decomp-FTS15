/* Preparo das listas e inserção dos lotes de desenho. */
#include "uvria_CXGSBatchModelManager.h"
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN17CXGSBatchModelBinC1EP21CXGSBatchModelManagerPS_iPKcS4_b) extern uvria_LoteModelo *uvria_CXGSBatchModelBin_cria(uvria_LoteModelo *,uvria_GestorLotesModelo *,uvria_LoteModelo *,int,const char *,const char *,bool);
UVRIA_JOGO(_ZN14CXGSVertexList4LockEv) extern void uvria_CXGSVertexList_Lock(uvria_CXGSVertexList *);
UVRIA_JOGO(_ZN14CXGSVertexList6UnlockEi) extern void uvria_CXGSVertexList_Unlock(uvria_CXGSVertexList *,int);

/* _ZN21CXGSBatchModelManager6AddBinEP17CXGSBatchModelBiniPKcS3_b @0037abf0
*/
uvria_LoteModelo *uvria_CXGSBatchModelManager_AddBin(uvria_GestorLotesModelo *este,uvria_LoteModelo *origem,int capacidade,const char *nome,const char *textura,bool opcao)
{
    uvria_LoteModelo *novo=uvria_novo(sizeof(*novo),0,0);
    novo=uvria_CXGSBatchModelBin_cria(novo,este,origem,capacidade,nome,textura,opcao);
    este->lotes[este->total++]=novo;
    return novo;
}

/* _ZN21CXGSBatchModelManager5BeginEv @0037acf0
*/
void uvria_CXGSBatchModelManager_Begin(uvria_GestorLotesModelo *este)
{
    uvria_CXGSVertexList_Lock(este->listas[este->atual]); este->destinos[este->atual]=este->listas[este->atual]->dados;
}

/* _ZN21CXGSBatchModelManager3EndEv @0037ad20
*/
void uvria_CXGSBatchModelManager_End(uvria_GestorLotesModelo *este)
{
    uvria_CXGSVertexList_Unlock(este->listas[este->atual],este->total_vertices);
}

/* _ZN21CXGSBatchModelManager9SetMatrixER12CXGSMatrix32 @0037b250 */
void uvria_CXGSBatchModelManager_SetMatrix(uvria_GestorLotesModelo *este,const uvria_CXGSMatrix32 *matriz)
{
    este->matriz=*matriz;
}


UVRIA_JOGO(dado_00843b10) extern uvria_CXGSMatrix32 uvria_matrizTemporariaVetor;

/* FUN_00389b50 @00379b50 */
void uvria_CXGSBatchModelManager_grava_matriz(const uvria_CXGSMatrix32 *matriz) { uvria_matrizTemporariaVetor=*matriz; }

static void enfileira(uvria_LoteModelo *lote,uint32_t numero)
{
    lote->comandos[lote->total_comandos++]=(void *)(uintptr_t)numero;
}
/* _ZN21CXGSBatchModelManager10SetTextureEiiP11CXGSTexture @0037b190 : fecha o trecho já juntado e troca a textura da etapa
*/
void uvria_CXGSBatchModelManager_SetTexture(uvria_GestorLotesModelo *este,int qual,int etapa,uvria_CXGSTexture *textura)
{
    uvria_LoteModelo *lote=este->lotes[qual];
    if(lote->texturas[etapa]==textura)return;
    if(lote->pendentes){
        enfileira(lote,0);
        enfileira(lote,(uint32_t)lote->inicio);
        enfileira(lote,(uint32_t)lote->pendentes);
        lote->inicio+=lote->pendentes; lote->pendentes=0;
    }
    enfileira(lote,(uint32_t)etapa^0x80000000u);
    lote->comandos[lote->total_comandos++]=textura;
    lote->texturas[etapa]=textura;
}
