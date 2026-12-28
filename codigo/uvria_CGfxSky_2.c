/* Modelo do céu e configuração do material de skybox. */
#include "uvria_pontos.h"
typedef struct {
    void *vt;
    int32_t passo; uint32_t formato;
    void **hw;
    uint8_t desconhecido_10[4];
    uint32_t passes,flags;
    int32_t modo,shader;
    bool compartilhado,instancia;
    uint8_t desconhecido_26[2];
    float tempo;
    uint32_t estado;
    float desconhecido_30;
    int32_t desconhecido_34;
    void **animacoes;
    uvria_CXGSMatrix32 **matrizes;
    float duracao,inverso;
    uint8_t repete,desconhecido_49[3];
    float escala;
    uint32_t desconhecido_50;
    int32_t quadros;
    float quadro;
    void *grupos;
    void **aux60,**aux64;
    bool dono_animacoes;
    uint8_t desconhecido_69[3];
    void *pesos;
    void **aux70;
    void *blend;
    uint8_t desconhecido_78[8 + UVRIA_PONTEIROS(2)];
    uint16_t total,desconhecido_82,total_aux,desconhecido_86;
    void **malhas;
    uint8_t desconhecido_8c[4];
    void *aux90,*aux94,*aux98;void *aux9c;
    uint8_t desconhecido_a0[12];
    void **auxac;
    void *auxb0;void *auxb4;void *auxb8;void *auxbc;
    uint32_t contagens[4];
    void *auxd0;
    uint32_t auxd4;
    void *auxd8;
    uint32_t bandeiras;
    float limites[7],escalas[2];
    float vetores[2][4];
    float escalaA, vetorC[4], escalaB, vetorD[4], escalaC, vetorE[4], escalaD;
    float aux164;
    uint32_t aux168;
    void *aux16c;
    uint8_t desconhecido_170[12];
} uvria_ModeloSky_2;

typedef struct { uint32_t antes[3 + UVRIA_PONTEIROS(1) / 4], detalhe;bool reduzir;uint8_t desconhecido_11[7];int minimo,maximo; } uvria_OpSky_2;
typedef void (*uvria_PreLoadSky_2)(uint16_t,void *,void *);
typedef struct {
    uvria_PreLoadSky_2 antes;void *ctx_antes;uvria_PreLoadSky_2 depois;void *ctx_depois;
    const char *pasta;uint32_t *material;uvria_OpSky_2 opcoes;
} uvria_PreparoSky_2;
typedef struct { uint32_t desconhecido_00;uvria_OpSky_2 opcoes;uvria_PreparoSky_2 preparo; } uvria_OpGlobSky_2;
typedef struct { uint8_t desconhecido_00[0x1088];int ceu; } uvria_InfoSky_2;
typedef struct { uint8_t desconhecido_00[0x24];uint8_t detalhe; } uvria_EspecSky_2;
UVRIA_TAMANHO32(uvria_ModeloSky_2,380);
UVRIA_TAMANHO32(uvria_OpSky_2,32);
UVRIA_LAYOUT32(uvria_OpGlobSky_2,preparo,36);
UVRIA_LAYOUT32(uvria_PreparoSky_2,pasta,16);
UVRIA_TAMANHO32(uvria_PreparoSky_2,56);
UVRIA_JOGO(_ZN7CGfxSky12ms_pModelSkyE) extern uvria_ModeloSky_2 *uvria_CGfxSky_ms_pModelSky;
UVRIA_JOGO(_ZN7CGfxSky14ms_eSkyTextureE) extern int uvria_CGfxSky_ms_eSkyTexture;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_InfoSky_2 uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpGlobSky_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecSky_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(_ZN7CGfxSky23PreloadMaterialCallbackEtP12CXGSMaterialPv) extern void uvria_CGfxSky_PreloadMaterialCallback(uint16_t,void *,void *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN9CXGSModelC2EPKcRK16CXGSMatSetupData15EModelLoadFlags) extern uvria_ModeloSky_2 *uvria_CXGSModel_cria(uvria_ModeloSky_2 *,const char *,const uvria_PreparoSky_2 *,int);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float,float,float);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(uvria_ModeloSky_2 *,const uvria_CXGSMatrix32 *,float);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t);
UVRIA_JOGO(glDepthFunc) extern void uvria_glDepthFunc(uint32_t);
UVRIA_JOGO(glDepthMask) extern void uvria_glDepthMask(uint8_t);
/* _ZN7CGfxSky6RenderEv @00178ef0 */
void uvria_CGfxSky_Render(void){
    uvria_CXGSMatrix32 matriz=uvria_MakeScaleMatrix32_eixos(8.0f,8.0f,8.0f);
    matriz.m[3][0]=0;matriz.m[3][1]=-10.0f;matriz.m[3][2]=0;
    uvria_glEnable(0xb71);uvria_glDepthFunc(0x203);uvria_glDepthMask(0);
    uvria_CXGSModel_Render(uvria_CGfxSky_ms_pModelSky,&matriz,-1.0f);
    uvria_glEnable(0xb71);uvria_glDepthFunc(0x203);uvria_glDepthMask(1);
}
/* _ZN7CGfxSky4InitEv @00178d70
*/
void uvria_CGfxSky_Init(void){
    uvria_CGfxSky_ms_eSkyTexture=uvria_CMatchSetup_ms_tInfo.ceu;
    uvria_g_tGlobalTexLoadOptions.preparo.opcoes=uvria_g_tGlobalTexLoadOptions.opcoes;
    uvria_g_tGlobalTexLoadOptions.preparo.pasta="PKG:/Data/models/sky";
    uvria_PreparoSky_2 p=uvria_g_tGlobalTexLoadOptions.preparo;
    p.antes=uvria_CGfxSky_PreloadMaterialCallback;
    p.opcoes.reduzir=false;p.opcoes.detalhe=uvria_GFXSPEC_pSpecification->detalhe;
    uvria_CGfxSky_ms_pModelSky=uvria_CXGSModel_cria(uvria_novo(sizeof(uvria_ModeloSky_2),0,0),"PKG:/Data/models/sky/skybox.xgm",&p,0);
}
