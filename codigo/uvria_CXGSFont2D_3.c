/* Fonte em textura: carga do arquivo .fnt, montagem dos desenhos das letras e escrita na tela. */
#include "uvria_CXGSFont2D_3.h"
#include "uvria_CXGSFile.h"
#define UVRIA_SEM_CENTRO (-999999.0f)
/* No arquivo, tudo em pixels da textura. A letra especial é igual e tem o nome no fim. */
typedef struct { int16_t pagina; uvria_letra letra; int16_t u, v, largura, altura, desloc_x, desloc_y, avanco, desconhecido_12; } uvria_LetraArquivo_3;
typedef struct { uvria_LetraArquivo_3 dados; uvria_letra nome[32]; } uvria_LetraEspecial_3;
typedef struct { uint32_t assinatura; uint8_t formato, versao; uint16_t bits; int32_t letras, paginas, especiais; } uvria_CabecalhoFonte_3;
typedef struct { uint32_t valor; } uvria_ExtraFonte_3;
typedef struct { float valor; } uvria_InversoPagina_3;
/* Tamanhos para a prova: sem letras especiais, a primeira memória pedida já é a dos desenhos. */
typedef struct { uvria_Glifo_3 itens[2]; } uvria_DoisGlifos_3;
typedef struct { uvria_Glifo_3 itens[3]; } uvria_TresGlifos_3;
typedef struct { uvria_InversoPagina_3 itens[2]; } uvria_DuasPaginas_3;
typedef struct { uvria_InversoPagina_3 itens[3]; } uvria_TresPaginas_3;
typedef struct { uvria_DoisGlifos_3 a; uvria_TresGlifos_3 b; uvria_DuasPaginas_3 c; uvria_TresPaginas_3 d; uvria_ExtraFonte_3 e; } uvria_TamanhosProva_3;
typedef struct { int32_t formato, formato_reserva; uint8_t desconhecido_08[24 + UVRIA_PONTEIROS(1)]; } uvria_OpcoesFonte_3;
typedef struct { float u, v, du, dv; } uvria_RecorteLetra_3;
typedef struct { const void *rtti[2]; uvria_Fonte_vt_3 funcoes; } uvria_TabelaFonte_3;
UVRIA_TAMANHO_FIXO(uvria_LetraArquivo_3, 0x14);
UVRIA_TAMANHO_FIXO(uvria_LetraEspecial_3, 0x54);
UVRIA_TAMANHO_FIXO(uvria_CabecalhoFonte_3, 0x14);
UVRIA_TAMANHO32(uvria_OpcoesFonte_3, 0x20);
UVRIA_JOGO(_ZTV10CXGSFont2D) extern const uvria_TabelaFonte_3 uvria_vt_CXGSFont2D;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas *uvria_XGS_pTex;
UVRIA_JOGO(XGS2D_iMatLib) extern int32_t uvria_XGS2D_iMatLib;
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino, const uvria_letra *origem);
UVRIA_JOGO(_ZN12CXGSFontBaseC2Ev) extern uvria_Fonte_3 *uvria_CXGSFontBase_cria(uvria_Fonte_3 *este);
UVRIA_JOGO(_ZN12CXGSFontBase13PrepareStringEP10TXGSStringff13EFontWrapTypeffPKw) extern void uvria_CXGSFontBase_PrepareString(uvria_Fonte_3 *este, uvria_Texto_3 *texto, float x, float y, int32_t quebra, float largura, float altura, const uvria_LetraTexto_3 *letras);
UVRIA_JOGO(_ZNK10CXGSFont2D11CalcUOffsetEPK10TXGSString) extern float uvria_CXGSFont2D_CalcUOffset(uvria_Fonte_3 *este, const uvria_Texto_3 *texto);
UVRIA_JOGO(_Z14XGS2D_EndBatchv) extern void uvria_XGS2D_EndBatch(void);
UVRIA_JOGO(_Z16XGS2D_BeginBatchv) extern void uvria_XGS2D_BeginBatch(void);
UVRIA_JOGO(_Z18XGS2D_SetMatLibMtli) extern void uvria_XGS2D_SetMatLibMtl(int);
UVRIA_JOGO(_Z16XGS2D_SetTextureP11CXGSTextureP16CXGS2D_TextureUVt) extern void uvria_XGS2D_SetTexture_uv(uvria_PaginaFonte_3 *textura, const uvria_RecorteLetra_3 *recorte, uint16_t opcoes);
UVRIA_JOGO(_Z23XGS2D_DrawTexturedRect4ffffjjjjfff) extern void uvria_XGS2D_DrawTexturedRect4(float x, float y, float w, float h, uint32_t a, uint32_t b, uint32_t c, uint32_t d, float angulo, float px, float py);
UVRIA_JOGO(_Z22XGS2D_DrawTexturedRectffffjfff) extern void uvria_XGS2D_DrawTexturedRect(float x, float y, float largura, float altura, uint32_t cor, float angulo, float cx, float cy);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
/* Só para a prova: o arquivo que ela inventa fica pendurado aqui, para as dicas acharem as leituras dele. O código não usa. */
typedef struct { uvria_CXGSFile *lista; } uvria_ArquivoDaProva_3;
UVRIA_JOGO(g_pXGSFileSystemPKG) extern uvria_ArquivoDaProva_3 uvria_g_pXGSFileSystemPKG;
UVRIA_JOGO(_Z18_LetterCompareFuncPKvS0_) extern int32_t uvria_LetterCompareFunc(const void *a, const void *b);
UVRIA_JOGO(qsort) extern void uvria_qsort(void *lista, uint32_t quantos, uint32_t bytes, int32_t (*compara)(const void *, const void *));
UVRIA_JOGO(_ZN18CXGSTextureManager13CreateTextureEPKcRK18CXGSTexLoadOptions) extern uvria_PaginaFonte_3 *uvria_CXGSTextureManager_CreateTexture(uvria_GestorTexturas *este, const char *nome, const uvria_OpcoesFonte_3 *opcoes);
UVRIA_JOGO(_ZN11CXGSTextureD2Ev) extern uvria_PaginaFonte_3 *uvria_CXGSTexture_destroi(uvria_PaginaFonte_3 *);
UVRIA_JOGO(_Z13XGSFont_Resetv) extern void uvria_XGSFont_Reset(void);
uvria_Fonte_3 *uvria_CXGSFont2D_cria(uvria_Fonte_3 *este, int32_t tamanho, const uvria_PtrKerning_3 *kerning, int32_t paginas, int32_t total_letras, int32_t total_especiais, uvria_LetraArquivo_3 *letras, uvria_LetraEspecial_3 *especiais, uvria_PtrPagina_3 *texturas, uint32_t bits, bool tem_material, float escala_especiais, int32_t entrelinha);

