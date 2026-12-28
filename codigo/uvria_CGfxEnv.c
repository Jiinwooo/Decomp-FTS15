/* Estádio: catálogo, seleção de seções e efeitos de ambiente. */
#include "uvria_CGfxEnv.h"
UVRIA_JOGO(_ZN7CGfxEnv19ms_tAvailableModelsE) extern uvria_EnvCatalogo uvria_CGfxEnv_catalogos[];
UVRIA_JOGO(_ZN7CGfxEnv25ms_iStadiumSectionIndicesE) extern int uvria_CGfxEnv_indices[];
UVRIA_JOGO(_ZN7CGfxEnv15ms_iObjectCountE) extern int uvria_CGfxEnv_total_objetos;
UVRIA_JOGO(_ZN7CGfxEnv14ms_iModelCountE) extern int uvria_CGfxEnv_total_modelos;
UVRIA_JOGO(_ZN7CGfxEnv10ms_tObjectE) extern uvria_EnvObjeto uvria_CGfxEnv_objetos[];
UVRIA_JOGO(_ZN7CGfxEnv9ms_tModelE) extern uvria_EnvModelo uvria_CGfxEnv_modelos[];
UVRIA_JOGO(_ZN7CGfxEnv11ms_tStadiumE) extern int uvria_CGfxEnv_estadio[];
UVRIA_JOGO(_ZN7CGfxEnv23ms_uCustomSectionColourE) extern unsigned uvria_CGfxEnv_cores[];
UVRIA_JOGO(_ZN7CGfxEnv26ms_tSectionUpgradeAnimInfoE) extern uvria_EnvAnimacao uvria_CGfxEnv_animacoes[];
UVRIA_JOGO(_ZN7CGfxEnv22ms_pConstructionModelsE) extern uvria_EnvConstrucao *uvria_CGfxEnv_obras[];
UVRIA_JOGO(_ZN7CGfxEnv15ms_sStadiumNameE) extern uvria_letra uvria_CGfxEnv_nome[];
UVRIA_JOGO(_ZN7CGfxEnv12ObjectUpdateEP10TEnvObject) extern void uvria_CGfxEnv_ObjectUpdate(uvria_EnvObjeto *);
UVRIA_JOGO(_ZN7CGfxEnv30ProcessSectionUpgradeAnimationEv) extern void uvria_CGfxEnv_ProcessSectionUpgradeAnimation(void);
UVRIA_JOGO(_ZN7CGfxEnv18ObjectShadowRenderEP10TEnvObjectb) extern void uvria_CGfxEnv_ObjectShadowRender(uvria_EnvObjeto *,bool);
UVRIA_JOGO(_Z7XMixColjjf) extern unsigned uvria_XMixCol(unsigned,unsigned,float);
UVRIA_JOGO(_Z10XMATH_Wrapiii) extern int uvria_XMATH_Wrap(int,int,int);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *,const char *,uint32_t);
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *,const uvria_letra *);
UVRIA_JOGO(_ZN7CGfxEnv27FreeStadiumDressingTexturesEv) extern void uvria_CGfxEnv_FreeStadiumDressingTextures(void);
UVRIA_JOGO(_ZN7CGfxEnv29CreateStadiumDressingTexturesEi) extern void uvria_CGfxEnv_CreateStadiumDressingTextures(int);
static int tipo_secao(unsigned secao)
{
    static const int tipos[]={0,1,0,2,0,1,0,2,4,3};
    return secao<10 ? tipos[secao] : -1;
}
static void sombras(unsigned filtro)
{
    for(int i=0;i<uvria_CGfxEnv_total_objetos;i++){
        uvria_EnvObjeto *obj=&uvria_CGfxEnv_objetos[i];
        if((obj->marcas&12)==filtro) uvria_CGfxEnv_ObjectShadowRender(obj,false);
    }
}

/* _ZN7CGfxEnv18GetSectionCapacityE15EStadiumSection @00165580
*/
int uvria_CGfxEnv_GetSectionCapacity(unsigned secao)
{
    return uvria_CGfxEnv_catalogos[tipo_secao(secao)].opcoes[uvria_CGfxEnv_indices[secao]].capacidade;
}

/* _ZN7CGfxEnv25GetSectionTypeFromSectionE15EStadiumSection @001665c0
*/
int uvria_CGfxEnv_GetSectionTypeFromSection(unsigned secao)
{
    return tipo_secao(secao);
}

/* _ZN7CGfxEnv18GetSectionTypeInfoE19EStadiumSectionType @001665ec
*/
uvria_EnvCatalogo * uvria_CGfxEnv_GetSectionTypeInfo(int tipo)
{
    return &uvria_CGfxEnv_catalogos[tipo];
}

/* _ZN7CGfxEnv26GetSectionTypeFromFileNameEPKc @001667a0 */
int uvria_CGfxEnv_GetSectionTypeFromFileName(const char *nome)
{
    if(strstr(nome,"corner")) return 0;
    if(strstr(nome,"end")) return 1;
    if(strstr(nome,"side")) return 2;
    if(strstr(nome,"exterior")) return 3;
    return strstr(nome,"surround") ? 4 : -1;
}

