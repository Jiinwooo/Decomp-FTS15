/* Ambiente do estádio: catálogo, transformações, objetos e seções. */
#include "uvria_CGfxEnv.h"
#include "uvria_pontos.h"
#include "uvria_CXGSTexture.h"
#include "uvria_CMatchSetup.h"
#include "uvria_CXGSMaterialManager.h"
typedef struct { uvria_CXGSTexture *texturas[4]; uint32_t cor; uint8_t secao,desconhecido_15[15]; } uvria_MatEnv_2;
typedef struct {
    void *modelo; float escala,raio; uint32_t desconhecido_0c;
    char nome[32]; uint32_t desconhecido_30; uvria_MatEnv_2 material;
} uvria_ModeloEnv_2;
typedef struct {
    int32_t modelo,x,y,z; uint32_t marcas;
    int32_t angulo_base; float escala; int32_t angulo;
    uvria_CXGSMatrix32 matriz;
} uvria_ObjetoEnv_2;
typedef struct { char nome[32]; int32_t x,y,z; uint32_t marcas; int32_t angulo; float escala; } uvria_ObjetoConfigEnv_2;
typedef struct { char secoes[10][32]; uint32_t cores[10]; char textura_assentos[32]; } uvria_EstadioConfigEnv_2;
typedef struct {
    uvria_letra nome[24]; uvria_ObjetoConfigEnv_2 objetos[64]; int32_t total;
    uvria_EstadioConfigEnv_2 estadio;
    uint8_t desconhecido_fbc[8]; uint32_t cor_assentos;
    uint8_t desconhecido_fc8[12]; int32_t pitch; uint32_t desconhecido_fd8;
} uvria_ConfigEnv_2;
typedef struct { uvria_CXGSVector32 centro; float raio,raio2; } uvria_EsferaEnv_2;
typedef struct { uint16_t marcas,material; int32_t total; void *desenhos; } uvria_GrupoMaterialEnv_2;
typedef struct { uint8_t desconhecido_00[0x34]; void *descritor; int32_t total; uvria_GrupoMaterialEnv_2 *grupos; } uvria_HWEnv_2;
typedef struct { uint8_t desconhecido_00[16]; uint16_t total_materiais; } uvria_MalhaEnv_2;
typedef struct {
    void *vt; int32_t passo; uint32_t formato; uvria_HWEnv_2 **hw;
    uint8_t desconhecido_10[0x28]; void **animacoes; uvria_CXGSMatrix32 **matrizes;
    uint8_t desconhecido_40[0x1c]; void *grupos,**aux60,**aux64;
    uint8_t desconhecido_68[4]; void *pesos,**aux70,*blend;
    uint8_t desconhecido_78[8 + UVRIA_PONTEIROS(2)]; uint16_t total; uint8_t desconhecido_82[6];
    uvria_MalhaEnv_2 **malhas;
} uvria_ContagemEnv_2;
UVRIA_TAMANHO32(uvria_ModeloEnv_2,0x58);
UVRIA_LAYOUT32(uvria_ModeloEnv_2,material,0x34);
UVRIA_TAMANHO_FIXO(uvria_ObjetoEnv_2,96);
UVRIA_TAMANHO_FIXO(uvria_ObjetoConfigEnv_2,56);
UVRIA_LAYOUT_FIXO(uvria_ConfigEnv_2,estadio,0xe34);
UVRIA_LAYOUT_FIXO(uvria_ConfigEnv_2,cor_assentos,0xfc4);
UVRIA_LAYOUT_FIXO(uvria_ConfigEnv_2,pitch,0xfd4);
UVRIA_TAMANHO_FIXO(uvria_ConfigEnv_2,0xfdc);
UVRIA_LAYOUT32(uvria_ContagemEnv_2,malhas,0x88);
UVRIA_JOGO(_ZN7CGfxEnv19ms_tAvailableModelsE) extern uvria_EnvCatalogo uvria_CGfxEnv_catalogos[6];
UVRIA_JOGO(_ZN7CGfxEnv25ms_iStadiumSectionIndicesE) extern int uvria_CGfxEnv_indices[10];
UVRIA_JOGO(_ZN7CGfxEnv15ms_iObjectCountE) extern int uvria_CGfxEnv_total_objetos;
UVRIA_JOGO(_ZN7CGfxEnv14ms_iModelCountE) extern int uvria_CGfxEnv_total_modelos;
UVRIA_JOGO(_ZN7CGfxEnv10ms_tObjectE) extern uvria_ObjetoEnv_2 uvria_CGfxEnv_objetos[64];
UVRIA_JOGO(_ZN7CGfxEnv9ms_tModelE) extern uvria_ModeloEnv_2 uvria_CGfxEnv_modelos[32];
UVRIA_JOGO(_ZN7CGfxEnv11ms_tStadiumE) extern int uvria_CGfxEnv_estadio[20];
UVRIA_JOGO(_ZN7CGfxEnv26ms_tSectionUpgradeAnimInfoE) extern uvria_EnvAnimacao uvria_CGfxEnv_animacoes[8];
UVRIA_JOGO(_ZN7CGfxEnv23ms_uCustomSectionColourE) extern uint32_t uvria_CGfxEnv_cores[8];
UVRIA_JOGO(_ZN7CGfxEnv15ms_sStadiumNameE) extern uvria_letra uvria_CGfxEnv_nome[24];
UVRIA_JOGO(_ZN7CGfxEnv26ms_pStadiumDressingTextureE) extern uvria_CXGSTexture *uvria_CGfxEnv_ms_pStadiumDressingTexture[4];
UVRIA_JOGO(_ZN7CGfxEnv22ms_iStadiumSeatTextureE) extern int uvria_CGfxEnv_textura_assentos;
UVRIA_JOGO(_ZN7CGfxEnv22ms_bDirectoriesScannedE) extern bool uvria_CGfxEnv_diretorios_lidos;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern void *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CContext17m_iCurrentContextE) extern int32_t uvria_CContext_m_iCurrentContext;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(cBall) extern uvria_TPoint uvria_cBall;
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
typedef struct { int estado; unsigned referencias; uvria_CXGSTexture *textura; uint8_t desconhecido_0c[140]; } uvria_EntradaTexEnv_2;
typedef struct { uvria_EntradaTexEnv_2 *entradas; int desconhecido_04,total; } uvria_GestorTexEnv_2;
UVRIA_TAMANHO32(uvria_EntradaTexEnv_2,0x98);
UVRIA_LAYOUT32(uvria_GestorTexEnv_2,total,8);
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexEnv_2 *uvria_XGS_pTex;
UVRIA_JOGO(_ZN19CXGSMaterialManager11GetMaterialEt) extern const char *uvria_CXGSMaterialManager_GetMaterial(void *,uint16_t);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_CXGSTexture *uvria_CXGSTexture_destroi(uvria_CXGSTexture *);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int32_t uvria_XMATH_ArcTan(int32_t,int32_t);
UVRIA_JOGO(_Z13GM_BlendAngleiii) extern int32_t uvria_GM_BlendAngle(int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z17MakeScaleMatrix32fff) extern uvria_CXGSMatrix32 uvria_MakeScaleMatrix32_eixos(float,float,float);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float);
UVRIA_JOGO(_Z16MatrixMultiply32R12CXGSMatrix32RKS_S2_) extern void uvria_MatrixMultiply32(uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb) extern bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaEnv_2 *,bool *);
UVRIA_JOGO(_ZN9CXGSModel6RenderEP12CXGSMatrix32f) extern void uvria_CXGSModel_Render(void *,const uvria_CXGSMatrix32 *,float);
UVRIA_JOGO(_ZN10CGfxShadow21RenderModelFakeShadowEP9CXGSModelfP12CXGSMatrix32S3_) extern void uvria_CGfxShadow_RenderModelFakeShadow(void *,float,const uvria_CXGSMatrix32 *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN15CGfxFloodLights8ShutdownEv) extern void uvria_CGfxFloodLights_Shutdown(void);
UVRIA_JOGO(_ZN15CGfxFloodLights4InitEv) extern void uvria_CGfxFloodLights_Init(void);
UVRIA_JOGO(_ZN15CGfxFloodLights14AddFloodLightsEPK9CXGSModelPK12CXGSMatrix32) extern void uvria_CGfxFloodLights_AddFloodLights(const void *,const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN7CGfxEnv26ScanStadiumModelsDirectoryEv) extern void uvria_CGfxEnv_ScanStadiumModelsDirectory(void);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *,const uvria_letra *);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *,const char *,uint32_t);
UVRIA_JOGO(_Z6strlwrPc) extern char *uvria_strlwr(char *);
UVRIA_JOGO(_ZN13CModelManager9FreeModelEP9CXGSModel) extern void uvria_CModelManager_FreeModel(void *);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(void *,int,bool);
UVRIA_JOGO(_ZN9CGfxCrowd8ShutdownEv) extern void uvria_CGfxCrowd_Shutdown(void);
UVRIA_JOGO(_ZN9CGfxPitch8ShutdownEv) extern void uvria_CGfxPitch_Shutdown(void);
UVRIA_JOGO(_ZN7CGfxEnv22StadiumVisibilityCheckEv) extern bool uvria_CGfxEnv_StadiumVisibilityCheck(void);
UVRIA_JOGO(_ZN7CGfxEnv20StadiumElementRenderEibj) extern void uvria_CGfxEnv_StadiumElementRender(int,bool,uint32_t);
typedef struct { const char *nome; uint32_t hash; } uvria_IDEnv_2;
typedef struct { float x,y,z,w; } uvria_RegEnv_2;
UVRIA_JOGO(_ZN10CXGSMatLib12SetCallbacksEPFvPK12CXGSMatLibIDiRP11CXGSTexturePvEPFvS2_S2_R15CShaderRegisterS6_EPFvS2_18EMatLibRenderStateRjS6_ES6_) extern void uvria_CXGSMatLib_SetCallbacks(void (*)(const uvria_IDEnv_2 *,int,uvria_CXGSTexture **,uvria_MatEnv_2 *),void (*)(const uvria_IDEnv_2 *,const uvria_IDEnv_2 *,uvria_RegEnv_2 *,uvria_MatEnv_2 *),void (*)(const void *,int,uint32_t *,void *),void *);
UVRIA_JOGO(_ZN7CGfxEnv8ModelGetEPKcbi) extern int uvria_CGfxEnv_ModelGet(const char *,bool,int);
void uvria_CGfxEnv_CalculateSectionCapacity(unsigned);
UVRIA_JOGO(_ZN7CGfxEnv19LoadSectionTexturesEP9TEnvModeli) extern void uvria_CGfxEnv_LoadSectionTextures(uvria_ModeloEnv_2 *,int);
UVRIA_JOGO(_ZN7CGfxEnv29CreateStadiumDressingTexturesEi) extern void uvria_CGfxEnv_CreateStadiumDressingTextures(int);
void uvria_CGfxEnv_StadiumAdd(const uvria_EstadioConfigEnv_2 *);
void uvria_CGfxEnv_EditSeatsTexture(uint32_t);
UVRIA_JOGO(_ZN10CGfxShadow19StadiumShadowCreateEv) extern void uvria_CGfxShadow_StadiumShadowCreate(void);
UVRIA_JOGO(_ZN11CMatchSetup17GetPitchWearLevelEv) extern int uvria_CMatchSetup_GetPitchWearLevel(void);
UVRIA_JOGO(_ZN9CGfxPitch4InitE13EPitchPatternif) extern void uvria_CGfxPitch_Init(int,int,float);
UVRIA_JOGO(_ZN7CGfxEnv10SetupCrowdE15EStadiumSection) extern void uvria_CGfxEnv_SetupCrowd(int);
UVRIA_JOGO(_ZN10CGfxShadow21StadiumShadowShutdownEv) extern void uvria_CGfxShadow_StadiumShadowShutdown(void);
UVRIA_JOGO(_Z17XGetContrastBWColj) extern uint32_t uvria_XGetContrastBWCol(uint32_t);
UVRIA_JOGO(_Z13XMATH_RGBDiffjj) extern uint32_t uvria_XMATH_RGBDiff(uint32_t,uint32_t);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int,float);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);