static inline uint32_t bytes_de(uint32_t quantos, uint32_t tamanho)
{
    uint64_t bytes = (uint64_t)quantos * tamanho;
    return bytes > UINT32_MAX ? UINT32_MAX : (uint32_t)bytes;
}

static inline void troca_material(int32_t material)
{
    uvria_XGS2D_EndBatch();
    uvria_XGS2D_BeginBatch();
    uvria_XGS2D_SetMatLibMtl(material);
}

/* _ZN10CXGSFont2D11PrintStringEP10TXGSStringff13EFontWrapTypefffffPKw @00396190
 * : defeito da original: depois da primeira letra especial, as comuns ficam sem o material e sem o deslocamento da textura.
*/
void uvria_CXGSFont2D_PrintString(uvria_Fonte_3 *este, uvria_Texto_3 *texto, float x, float y, int32_t quebra, float largura, float altura, float angulo, float centro_x, float centro_y, const uvria_LetraTexto_3 *letras)
{
    uvria_CXGSFontBase_PrepareString(este, texto, x, y, quebra, largura, altura, letras);
    int32_t material = uvria_XGS2D_iMatLib;
    float desloc_u = uvria_CXGSFont2D_CalcUOffset(este, texto);
    bool com_material = este->tem_material;
    if (com_material && uvria_XGS2D_iMatLib != texto->material) troca_material(texto->material);
    for (int pagina = 0; pagina < este->paginas; pagina++) {
        for (int i = 0; i < UVRIA_MAX_LETRAS; i++) {
            const uvria_LugarLetra_3 *lugar = &texto->letras[i];
            const uvria_Glifo_3 *g = lugar->glifo;
            if (!g) break;
            if (g->pagina != pagina) continue;
            if (g->especial && com_material) {
                if (uvria_XGS2D_iMatLib != material) troca_material(material);
                com_material = false;
                desloc_u = 0.0f;
            }
            uint32_t cor = texto->cor, cor_baixo = texto->cor_baixo;
            if (g->especial) {
                /* A especial já tem as próprias cores: da cor do texto só vale a transparência. */
                cor |= 0xffffff;
                if (cor_baixo) cor_baixo |= 0xffffff;
            }
            uvria_RecorteLetra_3 recorte = {desloc_u + g->u, g->v, g->du, g->dv};
            uvria_XGS2D_SetTexture_uv(este->texturas[g->pagina].item, &recorte, 1);
            float px = lugar->x + g->desloc_x * texto->escala_x, py = lugar->y + g->desloc_y * texto->escala_y;
            float w = texto->escala_x * (g->largura - g->desloc_x), h = texto->escala_y * g->altura;
            if (angulo != 0.0f) uvria_XGS2D_DrawTexturedRect(px, py, w, h, cor, angulo, centro_x, centro_y);
            else if (cor_baixo) uvria_XGS2D_DrawTexturedRect4(px, py, w, h, cor, cor, cor_baixo, cor_baixo, 0.0f, UVRIA_SEM_CENTRO, UVRIA_SEM_CENTRO);
            else uvria_XGS2D_DrawTexturedRect(px, py, w, h, cor, 0.0f, UVRIA_SEM_CENTRO, UVRIA_SEM_CENTRO);
        }
    }
    if (uvria_XGS2D_iMatLib != material && com_material) troca_material(material);
}

