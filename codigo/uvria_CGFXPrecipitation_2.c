/* Partículas meteorológicas, vento e densidade da chuva/neve. */
#include "uvria_CXGSVertexList.h"
#include "uvria_CXGSTexture.h"
#include "uvria_CMatchSetup.h"
typedef struct { uvria_CXGSVector32 posicao,velocidade; float tamanho; } uvria_WeatherParticle_2;
UVRIA_TAMANHO_FIXO(uvria_WeatherParticle_2,28);
typedef struct {
    uint8_t desconhecido_00[0x1c];uint16_t texturas;char caminho[64];uint8_t desconhecido_5e[0xc0];char nome[64];uint8_t desconhecido_15e[10];
} uvria_MaterialFontePrecip_2;
UVRIA_TAMANHO_FIXO(uvria_MaterialFontePrecip_2,0x168);
typedef struct {
    void *antes,*ctx_antes,*depois,*ctx_depois;
    uintptr_t desconhecido_10;void *material;uvria_OpcoesTextura opcoes;
} uvria_PreparoPrecip_2;
typedef struct { uint8_t *inicio; int material; } uvria_TrocaMaterialPrecip_2;
typedef struct {
    const void *const *vt;
    int shader_vertice,shader_pixel,primitiva;
    uint32_t formato;
    uvria_CXGSTexture *textura;
    int mistura,opcao;
    uint8_t ativo,desconhecido_21[3];
    int modo_buffer;
    bool dono_dados,dono_material;
    uint8_t desconhecido_2a[2];
    int material,total_trocas;
    uvria_TrocaMaterialPrecip_2 *auxiliar;
    int trocas;
    uint32_t buffer;
    bool travado;
    uint8_t desconhecido_41[3];
    int bytes_usados;
    uint8_t desloc_uv,desloc_cor,desloc_normal,desloc_posicao,desloc_tangente;
    uint8_t tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,atributos,escritos;
    int capacidade,passo;
    uint8_t *dados,*cursor;
} uvria_VertexListPrecip_2;
UVRIA_TAMANHO32(uvria_VertexListPrecip_2,0x64);
typedef struct {
    int primitiva,tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,modo_buffer;
    uvria_CXGSTexture *textura;int opcao,capacidade;
    uint8_t *dados;const uvria_MaterialFontePrecip_2 *material_fonte;
    uvria_PreparoPrecip_2 preparo;int material,total_trocas;
} uvria_VertexInitPrecip_2;
UVRIA_TAMANHO32(uvria_VertexInitPrecip_2,0x70);
UVRIA_LAYOUT32(uvria_VertexInitPrecip_2,material,0x68);
UVRIA_JOGO(_ZN17CGFXPrecipitation15s_eTypeForLevelE) extern int uvria_CGFXPrecipitation_s_eTypeForLevel;
UVRIA_JOGO(_ZN17CGFXPrecipitation9s_pLayersE) extern uvria_CXGSTexture *uvria_CGFXPrecipitation_s_pLayers[2];
UVRIA_JOGO(_ZN17CGFXPrecipitation11s_pVertListE) extern uvria_CXGSVertexList *uvria_CGFXPrecipitation_s_pVertList;
UVRIA_JOGO(_ZN17CGFXPrecipitation12s_pParticlesE) extern uvria_WeatherParticle_2 *uvria_CGFXPrecipitation_s_pParticles;
UVRIA_JOGO(_ZN17CGFXPrecipitation22s_bPrecipitationActionE) extern bool uvria_CGFXPrecipitation_s_bPrecipitationAction;
UVRIA_JOGO(_ZN17CGFXPrecipitation22s_precipitationDensityE) extern uint32_t uvria_CGFXPrecipitation_s_precipitationDensity;
UVRIA_JOGO(_ZN17CGFXPrecipitation12s_windActionE) extern uint32_t uvria_CGFXPrecipitation_s_windAction;
UVRIA_JOGO(_ZN17CGFXPrecipitation13s_bWindActionE) extern bool uvria_CGFXPrecipitation_s_bWindAction;
UVRIA_JOGO(_ZN17CGFXPrecipitation10s_iWeatherE) extern int uvria_CGFXPrecipitation_s_iWeather;
UVRIA_JOGO(_ZN17CGFXPrecipitation9s_bInitedE) extern bool uvria_CGFXPrecipitation_s_bInited;
UVRIA_JOGO(s_fMaxWind) extern float uvria_s_fMaxWind;
UVRIA_JOGO(dado_00704c18) extern float uvria_vento_precip;
UVRIA_JOGO(dado_006c3364) extern uint32_t uvria_densidade_precip;
UVRIA_JOGO(_ZN7CReplay13s_bReplaySlowE) extern bool uvria_CReplay_s_bReplaySlow;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_VertexListPrecip_2 *uvria_CXGSVertexList_cria(uvria_VertexListPrecip_2 *,uvria_VertexInitPrecip_2 *);

