/* Cores, composição e recursos de uniformes; todas as cargas e consultas
 * são dubladas na prova, inclusive a seleção dos dados da partida. */
#include "uvria_fts15_tipos.h"
typedef struct {
    int32_t id;uint8_t desconhecido_04;int8_t liga;uint16_t rival;
    int32_t nota,ataque,meio,defesa;
    uint32_t uniforme[2][10],goleiro[2][10];
    uint8_t desconhecido_b8[0xee - 0xb8];uint8_t patrocinador,fabricante;
    uint8_t desconhecido_f0[0x10ec - 0xf0];
    void *jogadores,*desconhecido_10f0,*tecnico;
} uvria_TeamKits_2;
UVRIA_TAMANHO32(uvria_TeamKits_2,0x10f8);
UVRIA_LAYOUT32(uvria_TeamKits_2,uniforme,0x18);
UVRIA_LAYOUT32(uvria_TeamKits_2,goleiro,0x68);
UVRIA_LAYOUT32(uvria_TeamKits_2,patrocinador,0xee);
typedef struct {
    uint16_t largura,largura_original,altura,altura_original;
    float largura_f,altura_f;
    int32_t niveis,formato,formato_paleta,bytes_paleta;
    uint8_t estado,desconhecido_21[3];
    uint8_t *dados,*paleta;
    uint32_t id,desconhecido_30,desconhecido_34,marcas;
    int32_t minimo,maximo;
} uvria_KitTextura_2;
UVRIA_TAMANHO32(uvria_KitTextura_2,0x44);
UVRIA_LAYOUT32(uvria_KitTextura_2,formato,0x14);
typedef struct {
    uint32_t modo_a,modo_b;
    uint32_t *erro; uint8_t desconhecido_0c[6], opcao18, opcao19, desconhecido_14[4];
    int32_t minimo,maximo;
} uvria_OpKit_2;
UVRIA_TAMANHO32(uvria_OpKit_2,0x20);
typedef struct { uvria_TeamKits_2 *equipe;int tamanho,perfis;uvria_KitTextura_2 *logo,*liga,*patrocinador,*fabricante; } uvria_KitTeamTextures_2;
UVRIA_TAMANHO32(uvria_KitTeamTextures_2,0x1c);
typedef struct { uint8_t desconhecido_00[0x18];int32_t modo,tamanho; } uvria_EspecKit_2;
typedef struct { int32_t id;uint32_t cores[2][2][2];uint8_t desconhecido_24[0x1470 - 0x24]; } uvria_CustomCores_2;
UVRIA_TAMANHO_FIXO(uvria_CustomCores_2,0x1470);
typedef struct { uint8_t desconhecido_00[0x2840 + UVRIA_PONTEIROS(35)];uvria_TeamKits_2 times[2]; } uvria_GameKits_2;
UVRIA_LAYOUT32(uvria_GameKits_2,times,0x2840);
UVRIA_JOGO(tGame) extern uvria_GameKits_2 uvria_tGame;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecKit_2 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(_ZN11CXGSTexture8GetPixelEii) extern uint8_t *uvria_CXGSTexture_GetPixel(uvria_KitTextura_2 *,int,int);
UVRIA_JOGO(_ZN11CXGSTexture9LoadPixelEPhib) extern uint32_t uvria_CXGSTexture_LoadPixel(uvria_KitTextura_2 *,uint8_t *,int,bool);
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern uvria_KitTextura_2 *uvria_CXGSTexture_LoadName(const char *,const uvria_OpKit_2 *,bool,bool);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_TeamKits_2 *uvria_CDataBase_GetTeamByID(int);
UVRIA_JOGO(_ZN9CDataBase17GetCustomTeamDataEi) extern uvria_CustomCores_2 *uvria_CDataBase_GetCustomTeamData(int);
UVRIA_JOGO(_ZN9CDataBase10TeamExistsEi) extern bool uvria_CDataBase_TeamExists(int);
UVRIA_JOGO(_ZN9CDataBase16CustomFileExistsE15ECustomFileTypei) extern bool uvria_CDataBase_CustomFileExists(int,int);
UVRIA_JOGO(_ZN9CDataBase17GetCustomFilePathE15ECustomFileType) extern const char *uvria_CDataBase_GetCustomFilePath(int);
UVRIA_JOGO(_ZN9CDataBase19IsTeamInternationalEi) extern bool uvria_CDataBase_IsTeamInternational(int);
UVRIA_JOGO(_Z18FETU_ResizeTextureP11CXGSTextureiibb) extern uvria_KitTextura_2 *uvria_FETU_ResizeTexture(uvria_KitTextura_2 *,int,int,bool,bool);
UVRIA_JOGO(_Z21FETU_GetTeamLogoThumbPP11CXGSTextureiiPK18CXGSTexLoadOptions) extern void uvria_FETU_GetTeamLogoThumb_textura(uvria_KitTextura_2 **,int,int,const uvria_OpKit_2 *);
UVRIA_JOGO(_Z16FETU_GetTeamLogoPP11CXGSTextureiiiPK18CXGSTexLoadOptions) extern void uvria_FETU_GetTeamLogo_textura(uvria_KitTextura_2 **,int,int,int,const uvria_OpKit_2 *);
UVRIA_JOGO(_Z18FETU_GetLeagueLogoP6TImageiiPc) extern void uvria_FETU_GetLeagueLogo(void *,int,int,char *);