static int tipo(unsigned secao)
{
    static const int tipos[10]={0,1,0,2,0,1,0,2,4,3};
    return secao<10?tipos[secao]:-1;
}
/* Constantes originais em 0x5f1580: ângulo e escala X por seção. */
static const float transformacoes[10][2]={{0,1},{0,1},{0,-1},{3.1415927410125732f,1},{3.1415927410125732f,1},{3.1415927410125732f,1},{3.1415927410125732f,-1},{0,1},{0,1},{0,1}};
static uvria_CXGSMatrix32 matriz_secao(unsigned secao)
{
    uvria_CXGSMatrix32 m=uvria_MakeScaleMatrix32_eixos(transformacoes[secao][1],1,1);
    uvria_CXGSMatrix32 rot=uvria_MakeYRotationMatrix32(transformacoes[secao][0]);
    uvria_MatrixMultiply32(&m,&rot,&m);
    return m;
}
static int32_t dif(int32_t a,int32_t b){return (int32_t)((uint32_t)a-(uint32_t)b);}
static int32_t abs_original(int32_t x){return x<0?(int32_t)(0u-(uint32_t)x):x;}

/* _ZN7CGfxEnv25ResetUpgradeAnimationInfoEv @001693e4 */
void uvria_CGfxEnv_ResetUpgradeAnimationInfo(void)
{
    for(unsigned i=0;i<8;i++){
        uvria_EnvAnimacao *a=&uvria_CGfxEnv_animacoes[i];
        a->fase=-1;a->meio=a->fim=NULL;a->deslocamento=a->velocidade=0;
    }
}

