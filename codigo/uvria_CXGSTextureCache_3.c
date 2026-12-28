/* Memória de texturas: devolve a imagem já lida, manda ler a que falta e solta as antigas quando passa do limite. */
#include "uvria_CXGSTextureCache.h"
#include "uvria_CXGSAsyncEvent_arquivo.h"
enum { UVRIA_ESPERA_A_CARGA = 1, UVRIA_LEITURA_FALHOU = 0x10000000, UVRIA_LEITURA_PRONTA = 0x20000000, UVRIA_EVENTO_ARQUIVO = 2, UVRIA_BYTES_DA_TEXTURA = 0x44 };
#define UVRIA_CARREGANDO 0x80000000u
typedef struct { int64_t tamanho, tempo; } uvria_AtributosCache_3;
typedef struct {
    void *destroi;
    void (*destroi_e_apaga)(uvria_ArquivoCache *);
    void *outras[4];
    const uvria_AtributosCache_3 *(*atributos)(uvria_ArquivoCache *);
    void *fechar;
    bool (*aberto)(uvria_ArquivoCache *);
    bool (*ler_depois)(uvria_ArquivoCache *, void *destino, int64_t onde, int64_t bytes, uint32_t contexto, uvria_CXGSAsyncEvent_arquivo *evento);
} uvria_ArquivoCache_vt;
UVRIA_LAYOUT32(uvria_ArquivoCache_vt, ler_depois, 0x24);
struct uvria_ArquivoCache { const uvria_ArquivoCache_vt *vt; };
/* Textura vista daqui: só o que entra na conta da memória. */
typedef struct { uint8_t desconhecido_00[0x1c]; int32_t bytes_paleta; } uvria_TamanhoTextura_3;
/* Só para a prova: o arquivo que ela inventa fica pendurado aqui, para as dicas acharem as leituras dele. */
typedef struct { uvria_ArquivoCache *lista; } uvria_ArquivoDaProva_3;
UVRIA_JOGO(g_pXGSFileSystemPKG) extern uvria_ArquivoDaProva_3 uvria_g_pXGSFileSystemPKG;
UVRIA_JOGO(_ZN16CXGSTextureCache14s_uMaxTexturesE) extern unsigned uvria_cache_limite;
UVRIA_JOGO(_ZN16CXGSTextureCache20s_uMaxMainHeapMemoryE) extern unsigned uvria_cache_orcamento;
UVRIA_JOGO(_ZN16CXGSTextureCache37m_fpPreCacheTextureProcessingCallbackE) extern uvria_PrepararCache uvria_cache_preparar;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_pCachedImagesE) extern uvria_ImagemCache *uvria_CXGSTextureCache_s_pCachedImages;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_pDummyTextureE) extern uvria_CXGSTexture *uvria_cache_reserva;
UVRIA_JOGO(_ZN16CXGSTextureCache22s_pCurrentAlphaTextureE) extern uvria_CXGSTexture *uvria_CXGSTextureCache_s_pCurrentAlphaTexture;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_fCurrentAlphaE) extern float uvria_CXGSTextureCache_s_fCurrentAlpha;
UVRIA_JOGO(_ZN16CXGSTextureCache17s_uFadeInPeriodMSE) extern uint32_t uvria_cache_ms_aparecer;
UVRIA_JOGO(_ZN16CXGSTextureCache15s_uUsedTexturesE) extern unsigned uvria_CXGSTextureCache_s_uUsedTextures;
UVRIA_JOGO(_ZN16CXGSTextureCache21s_uUsedMainHeapMemoryE) extern unsigned uvria_CXGSTextureCache_s_uUsedMainHeapMemory;
UVRIA_JOGO(_ZN16CXGSTextureCache20s_tTextureCacheMutexE) extern int uvria_CXGSTextureCache_s_tTextureCacheMutex;
UVRIA_JOGO(_ZN8CXGSTime14s_uFrameNumberE) extern uint32_t uvria_CXGSTime_s_uFrameNumber;
UVRIA_JOGO(_ZN8CXGSTime15s_uUnscaledTimeE) extern uint64_t uvria_tempo_bruto;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(_Z19XGSThread_LockMutexi) extern void uvria_XGSThread_LockMutex(int);
UVRIA_JOGO(_Z21XGSThread_UnlockMutexi) extern void uvria_XGSThread_UnlockMutex(int);
UVRIA_JOGO(_Z15XGSThread_Sleepi) extern void uvria_XGSThread_Sleep(int32_t periodo);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_OpcoesTextura *uvria_CXGSTexLoadOptions_cria(uvria_OpcoesTextura *este);
UVRIA_JOGO(_ZN11CXGSTexture24DetermineBestTextureFileEPKcPc) extern uvria_FormatoTextura *uvria_CXGSTexture_DetermineBestTextureFile(const char *nome, char *caminho);
UVRIA_JOGO(_ZNK11CXGSTexture11GetDataSizeEv) extern int uvria_CXGSTexture_GetDataSize(const uvria_CXGSTexture *este);
UVRIA_JOGO(_ZN18CXGSTextureManager13CreateTextureEPKcRK18CXGSTexLoadOptions) extern uvria_CXGSTexture *uvria_CXGSTextureManager_CreateTexture(uvria_GestorTexturas *este, const char *nome, const uvria_OpcoesTextura *opcoes);
UVRIA_JOGO(_ZN16CXGSTextureCache20ReleaseOldestTextureEb) extern bool uvria_CXGSTextureCache_ReleaseOldestTexture(bool forcado);
UVRIA_JOGO(_ZN16CXGSTextureCache14ReleaseTextureEj) extern void uvria_CXGSTextureCache_ReleaseTexture(unsigned qual);
UVRIA_JOGO(_ZN11CXGSTexture10LoadBufferEPKviRK18CXGSTexLoadOptionsP23TXGSTexture_FileHandlerb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadBuffer(const void *dados, int bytes, const uvria_OpcoesTextura *opcoes, const uvria_FormatoTextura *formato, bool local);
bool uvria_CXGSTextureCache_CheckForLoadCompletion(uvria_ImagemCache *imagem);
UVRIA_JOGO(_ZN16CXGSTextureCache17AsyncLoadCallbackEP14CXGSAsyncEventI22TXGSFileAsyncEventDataEPKS1_Pv) extern void uvria_CXGSTextureCache_AsyncLoadCallback(uvria_CXGSAsyncEvent_arquivo *evento, const uvria_TXGSFileAsyncEventData *dados, void *contexto);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataEC2E13EXGSEventTypebb) extern uvria_CXGSAsyncEvent_arquivo *uvria_CXGSAsyncEvent_arquivo_cria(uvria_CXGSAsyncEvent_arquivo *este, int32_t tipo, bool automatico, bool sinalizado);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataE11AddCallbackEPFvPS1_PKS0_PvES5_) extern void uvria_CXGSAsyncEvent_arquivo_AddCallback(uvria_CXGSAsyncEvent_arquivo *este, uvria_AvisoArquivo chamar, void *usuario);
UVRIA_JOGO(_ZN14CXGSAsyncEventI22TXGSFileAsyncEventDataED2Ev) extern uvria_CXGSAsyncEvent_arquivo *uvria_CXGSAsyncEvent_arquivo_destroi(uvria_CXGSAsyncEvent_arquivo *este);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_ArquivoCache *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);

