/* Fila de cenas NIS e processamento de cena ativa. */
#include "uvria_CNISScene.h"
#include "uvria_CMatchSetup.h"
typedef void (*uvria_NISProcessa_2)(uvria_CNISScene *,int);
typedef void (*uvria_NISFim_2)(int);
typedef struct {
    int32_t tipo,espera;
    uvria_NISProcessa_2 processa;
    uvria_NISFim_2 fim;
} uvria_TNISSeqData_2;
UVRIA_TAMANHO32(uvria_TNISSeqData_2,16);
typedef struct {
    uint8_t ativa,comecou,desconhecido_2[2];
    int32_t quantidade,quadro;
    uvria_TNISSeqData_2 fila[5];
} uvria_FilaNIS_2;
UVRIA_LAYOUT32(uvria_FilaNIS_2,fila,0xc);
UVRIA_TAMANHO32(uvria_FilaNIS_2,0x5c);
typedef struct uvria_CNISInterface_2 uvria_CNISInterface_2;
typedef struct {
    void (*prepara)(uvria_CNISInterface_2 *,int,uvria_NISFim_2,uvria_NISProcessa_2);
    void (*processa)(uvria_CNISInterface_2 *);
    void *desconhecido_8[2];
    bool (*ativa)(uvria_CNISInterface_2 *);
    bool (*pronta)(uvria_CNISInterface_2 *);
} uvria_CNISInterfaceVT_2;
struct uvria_CNISInterface_2 {const uvria_CNISInterfaceVT_2 *vt;};
UVRIA_LAYOUT32(uvria_CNISInterfaceVT_2,pronta,0x14);
typedef struct {int32_t quadro;} uvria_GameNIS_2;
UVRIA_JOGO(dado_0076c140) extern uvria_FilaNIS_2 uvria_lista_nis;
UVRIA_JOGO(dado_006c71f4) extern int32_t uvria_indice_nis;
UVRIA_JOGO(dado_0061aef4) extern const int32_t uvria_tipos_nis[17];
UVRIA_JOGO(tGame) extern uvria_GameNIS_2 uvria_tGame;
UVRIA_JOGO(NIS_eLastType) extern int32_t uvria_NIS_eLastType;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_Z27GC_ResetTouchInitialPressesv) extern void uvria_GC_ResetTouchInitialPresses(void);
UVRIA_JOGO(_ZN7CConfig13GetShowAdvertE11EAdvertType11EAdvertZone) extern bool uvria_CConfig_GetShowAdvert(int tipo,int zona);
UVRIA_JOGO(_ZN13CXGSBannerAds9AddBannerEi) extern void uvria_CXGSBannerAds_AddBanner(int qual);
UVRIA_JOGO(_ZN13CNISInterface11GetInstanceEv) extern uvria_CNISInterface_2 *uvria_CNISInterface_GetInstance(void);
UVRIA_JOGO(_ZN13CXGSBannerAds12RemoveBannerEv) extern void uvria_CXGSBannerAds_RemoveBanner(void);
UVRIA_JOGO(_Z14NISTEST_Activev) extern bool uvria_NISTEST_Active(void);
UVRIA_JOGO(_Z15NISTEST_Processv) extern void uvria_NISTEST_Process(void);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);

/* _Z9NIS_StartR11TNISSeqDatabb @002dd110
*/
void uvria_NIS_Start_fila(uvria_TNISSeqData_2 *seq,bool imediato,bool outra)
{
    (void)outra;
    if(!imediato&&(uvria_lista_nis.ativa||uvria_lista_nis.quantidade||seq->espera>0)){
        uvria_lista_nis.fila[uvria_lista_nis.quantidade]=*seq;
        if(uvria_lista_nis.quantidade==0)uvria_indice_nis=seq->espera<0?0:seq->espera;
        uvria_lista_nis.quantidade++;
        uvria_GC_ResetTouchInitialPresses();
        return;
    }
    if((uint32_t)seq->tipo<12&&((1u<<seq->tipo)&0x822)&&!uvria_XNET_bAreLinked&&uvria_CConfig_GetShowAdvert(2,0))
        uvria_CXGSBannerAds_AddBanner(-1);
    uvria_CNISInterface_2 *n=uvria_CNISInterface_GetInstance();
    n->vt->prepara(n,uvria_tipos_nis[seq->tipo],seq->fim,seq->processa);
    while(!n->vt->pronta(n)){}
    n->vt->processa(n);
    bool ativa=n->vt->ativa(n)&&n->vt->pronta(n);
    uvria_lista_nis.ativa=ativa;
    uvria_NIS_eLastType=seq->tipo;
    if(uvria_lista_nis.quantidade>0){
        for(int i=0;i<4;i++)uvria_lista_nis.fila[i]=uvria_lista_nis.fila[i+1];
        uvria_lista_nis.quantidade--;
        int espera=uvria_lista_nis.fila[0].espera;
        uvria_indice_nis=espera<0?0:espera;
    }
    uvria_GC_ResetTouchInitialPresses();
}

/* _Z11NIS_Processv @002dd518
*/
void uvria_NIS_Process(void)
{
    uvria_CNISInterface_2 *n=uvria_CNISInterface_GetInstance();
    if(uvria_NISTEST_Active()){
        uvria_NISTEST_Process();n->vt->processa(n);
    }else if(uvria_lista_nis.ativa)n->vt->processa(n);
    n=uvria_CNISInterface_GetInstance();
    if(!n){
        uvria_indice_nis=-1;
        uvria_lista_nis.ativa=0;
    }else{
        uvria_lista_nis.ativa=n->vt->ativa(n)&&n->vt->pronta(n);
        if(uvria_lista_nis.ativa){uvria_lista_nis.quadro=uvria_tGame.quadro;return;}
        if(uvria_indice_nis!=-1&&uvria_lista_nis.quantidade>0){
            if(uvria_indice_nis==0){
                uvria_indice_nis=-1;uvria_lista_nis.comecou=1;
                uvria_NIS_Start_fila(&uvria_lista_nis.fila[0],true,false);
            }else uvria_indice_nis--;
        }
        uvria_lista_nis.ativa=n->vt->ativa(n)&&n->vt->pronta(n);
        if(uvria_lista_nis.ativa){uvria_lista_nis.quadro=uvria_tGame.quadro;return;}
    }
    if(!uvria_CGameLoop_IsPaused()&&(uvria_NIS_eLastType!=5||uvria_CMatchSetup_ms_tInfo.modo==7))
        uvria_CXGSBannerAds_RemoveBanner();
}
