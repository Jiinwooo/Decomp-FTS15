/* Descritores e fragmentos dos programas do renderizador. */
#include "uvria_ShaderUsuario.h"
typedef struct {uint32_t formato[5];} uvria_DescrVertice;
typedef struct {char nome[32];} uvria_Fragmento;
UVRIA_JOGO(g_tUserShaders) extern uvria_ShaderUsuario uvria_g_tUserShaders[384];
UVRIA_JOGO(g_eXGSLightModel) extern int uvria_g_eXGSLightModel;
UVRIA_JOGO(g_bBloomEnabled) extern uint8_t uvria_g_bBloomEnabled;
UVRIA_JOGO(_Z23XGSGetDescriptorFromFVFP20TXGSVertexDescriptorjjbb) extern void uvria_XGSGetDescriptorFromFVF(uvria_DescrVertice *,unsigned,unsigned,bool,bool);
UVRIA_JOGO(_Z34XGSGraphicsInitialize_FogIsEnabledv) extern bool uvria_XGSGraphicsInitialize_FogIsEnabled(void);
UVRIA_JOGO(_Z15XGSCreateShaderPK16TFragmentRequestiP20TXGSVertexDescriptorbb) extern int uvria_XGSCreateShader(const uvria_Fragmento *,int,uvria_DescrVertice *,bool,bool);
UVRIA_JOGO(_Z24PlatformCreateUserShaderP22CXGSMatLibShaderBinaryiPPKcS3_Pv) extern void uvria_PlatformCreateUserShader(uvria_BinarioShader *,int,const char **,const char **,void *);
static void proximo(uvria_Fragmento *lista,int *n,const char *nome){strcpy(lista[(*n)++].nome,nome);}

/* _Z22XGSCreateShaderFromFVFj @00388048
*/
int uvria_XGSCreateShaderFromFVF(unsigned fvf)
{
    uvria_Fragmento f[10]={0};uvria_DescrVertice d[8];int n=0;
    uvria_XGSGetDescriptorFromFVF(d,8,fvf,false,false);
    proximo(f,&n,"position");proximo(f,&n,(fvf&0xf0u)?"standardmaterialwithvtxcol":"standardmaterial");
    const char *luz=uvria_g_eXGSLightModel?"pv":"pp";
    if(fvf&0xf000u){sprintf(f[n++].nome,"%s_prelighthelper",luz);sprintf(f[n++].nome,"%s_gllight",luz);}
    else sprintf(f[n++].nome,"%s_nolight",luz);
    if(fvf&0xf00u){proximo(f,&n,"simpletexture_x1");if((fvf&0xf000000u)==0x2000000u)proximo(f,&n,"simpletexture_x2_coord1");proximo(f,&n,"texturefunc_modulate");}
    proximo(f,&n,"colourdouble");if(uvria_XGSGraphicsInitialize_FogIsEnabled()==1)proximo(f,&n,"fog");
    if(uvria_g_bBloomEnabled)proximo(f,&n,"bloom");
    return uvria_XGSCreateShader(f,n,d,false,false);
}

/* _Z19XGSCreateUserShaderP22CXGSMatLibShaderBinaryP20TXGSVertexDescriptorPjS3_PPKcS6_Pv @0038874c
*/
int uvria_XGSCreateUserShader(uvria_BinarioShader *bin,uvria_DescrVertice *desc,const unsigned *vs,const unsigned *ps,const char **nomes_vs,const char **nomes_ps,void *usuario)
{
    int livre=-1;const char *v=bin->texto_vertice,*p=bin->texto_pixel;
    for(int i=0;i<384;i++){
        uvria_ShaderUsuario *s=&uvria_g_tUserShaders[i];
        if(s->referencias<1){if(livre<0)livre=i;}
        else if(s->texto_vertice==v && s->texto_pixel==p && s->descritor==desc){s->referencias=(int32_t)((uint32_t)s->referencias+1u);return i+32;}
    }
    if(livre<0)return 31;
    uvria_ShaderUsuario *s=&uvria_g_tUserShaders[livre];s->referencias=1;s->texto_vertice=v;s->texto_pixel=p;s->descritor=desc;
    __builtin_memcpy(s->registros_vs,vs,sizeof s->registros_vs);__builtin_memcpy(s->registros_ps,ps,sizeof s->registros_ps);
    uvria_PlatformCreateUserShader(bin,livre,nomes_vs,nomes_ps,usuario);
    return livre+32;
}