static inline uint32_t agora_ms(void) { return (uint32_t)uvria_tempo_bruto / 1000; }

/* As imagens ficam em ordem de número. A busca pode olhar uma vaga além da última, como na original. */
static inline uvria_ImagemCache *acha(uint32_t id)
{
    const int32_t n = (int32_t)uvria_CXGSTextureCache_s_uUsedTextures;
    int32_t menor = 0, maior = n;
    while (menor <= maior) {
        const int32_t meio = (menor + maior) >> 1;
        uvria_ImagemCache *p = &uvria_CXGSTextureCache_s_pCachedImages[meio];
        if (p->id == id && meio < n) return p;
        if (p->id > id) maior = meio - 1;
        else menor = meio + 1;
    }
    return NULL;
}

/* Escolhe a textura que está aparecendo, abre a trava e devolve a mesma textura. */
static inline uvria_CXGSTexture *entrega(uvria_CXGSTexture *textura, float opacidade)
{
    uvria_CXGSTextureCache_s_fCurrentAlpha = opacidade;
    uvria_CXGSTextureCache_s_pCurrentAlphaTexture = textura;
    uvria_XGSThread_UnlockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
    return textura;
}
static inline uvria_CXGSTexture *entrega_reserva(void)
{
    uvria_CXGSTextureCache_s_pCurrentAlphaTexture = NULL;
    uvria_XGSThread_UnlockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
    return uvria_cache_reserva;
}

static inline uvria_CXGSTexture *entrega_guardada(uvria_ImagemCache *p, uint32_t id, bool espera)
{
    p->quadro = uvria_CXGSTime_s_uFrameNumber;
    if (!(p->marcas & UVRIA_CARREGANDO)) {
        const uint32_t passou = agora_ms() - p->inicio, periodo = uvria_cache_ms_aparecer;
        return entrega(p->textura, passou < periodo ? (float)passou / (float)periodo : 1.0f);
    }
    if (!espera) return uvria_CXGSTextureCache_CheckForLoadCompletion(p) ? entrega(acha(id)->textura, 0.0f) : entrega_reserva();
    while (!uvria_CXGSTextureCache_CheckForLoadCompletion(p)) {
        uvria_XGSThread_UnlockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
        uvria_XGSThread_Sleep(1);
        uvria_XGSThread_LockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
        if (!(p->marcas & UVRIA_CARREGANDO)) return entrega_reserva();
    }
    return entrega(acha(id)->textura, 1.0f);
}

