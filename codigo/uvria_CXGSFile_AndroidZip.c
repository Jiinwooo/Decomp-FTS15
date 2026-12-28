/* Metadados e fechamento de uma entrada ZIP já aberta. */
#include "uvria_CXGSFile_AndroidZip.h"
UVRIA_JOGO(_ZTV19CXGSFile_AndroidZip) extern const void *const uvria_vt_CXGSFile_AndroidZip[];
UVRIA_JOGO(_ZN22CXGSFileSystem_Android14ms_pAsyncQueueE) extern uvria_FilaFSAndroid *uvria_CXGSFileSystem_Android_fila;
UVRIA_JOGO(zip_fclose) extern int uvria_zip_fclose(void *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
static bool fechar(uvria_CXGSFile_AndroidZip *este)
{
    if(este->aberto){
        if(uvria_zip_fclose(este->entrada)){ este->erro=14; return false; }
        este->aberto=false;
    }
    return true;
}

/* _ZN19CXGSFile_AndroidZip5WriteEPKvx @003c3118 */
int64_t uvria_CXGSFile_AndroidZip_Write(uvria_CXGSFile_AndroidZip *este,const void *origem,int64_t bytes)
{
    (void)este; (void)origem; (void)bytes; return -1;
}

/* _ZN19CXGSFile_AndroidZip6GetPosEv @003c3124 */
int64_t uvria_CXGSFile_AndroidZip_GetPos(uvria_CXGSFile_AndroidZip *este)
{
    if(este->aberto) return este->posicao;
    este->erro=14; return -1;
}

/* _ZN19CXGSFile_AndroidZip13GetAttributesEv @003c32f8 */
const uvria_AtributosArquivo * uvria_CXGSFile_AndroidZip_GetAttributes(uvria_CXGSFile_AndroidZip *este)
{
    return &este->atributos;
}

/* _ZN19CXGSFile_AndroidZip5CloseEv @003c3300 */
bool uvria_CXGSFile_AndroidZip_Close(uvria_CXGSFile_AndroidZip *este)
{
    return fechar(este);
}

/* _ZN19CXGSFile_AndroidZip6IsOpenEv @003c334c */
bool uvria_CXGSFile_AndroidZip_IsOpen(uvria_CXGSFile_AndroidZip *este)
{
    return este->aberto;
}

/* _ZN19CXGSFile_AndroidZip15GetAsyncHandlerEv @003c3354 */
uvria_FilaFSAndroid * uvria_CXGSFile_AndroidZip_GetAsyncHandler(uvria_CXGSFile_AndroidZip *este)
{
    (void)este; return uvria_CXGSFileSystem_Android_fila;
}

/* _ZN19CXGSFile_AndroidZip12GetModeFlagsEv @003c3374 */
unsigned uvria_CXGSFile_AndroidZip_GetModeFlags(uvria_CXGSFile_AndroidZip *este)
{
    return este->modo;
}

/* _ZN19CXGSFile_AndroidZipD2Ev @003c2fb4 */
uvria_CXGSFile_AndroidZip *uvria_CXGSFile_AndroidZip_destroi(uvria_CXGSFile_AndroidZip *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidZip+2);
    fechar(este); return este;
}

/* _ZN19CXGSFile_AndroidZipD0Ev @003c3014 */
void uvria_CXGSFile_AndroidZip_destroi_e_apaga(uvria_CXGSFile_AndroidZip *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidZip+2);
    if(este->aberto) (void)uvria_zip_fclose(este->entrada);
    uvria_apaga(este);
}

