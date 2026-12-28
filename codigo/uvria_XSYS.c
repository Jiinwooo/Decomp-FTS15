/* Serviços de arquivo e data, e gerador determinístico da simulação do jogo. */
#include "uvria_CMyProfile.h"
typedef int (*uvria_ErroFS)(void *,int,int,void *,const char *);
UVRIA_JOGO(_Z31SYSCORE_FileSystemErrorCallbackP14CXGSFileSystem9EXGSErroriP8CXGSFilePKc) extern int uvria_SYSCORE_FileSystemErrorCallback(void *,int,int,void *,const char *);
UVRIA_JOGO(_ZN14CXGSFileSystem16SetErrorCallbackEPF9EXGSErrorPS_S0_iP8CXGSFilePKcE) extern void uvria_CXGSFileSystem_SetErrorCallback(void *,uvria_ErroFS);
UVRIA_JOGO(g_pIPhonePackageFileSystem) extern void *uvria_g_pIPhonePackageFileSystem;
UVRIA_JOGO(g_pIPhoneDocsFileSystem) extern void *uvria_g_pIPhoneDocsFileSystem;
UVRIA_JOGO(g_pXGSFileSystem) extern void *uvria_g_pXGSFileSystem;
UVRIA_JOGO(g_pXGSFileSystemPKG) extern void *uvria_g_pXGSFileSystemPKG;
UVRIA_JOGO(_ZN10CXGSDevice21GetDateInRegionFormatEPwbiii) extern void uvria_CXGSDevice_GetDateInRegionFormat(uvria_letra *,bool,int,int,int);
UVRIA_JOGO(_ZN14CXGSServerTime14GetCurDateTimeEPiS0_S0_S0_S0_S0_S0_S0_) extern void uvria_CXGSServerTime_GetCurDateTime(int *,int *,int *,int *,int *,int *,int *,int *);
UVRIA_JOGO(rand_seed) extern uint32_t uvria_rand_seed;
UVRIA_JOGO(rand_seed_nosync) extern uint32_t uvria_rand_seed_nosync;
UVRIA_JOGO(dado_005ed0ba) extern const uint8_t uvria_tabelaSorteio[16384];
static uint32_t janela(uint32_t indice)
{
    uint32_t v=0;
    for(unsigned i=0;i<4;i++) v=(v<<8)|uvria_tabelaSorteio[(indice+i)&16383u];
    return v;
}
static uint32_t multiplica_alto(uint32_t a,uint32_t b){return (uint32_t)(((uint64_t)a*b)>>32);}
static int sorteio_com_sinal(uint32_t s,int limite)
{
    if(!limite) return 0;
    ++uvria_rand_seed;
    uint32_t escala=limite<0?0u-(uint32_t)limite:(uint32_t)limite;
    int magnitude=(int)multiplica_alto(janela(s),escala);
    return limite<0?-magnitude:magnitude;
}

/* _Z19XSYS_InitFileSystem15EDataFileSystem @00157380 */
void uvria_XSYS_InitFileSystem(int sistema)
{
    (void)sistema;uvria_CXGSFileSystem_SetErrorCallback(uvria_g_pIPhonePackageFileSystem,uvria_SYSCORE_FileSystemErrorCallback);
    uvria_CXGSFileSystem_SetErrorCallback(uvria_g_pIPhoneDocsFileSystem,uvria_SYSCORE_FileSystemErrorCallback);
    if(uvria_g_pXGSFileSystem) uvria_CXGSFileSystem_SetErrorCallback(uvria_g_pXGSFileSystem,uvria_SYSCORE_FileSystemErrorCallback);
    if(uvria_g_pXGSFileSystemPKG) uvria_CXGSFileSystem_SetErrorCallback(uvria_g_pXGSFileSystemPKG,uvria_SYSCORE_FileSystemErrorCallback);
}

/* _Z30XSYS_GetDateRegionFormatStringPwbiii @00157694 */
void uvria_XSYS_GetDateRegionFormatString(uvria_letra *saida,bool abreviar,int ano,int mes,int dia)
{
    uvria_CXGSDevice_GetDateInRegionFormat(saida,abreviar,ano,mes,dia);
}

/* _Z28XSYS_GetCurrentMatchDateTimeP14TMatchDateTime @00157698 */
void uvria_XSYS_GetCurrentMatchDateTime(uvria_TMatchDateTime *saida)
{
    uvria_CXGSServerTime_GetCurDateTime(&saida->ano,&saida->mes,&saida->dia,NULL,&saida->hora,&saida->minuto,NULL,&saida->desconhecido_14);
}

/* _Z17XSYS_RandomNoSynci @00158294
*/
int uvria_XSYS_RandomNoSync(int limite)
{
    if(!limite) return 0;
    return (int32_t)multiplica_alto(janela(uvria_rand_seed_nosync++),(uint32_t)limite);
}

/* _Z18XSYS_RandomSetSeedi @00158374 */
void uvria_XSYS_RandomSetSeed(int semente){uvria_rand_seed=(uint32_t)semente;}

/* _Z18XSYS_RandomGetSeedv @00158394 */
int uvria_XSYS_RandomGetSeed(void){return (int32_t)uvria_rand_seed;}

/* _Z12XSYS_RandomFf @001584f8
*/
float uvria_XSYS_RandomF(float limite)
{
    uint32_t amostra=multiplica_alto(janela(uvria_rand_seed++),10240u);
    return ((float)amostra/10240.0f)*limite;
}

/* _Z21XSYS_WriteMemHeapDumpi @001588b8 */
int uvria_XSYS_WriteMemHeapDump(int heap){return heap;}

/* _Z19XSYS_RandomFromSeedii @00158084
*/
int uvria_XSYS_RandomFromSeed(int semente,int limite){return sorteio_com_sinal((uint32_t)semente,limite);}

/* _Z11XSYS_Randomi @00158190
*/
int uvria_XSYS_Random(int limite){return sorteio_com_sinal(uvria_rand_seed,limite);}