/* Abre lugar na ordem certa. Ao empurrar, leva junto a vaga depois da última, como na original. */
static inline uint32_t poe_na_ordem(const uvria_ImagemCache *nova)
{
    const uint32_t n = uvria_CXGSTextureCache_s_uUsedTextures;
    uint32_t onde = 0;
    while (onde < n && nova->id >= uvria_CXGSTextureCache_s_pCachedImages[onde].id) onde++;
    uvria_CXGSTextureCache_s_uUsedTextures = n + 1;
    if (n) for (uint32_t i = n + 1; i > onde; i--) uvria_CXGSTextureCache_s_pCachedImages[i] = uvria_CXGSTextureCache_s_pCachedImages[i - 1];
    uvria_CXGSTextureCache_s_pCachedImages[onde] = *nova;
    return onde;
}

static inline void solta_ate_caber(void)
{
    if (uvria_CXGSTextureCache_s_uUsedMainHeapMemory <= uvria_cache_orcamento) return;
    for (uint32_t i = 0; i < uvria_CXGSTextureCache_s_uUsedTextures; i++)
        if (uvria_CXGSTextureCache_s_pCachedImages[i].marcas & UVRIA_CARREGANDO) uvria_CXGSTextureCache_CheckForLoadCompletion(&uvria_CXGSTextureCache_s_pCachedImages[i]);
    while (uvria_CXGSTextureCache_s_uUsedMainHeapMemory > uvria_cache_orcamento && uvria_CXGSTextureCache_ReleaseOldestTexture(false)) {}
}

static inline uvria_CXGSTexture *carrega_agora(uint32_t onde, const char *nome)
{
    uvria_ImagemCache *p = &uvria_CXGSTextureCache_s_pCachedImages[onde];
    uvria_XGSThread_UnlockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
    uvria_CXGSTexture *t = uvria_CXGSTextureManager_CreateTexture(uvria_XGS_pTex, nome, &p->opcoes);
    if (uvria_cache_preparar) uvria_cache_preparar(&t);
    uvria_XGSThread_LockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
    p->textura = t;
    if (!t) {
        uvria_CXGSTextureCache_ReleaseTexture(onde);
        return entrega_reserva();
    }
    const int32_t paleta = ((const uvria_TamanhoTextura_3 *)t)->bytes_paleta;
    p->bytes = (uint32_t)(paleta + uvria_CXGSTexture_GetDataSize(t)) + UVRIA_BYTES_DA_TEXTURA;
    uvria_CXGSTextureCache_s_uUsedMainHeapMemory += p->bytes;
    p->inicio -= uvria_cache_ms_aparecer;
    uvria_CXGSTextureCache_s_fCurrentAlpha = 1.0f;
    uvria_CXGSTextureCache_s_pCurrentAlphaTexture = p->textura;
    t = p->textura;
    solta_ate_caber();
    uvria_XGSThread_UnlockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
    return t;
}

/* Enquanto lê, "textura" guarda a memória do arquivo. */
static inline bool manda_ler(uvria_ImagemCache *p, uvria_ArquivoCache *arquivo, uint32_t id)
{
    if (!arquivo->vt->aberto(arquivo)) return false;
    const uint32_t bytes = (uint32_t)arquivo->vt->atributos(arquivo)->tamanho;
    uint8_t *lido = uvria_novo_vetor(bytes, 0, 0);
    if (!lido) return false;
    uvria_CXGSAsyncEvent_arquivo *evento = uvria_novo(sizeof *evento, 0, 0);
    uvria_CXGSAsyncEvent_arquivo_cria(evento, UVRIA_EVENTO_ARQUIVO, true, false);
    uvria_CXGSAsyncEvent_arquivo_AddCallback(evento, uvria_CXGSTextureCache_AsyncLoadCallback, (void *)(uintptr_t)id);
    p->textura = (uvria_CXGSTexture *)lido;
    p->arquivo = arquivo;
    p->bytes = bytes;
    if (arquivo->vt->ler_depois(arquivo, lido, 0, bytes, id, evento)) return true;
    uvria_apaga_vetor(lido);
    if (evento) {
        uvria_CXGSAsyncEvent_arquivo_destroi(evento);
        uvria_apaga(evento);
    }
    p->arquivo = NULL;
    p->textura = NULL;
    p->bytes = 0;
    return false;
}