/* _ZN7CGfxEnv19GetStadiumModelInfoE15EStadiumSectionPKc @001656d0
*/
uvria_EnvOpcao *uvria_CGfxEnv_GetStadiumModelInfo(unsigned secao,const char *nome)
{
    uvria_EnvCatalogo *c=&uvria_CGfxEnv_catalogos[tipo(secao)];
    if(!nome)return &c->opcoes[uvria_CGfxEnv_indices[secao]];
    for(int i=0;i<c->total;i++)if(!strcmp(c->opcoes[i].nome,nome))return &c->opcoes[i];
    return NULL;
}
/* _ZN7CGfxEnv11ModelExistsEPKc @001672d8
 * Complemento: nome apontando ao começo de um dos seis catálogos;
 * 400 casos/100% e mutante que omite o sexto reprovado.
*/
bool uvria_CGfxEnv_ModelExists(const char *nome)
{
    for(unsigned c=0;c<6;c++)
        for(unsigned i=0;i<128;i++)
            if(!strcasecmp(uvria_CGfxEnv_catalogos[c].opcoes[i].nome,nome))return true;
    return false;
}

/* _ZN7CGfxEnv30ProcessSectionUpgradeAnimationEv @00167c24
*/
void uvria_CGfxEnv_ProcessSectionUpgradeAnimation(void)
{
    for(int i=0;i<8;i++){
        uvria_EnvAnimacao *a=&uvria_CGfxEnv_animacoes[i];
        bool terminar=false;
        switch(a->fase){
        case 0:case 2:
            a->deslocamento=a->velocidade+a->deslocamento;
            a->velocidade=a->aceleracao+a->velocidade;
            if(a->deslocamento<=-a->altura){
                if(a->meio)a->meio(i);
                if(a->fase==2)a->fase=3;else if(a->fase==0)a->fase=1;
                a->velocidade=a->aceleracao=a->angulo=0;
                a->amplitude=a->deslocamento;
            }
            break;
        case 1:
            a->deslocamento+=0.75f;
            terminar=__builtin_fabsf(a->deslocamento)<=0.75f;
            break;
        case 3:
            a->deslocamento=a->amplitude*cosf(a->angulo);
            a->amplitude=(a->amplitude*7.0f)*0.125f;
            a->angulo+=0.2f;
            terminar=__builtin_fabsf(a->amplitude)<=0.01f;
            break;
        default:break;
        }
        if(terminar){a->deslocamento=0;if(a->fim)a->fim(i);a->deslocamento=0;a->fase=-1;}
    }
}

/* _ZN7CGfxEnv27CountModelDressingMaterialsEP9CXGSModel @00169d68
 * 600 casos adicionais com os ponteiros de malha podendo ser nulos.
*/
int uvria_CGfxEnv_CountModelDressingMaterials(const uvria_ContagemEnv_2 *modelo)
{
    int n=0;
    if(modelo->malhas)
        for(unsigned i=0;i<modelo->total;i++)
            for(unsigned j=0;j<modelo->malhas[i]->total_materiais;j++){
                const char *nome=uvria_CXGSMaterialManager_GetMaterial(uvria_XGS_pMtlL,modelo->hw[i]->grupos[j].material);
                if(nome&&strstr(nome,"stadium_dressing"))n++;
            }
    return n;
}

