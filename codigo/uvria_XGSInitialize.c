/* Inicializa o motor uma única vez; entradas e gráficos são opcionais. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(bXGSInit) extern bool uvria_bXGSInit;
UVRIA_JOGO(XGS_tMainThreadID) extern int32_t uvria_XGS_tMainThreadID;
UVRIA_JOGO(_ZN16CXGSHttpDownload16PrintVersionInfoEv) extern void uvria_CXGSHttpDownload_PrintVersionInfo(void);
UVRIA_JOGO(_Z23XGSTexture_PrintLibInfov) extern void uvria_XGSTexture_PrintLibInfo(void);
UVRIA_JOGO(_Z27AndroidApp_GetNEONAvailablev) extern bool uvria_AndroidApp_GetNEONAvailable(void);
UVRIA_JOGO(_Z16XGSMatrix_NoNEONv) extern void uvria_XGSMatrix_NoNEON(void);
/* No Android time_t é inteiro assinado da largura nativa; o gerador recebe só 32 bits. */
UVRIA_JOGO(time) extern intptr_t uvria_time(intptr_t *);
UVRIA_JOGO(_ZN10CXGSRandom10InitialiseEj) extern void uvria_CXGSRandom_Initialise(uint32_t);
UVRIA_JOGO(_ZN20CXGSRandomThreadsafe10InitialiseEj) extern void uvria_CXGSRandomThreadsafe_Initialise(uint32_t);
UVRIA_JOGO(_ZN8CXGSTime12UpdateTimersEv) extern void uvria_CXGSTime_UpdateTimers(void);
UVRIA_JOGO(_Z26XGSThread_GetCurrentThreadv) extern int32_t uvria_XGSThread_GetCurrentThread(void);
UVRIA_JOGO(_Z18XGSFILE_Initialisev) extern void uvria_XGSFILE_Initialise(void);
UVRIA_JOGO(_Z13XGSInput_Initv) extern void uvria_XGSInput_Init(void);
UVRIA_JOGO(_ZN10CXGSMatLib10InitialiseEv) extern void uvria_CXGSMatLib_Initialise(void);
UVRIA_JOGO(_Z21XGSGraphicsInitializeii) extern void uvria_XGSGraphicsInitialize(int,int);
/* _Z13XGSInitializeiibb @003aaf0c */
void uvria_XGSInitialize(int largura,int altura,bool entrada,bool graficos)
{
    uvria_CXGSHttpDownload_PrintVersionInfo();uvria_XGSTexture_PrintLibInfo();
    if(!uvria_AndroidApp_GetNEONAvailable())uvria_XGSMatrix_NoNEON();
    if(uvria_bXGSInit)return;uvria_bXGSInit=true;
    uint32_t semente=(uint32_t)uvria_time(NULL);uvria_CXGSRandom_Initialise(semente);uvria_CXGSRandomThreadsafe_Initialise(semente);
    uvria_CXGSTime_UpdateTimers();uvria_XGS_tMainThreadID=uvria_XGSThread_GetCurrentThread();uvria_XGSFILE_Initialise();
    if(entrada)uvria_XGSInput_Init();uvria_CXGSMatLib_Initialise();if(graficos)uvria_XGSGraphicsInitialize(largura,altura);
}