/* _ZN17CGFXPrecipitation8ShutdownEv @001760b8
*/
void uvria_CGFXPrecipitation_Shutdown(void)
{
    if(uvria_CGFXPrecipitation_s_eTypeForLevel==0||uvria_CGFXPrecipitation_s_eTypeForLevel==3)return;
    for(int i=0;i<2;i++)if(uvria_CGFXPrecipitation_s_pLayers[i])uvria_apaga(uvria_CXGSTexture_destroi(uvria_CGFXPrecipitation_s_pLayers[i]));
    uvria_CGFXPrecipitation_s_pLayers[0]=uvria_CGFXPrecipitation_s_pLayers[1]=NULL;
    if(uvria_CGFXPrecipitation_s_pVertList){
        uvria_CXGSVertexList *v=uvria_CGFXPrecipitation_s_pVertList;
        v->vt->destroi_e_apaga(v);uvria_CGFXPrecipitation_s_pVertList=NULL;
    }
    if(uvria_CGFXPrecipitation_s_pParticles){uvria_apaga_vetor(uvria_CGFXPrecipitation_s_pParticles);uvria_CGFXPrecipitation_s_pParticles=NULL;}
}
/* _ZN17CGFXPrecipitation27Particle_InitialiseParticleEPNS_16TWeatherParticleEb22EFTS_PrecipitationZoom @00176c78
*/
void uvria_CGFXPrecipitation_Particle_InitialiseParticle(uvria_WeatherParticle_2 *este,bool inicial,int zoom)
{
    if(inicial){
        float a=(float)uvria_XSYS_RandomNoSync(55)/10.0f;
        float b=(float)uvria_XSYS_RandomNoSync(10)/10.0f;
        este->posicao.y=(a-2.0f)+b;
    }else este->posicao.y=(float)uvria_XSYS_RandomNoSync(10)/10.0f+3.5f;
    este->posicao.z=5.0f;este->velocidade.z=0;
    if(zoom==2)este->tamanho=0.05f;
    else if(zoom==1)este->tamanho=0.8f;
    else if(zoom==0)este->tamanho=(float)uvria_XSYS_RandomNoSync(20)/20.0f+0.25f;
    int tipo=uvria_CGFXPrecipitation_s_eTypeForLevel;
    este->posicao.x=(float)uvria_XSYS_RandomNoSync(50)/10.0f;
    if(uvria_XSYS_RandomNoSync(2)!=0)este->posicao.x=-este->posicao.x;
    if(tipo==1)este->velocidade.y=-0.085f;
    else este->velocidade.y=-((float)uvria_XSYS_RandomNoSync(10)/1000.0f+0.007f);
    float vento=uvria_vento_precip;
    este->velocidade.x=vento*((float)uvria_XSYS_RandomNoSync(20)/40.0f+0.5f);
}
/* _ZN17CGFXPrecipitation26UpdatePrecipitationDensityEb @00175ddc
*/
void uvria_CGFXPrecipitation_UpdatePrecipitationDensity(bool forca)
{
    if(!uvria_CGFXPrecipitation_s_bPrecipitationAction||forca){
        if((uint16_t)uvria_XSYS_RandomNoSync(10000)==0||forca){
            uvria_CGFXPrecipitation_s_precipitationDensity=(uint16_t)uvria_XSYS_RandomNoSync(7);
            uvria_CGFXPrecipitation_s_bPrecipitationAction=true;
        }return;
    }
    uint32_t n=uvria_densidade_precip;
    switch(uvria_CGFXPrecipitation_s_precipitationDensity){
    case 0:if(n!=0){--uvria_densidade_precip;return;}break;
    case 1:case 2:
        if(n>=(uvria_CGFXPrecipitation_s_precipitationDensity==1?21u:76u)){
            uvria_vento_precip=0;uvria_CGFXPrecipitation_s_windAction=4;--uvria_densidade_precip;return;
        }break;
    case 4:if(n<200){++uvria_densidade_precip;return;}break;
    case 5:if((n>>4)<25){uvria_densidade_precip+=2;return;}break;
    case 6:if(n<997){uvria_densidade_precip+=4;return;}break;
    default:
        if(n<150)++uvria_densidade_precip;
        else if(n>400)uvria_densidade_precip-=2;
        else if(n<151)uvria_CGFXPrecipitation_s_bPrecipitationAction=false;
        else --uvria_densidade_precip;
        return;
    }
    if((uint16_t)uvria_XSYS_RandomNoSync(20000)==0)uvria_CGFXPrecipitation_s_precipitationDensity=3;
}
/* _ZN17CGFXPrecipitation10UpdateWindEb @00175b0c : além da prova primária dos limiares inteiros, intervalo 0.0002..0.9999 em 300 casos reproduz a atualização fracionária e rejeita as mutações de sinal e limiar do vento.
*/
void uvria_CGFXPrecipitation_UpdateWind(bool forca)
{
    if(!uvria_CGFXPrecipitation_s_bWindAction||forca){
        if((uint16_t)uvria_XSYS_RandomNoSync(100)==0||forca){
            uvria_CGFXPrecipitation_s_windAction=(uint16_t)uvria_XSYS_RandomNoSync(4);
            uvria_CGFXPrecipitation_s_bWindAction=true;
        }return;
    }
    float maximo=uvria_s_fMaxWind;
    if(uvria_CGFXPrecipitation_s_eTypeForLevel!=1)maximo*=0.5f;
    float v=uvria_vento_precip;
    switch(uvria_CGFXPrecipitation_s_windAction){
    case 0:if(v<=-maximo)break;uvria_vento_precip=v-0.0001f;return;
    case 1:if(v<=-maximo*0.5f)break;uvria_vento_precip=v-0.0001f;return;
    case 2:if(v>=maximo)break;uvria_vento_precip=v+0.0001f;return;
    case 3:if(v>=maximo*0.5f)break;uvria_vento_precip=v+0.0001f;return;
    default:
        if(v>-0.0001f&&v<0.0001f)uvria_CGFXPrecipitation_s_bWindAction=false;
        else if(v>=0)uvria_vento_precip=v-0.0001f;
        else uvria_vento_precip=v+0.0001f;
        return;
    }
    if((uint16_t)uvria_XSYS_RandomNoSync(50)==0)uvria_CGFXPrecipitation_s_windAction=4;
}
/* _ZN17CGFXPrecipitation15Particle_UpdateEv @001765a4
*/
void uvria_CGFXPrecipitation_Particle_Update(void)
{
    float tempo=uvria_CReplay_s_bReplaySlow?0.5f:1.0f;
    uvria_WeatherParticle_2 *p=uvria_CGFXPrecipitation_s_pParticles;
    for(unsigned i=0;i<1000;i++,p++){
        if(p->posicao.y>=-2.0f){p->posicao.x+=p->velocidade.x*tempo;p->posicao.y+=p->velocidade.y*tempo;p->posicao.z+=p->velocidade.z*tempo;}
        else if(i<uvria_densidade_precip)uvria_CGFXPrecipitation_Particle_InitialiseParticle(p,false,0);
    }
}