/* _ZN7CGfxEnv27FreeStadiumDressingTexturesEv @001696f4 */
void uvria_CGfxEnv_FreeStadiumDressingTextures(void)
{
    for(unsigned i=0;i<4;i++)if(uvria_CGfxEnv_ms_pStadiumDressingTexture[i]){
        uvria_apaga(uvria_CXGSTexture_destroi(uvria_CGfxEnv_ms_pStadiumDressingTexture[i]));
        uvria_CGfxEnv_ms_pStadiumDressingTexture[i]=NULL;
    }
}

/* _ZN7CGfxEnv12ObjectUpdateEP10TEnvObject @00167b10
 * Complemento no limiar exato de 0x1b8000, mutante >= rejeitado.
*/
void uvria_CGfxEnv_ObjectUpdate(uvria_ObjetoEnv_2 *obj)
{
    if(!(obj->marcas&1)){obj->angulo=obj->angulo_base;return;}
    if(uvria_CReplay_Playing()){
        obj->angulo=uvria_XMATH_ArcTan(dif(obj->y,uvria_cBall.y),dif(uvria_cBall.x,obj->x));
        return;
    }
    int ay=abs_original(obj->y),ax=abs_original(obj->x);
    if(!(abs_original(uvria_cBall.y)<ay&&ay>0x1b8000)){
        if(ax<=abs_original(uvria_cBall.x)||ax<=0x128000)return;
    }
    int alvo=uvria_XMATH_ArcTan(dif(obj->y,uvria_cBall.y),dif(uvria_cBall.x,obj->x));
    int rot=uvria_GM_BlendAngle(dif(obj->angulo,obj->angulo_base)&0x3fff,alvo,16);
    obj->angulo=(int32_t)((uint32_t)rot+(uint32_t)obj->angulo_base);
}

/* _ZN7CGfxEnv16GetSectionMatrixE15EStadiumSectionb @001655ec
*/
uvria_CXGSMatrix32 uvria_CGfxEnv_GetSectionMatrix(unsigned secao,bool animar)
{
    uvria_CXGSMatrix32 m=matriz_secao(secao);
    if(secao<8&&animar)m.m[3][1]=uvria_CGfxEnv_animacoes[secao].deslocamento;
    return m;
}

/* _ZN7CGfxEnv25GenerateTrainingEnvConfigER10TEnvConfigi @0016a590
 * Mutante que amplia a capacidade de nomes para 11 é equivalente:
 * apenas os dez itens inicializados são lidos.
*/
void uvria_CGfxEnv_GenerateTrainingEnvConfig(uvria_ConfigEnv_2 *cfg,int reserva)
{
    (void)reserva;
    if(!uvria_CGfxEnv_diretorios_lidos)uvria_CGfxEnv_ScanStadiumModelsDirectory();
    memset(cfg,0,sizeof *cfg);
    cfg->pitch=uvria_XSYS_Random(9);
    uvria_xstrcpy(cfg->nome,(const uvria_letra *)u"Training Ground");
    memcpy(cfg->estadio.textura_assentos,"chair.png",10);
    static const char *const nomes[10]={"corner_t_1_a.xgm","end_t_1_a.xgm","corner_t_1_a.xgm","side_t_3_b.xgm","corner_t_2_b.xgm","end_t_1_a.xgm","corner_t_1_a.xgm","side_t_1_a.xgm","x_surround_c.xgm","x_exterior_b.xgm"};
    for(int i=0;i<8;i++)uvria_strlcpy(cfg->estadio.secoes[i],nomes[i],32);
    uvria_strlcpy(cfg->estadio.secoes[9],nomes[9],32);
    uvria_strlcpy(cfg->estadio.secoes[8],nomes[8],32);
}

/* _ZN7CGfxEnv24UpdateStadiumFloodlightsEv @001664a0
*/
void uvria_CGfxEnv_UpdateStadiumFloodlights(void)
{
    uvria_CGfxFloodLights_Shutdown();uvria_CGfxFloodLights_Init();
    for(unsigned i=0;i<8;i++)if(uvria_CGfxEnv_estadio[i]>=0){
        uvria_CXGSMatrix32 m=matriz_secao(i);
        uvria_CGfxFloodLights_AddFloodLights(uvria_CGfxEnv_modelos[uvria_CGfxEnv_estadio[i]].modelo,&m);
    }
}

/* _ZN7CGfxEnv8ShutdownEv @0016960c
*/
void uvria_CGfxEnv_Shutdown(void)
{
    for(int i=0;i<uvria_CGfxEnv_total_modelos;i++){
        uvria_CModelManager_FreeModel(uvria_CGfxEnv_modelos[i].modelo);
        uvria_CGfxEnv_modelos[i].modelo=NULL;
    }
    uvria_CGfxEnv_total_modelos=uvria_CGfxEnv_total_objetos=0;
    if(uvria_CGfxEnv_textura_assentos!=-1){
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex,uvria_CGfxEnv_textura_assentos,false);
        uvria_CGfxEnv_textura_assentos=-1;
    }
    uvria_CGfxEnv_FreeStadiumDressingTextures();
    uvria_CGfxCrowd_Shutdown();uvria_CGfxPitch_Shutdown();
}

