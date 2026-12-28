/* Texturas do motor e despacho para a implementação da plataforma. */
#include "uvria_CXGSTexture.h"
#include "uvria_fts15_libc.h"
UVRIA_JOGO(_ZN11CXGSTexture16ms_pFileHandlersE) extern uvria_FormatoTextura *uvria_formatos_textura;
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *);
UVRIA_JOGO(_Z18GetDataSize_IPhoneiii) extern int uvria_GetDataSize_IPhone(int,int,int);
UVRIA_JOGO(_Z21RebuildMipMaps_IPhoneP11CXGSTexture20EXGSTex_MipGenFilter) extern void uvria_RebuildMipMaps_IPhone(uvria_CXGSTexture *,int);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
/* _ZN11CXGSTextureC1Ev @003a4b00 */
uvria_CXGSTexture * uvria_CXGSTexture_cria(uvria_CXGSTexture *este)
{
    este->largura=0; memset(este->desconhecido_02,0,sizeof este->desconhecido_02);
    este->altura=0; memset(este->desconhecido_06,0,sizeof este->desconhecido_06);
    este->formato=0; este->niveis=0; memset(este->desconhecido_18,0,sizeof este->desconhecido_18);
    este->estado=0; este->dados=NULL; memset(este->desconhecido_28,0,sizeof este->desconhecido_28);
    este->marcas=0; este->minimo=4; este->maximo=1; return este;
}

/* _ZN11CXGSTexture14AddFileHandlerEP23TXGSTexture_FileHandler @003a4b38 */
void uvria_CXGSTexture_AddFileHandler(uvria_FormatoTextura *novo)
{
    uvria_FormatoTextura **slot=&uvria_formatos_textura;
    while (*slot) {
        if (*slot == novo) return;
        if ((*slot)->prioridade < novo->prioridade) break;
        slot=&(*slot)->proximo;
    }
    novo->proximo=*slot; *slot=novo;
}

/* _ZN11CXGSTexture24DetermineBestTextureFileEPKcPc @003a4bb0 */
uvria_FormatoTextura * uvria_CXGSTexture_DetermineBestTextureFile(const char *nome,char *caminho)
{
    if (nome != caminho) strcpy(caminho,nome);
    char *sufixo=strrchr(caminho,'.');
    if (!sufixo) sufixo=caminho+strlen(caminho);
    for (uvria_FormatoTextura *f=uvria_formatos_textura; f; f=f->proximo) {
        strcpy(sufixo,f->extensao);
        if (uvria_CXGSFileSystem_FileExists(caminho)) return f;
    } return NULL;
}

/* _ZN11CXGSTexture13ResetAllFlagsEi @003a535c */
void uvria_CXGSTexture_ResetAllFlags(uvria_CXGSTexture *este,int novas)
{
    unsigned m=(unsigned)novas;
    if ((este->marcas ^ m) & 3) m |= 32;
    este->marcas=m;
}

/* _ZN11CXGSTexture19ApplyTexLoadOptionsERK18CXGSTexLoadOptions @003a5374 */
void uvria_CXGSTexture_ApplyTexLoadOptions(uvria_CXGSTexture *este,const uvria_OpcoesTextura *op)
{
    unsigned m=op->marcas | (op->opcao8?8:0) | (op->opcao4?4:0) | (op->opcao2?2:0);
    if (m & ~este->marcas & 3) este->marcas |= 32;
    este->marcas |= m; este->minimo=op->minimo; este->maximo=op->maximo;
}

/* _ZN11CXGSTexture8AddFlagsEi @003a53d4 */
void uvria_CXGSTexture_AddFlags(uvria_CXGSTexture *este,int novas)
{
    unsigned m=(unsigned)novas;
    if (m & ~este->marcas & 3) este->marcas |= 32;
    este->marcas |= m;
}

/* _ZNK11CXGSTexture11GetDataSizeEv @003a8598 */
int uvria_CXGSTexture_GetDataSize(const uvria_CXGSTexture *este)
{
    return uvria_GetDataSize_IPhone(este->largura,este->altura,este->formato);
}

/* _ZN11CXGSTexture14RebuildMipMapsE20EXGSTex_MipGenFilter @003a88d4 */
void uvria_CXGSTexture_RebuildMipMaps(uvria_CXGSTexture *este,int filtro)
{
    uvria_RebuildMipMaps_IPhone(este,filtro);
}

/* _ZN11CXGSTexture20FreeLocalTextureDataEv @003a88e0 */
void uvria_CXGSTexture_FreeLocalTextureData(uvria_CXGSTexture *este)
{
    if (este->dados) { uvria_apaga_vetor(este->dados); este->dados=NULL; }
}

/* _ZN11CXGSTexture12SetMinFilterE17EXGSTex_MinFilter @003a8b38 */
void uvria_CXGSTexture_SetMinFilter(uvria_CXGSTexture *este,int filtro)
{
    if (este->minimo == filtro) return;
    este->minimo=filtro; uvria_CXGSTexture_AddFlags(este,16);
}

/* _ZN11CXGSTexture12SetMagFilterE17EXGSTex_MagFilter @003a8b50 */
void uvria_CXGSTexture_SetMagFilter(uvria_CXGSTexture *este,int filtro)
{
    if (este->maximo == filtro) return;
    este->maximo=filtro; uvria_CXGSTexture_AddFlags(este,16);
}

