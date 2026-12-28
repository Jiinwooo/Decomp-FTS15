/* Posição, leitura e encerramento do asset. Contratos legados dos adaptadores
 * AAsset_seek e AAsset_read conservam deslocamento/pedido de 32 bits. */
#include "uvria_CXGSFile_Android.h"
UVRIA_JOGO(_ZTV16CXGSFile_Android) extern const void *const uvria_vt_CXGSFile_Android[];
UVRIA_JOGO(AAsset_close) extern void uvria_AAsset_close(void *);
UVRIA_JOGO(AAsset_seek) extern int32_t uvria_AAsset_seek(void *,int32_t,int);
UVRIA_JOGO(AAsset_read) extern int32_t uvria_AAsset_read(void *,void *,uint32_t);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);

/* _ZN16CXGSFile_Android6GetPosEv @003c1340 */
int64_t uvria_CXGSFile_Android_GetPos(uvria_ArquivoAsset *este)
{
    return uvria_AAsset_seek(este->asset,0,1);
}

/* _ZN16CXGSFile_Android5CloseEv @003c13ac */
bool uvria_CXGSFile_Android_Close(uvria_ArquivoAsset *este)
{
    if(este->aberto){uvria_AAsset_close(este->asset);este->aberto=false;}
    return true;
}

/* _ZN16CXGSFile_AndroidD0Ev @003c128c */
void uvria_CXGSFile_Android_destroi_e_apaga(uvria_ArquivoAsset *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_Android+2);
    if(este->aberto)uvria_AAsset_close(este->asset);
    uvria_apaga(este);
}

/* _ZN16CXGSFile_AndroidD1Ev @003c1240 */
uvria_ArquivoAsset *uvria_CXGSFile_Android_destroi(uvria_ArquivoAsset *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_Android+2);
    if(este->aberto){uvria_AAsset_close(este->asset);este->aberto=false;}
    return este;
}

/* _ZN16CXGSFile_Android4SeekExi @003c135c
 * Defeito original: ignora a palavra alta do deslocamento.
*/
int64_t uvria_CXGSFile_Android_Seek(uvria_ArquivoAsset *este,int64_t deslocamento,int origem)
{
    if(este->aberto){
        int32_t r=uvria_AAsset_seek(este->asset,(int32_t)deslocamento,origem);
        if(r!=-1)return r;
    }
    este->erro=14;return -1;
}

/* _ZN16CXGSFile_Android4ReadEPvx @003c12d4
*/
int64_t uvria_CXGSFile_Android_Read(uvria_ArquivoAsset *este,void *destino,int64_t pedido)
{
    if(pedido>=0&&este->aberto&&(este->modo&3)!=2){
        int32_t n=uvria_AAsset_read(este->asset,destino,(uint32_t)pedido);
        if(n>=0)return n;
    }
    este->erro=14;return -1;
}
