/* Navegação do seletor de número de camisa e detecção de conflito na escalação. */
#include "uvria_CFEButton.h"
#include "uvria_CMessageBox.h"
typedef struct {uint16_t id;uint8_t desconhecido_2[0x55-2],camisa,desconhecido_56[0x74-0x56];} uvria_FichaCamisa_3;
UVRIA_LAYOUT_FIXO(uvria_FichaCamisa_3,camisa,0x55);
UVRIA_TAMANHO_FIXO(uvria_FichaCamisa_3,0x74);
typedef struct {uint8_t camisa,resto[3];} uvria_NumeroVinculo_3;
typedef struct {int32_t time,total;uvria_NumeroVinculo_3 dados[32];int32_t ids[32];} uvria_VinculoCamisa_3;
UVRIA_LAYOUT_FIXO(uvria_VinculoCamisa_3,ids,0x88);
UVRIA_TAMANHO_FIXO(uvria_VinculoCamisa_3,0x108);
typedef struct uvria_BotaoCamisa_3 uvria_BotaoCamisa_3;
typedef struct {
    void (*destroi)(uvria_BotaoCamisa_3 *);
    void (*destroi_e_apaga)(uvria_BotaoCamisa_3 *);
    bool (*Process)(uvria_BotaoCamisa_3 *);
} uvria_BotaoCamisaVT_3;
struct uvria_BotaoCamisa_3 {const uvria_BotaoCamisaVT_3 *vt;};
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pPlayerE) extern uvria_FichaCamisa_3 *uvria_CFESelectShirtNumber_jogador;
UVRIA_JOGO(_ZN20CFESelectShirtNumber15ms_pOtherPlayerE) extern uvria_FichaCamisa_3 *uvria_CFESelectShirtNumber_ms_pOtherPlayer;
UVRIA_JOGO(_ZN20CFESelectShirtNumber8ms_pLinkE) extern uvria_VinculoCamisa_3 *uvria_CFESelectShirtNumber_vinculo;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pAcceptE) extern uvria_BotaoCamisa_3 *uvria_CFESelectShirtNumber_ms_pAccept;
UVRIA_JOGO(_ZN20CFESelectShirtNumber10ms_pCancelE) extern uvria_BotaoCamisa_3 *uvria_CFESelectShirtNumber_ms_pCancel;
UVRIA_JOGO(_ZN20CFESelectShirtNumber23ms_iSelectedShirtNumberE) extern int32_t uvria_CFESelectShirtNumber_numero;
UVRIA_JOGO(_ZN20CFESelectShirtNumber14ms_pMessageBoxE) extern uvria_CMessageBox *uvria_CFESelectShirtNumber_ms_pMessageBox;
UVRIA_JOGO(_ZN20CFESelectShirtNumber13ms_tArrowRectE) extern uvria_TRect uvria_CFESelectShirtNumber_ms_tArrowRect[4];
UVRIA_JOGO(_ZN20CFESelectShirtNumber19m_iOtherPlayerIndexE) extern int32_t uvria_CFESelectShirtNumber_indice_outro;
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN9CFEButton7SetTextEPKw) extern void uvria_CFEButton_SetText(uvria_BotaoCamisa_3 *,const uvria_letra *);
UVRIA_JOGO(_ZN20CFESelectShirtNumber16SwapShirtNumbersEv) extern void uvria_CFESelectShirtNumber_SwapShirtNumbers(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_FichaCamisa_3 *sai,int32_t,int32_t,bool,void *,int32_t);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t,float);
static bool tocou_seta(int32_t i)
{
    if(!uvria_CFETouchPointer_Released())return false;
    float x,y;uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    uvria_TRect r=uvria_CFESelectShirtNumber_ms_tArrowRect[i];
    float x0=r.x-4.0f,y0=r.y-4.0f;
    return x>=x0&&x<=x0+(r.largura+8.0f)&&y>=y0&&y<=y0+(r.altura+8.0f);
}
static void atualiza_numero(int32_t i)
{
    int32_t n=uvria_CFESelectShirtNumber_numero;
    if(n<0)n=uvria_CFESelectShirtNumber_jogador->camisa;
    switch(i){
        case 0:n=(int32_t)((uint32_t)n+10);if(n==100)n=1;break;
        case 1:n=(int32_t)((uint32_t)n+1);if(n==100)n=1;break;
        case 2:n=(int32_t)((uint32_t)n-10);if(n==0)n=1;break;
        case 3:n=(int32_t)((uint32_t)n-1);if(n==0)n=99;break;
    }
    if(n>=100)n-=100;
    else if(n<0)n+=100;
    uvria_CFESelectShirtNumber_numero=n;
}
static void libera_outro(void)
{
    if(uvria_CFESelectShirtNumber_ms_pOtherPlayer){
        uvria_apaga(uvria_CFESelectShirtNumber_ms_pOtherPlayer);
        uvria_CFESelectShirtNumber_ms_pOtherPlayer=NULL;
    }
}
static void texto_aceitar(int32_t id)
{
    uvria_BotaoCamisa_3 *b=uvria_CFESelectShirtNumber_ms_pAccept;
    const uvria_letra *texto=uvria_FTSstring(id);
    uvria_CFEButton_SetText(b,texto);
}
static void verifica_conflito(void)
{
    for(int32_t i=0;i<uvria_CFESelectShirtNumber_vinculo->total;i++){
        int32_t n=uvria_CFESelectShirtNumber_numero;
        if(n==uvria_CFESelectShirtNumber_vinculo->dados[i].camisa&&n!=uvria_CFESelectShirtNumber_jogador->camisa){
            libera_outro();
            uvria_FichaCamisa_3 ficha;
            if(uvria_CDataBase_GetPlayerInfo(&ficha,uvria_CFESelectShirtNumber_vinculo->ids[i],-2,true,NULL,-1)){
                uvria_FichaCamisa_3 *outro=uvria_novo(sizeof *outro,0,0);
                *outro=(uvria_FichaCamisa_3){0};
                uvria_CFESelectShirtNumber_ms_pOtherPlayer=outro;
                *outro=ficha;
                uvria_CFESelectShirtNumber_indice_outro=i;
                texto_aceitar(0x247);
            }
            break;
        }
        if(i==uvria_CFESelectShirtNumber_vinculo->total-1){
            texto_aceitar(0xe6);
            libera_outro();
        }
    }
}
/* _ZN20CFESelectShirtNumber7ProcessEv @0020ccc8
*/
int32_t uvria_CFESelectShirtNumber_Process(void)
{
    uvria_BotaoCamisa_3 *b=uvria_CFESelectShirtNumber_ms_pCancel;
    if(b->vt->Process(b))return true;
    b=uvria_CFESelectShirtNumber_ms_pAccept;
    if(b->vt->Process(b)){
        if(!uvria_CFESelectShirtNumber_ms_pOtherPlayer){
            int32_t n=uvria_CFESelectShirtNumber_numero;
            if(n<0||n==uvria_CFESelectShirtNumber_jogador->camisa)return true;
        }else uvria_CFESelectShirtNumber_SwapShirtNumbers();
        uvria_CFESelectShirtNumber_ms_pMessageBox->selecao=0;
        return true;
    }
    for(int32_t i=0;i<4;i++){
        if(tocou_seta(i)){
            atualiza_numero(i);
            verifica_conflito();
            uvria_SNDFE_PlaySFX(1,1.0f);
        }
    }
    return false;
}
