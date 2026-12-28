/* Efeito óptico de lente e visibilidade do sol. */
#include "uvria_pontos.h"
#include "uvria_CXGSTexture.h"
#include "uvria_CMatchSetup.h"
#include "uvria_fts15_libc.h"
typedef struct {
    uint8_t desconhecido_00[28];uint16_t texturas;char textura[256],nome[64];uint8_t desconhecido_15e[10];
} uvria_MaterialFonteLens_2;
UVRIA_TAMANHO_FIXO(uvria_MaterialFonteLens_2,0x168);
typedef struct {
    void *antes,*ctx_antes,*depois,*ctx_depois;
    uintptr_t desconhecido_10;void *material;uvria_OpcoesTextura opcoes;
} uvria_PreparoLens_2;
typedef struct { uint8_t *inicio; int material; } uvria_TrocaMaterialLens_2;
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
    uvria_TrocaMaterialLens_2 *auxiliar;
    int trocas;
    uint32_t buffer;
    bool travado;
    uint8_t desconhecido_41[3];
    int bytes_usados;
    uint8_t desloc_uv,desloc_cor,desloc_normal,desloc_posicao,desloc_tangente;
    uint8_t tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,atributos,escritos;
    int capacidade,passo;
    uint8_t *dados,*cursor;
} uvria_VertexListLens_2;
UVRIA_TAMANHO32(uvria_VertexListLens_2,0x64);
typedef struct {
    int primitiva,tipo_uv,tipo_cor,tipo_normal,tipo_posicao,tipo_tangente,modo_buffer;
    uvria_CXGSTexture *textura;int opcao,capacidade;
    uint8_t *dados;const uvria_MaterialFonteLens_2 *material_fonte;
    uvria_PreparoLens_2 preparo;int material,total_trocas;
} uvria_VertexInitLens_2;
UVRIA_TAMANHO32(uvria_VertexInitLens_2,0x70);
UVRIA_LAYOUT32(uvria_VertexInitLens_2,material,0x68);

UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN13CGFXLensFlare11s_bOnScreenE) extern bool uvria_CGFXLensFlare_s_bOnScreen;
UVRIA_JOGO(_ZN13CGFXLensFlare12s_fIntensityE) extern float uvria_CGFXLensFlare_s_fIntensity;
UVRIA_JOGO(_ZN13CGFXLensFlare13s_fVisibilityE) extern float uvria_CGFXLensFlare_s_fVisibility;
UVRIA_JOGO(_ZN13CGFXLensFlare17s_fLensFlareScaleE) extern float uvria_CGFXLensFlare_s_fLensFlareScale;
UVRIA_JOGO(_ZN13CGFXLensFlare15s_vSunDirectionE) extern uvria_CXGSVector32 uvria_CGFXLensFlare_s_vSunDirection;
UVRIA_JOGO(dado_007048e8) extern uvria_VertexListLens_2 *uvria_lista_reflexos;
UVRIA_JOGO(GFXSCENE_vLightDir) extern uvria_CXGSVector32 uvria_GFXSCENE_vLightDir;
UVRIA_JOGO(GFXCAMERA_vTarget) extern uvria_CXGSVector32 uvria_GFXCAMERA_vTarget;
UVRIA_JOGO(GFXCAMERA_vPos) extern uvria_CXGSVector32 uvria_GFXCAMERA_vPos;
UVRIA_JOGO(_ZN10CXGSCamera11GetPositionER12CXGSVector32) extern void uvria_CXGSCamera_GetPosition(uvria_CXGSVector32 *);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int,int);
UVRIA_JOGO(_ZN14CXGSVertexListC1ER25CXGSVertexList_InitParams) extern uvria_VertexListLens_2 *uvria_CXGSVertexList_cria(uvria_VertexListLens_2 *,uvria_VertexInitLens_2 *);
/* _ZN13CGFXLensFlare6UpdateEv @0016f24c
 * Só falta o fallback sqrtf para coordenadas não finitas; sem vetor
 * finito válido que o acione. Mutante do valor intermediário da
 * visibilidade é equivalente: sempre sobrescrito por 0.5 antes da saída.
*/
void uvria_CGFXLensFlare_Update(void){
    if(!(uvria_CGFXLensFlare_s_fLensFlareScale>0.0f)||uvria_CMatchSetup_ms_tInfo.clima||uvria_CMatchSetup_ms_tInfo.hora_do_dia)return;
    uvria_CXGSVector32 posicao;
    uvria_CXGSCamera_GetPosition(&posicao);
    float x=uvria_GFXCAMERA_vTarget.x-uvria_GFXCAMERA_vPos.x;
    float y=uvria_GFXCAMERA_vTarget.y-uvria_GFXCAMERA_vPos.y;
    float z=uvria_GFXCAMERA_vTarget.z-uvria_GFXCAMERA_vPos.z;
    float f=1.0f/sqrtf((x*x+y*y)+z*z);
    const uvria_CXGSVector32 *sol=&uvria_CGFXLensFlare_s_vSunDirection;
    float d=(-(y*f*sol->y)-x*f*sol->x)-z*f*sol->z;
    if(d>0.3623577f){
        uvria_CGFXLensFlare_s_bOnScreen=true;
        f=(d-0.3623577f)/-0.63764226f+1.0f;
        f=1.0f-(1.0f-f*f);
        uvria_CGFXLensFlare_s_fIntensity=(1.0f-f*f)*0.4f;
    }else{
        uvria_CGFXLensFlare_s_fIntensity=0.0f;
        if(d<0.0f)uvria_CGFXLensFlare_s_fVisibility=0.0f;
    }
    uvria_CGFXLensFlare_s_fVisibility=0.5f;
}
/* _ZN13CGFXLensFlare4InitEf @0016ef50
 * Faltam fallback sqrtf para vetor não finito e falha de canário.
 * Complemento oficial 300 casos escala=0.0001..0.01 rejeita limiar >1.
 * Prova Clang com construtor sintético confirma todos os campos usados
 * do descritor, caminhos/nome e normal do sol: sete mutantes rejeitados.
*/
void uvria_CGFXLensFlare_Init(float escala){
    if(uvria_CMatchSetup_ms_tInfo.refletores||uvria_CMatchSetup_ms_tInfo.clima||uvria_CMatchSetup_ms_tInfo.hora_do_dia)return;
    uvria_CGFXLensFlare_s_fVisibility=0;
    uvria_CGFXLensFlare_s_fIntensity=0;
    uvria_CGFXLensFlare_s_bOnScreen=false;
    uvria_CGFXLensFlare_s_fLensFlareScale=escala*255.0f;
    if(!(uvria_CGFXLensFlare_s_fLensFlareScale>0))return;
    uvria_VertexInitLens_2 p={0};
    p.primitiva=4;p.tipo_uv=3;p.tipo_cor=4;p.tipo_posicao=2;p.modo_buffer=3;p.opcao=0x3f800000;p.capacidade=66;
    uvria_CXGSTexLoadOptions_cria(&p.preparo.opcoes);p.material=-1;
    uvria_MaterialFonteLens_2 m={0};
    m.texturas=1;strcpy(m.nome,"basic_additive_col");strcpy(m.textura,"PKG:/Data/models/SpecialFX/LensFlare.bmp");
    p.material_fonte=&m;
    uvria_lista_reflexos=uvria_CXGSVertexList_cria(uvria_novo(sizeof(uvria_VertexListLens_2),0,0),&p);
    uvria_CXGSVector32 sol=uvria_GFXSCENE_vLightDir;
    float f=1.0f/sqrtf((sol.x*sol.x+sol.y*sol.y)+sol.z*sol.z);
    uvria_CGFXLensFlare_s_vSunDirection=(uvria_CXGSVector32){(sol.x*f)*0.55f,(sol.y*f)*0.55f,(sol.z*f)*0.55f};
}