/* _ZN10CXGSFont2DC2EiPPFiwwEiiiP7TLetterP6TGlyphPP11CXGSTexturejbfi @00395a84
 * : defeito da original: sem as letras 'i', 'I' e '1' ela lê a largura do espaço antes do começo da lista.
*/
uvria_Fonte_3 *uvria_CXGSFont2D_cria(uvria_Fonte_3 *este, int32_t tamanho, const uvria_PtrKerning_3 *kerning, int32_t paginas, int32_t total_letras, int32_t total_especiais, uvria_LetraArquivo_3 *letras, uvria_LetraEspecial_3 *especiais, uvria_PtrPagina_3 *texturas, uint32_t bits, bool tem_material, float escala_especiais, int32_t entrelinha)
{
    const uvria_TamanhosProva_3 *tamanhos_da_prova = NULL;    /* só para a prova achar os tipos */
    (void)tamanhos_da_prova;
    uvria_CXGSFontBase_cria(este);
    este->vt = &uvria_vt_CXGSFont2D.funcoes;
    este->kerning = kerning;
    if (total_especiais > 0) este->nomes = uvria_novo_vetor(bytes_de((uint32_t)total_especiais, sizeof *este->nomes), 0, 0);
    int32_t total = total_especiais + total_letras;
    este->total = total;
    este->glifos = uvria_novo_vetor(bytes_de((uint32_t)total, sizeof *este->glifos), 0, 0);
    este->especiais = total_especiais;
    este->tamanho = (float)tamanho;
    este->paginas = paginas;
    este->texturas = texturas;
    este->tem_material = tem_material;

    uvria_InversoPagina_3 *por_largura = uvria_novo_vetor(bytes_de((uint32_t)paginas, sizeof *por_largura), 0, 0);
    uvria_InversoPagina_3 *por_altura = uvria_novo_vetor(bytes_de((uint32_t)paginas, sizeof *por_altura), 0, 0);
    for (int i = 0; i < paginas; i++) {
        por_largura[i].valor = 1.0f / (float)este->texturas[i].item->largura_total;
        por_altura[i].valor = 1.0f / (float)este->texturas[i].item->altura_total;
    }

    int32_t maior = 0;
    if (total > 0) {
        float k = 1.0f / (float)(int32_t)(1u << (bits & 31)), mais_alta = 0.0f;
        for (int i = 0; i < total; i++) {
            uvria_Glifo_3 *g = &este->glifos[i];
            const uvria_LetraArquivo_3 *l;
            g->especial = i >= total_letras;
            if (g->especial) {
                const uvria_LetraEspecial_3 *e = &especiais[i - total_letras];
                uvria_letra *nome = uvria_novo_vetor(bytes_de((uint32_t)uvria_xstrlen(e->nome) + 1u, sizeof *nome), 0, 0);
                este->nomes[i - total_letras].texto = nome;
                uvria_xstrcpy(nome, e->nome);
                l = &e->dados;
            } else {
                l = &letras[i];
            }
            g->desloc_x = k * (float)l->desloc_x;
            g->desloc_y = k * (float)l->desloc_y;
            g->altura = k * (float)l->altura;
            g->u = k * ((float)l->u * por_largura[l->pagina].valor);
            g->v = k * ((float)l->v * por_altura[l->pagina].valor);
            g->du = k * ((float)l->largura * por_largura[l->pagina].valor);
            g->dv = k * ((float)l->altura * por_altura[l->pagina].valor);
            g->pagina = (uint16_t)l->pagina;
            g->largura = k * (float)(l->largura + l->desloc_x);
            g->avanco = k * (float)l->avanco;
            g->letra = l->letra;
            if (g->especial) {
                g->largura *= escala_especiais;
                g->avanco *= escala_especiais;
                g->altura *= escala_especiais;
            }
            float alta = g->altura + g->desloc_y;
            mais_alta = mais_alta > alta ? mais_alta : alta;
        }
        maior = (int32_t)(mais_alta + 0.5f);
    }
    este->entrelinha = entrelinha != -1 ? entrelinha : maior;
    if (letras) uvria_apaga_vetor(letras);
    if (especiais) uvria_apaga_vetor(especiais);
    if (por_largura) uvria_apaga_vetor(por_largura);
    if (por_altura) uvria_apaga_vetor(por_altura);

    int32_t indice = este->vt->achar(este, 'i');
    if (indice == -1) indice = este->vt->achar(este, 'I');
    if (indice == -1) indice = este->vt->achar(este, '1');
    este->espaco = (int32_t)este->glifos[indice].avanco;
    este->substituto = este->vt->achar(este, '*');
    if (este->substituto == -1) este->substituto = este->vt->achar(este, '#');
    if (este->substituto == -1) este->substituto = este->vt->achar(este, '?');
    if (este->substituto == -1) {
        indice = este->vt->achar(este, 0);
        este->substituto = indice == -1 ? 0 : indice;
    }
    este->tem_exclamacao = este->vt->achar(este, 0xa1) != -1;
    este->tem_interrogacao = este->vt->achar(este, 0xbf) != -1;
    este->desconhecido_14 = 1;
    return este;
}

