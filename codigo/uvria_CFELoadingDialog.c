/* Estado da janela de carregamento e textos UTF-16 próprios. */
#include "uvria_CFEButton.h"
typedef void (*uvria_Acao_carregamento)(void);
UVRIA_JOGO(_ZN16CFELoadingDialog12ms_pBodyTextE) extern uvria_letra *uvria_CFELoadingDialog_ms_pBodyText;
UVRIA_JOGO(_ZN16CFELoadingDialog11ms_fPercentE) extern float uvria_CFELoadingDialog_percentual;
UVRIA_JOGO(_ZN16CFELoadingDialog21ms_fpShutdownCallbackE) extern uvria_Acao_carregamento uvria_CFELoadingDialog_ao_fechar;
UVRIA_JOGO(_ZN16CFELoadingDialog10ms_bActiveE) extern bool uvria_CFELoadingDialog_ms_bActive;
UVRIA_JOGO(_ZN16CFELoadingDialog21ms_bShutdownTriggeredE) extern bool uvria_CFELoadingDialog_fechamento;
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
static void trocar_texto(uvria_letra **destino,const uvria_letra *origem)
{
    if (*destino) uvria_apaga_vetor(*destino);
    uint32_t letras=(uint32_t)uvria_xstrlen(origem)+1u;
    uint32_t bytes=letras>UINT32_MAX/sizeof(uvria_letra) ? UINT32_MAX : letras*sizeof(uvria_letra);
    *destino=uvria_novo_vetor(bytes,0,0);
    uvria_xstrcpy(*destino,origem);
}
/* _ZN16CFELoadingDialog11SetBodyTextEPw @001efa64
*/
void uvria_CFELoadingDialog_SetBodyText(const uvria_letra *texto){trocar_texto(&uvria_CFELoadingDialog_ms_pBodyText,texto);}
/* _ZN16CFELoadingDialog10SetPercentEf @001efad8 */
void uvria_CFELoadingDialog_SetPercent(float percentual){uvria_CFELoadingDialog_percentual=percentual;}
/* _ZN16CFELoadingDialog19SetShutdownCallbackEPFvvE @001efaf8 */
void uvria_CFELoadingDialog_SetShutdownCallback(uvria_Acao_carregamento ao_fechar){uvria_CFELoadingDialog_ao_fechar=ao_fechar;}
/* _ZN16CFELoadingDialog15TriggerShutdownEv @001efeb0 */
void uvria_CFELoadingDialog_TriggerShutdown(void){uvria_CFELoadingDialog_fechamento=true;}
/* _ZN16CFELoadingDialog9GetActiveEv @001f0c2c */
bool uvria_CFELoadingDialog_GetActive(void){return uvria_CFELoadingDialog_ms_bActive;}

/* A janela cria um botão completo; o cabeçalho comum nomeia seu prefixo. */
UVRIA_JOGO(_ZN16CFELoadingDialog19ms_fpCancelCallbackE) extern uvria_Acao_carregamento uvria_CFELoadingDialog_ao_cancelar;
UVRIA_JOGO(_ZN16CFELoadingDialog16ms_pCancelButtonE) extern uvria_CFEButton *uvria_CFELoadingDialog_ms_pCancelButton;
UVRIA_JOGO(_ZN16CFELoadingDialog8ms_tRectE) extern uvria_TRect uvria_CFELoadingDialog_ms_tRect;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN9CFEButton5SetupEPKwffffjbb) extern void uvria_CFEButton_Setup(uvria_CFEButton *este,const uvria_letra *texto,float x,float y,float largura,float altura,uint32_t cor,bool a,bool b);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
/* _ZN16CFELoadingDialog17SetCancelCallbackEPFvvE @001efb18
*/
void uvria_CFELoadingDialog_SetCancelCallback(uvria_Acao_carregamento callback)
{
    uvria_CFELoadingDialog_ao_cancelar=callback;
    if(uvria_CFELoadingDialog_ms_pCancelButton){
        uvria_CFEComponent *antigo=&uvria_CFELoadingDialog_ms_pCancelButton->peca;
        antigo->vt->destroi_e_apaga(antigo);
        uvria_CFELoadingDialog_ms_pCancelButton=NULL;
    }
    float x=uvria_CFELoadingDialog_ms_tRect.x,largura=uvria_CFELoadingDialog_ms_tRect.largura;
    uvria_CFEButton *novo=uvria_novo(sizeof(*novo),0,0);
    uvria_CFEButton_cria(novo);
    uvria_CFELoadingDialog_ms_pCancelButton=novo;
    const uvria_letra *rotulo=uvria_FTSstring(231);
    float y=uvria_CFELoadingDialog_ms_tRect.y+uvria_CFELoadingDialog_ms_tRect.altura;
    uvria_CFEButton_Setup(novo,rotulo,x+2.0f,((y-30.0f)-2.0f)-2.0f,largura-4.0f,30.0f,0xff1c619fu,false,false);
}
UVRIA_JOGO(_ZN16CFELoadingDialog8ms_eTypeE) extern uint32_t uvria_CFELoadingDialog_ms_eType;
UVRIA_JOGO(_ZN16CFELoadingDialog10ms_iFramesE) extern int32_t uvria_CFELoadingDialog_ms_iFrames;
UVRIA_JOGO(_ZN16CFELoadingDialog13ms_pTitleTextE) extern uvria_letra *uvria_CFELoadingDialog_ms_pTitleText;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
/* _ZN16CFELoadingDialog4InitE18ELoadingDialogTypePKwS2_b @001efc3c
 * O último teste de máscara do ARM, depois de excluir os outros tipos 0..7,
 * sempre seleciona 6 ou 7. Um tipo fora da faixa mantém a altura anterior.
*/
void uvria_CFELoadingDialog_Init(uint32_t tipo,const uvria_letra *titulo,const uvria_letra *corpo,bool opcao)
{
    (void)opcao;
    uvria_CFELoadingDialog_ms_eType=tipo;
    uvria_TRect *r=&uvria_CFELoadingDialog_ms_tRect;
    r->largura=304.0f;r->x=(uvria_CContext_s_fViewportWidth-r->largura)*0.5f;
    switch(tipo){
        case 0:case 2:case 3:r->altura=87.0f;break;
        case 1:case 4:case 5:r->altura=120.0f;break;
        case 6:case 7:r->altura=90.0f;break;
        default:break;
    }
    r->y=(uvria_CContext_s_fViewportHeight-r->altura)*0.5f;
    if(titulo)trocar_texto(&uvria_CFELoadingDialog_ms_pTitleText,titulo);
    if(corpo)trocar_texto(&uvria_CFELoadingDialog_ms_pBodyText,corpo);
    uvria_CFELoadingDialog_ms_bActive=true;uvria_CFELoadingDialog_ms_iFrames=0;uvria_CFELoadingDialog_fechamento=false;
}
