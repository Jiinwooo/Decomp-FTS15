/* Interação da câmera com as oito seções editáveis do estádio. */
#include "uvria_CFE3DStadium_3.h"
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportER6TPoint) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(uvria_TPoint *pos);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(GFXCAMERA_mProjMatrix) extern uvria_CXGSMatrix32 uvria_GFXCAMERA_mProjMatrix;
UVRIA_JOGO(GFXCAMERA_mInvView) extern uvria_CXGSMatrix32 uvria_GFXCAMERA_mInvView;
UVRIA_JOGO(dado_006c4030) extern uvria_Secao_estadio_3 uvria_secoes_estadio[8];
UVRIA_JOGO(_ZN7CGfxEnv25GetSectionTypeFromSectionE15EStadiumSection) extern int32_t uvria_CGfxEnv_GetSectionTypeFromSection(int32_t secao);
UVRIA_JOGO(_ZN12CFE3DStadium17SetCurrentSectionE15EStadiumSectionP12CXGSVector32) extern void uvria_CFE3DStadium_SetCurrentSection(uvria_CFE3DStadium_3 *este,int32_t secao,uvria_CXGSVector32 *foco);
UVRIA_JOGO(_Z21MakeYRotationMatrix32f) extern uvria_CXGSMatrix32 uvria_MakeYRotationMatrix32(float angulo);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_PK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply_ponteiro(uvria_CXGSVector32 *destino,const uvria_CXGSVector32 *origem,const uvria_CXGSMatrix32 *matriz);