static inline void solta(void *memoria)
{
    if (memoria) uvria_apaga_vetor(memoria);
}

/* _ZN10CXGSFont2D7NewFontEiPKciPPFiwwEPP12CXGSFontBaseRK18CXGSTexLoadOptions @003953fc
 * : devolve 0 se deu certo; 1 textura, 3 arquivo não abriu, 5 cabeçalho, 11 leitura.
*/
int32_t uvria_CXGSFont2D_NewFont(int32_t sem_uso, const char *nome, int32_t tamanho, const uvria_PtrKerning_3 *kerning, uvria_Fonte_3 **saida, const uvria_OpcoesFonte_3 *opcoes)
{
    const uvria_TamanhosProva_3 *tamanhos_da_prova = NULL;    /* só para a prova achar os tipos */
    (void)tamanhos_da_prova;
    (void)sem_uso;
    char caminho[4096];
    strcpy(caminho, nome);
    strcat(caminho, ".fnt");
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen(caminho, "rb", 0);
    if (!arquivo) return 3;
    if (!arquivo->vt->aberto(arquivo)) {
        arquivo->vt->destroi_e_apaga(arquivo);
        return 3;
    }
    uvria_CabecalhoFonte_3 c;
    if (arquivo->vt->Read(arquivo, &c, sizeof c) != sizeof c) {
        arquivo->vt->destroi_e_apaga(arquivo);
        return 11;
    }
    float escala = 1.0f;
    int32_t entrelinha = -1;
    if (c.assinatura != 0x46534758 || c.formato != 1 || c.versao >= 3
        || (c.versao >= 1 && arquivo->vt->Read(arquivo, &escala, sizeof escala) != sizeof escala)
        || (c.versao >= 2 && arquivo->vt->Read(arquivo, &entrelinha, sizeof entrelinha) != sizeof entrelinha)
        || c.paginas + c.letras <= 0 || c.paginas <= 0) {
        arquivo->vt->destroi_e_apaga(arquivo);
        return 5;
    }

    uvria_LetraArquivo_3 *letras = uvria_novo_vetor(bytes_de((uint32_t)c.letras, sizeof *letras), 0, 0);
    uvria_LetraEspecial_3 *especiais = uvria_novo_vetor(bytes_de((uint32_t)c.especiais, sizeof *especiais), 0, 0);
    uint32_t bytes = (uint32_t)c.letras * (uint32_t)sizeof *letras;
    if (arquivo->vt->Read(arquivo, letras, bytes) != bytes) {
        arquivo->vt->destroi_e_apaga(arquivo);
        solta(letras);
        solta(especiais);
        return 11;
    }
    bytes = (uint32_t)c.especiais * (uint32_t)sizeof *especiais;
    int64_t lidos = arquivo->vt->Read(arquivo, especiais, bytes);
    arquivo->vt->destroi_e_apaga(arquivo);
    if (lidos != bytes) {
        solta(letras);
        solta(especiais);
        return 11;
    }
    for (int i = 0; i < c.especiais; i++) uvria_xstrlen(especiais[i].nome);
    uvria_qsort(letras, (uint32_t)c.letras, sizeof *letras, uvria_LetterCompareFunc);
    uvria_qsort(especiais, (uint32_t)c.especiais, sizeof *especiais, uvria_LetterCompareFunc);

    uvria_PtrPagina_3 *texturas = uvria_novo_vetor(bytes_de((uint32_t)c.paginas, sizeof *texturas), 0, 0);
    for (int i = 0; i < c.paginas; i++) texturas[i].item = NULL;
    /* As páginas antes da primeira letra especial têm só letras comuns. */
    int32_t so_comuns = c.paginas;
    for (int i = 0; i < c.especiais; i++)
        if (so_comuns > especiais[i].dados.pagina) so_comuns = especiais[i].dados.pagina;
    bool faltou = false;
    for (int i = 0; i < c.paginas; i++) {
        sprintf(caminho, "%s_%.2i.", nome, i);
        uvria_OpcoesFonte_3 usadas = *opcoes;
        if (i < so_comuns && c.bits >> 8) usadas.formato = usadas.formato_reserva = 12;
        texturas[i].item = uvria_CXGSTextureManager_CreateTexture(uvria_XGS_pTex, caminho, &usadas);
        faltou |= !texturas[i].item;
    }
    if (faltou) {
        for (int i = 0; i < c.paginas; i++)
            if (texturas[i].item) {
                uvria_CXGSTexture_destroi(texturas[i].item);
                uvria_apaga(texturas[i].item);
                texturas[i].item = NULL;
            }
        uvria_apaga_vetor(texturas);
        solta(letras);
        solta(especiais);
        return 1;
    }
    uvria_Fonte_3 *fonte = uvria_novo(sizeof *fonte, 0, 0);
    uvria_CXGSFont2D_cria(fonte, tamanho, kerning, c.paginas, c.letras, c.especiais, letras, especiais, texturas, (uint8_t)c.bits, c.bits > 0xff, escala, entrelinha);
    *saida = fonte;
    uvria_XGSFont_Reset();
    return 0;
}