static uvria_EsferaEnv_2 esfera_objeto(const uvria_ObjetoEnv_2 *o,const uvria_ModeloEnv_2 *m)
{
    uvria_EsferaEnv_2 e={{(float)o->x*-0x1p-15f,(float)o->z*0x1p-15f,(float)o->y*0x1p-15f},m->raio*1.5f,0};
    e.raio2=e.raio*e.raio;return e;
}
static void matriz_objeto(uvria_CXGSMatrix32 *m,const uvria_ObjetoEnv_2 *o,const uvria_ModeloEnv_2 *modelo,const uvria_EsferaEnv_2 *e)
{
    float escala=(modelo->escala*0.75f)*o->escala;
    *m=uvria_MakeScaleMatrix32_eixos(escala,escala,escala);
    float a=(float)o->angulo;
    uvria_CXGSMatrix32 rot=uvria_MakeYRotationMatrix32(((a+a)*3.1415927410125732f)*0x1p-14f);
    uvria_MatrixMultiply32(m,&rot,m);
    m->m[3][0]=e->centro.x;m->m[3][1]=e->centro.y;m->m[3][2]=e->centro.z;
}
/* _ZN7CGfxEnv12ObjectRenderEP10TEnvObject @00168790
*/
void uvria_CGfxEnv_ObjectRender(uvria_ObjetoEnv_2 *obj)
{
    uvria_ModeloEnv_2 *modelo=&uvria_CGfxEnv_modelos[obj->modelo];
    uvria_EsferaEnv_2 e=esfera_objeto(obj,modelo);
    if(!uvria_CXGSCamera_IsSphereInFrustum(&e,NULL))return;
    uvria_CXGSMatrix32 m;
    matriz_objeto(&m,obj,modelo,&e);
    uvria_CXGSModel_Render(modelo->modelo,&m,-1);
}
/* _ZN7CGfxEnv18ObjectShadowRenderEP10TEnvObjectb @00167f50
*/
void uvria_CGfxEnv_ObjectShadowRender(uvria_ObjetoEnv_2 *obj,bool reserva)
{
    (void)reserva;
    uvria_ModeloEnv_2 *modelo=&uvria_CGfxEnv_modelos[obj->modelo];
    uvria_EsferaEnv_2 e=esfera_objeto(obj,modelo);
    if(!uvria_CXGSCamera_IsSphereInFrustum(&e,NULL))return;
    matriz_objeto(&obj->matriz,obj,modelo,&e);
    uvria_CGfxShadow_RenderModelFakeShadow(modelo->modelo,0,&obj->matriz,NULL);
}

/* _ZN7CGfxEnv6RenderEb @00168664
*/
void uvria_CGfxEnv_Render(bool reserva)
{
    (void)reserva;
    for(int i=0;i<uvria_CGfxEnv_total_objetos;i++)uvria_CGfxEnv_ObjectRender(&uvria_CGfxEnv_objetos[i]);
    if(!uvria_CGfxEnv_StadiumVisibilityCheck())return;
    for(int i=0;i<10;i++)uvria_CGfxEnv_StadiumElementRender(i,false,UINT32_MAX);
    uvria_CXGSMatLib_SetCallbacks(NULL,NULL,NULL,NULL);
}

static void indexa_secao(unsigned secao,int modelo)
{
    const uvria_EnvCatalogo *c=&uvria_CGfxEnv_catalogos[tipo(secao)];
    for(int i=0;i<c->total;i++)
        if(!strcasecmp(uvria_CGfxEnv_modelos[modelo].nome,c->opcoes[i].nome)){
            uvria_CGfxEnv_indices[secao]=i;break;
        }
    uvria_CGfxEnv_CalculateSectionCapacity(secao);
    uvria_CGfxEnv_LoadSectionTextures(&uvria_CGfxEnv_modelos[uvria_CGfxEnv_estadio[secao]],uvria_CGfxEnv_estadio[secao+10]);
}
/* _ZN7CGfxEnv20UpdateStadiumSectionEPK10TEnvConfig15EStadiumSection @001657bc
*/
void uvria_CGfxEnv_UpdateStadiumSection(const uvria_ConfigEnv_2 *cfg,unsigned secao)
{
    int modelo=uvria_CGfxEnv_ModelGet(cfg->estadio.secoes[secao],true,-1);
    uvria_CGfxEnv_estadio[secao]=modelo;
    indexa_secao(secao,modelo);
    uvria_CGfxEnv_UpdateStadiumFloodlights();
}
/* _ZN7CGfxEnv10ObjectsAddEPK10TEnvConfig @00164c00
 * O único endereço omitido é a falha do canário da pilha.
*/
void uvria_CGfxEnv_ObjectsAdd(const uvria_ConfigEnv_2 *cfg)
{
    if(!cfg)return;
    for(int i=0;i<cfg->total;i++){
        const uvria_ObjetoConfigEnv_2 *o=&cfg->objetos[i];
        char nome[256];
        uvria_strlcpy(nome,o->nome,32);
        uvria_strlwr(nome);
        int modelo=uvria_CGfxEnv_ModelGet(nome,false,-1);
        if(uvria_CGfxEnv_total_objetos<64){
            uvria_ObjetoEnv_2 *d=&uvria_CGfxEnv_objetos[uvria_CGfxEnv_total_objetos++];
            d->modelo=modelo;d->x=o->x;d->y=o->y;d->z=o->z;d->marcas=o->marcas;
            d->angulo=d->angulo_base=o->angulo;d->escala=o->escala;
        }
    }
}

