#include "uvria_CXGSFileIterator_PAK.h"
#define UVRIA_ASSINATURA_PAK 0x58504b00u
typedef struct { uint32_t total_pastas, total_arquivos, bytes_nomes; } uvria_ContagensPAK_3;
typedef struct { uint32_t valor; } uvria_AssinaturaPAK_3;
typedef struct { uvria_AssinaturaPAK_3 assinatura; uvria_ContagensPAK_3 contagem; } uvria_CabecalhoPAK_3;
/* Como a pasta e o arquivo estão no disco: posições em bytes ou números de ordem, em vez de ponteiros. */
typedef struct { uint32_t nome, arquivos, pastas, primeiro_arquivo, primeira_pasta; } uvria_PastaDisco_3;
typedef struct { uint32_t nome, tamanho, desconhecido_08, marcas, instante, comprimido; } uvria_ArquivoDisco_3;
typedef struct { int32_t cabecalho, pasta, arquivo; } uvria_TamanhosPAK_3;
typedef struct { uvria_CXGSFile base; int32_t erro; } uvria_ArquivoErro_3;
typedef struct {
    const void *vt;
    void *aviso;
    uvria_CXGSFile *hospedeiro;
    uvria_CabecalhoPAK_3 cabecalho;
    uvria_DiretorioPAK *pastas;
    uvria_EntradaPAK *arquivos;
    char *nomes;
} uvria_SistemaPAK_3;
UVRIA_LAYOUT32(uvria_SistemaPAK_3, cabecalho, 0xc);
UVRIA_LAYOUT32(uvria_SistemaPAK_3, pastas, 0x1c);
UVRIA_TAMANHO_FIXO(uvria_PastaDisco_3, 20);
UVRIA_TAMANHO_FIXO(uvria_ArquivoDisco_3, 24);
UVRIA_JOGO(_ZN18CXGSFileSystem_PAK25ms_tStructSizesForVersionE) extern const uvria_TamanhosPAK_3 uvria_CXGSFileSystem_PAK_ms_tStructSizesForVersion[1];
UVRIA_JOGO(_Z18EndianSwitchDWordsPii) extern void uvria_EndianSwitchDWords(uint32_t *dados, int32_t quantidade);
UVRIA_JOGO(_Z18EndianSwitchWorkerPvS_PKciPS1_) extern void uvria_EndianSwitchWorker(void *dados, void *seguinte, const char *formato, int32_t repeticoes, const char **resto);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

static inline uint32_t bytes_de(uint32_t quantos, uint32_t tamanho)
{
    uint64_t bytes = (uint64_t)quantos * tamanho;
    return bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes;
}

static inline void solta(uvria_SistemaPAK_3 *este)
{
    if (este->pastas) uvria_apaga_vetor(este->pastas);
    este->pastas = NULL;
    if (este->arquivos) uvria_apaga_vetor(este->arquivos);
    este->arquivos = NULL;
    if (este->nomes) uvria_apaga_vetor(este->nomes);
    este->nomes = NULL;
}

static inline bool falhou(int64_t lidos, int64_t bytes) { return lidos < 0 || lidos != bytes; }