/* VCVT.S32.F32 usa truncamento saturado, inclusive para entradas não finitas. */
static int32_t converte_fixo(float n)
{
    if (n!=n) return 0;
    if (n>=2147483648.0f) return INT32_MAX;
    if (n<=-2147483648.0f) return INT32_MIN;
    return (int32_t)n;
}
static int32_t delta_toque(int32_t a,int32_t b)
{
    return (int32_t)((uint32_t)a-(uint32_t)b);
}
static void intervalo(float a,float b,float origem,float inversa,float *entrada,float *saida)
{
    float minimo=a>b?b:a, maximo=a>b?a:b;
    if (inversa<0.0f) { float troca=minimo; minimo=maximo; maximo=troca; }
    *entrada=inversa*(minimo-origem);
    *saida=inversa*(maximo-origem);
}
static bool cruza_secao(const uvria_Secao_estadio_3 *sec,const uvria_CXGSVector32 *origem,const uvria_CXGSVector32 *inversa)
{
    float ex,ey,ez,sx,sy,sz;
    intervalo(sec->limite_a.x,sec->limite_b.x,origem->x,inversa->x,&ex,&sx);
    /* A tabela guarda os limites na ordem X,Z,Y; preservar a troca de eixos do ARM. */
    intervalo(sec->limite_a.y,sec->limite_b.y,origem->z,inversa->z,&ez,&sz);
    intervalo(sec->limite_a.z,sec->limite_b.z,origem->y,inversa->y,&ey,&sy);
    if (sx>sz) sx=sz;
    if (ex>ez) ez=ex;
    if (sy>sx) sy=sx;
    if (ey>ez) ez=ey;
    return ez<sy && sy>0x1p-23f;
}
static void atualiza_centro(uvria_Secao_estadio_3 *sec)
{
    if (sec->recalcula) {
        sec->centro.x=(sec->limite_a.x+sec->limite_b.x)*0.5f;
        sec->centro.y=(sec->limite_a.y+sec->limite_b.y)*0.5f;
        sec->centro.z=(sec->limite_a.z+sec->limite_b.z)*0.5f;
        sec->extensao.x=sec->limite_b.x-sec->centro.x;
        sec->extensao.y=sec->limite_b.y-sec->centro.y;
        sec->extensao.z=sec->limite_b.z-sec->centro.z;
        sec->recalcula=false;
    }
}
static bool voltada_para_camera(uvria_Secao_estadio_3 *sec,const uvria_CXGSVector32 *direcao)
{
    atualiza_centro(sec);
    float x=(float)converte_fixo(sec->centro.x)*-0x1p-15f;
    float y=sec->centro.z*0x1p-15f;
    float z=sec->centro.y*0x1p-15f;
    return z*direcao->z+(x*direcao->x+y*direcao->y)>=0.0f;
}
static int32_t secao_apontada(uvria_CFE3DStadium_3 *este,const uvria_TPoint *toque,const uvria_CXGSVector32 *foco)
{
    const uvria_CXGSMatrix32 *m=&uvria_GFXCAMERA_mInvView;
    float px=(float)toque->x+0.5f,py=(float)toque->y+0.5f;
    float u=((px+px)/uvria_CContext_s_fViewportWidth-1.0f)/uvria_GFXCAMERA_mProjMatrix.m[0][0];
    float v=-((py+py)/uvria_CContext_s_fViewportHeight-1.0f)/uvria_GFXCAMERA_mProjMatrix.m[1][1];
    float dx=m->m[2][0]+(u*m->m[0][0]+v*m->m[1][0]);
    float dy=m->m[2][1]+(u*m->m[0][1]+v*m->m[1][1]);
    float dz=m->m[2][2]+(u*m->m[0][2]+v*m->m[1][2]);
    uvria_CXGSVector32 origem={
        (float)converte_fixo(-m->m[3][0]*32768.0f),
        (float)converte_fixo(m->m[3][1]*32768.0f),
        (float)converte_fixo(m->m[3][2]*32768.0f)
    };
    uvria_CXGSVector32 inversa={
        1.0f/(float)converte_fixo(-dx*32768.0f),
        1.0f/(float)converte_fixo(dy*32768.0f),
        1.0f/(float)converte_fixo(dz*32768.0f)
    };
    bool candidatos[8]={false}, prioritaria=false;
    int32_t total=0;
    for (int32_t i=0;i<8;i++) {
        int32_t tipo=uvria_CGfxEnv_GetSectionTypeFromSection(i);
        uvria_Secao_estadio_3 *sec=&uvria_secoes_estadio[i];
        if (cruza_secao(sec,&origem,&inversa)) {
            uvria_CXGSVector32 direcao={foco->x-este->camera.x,foco->y-este->camera.y,foco->z-este->camera.z};
            if (voltada_para_camera(sec,&direcao)) {
                candidatos[i]=true;
                total++;
                prioritaria|=tipo==0;
            }
        }
    }
    if (total==1) {
        for (int32_t i=0;i<8;i++) if (candidatos[i]) return i;
    } else if (total>=2) {
        float x=m->m[3][0],y=m->m[3][1],z=m->m[3][2];
        for (int32_t i=0;i<8;i++) {
            int32_t tipo=uvria_CGfxEnv_GetSectionTypeFromSection(i);
            if (!candidatos[i]) continue;
            if (prioritaria) {
                if (tipo==0) return i;
            } else {
                uvria_Secao_estadio_3 *sec=&uvria_secoes_estadio[i];
                if (!(x>=sec->limite_a.x && x<=sec->limite_b.x &&
                      y>=sec->limite_a.y && y<=sec->limite_b.y &&
                      z>=sec->limite_a.z && z<=sec->limite_b.z)) return i;
            }
        }
    }
    return -1;
}
static int32_t secao_proxima(const uvria_CFE3DStadium_3 *este)
{
    float menor=3.402823466e38f;
    int32_t escolhida=-1;
    for (int32_t i=0;i<8;i++) {
        const uvria_Secao_estadio_3 *sec=&uvria_secoes_estadio[i];
        float x=(float)sec->x*0x1p-15f+este->foco.x;
        float y=este->foco.y-(float)sec->y*0x1p-15f;
        float z=este->foco.z-(float)sec->z*0x1p-15f;
        float d=sqrtf((x*x+y*y)+z*z);
        if (d<menor) { menor=d; escolhida=i; }
    }
    return escolhida;
}
/* _ZN12CFE3DStadium12ProcessTouchER12CXGSVector32 @001d95ec : cobertura 99%: apenas o fallback de sqrtf após resultado NaN não foi atingido pelos dados finitos.
*/
bool uvria_CFE3DStadium_ProcessTouch(uvria_CFE3DStadium_3 *este,uvria_CXGSVector32 *foco)
{
    uvria_TPoint toque;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(&toque);
    if (uvria_CFETouchPointer_PressDown() &&
        (float)toque.x>=este->area.x && (float)toque.x<=este->area.x+este->area.largura &&
        (float)toque.y>=este->area.y && (float)toque.y<=este->area.y+este->area.altura) {
        este->tocou=true;
        este->arrastando=true;
        este->procura_secao=false;
        este->velocidade=0.0f;
        este->inicio=toque;
        este->ultimo=toque;
    }
    if (uvria_CFETouchPointer_Released()) {
        este->arrastando=false;
        int32_t delta=(int32_t)((uint32_t)delta_toque(toque.x,este->inicio.x)+(uint32_t)delta_toque(toque.y,este->inicio.y));
        if (__builtin_fabsf((float)delta)<5.0f) {
            int32_t secao=secao_apontada(este,&toque,foco);
            if (secao>=0) {
                uvria_CFE3DStadium_SetCurrentSection(este,secao,foco);
                return false;
            }
        } else {
            este->procura_secao=true;
        }
    }
    if (uvria_CFETouchPointer_HeldDown() && este->arrastando) {
        este->velocidade=(float)delta_toque(toque.x,este->ultimo.x)*-0.5f;
        este->ultimo=toque;
    }
    if (!este->arrastando) {
        if (__builtin_fabsf(este->velocidade)>=0.05f) {
            este->velocidade=(este->velocidade*3.0f)*0.25f;
        } else if (este->procura_secao) {
            uvria_CFE3DStadium_SetCurrentSection(este,secao_proxima(este),foco);
            este->procura_secao=false;
            return false;
        }
    }
    este->angulo+=este->velocidade*0.02f;
    uvria_CXGSMatrix32 m=uvria_MakeYRotationMatrix32(este->angulo);
    uvria_VectorMatrixMultiply_ponteiro(foco,foco,&m);
    return este->arrastando;
}

