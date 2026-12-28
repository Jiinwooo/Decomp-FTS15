/* Liberação dos componentes visuais da loja. */
#include "uvria_CFEPanelScreen.h"
typedef struct {
    uvria_CFEPanelScreen tela;
    uvria_CFEComponent *menu;
    uint8_t desconhecido_f0[4];
    void **listas[4];
    int32_t total;
} uvria_CFESShop_2;
UVRIA_LAYOUT32(uvria_CFESShop_2,menu,0xec);
UVRIA_LAYOUT32(uvria_CFESShop_2,listas,0xf4);
UVRIA_LAYOUT32(uvria_CFESShop_2,total,0x104);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

/* _ZN8CFESShop8FreeMenuEv @002427d4
*/
void uvria_CFESShop_FreeMenu(uvria_CFESShop_2 *este)
{
    for(int32_t l=0;l<4;++l) {
        if(este->listas[l]) {
            for(int32_t i=0;i<este->total;++i) {
                if(este->listas[l][i]) {
                    uvria_apaga_vetor(este->listas[l][i]);
                    este->listas[l][i]=NULL;
                }
            }
            uvria_apaga_vetor(este->listas[l]);
            este->listas[l]=NULL;
        }
    }
    if(este->menu) {
        este->menu->vt->destroi_e_apaga(este->menu);
        este->menu=NULL;
    }
}

#include "uvria_CMyProfile.h"
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_Z20GPIAP_GetNumProductsv) extern int32_t uvria_GPIAP_GetNumProducts(void);
UVRIA_JOGO(_Z25GPIAP_GetProductPurchasedi) extern int32_t uvria_GPIAP_GetProductPurchased(int32_t);
UVRIA_JOGO(_ZN12CUnlockables13UnlockVIPPassEb) extern void uvria_CUnlockables_UnlockVIPPass(bool);
UVRIA_JOGO(_ZN10CMyProfile11SetUserTypeE9EUserTypeb) extern void uvria_CMyProfile_SetUserType(uvria_CMyProfile *,int32_t,bool);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_ZN18CMessageBoxHandler13NewMessageBoxEPFbiPvES0_15EMessageBoxTypePKwS5_iPwiib) extern void uvria_CMessageBoxHandler_NewMessageBox(bool (*)(int32_t,void *),void *,int32_t,const uvria_letra *,const uvria_letra *,int32_t,uvria_letra *,int32_t,int32_t,bool);
/* _ZN8CFESShop16RestorePurchasesEb @00242990
 * A confirmação vem da API original da loja, sem substituir nem alterar a validação.
*/
void uvria_CFESShop_RestorePurchases(uvria_CFESShop_2 *este,bool mostrar)
{
    (void)este;
    bool restaurado=false;
    int32_t total=uvria_GPIAP_GetNumProducts();
    for(int32_t i=0;i<total;++i) {
        int32_t confirmado=uvria_GPIAP_GetProductPurchased(i);
        if(i==7 && confirmado==1) {
            uvria_CUnlockables_UnlockVIPPass(false);
            restaurado=true;
        }
        total=uvria_GPIAP_GetNumProducts();
    }
    if(mostrar) {
        const uvria_letra *titulo,*aviso;
        if(restaurado) {
            uvria_CMyProfile_SetUserType(&uvria_MP_cMyProfile,1,true);
            titulo=uvria_FTSstring(0xa0b);aviso=uvria_FTSstring(0xad5);
        } else {
            titulo=uvria_FTSstring(0x93b);aviso=uvria_FTSstring(0xad6);
        }
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,aviso,0,NULL,0,128,false);
    }
}

typedef struct {int32_t tipo;uint8_t desconhecido_4[0x300];uvria_letra preco[128];} uvria_PacoteLojaCompra_2;
typedef struct {uint8_t desconhecido_0[0x24];uvria_letra preco[16];} uvria_ProdutoLojaCompra_2;
UVRIA_TAMANHO32(uvria_PacoteLojaCompra_2,0x404);
UVRIA_LAYOUT32(uvria_PacoteLojaCompra_2,preco,0x304);
UVRIA_LAYOUT32(uvria_ProdutoLojaCompra_2,preco,0x24);
UVRIA_JOGO(dado_00734660) extern uvria_PacoteLojaCompra_2 uvria_pacotes_loja[8];
UVRIA_JOGO(_ZN8CFESShop15s_iSelectedItemE) extern int32_t uvria_CFESShop_s_iSelectedItem;
UVRIA_JOGO(_Z20GPIAP_GetProductInfoi) extern const uvria_ProdutoLojaCompra_2 *uvria_GPIAP_GetProductInfo(int32_t);
UVRIA_JOGO(_ZN8CFESShop18BuyProductCallbackE17ESKCallBackResulti) extern void uvria_CFESShop_BuyProductCallback(int32_t,int32_t);
UVRIA_JOGO(_Z20GPIAP_ConsumeProductiPFv17ESKCallBackResultiE) extern void uvria_GPIAP_ConsumeProduct(int32_t,void (*)(int32_t,int32_t));
UVRIA_JOGO(_Z16GPIAP_BuyProductiPFv17ESKCallBackResultiE) extern int32_t uvria_GPIAP_BuyProduct(int32_t,void (*)(int32_t,int32_t));
UVRIA_JOGO(_ZN16CFELoadingDialog4InitE18ELoadingDialogTypePKwS2_b) extern void uvria_CFELoadingDialog_Init(int32_t,const uvria_letra *,const uvria_letra *,bool);
UVRIA_JOGO(_Z9xsnprintfPwjPKwz) extern int32_t uvria_xsnprintf(uvria_letra *,unsigned,const uvria_letra *,...);
/* _ZN8CFESShop10BuyProductEi @00242dc8
 * Guarda: índice fora do catálogo não chega à API da loja.
*/
void uvria_CFESShop_BuyProduct(int32_t pacote)
{
    if(pacote>=0) uvria_CFESShop_s_iSelectedItem=pacote;
    int32_t item=uvria_CFESShop_s_iSelectedItem;
    if(item<0||item>=8) return;
    uvria_letra texto[128];
    uvria_xsnprintf(texto,128,u"%s",uvria_pacotes_loja[item].preco);
    item=uvria_CFESShop_s_iSelectedItem;
    const uvria_ProdutoLojaCompra_2 *info=uvria_GPIAP_GetProductInfo(item);
    if(info) {
        uvria_xsnprintf(texto,128,u"%s",info->preco);
        if(uvria_GPIAP_GetProductPurchased(item)==1) {
            uvria_GPIAP_ConsumeProduct(item,uvria_CFESShop_BuyProductCallback);
            return;
        }
        if(uvria_GPIAP_BuyProduct(item,uvria_CFESShop_BuyProductCallback)==1) {
            const uvria_letra *titulo=uvria_FTSstring(0x641);
            const uvria_letra *aviso=uvria_FTSstring(0x4ac);
            uvria_CFELoadingDialog_Init(1,titulo,aviso,false);
        }
    }
}

UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_ZN16CFELoadingDialog15TriggerShutdownEv) extern void uvria_CFELoadingDialog_TriggerShutdown(void);
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int32_t uvria_CConfig_GetVar(int32_t);
UVRIA_JOGO(aEvents) extern const uvria_letra *uvria_aEvents[0x74];
UVRIA_JOGO(CREDITS_ePurchaseTrigger) extern int32_t uvria_CREDITS_ePurchaseTrigger;
UVRIA_JOGO(sCreditTriggerFlurryStrings) extern const uvria_letra *uvria_sCreditTriggerFlurryStrings[11];
UVRIA_JOGO(_ZN17FootballAnalytics8LogEventE12eFlurryEventbPKwS2_) extern void uvria_FootballAnalytics_LogEvent_valor(int32_t,bool,const uvria_letra *,const uvria_letra *);
UVRIA_JOGO(_ZN8CFESShop15ms_bCoinOfferOnE) extern bool uvria_CFESShop_ms_bCoinOfferOn;
UVRIA_JOGO(_ZN8CFESShop13ms_bSetupMenuE) extern bool uvria_CFESShop_ms_bSetupMenu;
UVRIA_JOGO(_ZN8CContext23s_bForcePostVIPPurchaseE) extern bool uvria_CContext_s_bForcePostVIPPurchase;
UVRIA_JOGO(_ZN8CCredits10AddCreditsEibbb) extern void uvria_CCredits_AddCredits(int32_t,bool,bool,bool);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
/* _ZN8CFESShop16ValidationResultE17ESKCallBackResulti @00243ad8
 * Preserva o retorno da validação original; nenhum crédito é emitido por erro ou cancelamento.
*/
void uvria_CFESShop_ValidationResult(int32_t resultado,int32_t produto)
{
    uvria_CFELoadingDialog_TriggerShutdown();
    if(resultado==1) {
        uvria_letra texto[256];
        uvria_xsnprintf(texto,256,uvria_FTSstring(0xa60),produto);
        const uvria_letra *titulo=uvria_FTSstring(0x93b);
        uvria_CMessageBoxHandler_NewMessageBox(NULL,NULL,0,titulo,texto,0,NULL,0,128,false);
        return;
    }
    if(resultado!=0) return;
    int32_t item=uvria_CFESShop_s_iSelectedItem;
    if(item<0||item>=8) return;
    int32_t tipo=uvria_pacotes_loja[item].tipo;
    if(tipo>=0&&tipo<=6) {
        int32_t quantos=uvria_CConfig_GetVar(0xa4-tipo);
        if(quantos!=0) {
            uvria_letra texto[256];
            /* Um int32_t decimal tem no máximo 11 caracteres; cabe em 256 letras. */
            uvria_xsprintf_c(texto,"%i",quantos);
            uvria_FootballAnalytics_LogEvent_valor(0x3b,false,texto,uvria_aEvents[0x3b]);
            int32_t motivo=uvria_CREDITS_ePurchaseTrigger;
            if(motivo>=0&&motivo<11) {
                uvria_FootballAnalytics_LogEvent_valor(0x3d,false,uvria_sCreditTriggerFlurryStrings[motivo],uvria_aEvents[0x3d]);
                if(uvria_MP_cMyProfile.tipo_usuario!=1)
                    uvria_FootballAnalytics_LogEvent_valor(0x3c,false,uvria_sCreditTriggerFlurryStrings[uvria_CREDITS_ePurchaseTrigger],uvria_aEvents[0x3c]);
            }
            if(uvria_CFESShop_ms_bCoinOfferOn) quantos+=(int32_t)((float)(uint32_t)quantos*0.25f);
            uvria_CCredits_AddCredits(quantos,true,false,true);
            if(uvria_CFESShop_ms_bCoinOfferOn) uvria_CFESShop_ms_bSetupMenu=true;
        }
    } else if(tipo==7) {
        uvria_CUnlockables_UnlockVIPPass(false);
        uvria_CContext_s_bForcePostVIPPurchase=true;
    }
    (void)uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
}