/* _ZN7CGfxEnv7ProcessEf @00167aa4
*/
void uvria_CGfxEnv_Process(float tempo)
{
    (void)tempo;
    for(int i=0;i<uvria_CGfxEnv_total_objetos;i++) uvria_CGfxEnv_ObjectUpdate(&uvria_CGfxEnv_objetos[i]);
    uvria_CGfxEnv_ProcessSectionUpgradeAnimation();
}

/* _ZN7CGfxEnv22RenderObjStaticShadowsEv @00167ec8
*/
void uvria_CGfxEnv_RenderObjStaticShadows(void)
{
    sombras(4);
}

/* _ZN7CGfxEnv23RenderObjDynamicShadowsEv @001680d4
*/
void uvria_CGfxEnv_RenderObjDynamicShadows(void)
{
    sombras(12);
}

/* _ZN7CGfxEnv13RenderStateCBEPK12CXGSMatLibID18EMatLibRenderStateRjPv @00168648
*/
void uvria_CGfxEnv_RenderStateCB(const void *material,int estado,unsigned *valor,const uvria_EnvParametro *parametro)
{
    (void)material;
    if(parametro) *valor=estado==7 ? 0 : parametro->cor;
}

/* _ZN7CGfxEnv29SetStadiumSectionCustomColourE15EStadiumSectionj @00169354
*/
void uvria_CGfxEnv_SetStadiumSectionCustomColour(int secao,unsigned cor)
{
    uvria_CGfxEnv_cores[secao]=uvria_XMixCol(cor,0xff000000u,0.8f);
}

/* _ZN7CGfxEnv27ResetSelectedStadiumElementE15EStadiumSection @00169390
*/
void uvria_CGfxEnv_ResetSelectedStadiumElement(int secao)
{
    uvria_CGfxEnv_cores[secao]=0xff000000u;
}

/* _ZN7CGfxEnv16GetAnimationInfoE15EStadiumSection @001693c0
*/
uvria_EnvAnimacao * uvria_CGfxEnv_GetAnimationInfo(int secao)
{
    return &uvria_CGfxEnv_animacoes[secao];
}

/* _ZN7CGfxEnv33InitialiseSectionUpgradeAnimationE15EStadiumSection23ESectionUpgradeAnimTypePFvS0_ES3_ @001694a8
*/
void uvria_CGfxEnv_InitialiseSectionUpgradeAnimation(int secao,int tipo,void (*meio)(int),void (*fim)(int))
{
    uvria_EnvAnimacao *a=&uvria_CGfxEnv_animacoes[secao];
    a->tipo=tipo; a->deslocamento=0; a->velocidade=0;
    a->altura=uvria_CGfxEnv_modelos[uvria_CGfxEnv_estadio[secao]].altura;
    a->meio=meio; a->fim=fim;
    if(tipo==0 || tipo==1){ a->fase=tipo*2; a->aceleracao=-0.4f; }
}

/* _ZN7CGfxEnv15GetSectionModelE15EStadiumSection @00169564
*/
uvria_EnvModelo * uvria_CGfxEnv_GetSectionModel(int secao)
{
    return &uvria_CGfxEnv_modelos[uvria_CGfxEnv_estadio[secao]];
}

/* _ZN7CGfxEnv29GetOrientedSectionFromSectionE15EStadiumSectioni @00169598 */
int uvria_CGfxEnv_GetOrientedSectionFromSection(int secao,int graus)
{
    int indice=uvria_XMATH_Wrap(5-graus/45,0,8);
    while((unsigned)indice<10 && ((0x55u>>indice)&1)) indice=uvria_XMATH_Wrap(indice-1,0,8);
    return uvria_XMATH_Wrap(secao+5-indice,0,8);
}

/* _ZN7CGfxEnv22SetSectionConstructingER10TEnvConfig15EStadiumSection @00169bcc
*/
void uvria_CGfxEnv_SetSectionConstructing(uvria_EnvConfig *cfg,unsigned secao)
{
    const uvria_EnvConstrucao *obra=uvria_CGfxEnv_obras[tipo_secao(secao)];
    if(obra) uvria_strlcpy(cfg->secoes[secao],obra->nome,sizeof cfg->secoes[secao]);
}

/* _ZN7CGfxEnv17InitCameraFlashesEv @00169e4c
*/
void uvria_CGfxEnv_InitCameraFlashes(void)
{
    for(int i=0;i<uvria_CGfxEnv_total_modelos;i++)
        if(uvria_CGfxEnv_objetos[i].marcas&16) (void)uvria_XSYS_RandomNoSync(16);
}

/* _ZN7CGfxEnv14SetStadiumNameEPw @00169ec4 */
void uvria_CGfxEnv_SetStadiumName(const uvria_letra *nome)
{
    uvria_xstrcpy(uvria_CGfxEnv_nome,nome);
    uvria_CGfxEnv_FreeStadiumDressingTextures(); uvria_CGfxEnv_CreateStadiumDressingTextures(-1);
}

