/* Adaptador para leitura descompactada sobre outro arquivo. */
#include "uvria_CXGSFile_ZLib.h"
UVRIA_JOGO(_ZTV13CXGSFile_ZLib) extern const void *const uvria_vt_CXGSFile_ZLib[];
UVRIA_JOGO(inflateEnd) extern int uvria_inflateEnd(uvria_FluxoZ *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static void soltar(uvria_CXGSFile_ZLib *este,bool apaga)
{
    if(este->origem){ este->origem->vt->destroi_e_apaga(este->origem); este->origem=NULL; }
    if(este->buffer){
        uvria_inflateEnd(&este->fluxo);
        if(este->buffer) uvria_apaga_vetor(este->buffer);
        if(!apaga) este->buffer=NULL;
    }
}

/* _ZN13CXGSFile_ZLib5WriteEPKvx @003b08ec */
int64_t uvria_CXGSFile_ZLib_Write(uvria_CXGSFile_ZLib *este,const void *origem,int64_t bytes)
{
    (void)origem; (void)bytes;
    este->base.vt->fechar(&este->base); este->erro=14; return -1;
}

/* _ZN13CXGSFile_ZLib6GetPosEv @003b0918 */
int64_t uvria_CXGSFile_ZLib_GetPos(uvria_CXGSFile_ZLib *este)
{
    return este->fluxo.total_out.baixo;
}

/* _ZN13CXGSFile_ZLib13GetAttributesEv @003b0b18 */
const uvria_AtributosArquivo * uvria_CXGSFile_ZLib_GetAttributes(uvria_CXGSFile_ZLib *este)
{
    return &este->atributos;
}

/* _ZN13CXGSFile_ZLib5CloseEv @003b0b20 */
bool uvria_CXGSFile_ZLib_Close(uvria_CXGSFile_ZLib *este)
{
    soltar(este,false); return true;
}

/* _ZN13CXGSFile_ZLib6IsOpenEv @003b0b7c */
bool uvria_CXGSFile_ZLib_IsOpen(uvria_CXGSFile_ZLib *este)
{
    return este->origem!=NULL;
}

/* _ZN13CXGSFile_ZLib12GetModeFlagsEv @003b0ca4 */
int uvria_CXGSFile_ZLib_GetModeFlags(uvria_CXGSFile_ZLib *este)
{
    (void)este; return 1;
}

/* _ZN13CXGSFile_ZLibC2EP8CXGSFilej @003b04bc */
uvria_CXGSFile_ZLib *uvria_CXGSFile_ZLib_cria(uvria_CXGSFile_ZLib *este,uvria_CXGSFile *origem,unsigned tamanho)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_ZLib+2); este->origem=origem;
    este->atributos=*origem->vt->atributos(origem); este->atributos.tamanho=tamanho;
    memset(&este->fluxo,0,sizeof este->fluxo); este->buffer=NULL; este->erro=0;
    este->origem->vt->buscar(este->origem,0,0); return este;
}

/* _ZN13CXGSFile_ZLibD2Ev @003b056c */
uvria_CXGSFile_ZLib *uvria_CXGSFile_ZLib_destroi(uvria_CXGSFile_ZLib *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_ZLib+2); soltar(este,false); return este;
}

/* _ZN13CXGSFile_ZLibD0Ev @003b05e8 */
void uvria_CXGSFile_ZLib_destroi_e_apaga(uvria_CXGSFile_ZLib *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_ZLib+2); soltar(este,true); uvria_apaga(este);
}