#include "uvria_CGfxEnv.h"
#include "uvria_CXGSRandomNumberGenerator.h"
/* O runtime usa uma palavra de guarda na ABI32 e uma dupla na ABI64.
 * A área fica alinhada e reservada por inteiro; o teste só observa os bits baixos. */
typedef struct { uint8_t bits, reserva[sizeof(void *) - 1]; } uvria_Guarda_camera_3;
_Static_assert(sizeof(uvria_Guarda_camera_3)==sizeof(void *),"tamanho da guarda");
typedef struct {
    float orbita, fase, amplitude_x;
    uvria_Guarda_camera_3 guarda_x;
    float amplitude_y;
    uvria_Guarda_camera_3 guarda_y;
    float amplitude_z;
    uvria_Guarda_camera_3 guarda_z;
} uvria_Animacao_camera_3;
UVRIA_LAYOUT32(uvria_Animacao_camera_3,guarda_x,0xc);
UVRIA_LAYOUT32(uvria_Animacao_camera_3,guarda_y,0x14);
UVRIA_LAYOUT32(uvria_Animacao_camera_3,guarda_z,0x1c);
UVRIA_JOGO(dado_00730660) extern uvria_Animacao_camera_3 uvria_animacao_camera_estadio;
UVRIA_JOGO(_ZN7CGfxEnv15GetSectionModelE15EStadiumSection) extern uvria_EnvModelo *uvria_CGfxEnv_GetSectionModel(int32_t secao);
UVRIA_JOGO(_ZN9TEnvModel9GetCentreE15EStadiumSectionb) extern uvria_CXGSVector32 uvria_TEnvModel_GetCentre(const uvria_EnvModelo *este,int32_t secao,bool animar);
UVRIA_JOGO(_ZN7CGfxEnv16GetAnimationInfoE15EStadiumSection) extern uvria_EnvAnimacao *uvria_CGfxEnv_GetAnimationInfo(int32_t secao);
UVRIA_JOGO(_ZN7CGfxEnv7ProcessEf) extern void uvria_CGfxEnv_Process(float tempo);
UVRIA_JOGO(_ZN10CXGSRandom13s_pDefaultRNGE) extern uvria_SorteioJogo *uvria_CXGSRandom_s_pDefaultRNG;
UVRIA_JOGO(_ZN25CXGSRandomNumberGenerator8GetFloatEff) extern float uvria_CXGSRandomNumberGenerator_GetFloat(uvria_SorteioJogo *este,float minimo,float maximo);
UVRIA_JOGO(__cxa_guard_acquire) extern int32_t uvria_guard_acquire(uvria_Guarda_camera_3 *guarda);
UVRIA_JOGO(__cxa_guard_release) extern void uvria_guard_release(uvria_Guarda_camera_3 *guarda);
static void define_amplitude(float *amplitude,uvria_Guarda_camera_3 *guarda)
{
    if (!(__atomic_load_n((uint8_t *)&guarda->bits,__ATOMIC_ACQUIRE)&1u) && uvria_guard_acquire(guarda)) {
        *amplitude=uvria_CXGSRandomNumberGenerator_GetFloat(uvria_CXGSRandom_s_pDefaultRNG,0.5f,1.2f);
        uvria_guard_release(guarda);
    }
}
static void balanca_camera(uvria_CXGSVector32 *camera,uvria_CXGSVector32 *foco)
{
    uvria_Animacao_camera_3 *a=&uvria_animacao_camera_estadio;
    define_amplitude(&a->amplitude_x,&a->guarda_x);
    define_amplitude(&a->amplitude_y,&a->guarda_y);
    define_amplitude(&a->amplitude_z,&a->guarda_z);
    float x=a->amplitude_x*sinf(a->fase);
    float y=a->amplitude_y*sinf(a->fase+0.1f);
    float z=a->amplitude_z*sinf(a->fase+0.2f);
    camera->x+=x;
    camera->y+=y;
    camera->z+=z;
    foco->x+=x;
    foco->y+=y;
    foco->z+=z;
    a->fase+=0.6f;
}
static float aproxima(float atual,float alvo)
{
    return atual+(alvo-atual)*0.125f;
}
/* _ZN12CFE3DStadium7ProcessEv @001d9f68 : cobertura 99%: fallback de sqrtf após NaN não atingido pelos vetores finitos.
*/
bool uvria_CFE3DStadium_Process(uvria_CFE3DStadium_3 *este)
{
    uvria_CXGSVector32 camera,foco;
    bool arrastando=false;
    if (este->modo==9) {
        camera=este->visao_fixa;
        foco=(uvria_CXGSVector32){(camera.x+camera.x)/3.0f,0.0f,0.0f};
    } else if (este->modo==0) {
        uvria_CXGSMatrix32 m=uvria_MakeYRotationMatrix32(uvria_animacao_camera_estadio.orbita);
        float c=cosf(uvria_animacao_camera_estadio.orbita);
        float s=sinf(uvria_animacao_camera_estadio.orbita);
        uvria_CXGSVector32 origem={0.0f,0.0f,236.0f};
        uvria_VectorMatrixMultiply_ponteiro(&camera,&origem,&m);
        camera.y=180.0f;
        foco=(uvria_CXGSVector32){s*20.0f,0.0f,c*20.0f};
        uvria_animacao_camera_estadio.orbita+=0.02f;
    } else {
        int32_t secao=este->secao;
        uvria_EnvModelo *modelo=uvria_CGfxEnv_GetSectionModel(secao);
        foco=uvria_TEnvModel_GetCentre(modelo,este->secao,false);
        arrastando=uvria_CFE3DStadium_ProcessTouch(este,&foco);
        camera=(uvria_CXGSVector32){-0.0f,15.0f,0.0f};
        int32_t distancia=uvria_secoes_estadio[secao].distancia;
        if (distancia) {
            float x=foco.x, y=15.0f-foco.y, z=0.0f-foco.z;
            float inverso=1.0f/sqrtf((x*x+y*y)+z*z);
            camera.x=camera.x-(x*inverso)*(float)distancia;
            camera.y=camera.y+(y*inverso)*(float)distancia;
            camera.z=camera.z+(z*inverso)*(float)distancia;
        }
    }
    for (int32_t i=0;i<8;i++) {
        if (uvria_CGfxEnv_GetAnimationInfo(i)->fase==1) {
            balanca_camera(&camera,&foco);
            break;
        }
    }
    este->foco.y=aproxima(este->foco.y,foco.y);
    este->foco.z=aproxima(este->foco.z,foco.z);
    este->camera.x=aproxima(este->camera.x,camera.x);
    este->camera.y=aproxima(este->camera.y,camera.y);
    este->camera.z=aproxima(este->camera.z,camera.z);
    este->foco.x=aproxima(este->foco.x,foco.x);
    uvria_CGfxEnv_Process(0.0f);
    return arrastando;
}