static inline uvria_CXGSTexture *carrega_depois(uint32_t onde, const char *nome, uint32_t id)
{
    uvria_ImagemCache *p = &uvria_CXGSTextureCache_s_pCachedImages[onde];
    p->textura = NULL;
    p->bytes = 0;
    p->marcas |= UVRIA_CARREGANDO;
    uvria_ArquivoCache *arquivo = uvria_CXGSFileSystem_fopen(nome, "rb", 0);
    if (!arquivo || !manda_ler(p, arquivo, id)) {
        if (arquivo) arquivo->vt->destroi_e_apaga(arquivo);
        uvria_CXGSTextureCache_ReleaseTexture(onde);
    }
    solta_ate_caber();
    return entrega_reserva();
}

/* _ZN16CXGSTextureCache10GetTextureEPKcRK18CXGSTexLoadOptionsj @003a5b80
 * : trecho morto: a imagem que acabou de carregar sempre está na lista; se não estivesse, a original usaria um ponteiro nulo.
*/
uvria_CXGSTexture *uvria_CXGSTextureCache_GetTexture(const char *nome, const uvria_OpcoesTextura *opcoes, uint32_t marcas)
{
    char caminho[4096];
    uvria_XGSThread_LockMutex(uvria_CXGSTextureCache_s_tTextureCacheMutex);
    const uint32_t id = uvria_XGSHash(nome);
    uvria_ImagemCache *guardada = acha(id);
    if (guardada) return entrega_guardada(guardada, id, marcas & UVRIA_ESPERA_A_CARGA);
    if (uvria_CXGSTextureCache_s_uUsedTextures + 1 == uvria_cache_limite && !uvria_CXGSTextureCache_ReleaseOldestTexture(false)) return entrega_reserva();
    uvria_ImagemCache nova;
    uvria_CXGSTexLoadOptions_cria(&nova.opcoes);
    if (uvria_CXGSTexture_DetermineBestTextureFile(nome, caminho)) nome = caminho;
    nova.textura = NULL;
    nova.id = id;
    nova.bytes = 0;
    nova.inicio = agora_ms();
    nova.quadro = uvria_CXGSTime_s_uFrameNumber;
    nova.marcas = marcas;
    nova.opcoes = *opcoes;
    const uint32_t onde = poe_na_ordem(&nova);
    return marcas & UVRIA_ESPERA_A_CARGA ? carrega_agora(onde, nome) : carrega_depois(onde, nome, id);
}

static inline uint32_t vaga(const uvria_ImagemCache *imagem) { return (uint32_t)(imagem - uvria_CXGSTextureCache_s_pCachedImages); }

/* _ZN16CXGSTextureCache22CheckForLoadCompletionEP15CXGSCachedImage @003a66ac : a leitura acabou? Então monta a textura e abre espaço

 * uvria_CXGSTextureCache_s_uUsedMainHeapMemory=0..3000 uvria_cache_orcamento=0..3000 ret(uvria_CXGSTexture_GetDataSize)=0..2000 efeito(uvria_CXGSTextureCache_ReleaseOldestTexture)=uvria_CXGSTextureCache_s_uUsedMainHeapMemory:0..2000 */
bool uvria_CXGSTextureCache_CheckForLoadCompletion(uvria_ImagemCache *imagem)
{
    if (imagem->marcas & UVRIA_LEITURA_FALHOU) {
        uvria_CXGSTextureCache_ReleaseTexture(vaga(imagem));
        return false;
    }
    if (!(imagem->marcas & UVRIA_LEITURA_PRONTA)) return false;
    uvria_CXGSTexture *t = uvria_CXGSTexture_LoadBuffer(imagem->textura, (int)imagem->bytes, &imagem->opcoes, NULL, false);
    if (!t) {
        imagem->textura = NULL;             /* defeito da original: a memória do arquivo não é solta */
        uvria_CXGSTextureCache_ReleaseTexture(vaga(imagem));
        return false;
    }
    if (imagem->textura) uvria_apaga_vetor(imagem->textura);
    imagem->textura = t;
    const int32_t paleta = ((const uvria_TamanhoTextura_3 *)t)->bytes_paleta;
    imagem->bytes = (uint32_t)(paleta + uvria_CXGSTexture_GetDataSize(t)) + UVRIA_BYTES_DA_TEXTURA;
    uvria_CXGSTextureCache_s_uUsedMainHeapMemory += imagem->bytes;
    imagem->inicio = (uint32_t)(uvria_tempo_bruto / 1000);
    imagem->marcas &= ~(UVRIA_CARREGANDO | UVRIA_LEITURA_PRONTA);
    solta_ate_caber();
    return true;
}
