/* Busca do nome de uma imagem nos três índices de atlas. */
#include "uvria_CFEImages.h"
typedef struct { uvria_Atlas_textura *atlas; uint16_t indice; } uvria_Dado_atlas_3;
UVRIA_LAYOUT32(uvria_Dado_atlas_3,indice,4);
UVRIA_JOGO(strlcpy) extern uint32_t uvria_strlcpy(char *destino,const char *origem,uint32_t cabe);
UVRIA_JOGO(_Z6strlwrPc) extern char *uvria_strlwr(char *texto);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
UVRIA_JOGO(_ZN9CFEImages9LoadAtlasE8TAtlasID) extern int32_t uvria_CFEImages_LoadAtlas(uvria_CFEImages *este,int32_t id);
UVRIA_JOGO(_Z15SYSCORE_GetTickv) extern uint64_t uvria_SYSCORE_GetTick(void);
/* _ZN9CFEImages16FindAndOpenAtlasEP10TAtlasDataPKcRi @001d23c0
*/
bool uvria_CFEImages_FindAndOpenAtlas(uvria_CFEImages *este,uvria_Dado_atlas_3 *saida,const char *nome,int32_t *id)
{
    char caminho[1024];
    uvria_strlcpy(caminho,nome,sizeof caminho);
    uvria_strlwr(caminho);
    uint32_t chave=uvria_XGSHash(caminho);
    if (!este->listas) return false;
    for (int32_t n=0;n<3;n++) {
        const uint32_t *lista=este->listas->itens[n];
        if (!lista) continue;
        for (uint16_t pos=0;pos<este->contagens->itens[n];pos++) {
            if (lista[pos]==chave) {
                *id=n;
                int32_t indice=uvria_CFEImages_LoadAtlas(este,n);
                if (indice<0) return false;
                saida->atlas=este->cache->itens[indice].atlas;
                saida->indice=pos;
                uint32_t instante=(uint32_t)uvria_SYSCORE_GetTick();
                este->cache->itens[indice].instante=instante;
                return true;
            }
        }
    }
    return false;
}


#include "uvria_CXGSTexture.h"

typedef struct { uint32_t chave; uint8_t desconhecido_4[28]; } uvria_Regiao_atlas_3;
struct uvria_Atlas_textura {
    char nome[32];
    uint16_t total;
    uvria_CXGSTexture **texturas;
    uint16_t total_regioes;
    uvria_Regiao_atlas_3 *regioes;
};
UVRIA_LAYOUT32(uvria_Atlas_textura,total_regioes,0x28);
UVRIA_LAYOUT32(uvria_Atlas_textura,regioes,0x2c);
UVRIA_TAMANHO32(uvria_Atlas_textura,0x30);
typedef struct { int32_t desconhecido_0[2]; uint32_t *erro; uint8_t desconhecido_c[4]; bool reduzidas; uint8_t desconhecido_11[15]; } uvria_Opcoes_atlas_3;
UVRIA_TAMANHO32(uvria_Opcoes_atlas_3,32);
typedef struct { uint32_t cabecalho; uvria_Opcoes_atlas_3 opcoes; } uvria_Opcoes_globais_atlas_3;
UVRIA_JOGO(g_tGlobalTexLoadOptions) extern uvria_Opcoes_globais_atlas_3 uvria_g_tGlobalTexLoadOptions;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN16CXGSTextureAtlasC1Ev) extern uvria_Atlas_textura *uvria_CXGSTextureAtlas_cria(uvria_Atlas_textura *este);
UVRIA_JOGO(_ZN16CXGSTextureAtlasD1Ev) extern uvria_Atlas_textura *uvria_CXGSTextureAtlas_destroi(uvria_Atlas_textura *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZN16CXGSTextureAtlas12LoadFromFileEPKcRK18CXGSTexLoadOptionsb) extern bool uvria_CXGSTextureAtlas_LoadFromFile(uvria_Atlas_textura *este,const char *nome,const uvria_Opcoes_atlas_3 *opcoes,bool reduz);
static const char *const nomes_atlas_3[]={
    "Data/HUD/HUD.atlas","Data/HUD/Replay/HUDReplay.atlas","Data/FE/UI/UI.atlas"
};
/* _ZN9CFEImages13LoadAtlasDataEv @001d20a0 : cobertura 98%: 1d2264 e 1d2268 inatingíveis; o ramo anterior em 1d2224 sai quando id==2, logo o incremento não chega a 3.
*/
void uvria_CFEImages_LoadAtlasData(uvria_CFEImages *este)
{
    este->cache=uvria_novo_vetor(sizeof *este->cache,0,0);
    *este->cache=(uvria_Cache_atlas){0};
    este->listas=uvria_novo_vetor(sizeof *este->listas,0,0);
    *este->listas=(uvria_Listas_atlas){0};
    este->contagens=uvria_novo_vetor(sizeof *este->contagens,0,0);
    *este->contagens=(uvria_Contagens_atlas){0};
    for (int32_t id=0;id<3;id++) {
        uvria_Opcoes_atlas_3 opcoes=uvria_g_tGlobalTexLoadOptions.opcoes;
        opcoes.reduzidas=false;
        uvria_Atlas_textura *atlas=uvria_novo(sizeof *atlas,0,0);
        este->cache->itens[0].atlas=uvria_CXGSTextureAtlas_cria(atlas);
        uvria_CXGSTextureAtlas_LoadFromFile(este->cache->itens[0].atlas,nomes_atlas_3[id],&opcoes,id!=2);
        uint16_t total=este->cache->itens[0].atlas->total_regioes;
        if (total) {
            este->listas->itens[id]=uvria_novo_vetor(total*sizeof(uint32_t),0,0);
            este->contagens->itens[id]=total;
            for (uint16_t i=0;i<total;i++)
                este->listas->itens[id][i]=este->cache->itens[0].atlas->regioes[i].chave;
        } else {
            este->listas->itens[id]=NULL;
            este->contagens->itens[id]=0;
        }
        if (id==2) {
            este->cache->itens[0].id=2;
            este->cache->itens[0].instante=(uint32_t)uvria_SYSCORE_GetTick();
        } else {
            if (este->cache->itens[0].atlas)
                uvria_apaga(uvria_CXGSTextureAtlas_destroi(este->cache->itens[0].atlas));
            este->cache->itens[0].atlas=NULL;
            este->cache->itens[0].id=-1;
            este->cache->itens[0].instante=0;
        }
    }
}