/* _ZN18CXGSFileSystem_PAK10InitialiseEP8CXGSFile13EXGSMemHeapID @0039f7ac
 * : defeito da original: num pacote de ordem trocada, a troca dos bytes de cada pasta e de cada arquivo é feita no lugar
 * : de destino, antes de copiar para lá o que foi lido, e por isso não adianta.
 * : com --casos 2000 a prova passa por 100% dela; com o número de casos padrão, por 99%.
*/
int32_t uvria_CXGSFileSystem_PAK_Initialise(uvria_SistemaPAK_3 *este, uvria_CXGSFile *arquivo, int32_t heap)
{
    if (!arquivo || !arquivo->vt->aberto(arquivo)) return 14;
    int64_t posicao = arquivo->vt->buscar(arquivo, 0, 0);
    if (posicao < 0) return ((uvria_ArquivoErro_3 *)arquivo)->erro;
    if (posicao != 0) return 20;

    uvria_CabecalhoPAK_3 *c = &este->cabecalho;
    *c = (uvria_CabecalhoPAK_3){{0}, {0, 0, 0}};
    int64_t lidos = arquivo->vt->Read(arquivo, &c->assinatura, sizeof c->assinatura);
    if (lidos < 0) return ((uvria_ArquivoErro_3 *)arquivo)->erro;
    if (lidos != 4) return 5;
    /* O byte de baixo é a versão, e só a versão 0 passa. */
    bool trocada = (c->assinatura.valor & 0xffffff00u) != UVRIA_ASSINATURA_PAK;
    if (trocada) uvria_EndianSwitchDWords(&c->assinatura.valor, 1);
    if (c->assinatura.valor != UVRIA_ASSINATURA_PAK) return 5;
    if (trocada) uvria_EndianSwitchDWords(&c->assinatura.valor, 1);
    lidos = arquivo->vt->Read(arquivo, &c->contagem, sizeof c->contagem);
    if (lidos < 0) return ((uvria_ArquivoErro_3 *)arquivo)->erro;
    if (lidos != 12) return 5;
    if (trocada) uvria_EndianSwitchWorker(c, c + 1, "4i", 1, NULL);
    if (!c->contagem.total_pastas || !c->contagem.total_arquivos || !c->contagem.bytes_nomes) return 5;

    este->pastas = uvria_novo_vetor(bytes_de(c->contagem.total_pastas, sizeof *este->pastas), heap, 0);
    este->arquivos = uvria_novo_vetor(bytes_de(c->contagem.total_arquivos, sizeof *este->arquivos), heap, 0);
    este->nomes = uvria_novo_vetor(c->contagem.bytes_nomes, heap, 0);
    if (!este->pastas || !este->nomes || !este->arquivos) {
        solta(este);
        return 12;
    }

    int32_t bytes = uvria_CXGSFileSystem_PAK_ms_tStructSizesForVersion[(uint8_t)c->assinatura.valor].pasta;
    for (uint32_t i = 0; i < c->contagem.total_pastas; i++) {
        uvria_PastaDisco_3 lida;
        lidos = arquivo->vt->Read(arquivo, &lida, bytes);
        if (falhou(lidos, bytes)) goto erro;
        uvria_DiretorioPAK *p = &este->pastas[i];
        if (trocada) uvria_EndianSwitchWorker(p, p + 1, "n2i2n", 1, NULL);
        p->nome = i ? este->nomes + lida.nome : NULL;
        p->arquivos = (int)lida.arquivos;
        p->pastas = (int)lida.pastas;
        p->entradas = lida.arquivos ? este->arquivos + lida.primeiro_arquivo : NULL;
        p->diretorios = lida.pastas ? este->pastas + lida.primeira_pasta : NULL;
    }
    bytes = uvria_CXGSFileSystem_PAK_ms_tStructSizesForVersion[(uint8_t)c->assinatura.valor].arquivo;
    for (uint32_t i = 0; i < c->contagem.total_arquivos; i++) {
        uvria_ArquivoDisco_3 lido;
        lidos = arquivo->vt->Read(arquivo, &lido, bytes);
        if (falhou(lidos, bytes)) goto erro;
        uvria_EntradaPAK *e = &este->arquivos[i];
        if (trocada) uvria_EndianSwitchWorker(e, e + 1, "n5i", 1, NULL);
        *e = (uvria_EntradaPAK){este->nomes + lido.nome, lido.tamanho, lido.desconhecido_08, lido.marcas, lido.instante, lido.comprimido};
    }
    lidos = arquivo->vt->Read(arquivo, este->nomes, c->contagem.bytes_nomes);
    if (falhou(lidos, c->contagem.bytes_nomes)) goto erro;
    este->hospedeiro = arquivo;
    return 0;
erro:
    solta(este);
    return lidos < 0 ? ((uvria_ArquivoErro_3 *)arquivo)->erro : 5;
}