/* _ZN7CGfxEnv4InitERK10TEnvConfigib @00162e10
 * O único endereço omitido é a falha do canário da pilha.
*/
void uvria_CGfxEnv_Init(const uvria_ConfigEnv_2 *cfg,int id,bool multidao)
{
    uvria_CGfxFloodLights_Init();
    uvria_ConfigEnv_2 copia=*cfg;
    if(id!=-1&&uvria_CContext_ms_pThis&&uvria_CContext_m_iCurrentContext==0)
        uvria_strlcpy(copia.estadio.secoes[9],"x_exterior_f.xgm",32);
    uvria_CGfxEnv_ScanStadiumModelsDirectory();
    uvria_xstrcpy(uvria_CGfxEnv_nome,cfg->nome);
    uvria_CGfxEnv_CreateStadiumDressingTextures(id);
    uvria_CGfxEnv_StadiumAdd(&copia.estadio);
    uvria_CGfxEnv_EditSeatsTexture(copia.cor_assentos);
    uvria_CGfxEnv_ObjectsAdd(&copia);
    uvria_CGfxShadow_StadiumShadowCreate();
    int desgaste=uvria_CMatchSetup_GetPitchWearLevel();
    uvria_CGfxPitch_Init(copia.pitch,desgaste,1.0f);
    if(multidao)uvria_CGfxEnv_SetupCrowd(-1);
    uvria_CGfxShadow_StadiumShadowShutdown();
}

/* _ZN7CGfxEnv24PrintStadiumDressingTextEPwiijji @0016a3f0
*/
void uvria_CGfxEnv_PrintStadiumDressingText(const uvria_letra *texto,int x,int y,uint32_t cor,uint32_t fundo,int largura)
{
    uint32_t contraste=uvria_XGetContrastBWCol(cor);
    bool contorno=uvria_XMATH_RGBDiff(fundo,contraste)<150;
    uint32_t borda=contorno?uvria_XGetContrastBWCol(contraste):contraste;
    uvria_FESU_SetFontScale(2,-1);
    uvria_FESU_SetFontScaleForWidth(texto,largura,-1);
    uvria_CXGSVector32x2 dimensao=uvria_XGSFont_GetUnicodeTextDimensions(texto);
    if(contorno){
        uvria_XGSFont_SetColour(borda,0);
        float centro=(float)y-dimensao.y*0.5f;
        float esquerda=(float)(int32_t)((uint32_t)x-1),direita=(float)(int32_t)((uint32_t)x+1);
        uvria_XGSFont_PrintfUnicode(esquerda,centro-1,texto);
        uvria_XGSFont_PrintfUnicode(esquerda,centro+1,texto);
        uvria_XGSFont_PrintfUnicode(direita,centro+1,texto);
        uvria_XGSFont_PrintfUnicode(direita,centro-1,texto);
    }
    uvria_XGSFont_SetColour(contraste,0);
    uvria_XGSFont_PrintfUnicode((float)x,(float)y+dimensao.y*-0.5f,texto);
}

/* Guardas C++: quatro bytes na ARM32 e oito na ABI nativa de 64 bits.
 * Só o primeiro bit indica inicialização concluída. */
typedef struct __attribute__((aligned(sizeof(void *)))) { uint8_t primeiro; uint8_t reserva[sizeof(void *)-1]; } uvria_GuardEnv_2;
UVRIA_TAMANHO32(uvria_GuardEnv_2,4);
UVRIA_JOGO(__cxa_guard_acquire) extern int uvria_guard_acquire(uvria_GuardEnv_2 *);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uvria_GuardEnv_2 *);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *);
UVRIA_JOGO(dado_006f6450) extern uint32_t uvria_hash_env_def;
UVRIA_JOGO(dado_006f6454) extern uvria_GuardEnv_2 uvria_guard_env_def;
UVRIA_JOGO(dado_006f6458) extern uint32_t uvria_hash_env_assentos;
UVRIA_JOGO(dado_006f645c) extern uvria_GuardEnv_2 uvria_guard_env_assentos;
UVRIA_JOGO(dado_006f6460) extern uint32_t uvria_hash_env_dressing;
UVRIA_JOGO(dado_006f6464) extern uvria_GuardEnv_2 uvria_guard_env_dressing;
UVRIA_JOGO(dado_006f6468) extern uint32_t uvria_hash_env_dressing1;
UVRIA_JOGO(dado_006f646c) extern uvria_GuardEnv_2 uvria_guard_env_dressing1;
UVRIA_JOGO(dado_006f6470) extern uint32_t uvria_hash_env_custom0;
UVRIA_JOGO(dado_006f6474) extern uvria_GuardEnv_2 uvria_guard_env_custom0;
UVRIA_JOGO(dado_006f6478) extern uint32_t uvria_hash_env_custom1;
UVRIA_JOGO(dado_006f647c) extern uvria_GuardEnv_2 uvria_guard_env_custom1;
UVRIA_JOGO(dado_006f6480) extern uint32_t uvria_hash_env_custom2;
UVRIA_JOGO(dado_006f6484) extern uvria_GuardEnv_2 uvria_guard_env_custom2;
UVRIA_JOGO(GFXSCENE_vSimpleLightingDir) extern uvria_CXGSVector32 uvria_GFXSCENE_vSimpleLightingDir;
UVRIA_JOGO(GFXSCENE_vSimpleLightingParams) extern uvria_CXGSVector32 uvria_GFXSCENE_vSimpleLightingParams;
static void inicializa_hash(uint32_t *hash,uvria_GuardEnv_2 *guard,const char *nome)
{
    if(!(__atomic_load_n(&guard->primeiro,__ATOMIC_ACQUIRE)&1)&&uvria_guard_acquire(guard)){
        *hash=uvria_XGSHash(nome);
        uvria_guard_release(guard);
    }
}
/* _ZN7CGfxEnv10MaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv @00168150
*/
void uvria_CGfxEnv_MaterialCB(const uvria_IDEnv_2 *id,int reserva,uvria_CXGSTexture **saida,uvria_MatEnv_2 *ctx)
{
    (void)reserva;
    if(!ctx)return;
    inicializa_hash(&uvria_hash_env_def,&uvria_guard_env_def,"Stadium_default");
    inicializa_hash(&uvria_hash_env_assentos,&uvria_guard_env_assentos,"Stadium_seating");
    inicializa_hash(&uvria_hash_env_dressing,&uvria_guard_env_dressing,"Stadium_dressing");
    inicializa_hash(&uvria_hash_env_dressing1,&uvria_guard_env_dressing1,"Stadium_dressing_1");
    uint32_t h=id->hash;
    if(h==uvria_hash_env_def)*saida=ctx->texturas[0];
    else if(h==uvria_hash_env_assentos)*saida=ctx->texturas[1];
    else if(h==uvria_hash_env_dressing)*saida=ctx->texturas[2];
    else if(h==uvria_hash_env_dressing1)*saida=ctx->texturas[3];
}

