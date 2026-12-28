/* Ciclo da janela de espera; tarefas e callbacks continuam no jogo. */
#include "uvria_CFELoadingDialog_3.h"
UVRIA_JOGO(_ZN16CFELoadingDialog12ms_pBodyTextE) extern uvria_letra *uvria_CFELoadingDialog_ms_pBodyText;
UVRIA_JOGO(_ZN16CFELoadingDialog13ms_pTitleTextE) extern uvria_letra *uvria_CFELoadingDialog_ms_pTitleText;
UVRIA_JOGO(_ZN16CFELoadingDialog21ms_fpShutdownCallbackE) extern uvria_Acao_carregamento uvria_CFELoadingDialog_ao_fechar;
UVRIA_JOGO(_ZN16CFELoadingDialog19ms_fpCancelCallbackE) extern uvria_Acao_carregamento uvria_CFELoadingDialog_ao_cancelar;
UVRIA_JOGO(_ZN16CFELoadingDialog16ms_pCancelButtonE) extern uvria_Botao_carregamento_3 *uvria_CFELoadingDialog_ms_pCancelButton;
UVRIA_JOGO(_ZN16CFELoadingDialog10ms_bActiveE) extern bool uvria_CFELoadingDialog_ms_bActive;
UVRIA_JOGO(_ZN16CFELoadingDialog21ms_bShutdownTriggeredE) extern bool uvria_CFELoadingDialog_fechamento;
UVRIA_JOGO(_ZN16CFELoadingDialog8ms_eTypeE) extern uint32_t uvria_CFELoadingDialog_ms_eType;
UVRIA_JOGO(_ZN16CFELoadingDialog10ms_iFramesE) extern int32_t uvria_CFELoadingDialog_ms_iFrames;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN11CCustomData15ProcessDownloadEv) extern void uvria_CCustomData_ProcessDownload(void);
UVRIA_JOGO(_ZN11CCustomData25ProcessRefreshPasteAssetsEv) extern void uvria_CCustomData_ProcessRefreshPasteAssets(void);
UVRIA_JOGO(_ZN10CDownloads20GetDownloadFilesInfoEv) extern uvria_TDownloadFilesInfo *uvria_CDownloads_GetDownloadFilesInfo(void);
UVRIA_JOGO(_ZN7CSeason16GetAsyncLoadInfoEv) extern uvria_TCargaTemporada *uvria_CSeason_GetAsyncLoadInfo(void);

static void encerra_carregamento(void)
{
    if (uvria_CFELoadingDialog_ms_pCancelButton) {
        uvria_CFELoadingDialog_ms_pCancelButton->vt->destroi_e_apaga(uvria_CFELoadingDialog_ms_pCancelButton);
        uvria_CFELoadingDialog_ms_pCancelButton=NULL;
    }
    if (uvria_CFELoadingDialog_ms_pTitleText) {
        uvria_apaga_vetor(uvria_CFELoadingDialog_ms_pTitleText);
        uvria_CFELoadingDialog_ms_pTitleText=NULL;
    }
    if (uvria_CFELoadingDialog_ms_pBodyText) {
        uvria_apaga_vetor(uvria_CFELoadingDialog_ms_pBodyText);
        uvria_CFELoadingDialog_ms_pBodyText=NULL;
    }
    uvria_CFELoadingDialog_ms_bActive=false;
    uvria_CFELoadingDialog_ao_cancelar=NULL;
    if (uvria_CFELoadingDialog_ao_fechar) uvria_CFELoadingDialog_ao_fechar();
    uvria_CFELoadingDialog_ao_fechar=NULL;
}

/* _ZN16CFELoadingDialog7ProcessEv @001f0004
*/
int32_t uvria_CFELoadingDialog_Process(void)
{
    if (!uvria_CFELoadingDialog_ms_bActive) return 0;
    uvria_CFELoadingDialog_ms_iFrames=(int32_t)((uint32_t)uvria_CFELoadingDialog_ms_iFrames+1u);
    uvria_CCustomData_ProcessDownload();
    if (uvria_CFELoadingDialog_ms_pCancelButton &&
        uvria_CFELoadingDialog_ms_pCancelButton->vt->Process(uvria_CFELoadingDialog_ms_pCancelButton) &&
        uvria_CFELoadingDialog_ms_iFrames>0) {
        if (uvria_CFELoadingDialog_ao_cancelar) uvria_CFELoadingDialog_ao_cancelar();
        encerra_carregamento();
    }
    switch (uvria_CFELoadingDialog_ms_eType) {
        case 5: uvria_CCustomData_ProcessRefreshPasteAssets(); break;
        case 6: if (uvria_CDownloads_GetDownloadFilesInfo()->faltam==0) encerra_carregamento(); break;
        case 7: {
            uvria_TCargaTemporada *carga=uvria_CSeason_GetAsyncLoadInfo();
            if (carga && carga->etapa==2) encerra_carregamento();
            break;
        }
    }
    if (uvria_CFELoadingDialog_fechamento) {
        encerra_carregamento();
        uvria_CFELoadingDialog_fechamento=false;
    }
    return 0;
}