void uvria_CGFXPrecipitation_Particle_Initialise(void)
{
    uvria_VertexInitPrecip_2 a={0};
    a.primitiva=4;a.tipo_uv=3;a.tipo_cor=4;a.tipo_posicao=2;a.modo_buffer=3;a.opcao=0x3f800000;a.capacidade=6000;
    uvria_CXGSTexLoadOptions_cria(&a.preparo.opcoes);a.material=-1;
    uvria_MaterialFontePrecip_2 material={0};material.texturas=1;
    memcpy(material.nome,"basic_alpha_col",sizeof "basic_alpha_col");
    if(uvria_CGFXPrecipitation_s_eTypeForLevel==1)memcpy(material.caminho,"PKG:/Data/models/SpecialFX/Rain.png",sizeof "PKG:/Data/models/SpecialFX/Rain.png");
    else memcpy(material.caminho,"PKG:/Data/models/SpecialFX/snowflake.png",sizeof "PKG:/Data/models/SpecialFX/snowflake.png");
    a.material_fonte=&material;
    uvria_CGFXPrecipitation_s_pVertList=(uvria_CXGSVertexList *)uvria_CXGSVertexList_cria(uvria_novo(sizeof(uvria_VertexListPrecip_2),0,0),&a);
    uvria_CGFXPrecipitation_s_pParticles=uvria_novo_vetor(1000*sizeof(uvria_WeatherParticle_2),0,0);
    for(int i=0;i<1000;i++)uvria_CGFXPrecipitation_Particle_InitialiseParticle(&uvria_CGFXPrecipitation_s_pParticles[i],true,0);
}
/* _ZN17CGFXPrecipitation4InitEv @00175684
*/
void uvria_CGFXPrecipitation_Init(void)
{
    uvria_CGFXPrecipitation_s_eTypeForLevel=3;
    int clima=uvria_CMatchSetup_ms_tInfo.clima;
    uvria_CGFXPrecipitation_s_iWeather=clima;
    if(clima==1||clima==2){
        uvria_CGFXPrecipitation_s_eTypeForLevel=clima;
        uvria_CGFXPrecipitation_Particle_Initialise();
        uvria_CGFXPrecipitation_s_bWindAction=false;
        uvria_CGFXPrecipitation_s_bPrecipitationAction=false;
        (void)uvria_XSYS_RandomNoSync(100);
        uvria_CGFXPrecipitation_s_windAction=(uint16_t)uvria_XSYS_RandomNoSync(4);
        uvria_CGFXPrecipitation_s_bWindAction=true;
        (void)uvria_XSYS_RandomNoSync(10000);
        uvria_CGFXPrecipitation_s_precipitationDensity=(uint16_t)uvria_XSYS_RandomNoSync(7);
        uvria_CGFXPrecipitation_s_bPrecipitationAction=true;uvria_CGFXPrecipitation_s_bInited=true;
    }else if(clima==0)uvria_CGFXPrecipitation_s_eTypeForLevel=0;
}