static uint32_t troca_rb(uint32_t cor)
{
    return 0xff000000u|(cor&0xff00u)|(cor<<16)|((cor>>16)&0xff);
}
/* _ZN8CGfxKits17UpdateTeamColoursEP5CTeamP11CXGSTexturei15EKitTextureType @00183668
*/
void uvria_CGfxKits_UpdateTeamColours(uvria_TeamKits_2 *equipe,uvria_KitTextura_2 *textura,int indice,int tipo)
{
    unsigned w=textura->largura;
    uint8_t *p=uvria_CXGSTexture_GetPixel(textura,w>>1,(w*76u)>>9);
    uint32_t camisa=uvria_CXGSTexture_LoadPixel(textura,p,0,false);
    p=uvria_CXGSTexture_GetPixel(textura,(w*164u)>>9,(w*440u)>>9);
    uint32_t calcao=uvria_CXGSTexture_LoadPixel(textura,p,0,false);
    if(tipo==1){equipe->goleiro[indice][0]=troca_rb(camisa);equipe->goleiro[indice][4]=troca_rb(calcao);}
    else if(tipo==0){equipe->uniforme[indice][0]=troca_rb(camisa);equipe->uniforme[indice][4]=troca_rb(calcao);}
}

static unsigned mistura_canal(unsigned anterior,unsigned tinta,unsigned peso,unsigned inverso,unsigned bits,bool soma)
{
    if(soma)return (anterior*inverso+tinta*peso)>>bits;
    return ((anterior*inverso)>>bits)+((tinta*peso)>>bits);
}
static void aplica_textura(uvria_KitTextura_2 *destino,uvria_KitTextura_2 *origem,int x,int y,uint32_t tinta,bool colore,bool preserva)
{
    int formato=colore?origem->formato:destino->formato;
    uint8_t *de=uvria_CXGSTexture_GetPixel(origem,0,0),*para=uvria_CXGSTexture_GetPixel(destino,x,y);
    unsigned largura=origem->largura,altura=origem->altura;
    unsigned bits=formato==2?4u:8u,bytes=formato==2?2u:4u,limite=(1u<<bits)-1;
    unsigned desloc_alpha=formato==2?0u:24u;
    for(unsigned i=0;i<altura;i++){
        for(unsigned j=0;j<largura;j++){
            uint32_t fonte=0,antigo=0;
            uint8_t *a=de+j*bytes,*b=para+j*bytes;
            memcpy(&fonte,a,bytes);
            unsigned alpha=(fonte>>desloc_alpha)&limite;
            if(!alpha)continue;
            memcpy(&antigo,b,bytes);
            unsigned peso=alpha+1,inverso=limite^alpha;
            unsigned a_final=preserva?(peso>limite?limite:peso):limite;
            uint32_t saida=a_final<<desloc_alpha;
            uint32_t cor=colore?tinta:fonte;
            for(unsigned k=0;k<3;k++){
                unsigned desloc=formato==2?(k+1)*4:k*8;
                unsigned c=mistura_canal((antigo>>desloc)&limite,(cor>>desloc)&limite,peso,inverso,bits,colore);
                saida|=c<<desloc;
            }
            memcpy(b,&saida,bytes);
        }
        if(i+1<altura){de+=largura*bytes;para+=(unsigned)destino->largura*bytes;}
    }
}
/* _ZN8CGfxKits13ApplyTextureXEP11CXGSTextureS1_ii @00183ef8 : mutações do auxiliar de mistura e do passo de linha foram provadas separadamente. Trocar tinta 0 por 1 é equivalente quando colore é false; inverter a ordem dos três canais de 32 bits também é equivalente.
*/
void uvria_CGfxKits_ApplyTextureX(uvria_KitTextura_2 *destino,uvria_KitTextura_2 *origem,int x,int y)
{
    aplica_textura(destino,origem,x,y,0,false,true);
}
/* _ZN8CGfxKits16ApplyTextureColXEP11CXGSTextureS1_jiib @00183c70 : provas dirigidas rejeitam mutações de arredondamento, peso alfa, formatador de origem, saturação e stride do destino.
*/
void uvria_CGfxKits_ApplyTextureColX(uvria_KitTextura_2 *destino,uvria_KitTextura_2 *origem,uint32_t cor,int x,int y,bool preserva)
{
    aplica_textura(destino,origem,x,y,cor,true,preserva);
}
/* _ZN8CGfxKits9GetColourEii11ETeamColourbbi @001846b0 : 300 casos complementares com cores fora de 0..9, dados personalizados presentes e TeamExists verdadeiro. Alterar o limite de 9 para 10 é equivalente: a cor 10 falha na máscara e retorna o mesmo preto.
*/
uint32_t uvria_CGfxKits_GetColour(int id,int uniforme,unsigned cor,bool goleiro,bool custom,int lado)
{
    uvria_TeamKits_2 *t=uvria_CDataBase_GetTeamByID(id);
    if(uvria_XNET_bAreLinked)t=&uvria_tGame.times[lado];
    uvria_CustomCores_2 *c=uvria_CDataBase_GetCustomTeamData(id);
    if(!uvria_CDataBase_TeamExists(id))return UINT32_MAX;
    if(c&&custom){
        if(cor>9)return 0xff000000u;
        if(!(0x3bbu&(1u<<cor))){
            if(cor==2)return c->cores[goleiro][uniforme!=0][0];
            if(cor==6)return c->cores[goleiro][uniforme!=0][1];
            return 0xff000000u;
        }
    }
    return goleiro?t->goleiro[uniforme][cor]:t->uniforme[uniforme][cor];
}
/* _ZN8CGfxKits12GetCustomKitEP21TBuildKitTeamTexturesi15EKitTextureTypejRK18CXGSTexLoadOptions @001834e8 : falta apenas a falha de canário 0x183620. O ARM devolve a textura redimensionada em r0; retorno nulo nos casos sem recurso.
*/
uvria_KitTextura_2 *uvria_CGfxKits_GetCustomKit(uvria_KitTeamTextures_2 *kit,int indice,int tipo,uint32_t formato,const uvria_OpKit_2 *config)
{
    if(!kit||!kit->equipe)return NULL;
    uvria_CustomCores_2 *c=uvria_CDataBase_GetCustomTeamData(kit->equipe->id);
    if(tipo==2||!c)return NULL;
    int qual=tipo==1?(indice==0?4:5):(indice==0?2:3);
    if(uvria_CDataBase_CustomFileExists(qual,kit->equipe->id)!=1)return NULL;
    const char *fmt=uvria_CDataBase_GetCustomFilePath(qual);char caminho[128];
    sprintf(caminho,fmt,kit->equipe->id);
    uvria_OpKit_2 op=*config;op.modo_a=op.modo_b=formato;op.opcao18=1;op.opcao19=0;
    uvria_KitTextura_2 *tex=uvria_CXGSTexture_LoadName(caminho,&op,true,false);
    return uvria_FETU_ResizeTexture(tex,kit->tamanho,kit->tamanho,true,false);
}
static int escala_kit(int tamanho,unsigned fator)
{
    return (int32_t)((uint32_t)tamanho*fator)/512;
}
/* _ZN8CGfxKits19LoadKitTeamTexturesEP5CTeamP21TBuildKitTeamTexturesRK18CXGSTexLoadOptionsiib @001839e0 : falta apenas falha de canário 0x183c4c.
*/
void uvria_CGfxKits_LoadKitTeamTextures(uvria_TeamKits_2 *equipe,uvria_KitTeamTextures_2 *kit,const uvria_OpKit_2 *config,int tamanho,int perfis,bool mini)
{
    uvria_OpKit_2 op=*config;int modo=uvria_GFXSPEC_pSpecification->modo;
    op.modo_a=op.modo_b=modo;op.opcao18=0;op.opcao19=1;
    if(tamanho==0)tamanho=uvria_GFXSPEC_pSpecification->tamanho;
    kit->equipe=equipe;kit->tamanho=tamanho;kit->perfis=perfis;
    if(!equipe)return;
    if(mini)uvria_FETU_GetTeamLogoThumb_textura(&kit->logo,equipe->id,modo,&op);
    else uvria_FETU_GetTeamLogo_textura(&kit->logo,equipe->id,0,modo,&op);
    if(!uvria_CDataBase_IsTeamInternational(equipe->id)&&(unsigned)equipe->liga<44){
        char caminho[256];uvria_FETU_GetLeagueLogo(NULL,equipe->liga,3,caminho);
        kit->liga=uvria_CXGSTexture_LoadName(caminho,&op,true,false);
    }
    char nome[256];
    sprintf(nome,"PKG:/data/models/player/kits/sponsors/kitmaker_ftg_%i.png",equipe->fabricante&1);
    kit->fabricante=uvria_CXGSTexture_LoadName(nome,&op,true,false);
    if((uint8_t)(equipe->patrocinador-1)<21){
        sprintf(nome,"PKG:/data/models/player/kits/sponsors/sponsor%i.png",equipe->patrocinador-1);
        kit->patrocinador=uvria_CXGSTexture_LoadName(nome,&op,true,false);
    }
    int lado=escala_kit(tamanho,48);
    kit->logo=uvria_FETU_ResizeTexture(kit->logo,lado,lado,true,false);
    if(kit->liga)kit->liga=uvria_FETU_ResizeTexture(kit->liga,lado,lado,true,false);
    kit->fabricante=uvria_FETU_ResizeTexture(kit->fabricante,lado,lado,true,false);
    if(kit->patrocinador)kit->patrocinador=uvria_FETU_ResizeTexture(kit->patrocinador,escala_kit(tamanho,80),escala_kit(tamanho,40),true,false);
}
