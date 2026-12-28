/* Posição, estado e metadados de um arquivo dentro de um pacote. */
#include "uvria_CXGSFile_PAK.h"
UVRIA_JOGO(_ZTV12CXGSFile_PAK) extern const void *const uvria_vt_CXGSFile_PAK[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN12CXGSFile_PAK5WriteEPKvx @003a0918 */
int64_t uvria_CXGSFile_PAK_Write(uvria_CXGSFile_PAK *este,const void *origem,int64_t bytes)
{
    (void)origem; (void)bytes; este->erro=14; return -1;
}

/* _ZN12CXGSFile_PAK6GetPosEv @003a092c */
int64_t uvria_CXGSFile_PAK_GetPos(uvria_CXGSFile_PAK *este)
{
    if(este->entrada) return este->posicao;
    este->erro=14; return -1;
}

/* _ZN12CXGSFile_PAK4SeekExi @003a0954
*/
int64_t uvria_CXGSFile_PAK_Seek(uvria_CXGSFile_PAK *este,int64_t deslocamento,int origem)
{
    if(este->entrada){
        uint64_t nova=(uint64_t)deslocamento;
        if(origem==2) nova=(uint64_t)este->atributos.tamanho-nova;
        else if(origem!=0) nova+=este->posicao;
        if((int64_t)nova>=0 && (int64_t)nova<=este->atributos.tamanho){
            este->posicao=(uint32_t)nova; return este->posicao;
        }
    }
    este->erro=14; return -1;
}

/* _ZN12CXGSFile_PAK13GetAttributesEv @003a09ec */
uvria_AtributosPAK * uvria_CXGSFile_PAK_GetAttributes(uvria_CXGSFile_PAK *este)
{
    return &este->atributos;
}

/* _ZN12CXGSFile_PAK5CloseEv @003a09f4 */
bool uvria_CXGSFile_PAK_Close(uvria_CXGSFile_PAK *este)
{
    este->entrada=NULL; return true;
}

/* _ZN12CXGSFile_PAK6IsOpenEv @003a0a04 */
bool uvria_CXGSFile_PAK_IsOpen(uvria_CXGSFile_PAK *este)
{
    return este->entrada!=NULL;
}

/* _ZN12CXGSFile_PAK15GetAsyncHandlerEv @003a0a14 */
uvria_FilaArquivo * uvria_CXGSFile_PAK_GetAsyncHandler(uvria_CXGSFile_PAK *este)
{
    uvria_CXGSFile *arquivo=este->sistema->hospedeiro;
    return arquivo->vt->fila(arquivo);
}

/* _ZN12CXGSFile_PAK12GetModeFlagsEv @003a0a28 */
int uvria_CXGSFile_PAK_GetModeFlags(uvria_CXGSFile_PAK *este)
{
    (void)este; return 1;
}

/* _ZN12CXGSFile_PAKD2Ev @003a0440 */
uvria_CXGSFile_PAK *uvria_CXGSFile_PAK_destroi(uvria_CXGSFile_PAK *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_PAK+2);
    este->entrada=NULL; return este;
}

/* _ZN12CXGSFile_PAKD0Ev @003a046c */
void uvria_CXGSFile_PAK_destroi_e_apaga(uvria_CXGSFile_PAK *este)
{
    uvria_apaga(este);
}