typedef struct { uint8_t reservado; } uvria_Perfil_ajuda_estadio_3;
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_ajuda_estadio_3 uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN10CMyProfile19GetHaveSeenHelpTextEj) extern bool uvria_CMyProfile_GetHaveSeenHelpText(uvria_Perfil_ajuda_estadio_3 *perfil,uint32_t id);
UVRIA_JOGO(_ZN10CMyProfile19SetHaveSeenHelpTextEj) extern void uvria_CMyProfile_SetHaveSeenHelpText(uvria_Perfil_ajuda_estadio_3 *perfil,uint32_t id);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern void uvria_CMyProfile_Save(uvria_Perfil_ajuda_estadio_3 *perfil);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
static bool dentro_painel(uvria_CFEPanel *painel,const uvria_TPoint *toque)
{
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&painel->peca);
    if (!((float)toque->x>=r.x)) return false;
    float x=uvria_CFEComponent_GetDrawRect(&painel->peca).x;
    float w=uvria_CFEComponent_GetDrawRect(&painel->peca).largura;
    if (!((float)toque->x<=x+w)) return false;
    r=uvria_CFEComponent_GetDrawRect(&painel->peca);
    if (!((float)toque->y>=r.y)) return false;
    float y=uvria_CFEComponent_GetDrawRect(&painel->peca).y;
    float h=uvria_CFEComponent_GetDrawRect(&painel->peca).altura;
    return (float)toque->y<=y+h;
}
static bool toca_gramado(const uvria_TPoint *toque)
{
    const uvria_CXGSMatrix32 *m=&uvria_GFXCAMERA_mInvView;
    float px=(float)toque->x+0.5f,py=(float)toque->y+0.5f;
    float u=((px+px)/uvria_CContext_s_fViewportWidth-1.0f)/uvria_GFXCAMERA_mProjMatrix.m[0][0];
    float v=-((py+py)/uvria_CContext_s_fViewportHeight-1.0f)/uvria_GFXCAMERA_mProjMatrix.m[1][1];
    float dy=m->m[2][1]+(u*m->m[0][1]+v*m->m[1][1]);
    float t=(0.0f-m->m[3][1])/(dy>=-0.01f?-0.01f:dy);
    float dx=m->m[2][0]+(u*m->m[0][0]+v*m->m[1][0]);
    int32_t x=converte_fixo((m->m[3][0]+dx*t)*-32768.0f);
    if ((uint32_t)x+0x128000u>0x250000u) return false;
    float dz=m->m[2][2]+(u*m->m[0][2]+v*m->m[1][2]);
    int32_t z=converte_fixo((m->m[3][2]+dz*t)*32768.0f);
    return (uint32_t)z+0x1b8000u<=0x370000u;
}
static void registra_ajuda(uint32_t id)
{
    if (!uvria_CMyProfile_GetHaveSeenHelpText(&uvria_MP_cMyProfile,id)) {
        uvria_CMyProfile_SetHaveSeenHelpText(&uvria_MP_cMyProfile,id);
        uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    }
}
static int32_t escolhe_secao_overview(uvria_CFE3DStadium_3 *este)
{
    float x=este->camera.x,y=este->foco.y,z=este->camera.z;
    uvria_CXGSVector32 origem={
        (float)converte_fixo(-x*32768.0f),
        (float)converte_fixo(y*32768.0f),
        (float)converte_fixo(z*32768.0f)
    };
    /* A original subtrai a coordenada Y de si mesma. */
    uvria_CXGSVector32 inversa={
        1.0f/(float)converte_fixo(-(este->foco.x-x)*32768.0f),
        1.0f/(float)converte_fixo((y-y)*32768.0f),
        1.0f/(float)converte_fixo((este->foco.z-z)*32768.0f)
    };
    int32_t escolhida=este->secao;
    float maior=0.0f;
    for (int32_t i=0;i<8;i++) {
        (void)uvria_CGfxEnv_GetSectionTypeFromSection(i);
        uvria_Secao_estadio_3 *sec=&uvria_secoes_estadio[i];
        if (cruza_secao(sec,&origem,&inversa)) {
            atualiza_centro(sec);
            float cx=(float)converte_fixo(sec->centro.x)*-0x1p-15f-x;
            float cy=sec->centro.z*0x1p-15f-y;
            float cz=sec->centro.y*0x1p-15f-z;
            float d=cz*cz+(cx*cx+cy*cy);
            /* A original compara pela maior distância, não a mais próxima. */
            if (d>maior) { maior=d; escolhida=i; }
        }
    }
    return escolhida;
}
/* _ZN12CFE3DStadium20ProcessTouchOverviewER18ESeasonStadiumModeP8CFEPanel @001d8f40
*/
void uvria_CFE3DStadium_ProcessTouchOverview(uvria_CFE3DStadium_3 *este,int32_t *modo,uvria_CFEPanel *painel)
{
    uvria_TPoint toque;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport_ponto(&toque);
    if (!uvria_CFETouchPointer_Released() || !dentro_painel(painel,&toque)) return;
    if (toca_gramado(&toque)) {
        *modo=3;
        registra_ajuda(0x2000u);
        return;
    }
    *modo=1;
    registra_ajuda(0x1000u);
    este->secao=escolhe_secao_overview(este);
    if (este->secao>=0 && este->secao<8) este->modo=este->secao+1;
    else if (este->secao==-1 || este->secao==8) este->modo=0;
    este->velocidade=0.0f;
    este->angulo=0.0f;
    if (este->mudou_secao) este->mudou_secao();
}