/* _ZN7CGfxEnv10ConstantCBEPK12CXGSMatLibIDS2_R15CShaderRegisterPv @001683b4
*/
void uvria_CGfxEnv_ConstantCB(const uvria_IDEnv_2 *material,const uvria_IDEnv_2 *id,uvria_RegEnv_2 *reg,uvria_MatEnv_2 *ctx)
{
    (void)material;
    inicializa_hash(&uvria_hash_env_custom0,&uvria_guard_env_custom0,"Custom0");
    inicializa_hash(&uvria_hash_env_custom1,&uvria_guard_env_custom1,"Custom1");
    inicializa_hash(&uvria_hash_env_custom2,&uvria_guard_env_custom2,"Custom2");
    if(id->hash==uvria_hash_env_custom0){
        const uvria_CXGSVector32 *v=&uvria_GFXSCENE_vSimpleLightingDir;
        *reg=(uvria_RegEnv_2){v->x,v->y,v->z,0};
    }else if(id->hash==uvria_hash_env_custom1){
        const uvria_CXGSVector32 *v=&uvria_GFXSCENE_vSimpleLightingParams;
        *reg=(uvria_RegEnv_2){v->x,v->y,v->z,0};
    }else if(id->hash==uvria_hash_env_custom2){
        if(ctx&&ctx->secao<8){
            uint32_t c=uvria_CGfxEnv_cores[ctx->secao];
            *reg=(uvria_RegEnv_2){(float)(c&255)/255.0f,(float)((c>>8)&255)/255.0f,(float)((c>>16)&255)/255.0f,1};
        }else *reg=(uvria_RegEnv_2){0,0,0,0};
    }
}
UVRIA_JOGO(_ZN7CGfxEnv13RenderStateCBEPK12CXGSMatLibID18EMatLibRenderStateRjPv) extern void uvria_CGfxEnv_RenderStateCB(const void *,int,uint32_t *,void *);
UVRIA_JOGO(_ZN12CXGSVector3213s_vZeroVectorE) extern const uvria_CXGSVector32 uvria_CXGSVector32_s_vZeroVector;
UVRIA_JOGO(GFXSHADOW_iLightCount) extern int uvria_GFXSHADOW_iLightCount;
UVRIA_JOGO(GFXSHADOW_vLightDir) extern uvria_CXGSVector32 uvria_GFXSHADOW_vLightDir[4];
/* _ZN7CGfxEnv26StadiumElementShadowRenderEi @0016997c
*/
void uvria_CGfxEnv_StadiumElementShadowRender(int secao)
{
    int id=uvria_CGfxEnv_estadio[secao];
    if(id<0)return;
    uvria_ModeloEnv_2 *mod=&uvria_CGfxEnv_modelos[id];
    uvria_CXGSMatrix32 m=matriz_secao((unsigned)secao);
    m.m[3][0]=uvria_CXGSVector32_s_vZeroVector.x;m.m[3][1]=uvria_CXGSVector32_s_vZeroVector.y;m.m[3][2]=uvria_CXGSVector32_s_vZeroVector.z;
    uvria_CXGSMatLib_SetCallbacks(uvria_CGfxEnv_MaterialCB,uvria_CGfxEnv_ConstantCB,uvria_CGfxEnv_RenderStateCB,&mod->material);
    bool noite=uvria_CMatchSetup_ms_tInfo.hora_do_dia!=0;
    for(int i=0;i<uvria_GFXSHADOW_iLightCount;i++){
        const uvria_CXGSVector32 *l=&uvria_GFXSHADOW_vLightDir[i];
        float y=noite?l->y*4.0f:l->y;
        uvria_CXGSMatrix32 p={{{1,0,0,0},{-(l->x/y),0.01f,-(l->z/y),0},{0,0,1,0},{0,0,0,1}}};
        uvria_CXGSMatrix32 final;
        uvria_MatrixMultiply32(&final,&p,&m);
        uvria_CXGSModel_Render(mod->modelo,&final,-1.0f);
    }
}

UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern uint32_t *uvria_CXGSTexture_GetPixel(uvria_CXGSTexture *,int,int);
UVRIA_JOGO(_ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter) extern void uvria_CXGSTexture_RebuildMipMaps(uvria_CXGSTexture *,int);
/* _ZN7CGfxEnv16EditSeatsTextureEj @00164a60
*/
void uvria_CGfxEnv_EditSeatsTexture(uint32_t cor)
{
    int id=uvria_CGfxEnv_textura_assentos;
    if(id<0)return;
    uvria_CXGSTexture *tex=id<uvria_XGS_pTex->total?uvria_XGS_pTex->entradas[id].textura:NULL;
    cor=uvria_XMixCol(cor,0xff000000u,0.2f);
    if(uvria_CMatchSetup_ms_tInfo.hora_do_dia!=0)cor=uvria_XMixCol(cor,0xff000000u,0.5f);
    uint32_t invertida=((cor>>16)&255u)|(cor&0xff00ff00u)|((cor&255u)<<16);
    for(unsigned y=0;y<tex->altura;y++){
        uint32_t *linha=uvria_CXGSTexture_GetPixel(tex,0,y);
        if(!linha)return;
        for(unsigned x=0;x<tex->largura;x++){
            uint32_t p=linha[x],r=(p>>16)&255u,g=(p>>8)&255u,b=p&255u;
            if(r==g&&g==b)continue;
            if(r<b)r=b;if(r<g)r=g;
            linha[x]=uvria_XMixCol(0xff000000u,invertida,(float)r/255.0f);
        }
    }
    tex->estado=1;
    uvria_CXGSTexture_RebuildMipMaps(tex,-1);
}
typedef struct { uint32_t tipo; char nome[32]; uint8_t restante[48]; } uvria_StandDescricaoEnv_2;
typedef struct {
    uint8_t desconhecido_00[0x3c]; void *assentos;
    uint32_t desconhecido_40; void *dados; uint32_t desconhecido_48;
    void *malhaA,*malhaB; uint8_t desconhecido_54[8]; void *malhaC;
    uint8_t desconhecido_60[16];
} uvria_StandEnv_2;
UVRIA_TAMANHO_FIXO(uvria_StandDescricaoEnv_2,84);
UVRIA_TAMANHO32(uvria_StandEnv_2,112);
UVRIA_JOGO(dado_006c006c) extern uvria_StandDescricaoEnv_2 uvria_descricoes_env[153];
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN14CGfxCrowdStandC2Ev) extern uvria_StandEnv_2 *uvria_CGfxCrowdStand_cria(uvria_StandEnv_2 *);
UVRIA_JOGO(_ZN14CGfxCrowdStandD1Ev) extern uvria_StandEnv_2 *uvria_CGfxCrowdStand_destroi(uvria_StandEnv_2 *);
UVRIA_JOGO(_ZN14CGfxCrowdStand16GetStandCapacityEP9CXGSModelPK20TEnvModelDescription) extern int uvria_CGfxCrowdStand_GetStandCapacity(uvria_StandEnv_2 *,void *,const uvria_StandDescricaoEnv_2 *);
/* _ZN7CGfxEnv24CalculateSectionCapacityE15EStadiumSection @00165d90
*/
void uvria_CGfxEnv_CalculateSectionCapacity(unsigned secao)
{
    int id=uvria_CGfxEnv_estadio[secao];
    uvria_ModeloEnv_2 *m=&uvria_CGfxEnv_modelos[id];
    const uvria_StandDescricaoEnv_2 *d=NULL;
    for(unsigned i=0;i<153;i++)if(!strcmp(m->nome,uvria_descricoes_env[i].nome)){d=&uvria_descricoes_env[i];break;}
    uvria_EnvOpcao *op=&uvria_CGfxEnv_catalogos[tipo(secao)].opcoes[uvria_CGfxEnv_indices[secao]];
    if(op->capacidade==-1){
        uvria_StandEnv_2 *s=uvria_novo(sizeof *s,0,0);
        uvria_CGfxCrowdStand_cria(s);
        int capacidade=uvria_CGfxCrowdStand_GetStandCapacity(s,m->modelo,d);
        if(s)uvria_apaga(uvria_CGfxCrowdStand_destroi(s));
        op->capacidade=capacidade;
    }
}

typedef struct { uint32_t modoA,modoB; uint32_t *erro; uint8_t desconhecido_0c[6], seating, desconhecido_13[13]; } uvria_OpTexEnv_2;
typedef struct { uint32_t desconhecido_00; uvria_OpTexEnv_2 opcoes; } uvria_OpTexGlobEnv_2;
UVRIA_TAMANHO32(uvria_OpTexEnv_2,32);
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_OpTexGlobEnv_2 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int uvria_CXGSTextureManager_LoadTexture(uvria_GestorTexEnv_2 *,const char *,const uvria_OpTexEnv_2 *);
/* _ZN7CGfxEnv10StadiumAddEPK17TEnvConfigStadium @001647cc
 * O único endereço omitido é a falha do canário da pilha.
*/
void uvria_CGfxEnv_StadiumAdd(const uvria_EstadioConfigEnv_2 *cfg)
{
    if(!cfg)return;
    if(cfg->textura_assentos[0]){
        uvria_OpTexEnv_2 op=uvria_g_tGlobalTexLoadOptions.opcoes;
        op.modoA=op.modoB=3;op.seating=1;
        char caminho[256];
        sprintf(caminho,"PKG:data/env/stadium/%s",cfg->textura_assentos);
        if(uvria_CGfxEnv_textura_assentos==-1)uvria_CGfxEnv_textura_assentos=uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex,caminho,&op);
    }
    for(unsigned i=0;i<10;i++){
        if(!cfg->secoes[i][0]||!uvria_CGfxEnv_ModelExists(cfg->secoes[i])){
            uvria_CGfxEnv_estadio[i]=-1;
            continue;
        }
        int id=uvria_CGfxEnv_ModelGet(cfg->secoes[i],true,-1);
        uvria_CGfxEnv_estadio[i]=id;
        uvria_CGfxEnv_estadio[i+10]=(int)cfg->cores[i];
        indexa_secao(i,id);
    }
    uvria_CGfxEnv_UpdateStadiumFloodlights();
}
