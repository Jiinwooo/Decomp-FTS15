/* Leitura com dois buffers e delegação ao arquivo hospedeiro. */
#include "uvria_CXGSFile_Buffered.h"
UVRIA_JOGO(_ZTV17CXGSFile_Buffered) extern const void *const uvria_vt_CXGSFile_Buffered[];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN17CXGSFile_Buffered10FillBufferEix) extern bool uvria_CXGSFile_Buffered_FillBuffer(uvria_CXGSFile_Buffered *,int,int64_t);
UVRIA_JOGO(_ZN17CXGSFile_Buffered5CloseEv) extern bool uvria_CXGSFile_Buffered_Close(uvria_CXGSFile_Buffered *);
static void encerrar(uvria_CXGSFile_Buffered *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_Buffered+2);
    uvria_CXGSFile_Buffered_Close(este);
}

/* _ZN17CXGSFile_Buffered6GetPosEv @003af4f4 */
int64_t uvria_CXGSFile_Buffered_GetPos(uvria_CXGSFile_Buffered *este)
{
    return este->origem ? este->posicao : -1;
}

/* _ZN17CXGSFile_Buffered13GetAttributesEv @003af848 */
const uvria_AtributosArquivo * uvria_CXGSFile_Buffered_GetAttributes(uvria_CXGSFile_Buffered *este)
{
    return este->origem ? este->origem->vt->atributos(este->origem) : NULL;
}

/* _ZN17CXGSFile_Buffered6IsOpenEv @003afb2c */
bool uvria_CXGSFile_Buffered_IsOpen(uvria_CXGSFile_Buffered *este)
{
    return este->origem!=NULL;
}

/* _ZN17CXGSFile_Buffered12ReadCallbackEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv @003afb3c */
void uvria_CXGSFile_Buffered_ReadCallback(void *evento,const uvria_RetornoBuf *retorno,void *contexto)
{
    (void)evento; (void)contexto;
    uvria_CXGSFile_Buffered *dono=retorno->dono;
    dono->ocupado[retorno->destino==dono->bloco[0] ? 0 : 1]=0;
    if(retorno->resultado<0) dono->erro=retorno->origem->erro;
}

/* _ZN17CXGSFile_Buffered15GetAsyncHandlerEv @003afb7c */
uvria_FilaArquivo * uvria_CXGSFile_Buffered_GetAsyncHandler(uvria_CXGSFile_Buffered *este)
{
    return este->origem ? este->origem->vt->fila(este->origem) : NULL;
}

/* _ZN17CXGSFile_Buffered12GetModeFlagsEv @003afb98 */
int uvria_CXGSFile_Buffered_GetModeFlags(uvria_CXGSFile_Buffered *este)
{
    return este->origem ? este->origem->vt->modo(este->origem) : -1;
}

/* _ZN17CXGSFile_BufferedC2EP8CXGSFilejj13EXGSMemHeapID @003ae7e8
*/
uvria_CXGSFile_Buffered *uvria_CXGSFile_Buffered_cria(uvria_CXGSFile_Buffered *este,uvria_CXGSFile *origem,unsigned capacidade,unsigned alinhamento,int heap)
{
    if(!alinhamento) alinhamento=1;
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_Buffered+2);
    este->origem=origem; este->alinhamento=alinhamento; este->capacidade=capacidade & (0u-alinhamento);
    este->bloco[0]=uvria_novo_vetor(este->capacidade,heap,0);
    este->bloco[1]=uvria_novo_vetor(este->capacidade,heap,0);
    memset(este->ocupado,0,sizeof este->ocupado); este->inicio[0]=-1; este->inicio[1]=-1; este->erro=0;
    este->posicao=origem->vt->posicao(origem); este->tamanho=origem->vt->atributos(origem)->tamanho;
    if(uvria_CXGSFile_Buffered_FillBuffer(este,0,este->posicao))
        uvria_CXGSFile_Buffered_FillBuffer(este,1,(int64_t)((uint64_t)este->posicao+este->capacidade));
    return este;
}

/* _ZN17CXGSFile_BufferedD1Ev @003aebd8 */
uvria_CXGSFile_Buffered *uvria_CXGSFile_Buffered_destroi(uvria_CXGSFile_Buffered *este)
{
    encerrar(este); return este;
}

/* _ZN17CXGSFile_BufferedD0Ev @003aec10 */
void uvria_CXGSFile_Buffered_destroi_e_apaga(uvria_CXGSFile_Buffered *este)
{
    encerrar(este); uvria_apaga(este);
}

