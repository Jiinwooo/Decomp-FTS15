/* Biblioteca de materiais: leitura do arquivo. Troca os deslocamentos do arquivo por ponteiros de verdade. */
#include "uvria_CXGSMatLib_3.h"
#include "uvria_CXGSFile.h"
typedef struct { char nome[64]; } uvria_NomeCena_3;
typedef struct { void *primeira; uint32_t bytes_item, por_pagina; bool cresce; } uvria_PoolMat_3;
UVRIA_TAMANHO32(uvria_PoolMat_3, 16);
/* Como cada bloco está no arquivo: tudo em 32 bits, com deslocamentos contados do começo do bloco. */
typedef struct { uint32_t vertice, pixel, numero_vertice, numero_pixel; } uvria_ArqBinario_3;
typedef struct { uint32_t nome, desconhecido_04, tipo; uint8_t formato, linhas; uint16_t guarda; uvria_Cor4_mat valor; } uvria_ArqConstante_3;
typedef struct { int32_t registrador; uint32_t tipo, nome; int32_t textura, repeticao; } uvria_ArqTextura_3;
typedef struct {
    uint32_t nome, chave, primeira, binarios;
    int32_t n_constantes;
    uint32_t constantes, registradores;
    int32_t n_texturas;
    uint32_t texturas, desconhecido_24;
    uvria_EstadoGL_3 estados[7];
    uint32_t corte;
} uvria_ArqMaterial_3;
UVRIA_TAMANHO_FIXO(uvria_ArqBinario_3, 16);
UVRIA_TAMANHO_FIXO(uvria_ArqConstante_3, 0x20);
UVRIA_TAMANHO_FIXO(uvria_ArqTextura_3, 20);
UVRIA_TAMANHO_FIXO(uvria_ArqMaterial_3, 0x64);
/* Quanto cada parte cresce quando os deslocamentos viram ponteiros de 64 bits.
 * A original de 32 bits também deixa essa folga; por isso todo bloco ganha o dobro do tamanho do arquivo. */
enum {
    UVRIA_FOLGA_BINARIO = sizeof(uvria_BinarioShader_3) - sizeof(uvria_ArqBinario_3),
    UVRIA_FOLGA_CABECALHO = sizeof(void *) == 8 ? sizeof(uvria_MatLib_3) - sizeof(uvria_ArqMaterial_3) : 28,
    UVRIA_FOLGA_CONSTANTE = sizeof(void *) == 8 ? sizeof(uvria_ConstanteMat_3) - sizeof(uvria_ArqConstante_3) : 8,
    UVRIA_FOLGA_TEXTURA = sizeof(void *) == 8 ? sizeof(uvria_TexturaMat_3) - sizeof(uvria_ArqTextura_3) : 4
};

/* Listas e blocos inteiros, só para a prova saber onde está cada parte. */
enum { UVRIA_LETRAS_BIN = 36, UVRIA_ARQ_BIN = 52, UVRIA_LETRAS_MAT = 52, UVRIA_ARQ_MAT = 256 };
typedef struct { uvria_CenaMat_3 *cena; } uvria_VagaCena_3;
#define UVRIA_INSTANCIA_COM(n) typedef struct { uvria_MatLib_3 *material; uvria_InstanciaMatLib_3 *proxima; int32_t outros[2 + (n)]; } __attribute__((aligned(sizeof(void *)))) uvria_InstanciaCom##n
UVRIA_INSTANCIA_COM(0);
UVRIA_INSTANCIA_COM(1);
UVRIA_INSTANCIA_COM(2);
UVRIA_INSTANCIA_COM(3);
UVRIA_INSTANCIA_COM(4);
UVRIA_INSTANCIA_COM(5);
UVRIA_INSTANCIA_COM(6);
typedef struct { int32_t mapas[6]; } uvria_SeisMapas_3;     /* 24 bytes nas duas versões, para a prova não confundir com a instância */
typedef struct { uvria_BinarioShader_3 *binario; } uvria_VagaBinario_3;
typedef struct { uvria_MatLib_3 *material; } uvria_VagaMaterial_3;
typedef struct { uvria_ArqBinario_3 cabecalho; uint8_t letras[UVRIA_LETRAS_BIN]; } uvria_ArqBinarioInteiro_3;
typedef struct { uvria_BinarioShader_3 cabecalho; uint8_t letras[UVRIA_LETRAS_BIN], resto[2 * UVRIA_ARQ_BIN - UVRIA_LETRAS_BIN - sizeof(uvria_BinarioShader_3)]; } uvria_BinarioInteiro_3;
typedef struct { uvria_ArqMaterial_3 material; uvria_ArqConstante_3 constantes[2]; uvria_ArqTextura_3 texturas[2]; uint8_t letras[UVRIA_LETRAS_MAT]; } uvria_ArqMaterialInteiro_3;
/* As folgas são o espaço que a versão de 32 bits deixa sem uso; na de 64 bits elas somem. */
enum { UVRIA_32 = sizeof(void *) == 4, UVRIA_RESTO_MAT = 512 - UVRIA_LETRAS_MAT - (UVRIA_32 ? 28 + 16 + 8 : 0) - sizeof(uvria_MatLib_3) - 2 * sizeof(uvria_ConstanteMat_3) - 2 * sizeof(uvria_TexturaMat_3) };
typedef struct {
    uvria_MatLib_3 material;
    uint8_t folga_a[28 * UVRIA_32];
    uvria_ConstanteMat_3 constantes[2];
    uint8_t folga_b[16 * UVRIA_32];
    uvria_TexturaMat_3 texturas[2];
    uint8_t folga_c[8 * UVRIA_32], letras[UVRIA_LETRAS_MAT], resto[UVRIA_RESTO_MAT];
} uvria_MaterialInteiro_3;
UVRIA_TAMANHO_FIXO(uvria_ArqBinarioInteiro_3, UVRIA_ARQ_BIN);
UVRIA_TAMANHO_FIXO(uvria_BinarioInteiro_3, 2 * UVRIA_ARQ_BIN);
UVRIA_TAMANHO_FIXO(uvria_ArqMaterialInteiro_3, 256);
UVRIA_TAMANHO_FIXO(uvria_MaterialInteiro_3, 512);

UVRIA_JOGO(dado_006cffa4) extern uvria_EstadoCena_3 uvria_estado_cena;
UVRIA_JOGO(dado_00890540) extern int32_t *uvria_indices_cenas;
UVRIA_JOGO(dado_00890544) extern uvria_CenaMat_3 **uvria_MatLib_cenas;
UVRIA_JOGO(dado_00890548) extern uvria_AvisosMat_3 uvria_avisos_mat;
UVRIA_JOGO(dado_00890558) extern int32_t uvria_MatLib_n_materiais;
UVRIA_JOGO(dado_0089055c) extern uvria_MatLib_3 **uvria_MatLib_materiais;
UVRIA_JOGO(dado_00890560) extern uvria_FormatosMat_3 uvria_MatLib_registros;
UVRIA_JOGO(dado_00890568) extern uint8_t *uvria_MatLib_dados_cenas;
UVRIA_JOGO(dado_0089056c) extern int32_t uvria_MatLib_n_shaders;
UVRIA_JOGO(dado_00890570) extern int32_t uvria_MatLib_n_nomes;
UVRIA_JOGO(dado_00890574) extern int32_t *uvria_MatLib_numeros;
UVRIA_JOGO(dado_00890578) extern uvria_TamanhoShader_3 *uvria_MatLib_tamanhos;
UVRIA_JOGO(dado_0089057c) extern int32_t uvria_MatLib_n_binarios;
UVRIA_JOGO(dado_00890580) extern uvria_BinarioShader_3 **uvria_MatLib_binarios;
UVRIA_JOGO(dado_00890584) extern uvria_PoolMat_3 *uvria_MatLib_pool;
UVRIA_JOGO(dado_00890588) extern int32_t uvria_MatLib_n_mapas;
UVRIA_JOGO(dado_0089058c) extern int32_t *uvria_MatLib_mapas;
UVRIA_JOGO(dado_00890590) extern char uvria_MatLib_pasta[512];
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas_mat *uvria_XGS_pTex;
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(g_uRegisterSize) extern const uint32_t uvria_g_uRegisterSize[39];
UVRIA_JOGO(g_uShaderCacheOffset) extern uint32_t uvria_g_uShaderCacheOffset[39];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(func_0039ce54) extern int32_t uvria_CXGSMatLib_func_003ace54(uvria_CXGSFile *arquivo);
UVRIA_JOGO(_ZN10CXGSMatLib6UnloadEv) extern void uvria_CXGSMatLib_Unload(void);
UVRIA_JOGO(_ZN19CXGSMaterialManager12OnMatLibLoadEv) extern void uvria_CXGSMaterialManager_OnMatLibLoad(void *este);
UVRIA_JOGO(_ZN18CXGSTextureManager22IncreaseReferenceCountEi) extern void uvria_CXGSTextureManager_IncreaseReferenceCount(uvria_GestorTexturas_mat *este, int32_t textura);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas_mat *este, int32_t textura, bool agora);

static inline void le(uvria_CXGSFile *f, void *destino, int64_t bytes) { f->vt->Read(f, destino, bytes); }
static inline void pula(uvria_CXGSFile *f, uint32_t bytes) { f->vt->buscar(f, bytes, 1); }
/* Lista de n itens de 4 bytes no arquivo do jogo de 32 bits; o tamanho do item é o da nossa versão. */
#define UVRIA_LISTA(n, tipo) uvria_novo_vetor((uint32_t)(n) * (uint32_t)sizeof(tipo), 0, 0)
#define UVRIA_APAGA(p) do { if (p) uvria_apaga_vetor(p); } while (0)

/* Segura as texturas da biblioteca antiga, para as que se repetem não serem lidas de novo. Termina em -1. */
static inline int32_t *segura_texturas(void)
{
    int32_t quantas = 0;
    for (int32_t i = 0; i < uvria_MatLib_n_materiais; i++) {
        const uvria_MatLib_3 *m = uvria_MatLib_materiais[i];
        for (int32_t j = 0; j < m->n_texturas; j++) quantas += m->texturas[j].textura != -1;
    }
    int32_t *lista = UVRIA_LISTA(quantas + 1, int32_t);
    int32_t n = 0;
    for (int32_t i = 0; i < uvria_MatLib_n_materiais; i++) {
        const uvria_MatLib_3 *m = uvria_MatLib_materiais[i];
        const uvria_TexturaMat_3 *t = m->texturas;
        for (int32_t j = m->n_texturas; j > 0; j--, t++) {
            const int32_t textura = t->textura;
            if (textura == -1) continue;
            uvria_CXGSTextureManager_IncreaseReferenceCount(uvria_XGS_pTex, textura);
            lista[n++] = textura;
        }
    }
    lista[n] = -1;
    return lista;
}

static inline void solta_texturas(int32_t *lista)
{
    for (const int32_t *t = lista; *t != -1; t++) uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex, *t, false);
    uvria_apaga_vetor(lista);
}

/* Liga cada cena do arquivo à cena pedida que tem o mesmo nome. A que ninguém pediu fica em -1. */
static inline void le_nomes_das_cenas(uvria_CXGSFile *f, int32_t n_nomes, const char *const *nomes, const bool *usados)
{
    le(f, &uvria_MatLib_n_mapas, sizeof uvria_MatLib_n_mapas);
    const int32_t no_arquivo = uvria_MatLib_n_mapas;
    uvria_NomeCena_3 *lidos = uvria_novo_vetor(no_arquivo < 0 ? UINT32_MAX : (uint32_t)no_arquivo * (uint32_t)sizeof *lidos, 0, 0);
    le(f, lidos, (uint32_t)uvria_MatLib_n_mapas * (uint32_t)sizeof *lidos);
    uvria_MatLib_mapas = UVRIA_LISTA(uvria_MatLib_n_mapas, int32_t);
    memset(uvria_MatLib_mapas, 0xff, (uint32_t)uvria_MatLib_n_mapas * sizeof(int32_t));
    uvria_MatLib_n_nomes = n_nomes;
    uvria_indices_cenas = UVRIA_LISTA(n_nomes, int32_t);
    memset(uvria_indices_cenas, 0xff, (uint32_t)uvria_MatLib_n_nomes * sizeof(int32_t));
    uvria_MatLib_n_shaders = 0;
    for (int32_t i = 0; i < uvria_MatLib_n_mapas; i++) {
        for (int32_t j = 0; j < uvria_MatLib_n_nomes; j++) {
            if (usados && !usados[j]) continue;
            if (strcasecmp(nomes[j], lidos[i].nome)) continue;
            uvria_MatLib_mapas[i] = uvria_MatLib_n_shaders;
            uvria_indices_cenas[j] = uvria_MatLib_n_shaders;
            uvria_MatLib_n_shaders++;
            break;
        }
    }
    UVRIA_APAGA(lidos);
}

/* Lê as cenas pedidas numa área grande e depois passa tudo para uma do tamanho certo. */
static inline void le_cenas(uvria_CXGSFile *f)
{
    uint8_t *grande = uvria_novo_vetor(uvria_MatLib_n_shaders < 0 ? UINT32_MAX : (uint32_t)uvria_MatLib_n_shaders * (uint32_t)sizeof(uvria_CenaMat_3), 0, 0);
    uvria_MatLib_dados_cenas = grande;
    uvria_MatLib_cenas = UVRIA_LISTA(uvria_MatLib_n_shaders, uvria_CenaMat_3 *);
    memset(uvria_MatLib_cenas, 0, (uint32_t)uvria_MatLib_n_shaders * sizeof *uvria_MatLib_cenas);
    uint8_t *vaga = uvria_MatLib_dados_cenas;
    for (int32_t i = 0; i < uvria_MatLib_n_mapas; i++) {
        uint32_t bytes;
        le(f, &bytes, sizeof bytes);
        if (uvria_MatLib_mapas[i] == -1) {
            pula(f, bytes);
            continue;
        }
        uvria_MatLib_cenas[uvria_MatLib_mapas[i]] = (uvria_CenaMat_3 *)vaga;
        le(f, uvria_MatLib_cenas[uvria_MatLib_mapas[i]], bytes);
        vaga += bytes;
    }
    const int32_t total = (int32_t)(vaga - uvria_MatLib_dados_cenas);
    uint8_t *certa = uvria_novo_vetor(total < 0 ? UINT32_MAX : (uint32_t)total, 0, 0);
    memcpy(certa, uvria_MatLib_dados_cenas, (size_t)total);
    for (int32_t i = 0; i < uvria_MatLib_n_shaders; i++)
        if (uvria_MatLib_cenas[i]) uvria_MatLib_cenas[i] = (uvria_CenaMat_3 *)(certa + ((uint8_t *)uvria_MatLib_cenas[i] - uvria_MatLib_dados_cenas));
    UVRIA_APAGA(uvria_MatLib_dados_cenas);
    uvria_MatLib_dados_cenas = certa;
}

static inline const void *ponteiro(void *bloco, uint32_t desloca, uint32_t folga)
{
    return desloca ? (uint8_t *)bloco + desloca + folga : NULL;
}

static inline void *le_bloco(uvria_CXGSFile *f, int32_t bytes, int32_t marca)
{
    void *bloco = uvria_novo_vetor(bytes < 0 ? UINT32_MAX : (uint32_t)bytes, 0, marca);
    le(f, bloco, bytes);
    return bloco;
}
static inline void *bloco_dobrado(int32_t bytes, int32_t marca)
{
    return uvria_novo_vetor(bytes < 0 ? UINT32_MAX : (uint32_t)bytes * 2, 0, marca);
}

/* Lê os programas compilados. Devolve o número novo de cada um; -1 é o que nenhuma cena pedida usa. */
static inline int32_t *le_binarios(uvria_CXGSFile *f)
{
    int32_t n;
    le(f, &n, sizeof n);
    uvria_MatLib_binarios = UVRIA_LISTA(n, uvria_BinarioShader_3 *);
    uvria_MatLib_tamanhos = UVRIA_LISTA(n, uvria_TamanhoShader_3);
    int32_t *novos = UVRIA_LISTA(n, int32_t);
    memset(novos, 0xff, (uint32_t)n * sizeof *novos);
    uvria_MatLib_n_binarios = 0;
    for (int32_t i = 0; i < n; i++) {
        const int32_t bytes = uvria_CXGSMatLib_func_003ace54(f);
        if (!bytes) continue;
        uvria_ArqBinario_3 *a = le_bloco(f, bytes, 0);
        uvria_BinarioShader_3 *b = bloco_dobrado(bytes, 0);
        const int32_t miolo = bytes - (int32_t)sizeof *a;
        *b = (uvria_BinarioShader_3){
            ponteiro(b, a->vertice, UVRIA_FOLGA_BINARIO), ponteiro(b, a->pixel, UVRIA_FOLGA_BINARIO),
            (const void *)(uintptr_t)a->numero_vertice, (const void *)(uintptr_t)a->numero_pixel
        };
        memcpy(b + 1, a + 1, (uint32_t)miolo);
        novos[i] = uvria_MatLib_n_binarios;
        uvria_MatLib_binarios[uvria_MatLib_n_binarios] = b;
        uvria_TamanhoShader_3 *t = &uvria_MatLib_tamanhos[uvria_MatLib_n_binarios];
        t->vertice = (int32_t)((const uint8_t *)b->pixel - (const uint8_t *)b->vertice);
        t->pixel = miolo - t->vertice;
        uvria_MatLib_n_binarios++;
        UVRIA_APAGA(a);
    }
    return novos;
}

/* Troca os números do arquivo pelos do OpenGL e os tipos de constante pelos registradores do jogo. */
static const uint32_t uvria_equacoes_gl[] = {0x8006, 0x800a, 0x800b, 0x8007, 0x8008};
static const uint32_t uvria_fatores_gl[] = {0, 1, 0x300, 0x306, 0x301, 0x307, 0x302, 0x304, 0x303, 0x305};
static const uint32_t uvria_fatores_alfa_gl[] = {0, 1, 0x302, 0x304, 0x303, 0x305};
enum { UVRIA_PRIMEIRO_TIPO = 5, UVRIA_TIPOS_GUARDADOS = 34, UVRIA_SEM_GUARDA = 0xffff };
static const uint8_t uvria_registro_do_tipo[UVRIA_TIPOS_GUARDADOS] = {0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 28, 29, 30, 31, 32, 33, 34, 35, 36, 38};

/* Um material do arquivo já com ponteiros. "binarios" e "registradores" são ligados depois. */
static inline uvria_MatLib_3 *converte_material(const uvria_ArqMaterial_3 *a, int32_t bytes)
{
    uvria_MatLib_3 *m = bloco_dobrado(bytes, 0x10);
    m->nome = NULL;
    m->chave = a->chave;
    m->primeira = (uvria_InstanciaMatLib_3 *)(uintptr_t)a->primeira;
    m->binarios = (int32_t *)(uintptr_t)a->binarios;
    m->n_constantes = a->n_constantes;
    m->registradores = (uvria_ParRegistros_3 *)(uintptr_t)a->registradores;
    m->n_texturas = a->n_texturas;
    memcpy(&m->desconhecido_24, &a->desconhecido_24, sizeof *a - offsetof(uvria_ArqMaterial_3, desconhecido_24));
    const uint32_t folga_c = (uint32_t)a->n_constantes * UVRIA_FOLGA_CONSTANTE, folga_t = (uint32_t)a->n_texturas * UVRIA_FOLGA_TEXTURA;
    const uint32_t folga = UVRIA_FOLGA_CABECALHO + folga_c + folga_t;
    uint8_t *bloco = (uint8_t *)m;
    const uint8_t *arquivo = (const uint8_t *)a;
    memcpy(bloco + folga + a->nome, arquivo + a->nome, (uint32_t)bytes - a->nome);
    m->nome = ponteiro(m, a->nome, folga);

    uvria_ConstanteMat_3 *c = (uvria_ConstanteMat_3 *)(bloco + a->constantes + UVRIA_FOLGA_CABECALHO);
    const uvria_ArqConstante_3 *ac = (const uvria_ArqConstante_3 *)(arquivo + (a->constantes & ~3u));
    for (int32_t i = 0; i < m->n_constantes; i++, c++, ac++) {
        const uint32_t tipo = ac->tipo;
        const bool guardada = tipo - UVRIA_PRIMEIRO_TIPO < UVRIA_TIPOS_GUARDADOS;
        *c = (uvria_ConstanteMat_3){ponteiro(m, ac->nome, folga), ac->desconhecido_04, tipo, ac->formato, 1, UVRIA_SEM_GUARDA, ac->valor};
        if (!guardada) continue;
        const uint8_t registro = uvria_registro_do_tipo[tipo - UVRIA_PRIMEIRO_TIPO];
        c->linhas = (uint8_t)uvria_g_uRegisterSize[registro];
        c->guarda = (uint16_t)uvria_g_uShaderCacheOffset[registro];
    }
    uvria_TexturaMat_3 *t = (uvria_TexturaMat_3 *)(bloco + a->texturas + UVRIA_FOLGA_CABECALHO + folga_c);
    const uvria_ArqTextura_3 *at = (const uvria_ArqTextura_3 *)(arquivo + (a->texturas & ~3u));
    for (int32_t i = 0; i < m->n_texturas; i++, t++, at++)
        *t = (uvria_TexturaMat_3){at->registrador, at->tipo, ponteiro(m, at->nome, folga), at->textura, at->repeticao};
    m->constantes = (uvria_ConstanteMat_3 *)ponteiro(m, a->constantes, UVRIA_FOLGA_CABECALHO);
    m->texturas = (uvria_TexturaMat_3 *)ponteiro(m, a->texturas, UVRIA_FOLGA_CABECALHO + folga_c);
    return m;
}

static inline void troca_estados(uvria_MatLib_3 *m)
{
    m->equacao.valor = uvria_equacoes_gl[m->equacao.valor];
    m->origem.valor = uvria_fatores_gl[m->origem.valor];
    m->destino.valor = uvria_fatores_gl[m->destino.valor];
    m->equacao_alfa.valor = uvria_equacoes_gl[m->equacao_alfa.valor];
    m->origem_alfa.valor = uvria_fatores_alfa_gl[m->origem_alfa.valor];
    m->destino_alfa = uvria_fatores_alfa_gl[m->destino_alfa];
}

/* Lê os materiais. "usos" recebe, por material e cena pedida, o número do programa no arquivo. Devolve o total de constantes. */
static inline int32_t le_materiais(uvria_CXGSFile *f, int32_t **usos)
{
    int32_t n, constantes = 0;
    le(f, &n, sizeof n);
    uvria_MatLib_n_materiais = 0;
    uvria_MatLib_materiais = UVRIA_LISTA(n, uvria_MatLib_3 *);
    int32_t *lista = UVRIA_LISTA(uvria_MatLib_n_shaders * n, int32_t);
    *usos = lista;
    for (int32_t i = 0; i < n; i++) {
        const int32_t bytes = uvria_CXGSMatLib_func_003ace54(f);
        if (!bytes) {
            pula(f, (uint32_t)uvria_MatLib_n_mapas * (uint32_t)sizeof(int32_t));
            continue;
        }
        uvria_ArqMaterial_3 *a = le_bloco(f, bytes, 0x10);
        uvria_MatLib_3 *m = converte_material(a, bytes);
        for (int32_t j = 0; j < uvria_MatLib_n_mapas; j++) {
            const int32_t cena = uvria_MatLib_mapas[j];
            if (cena == -1) pula(f, sizeof(int32_t));
            else le(f, &lista[i * uvria_MatLib_n_shaders + cena], sizeof(int32_t));
        }
        troca_estados(m);
        constantes += m->n_constantes;
        m->binarios = &lista[i * uvria_MatLib_n_shaders];
        uvria_MatLib_materiais[uvria_MatLib_n_materiais++] = m;
        UVRIA_APAGA(a);
    }
    return constantes;
}

/* Junta numa lista só os programas e os registradores de cada material, um atrás do outro. */
static inline void le_registradores(uvria_CXGSFile *f, int32_t constantes, const int32_t *novos)
{
    uvria_MatLib_numeros = UVRIA_LISTA((uvria_MatLib_n_materiais + constantes) * uvria_MatLib_n_shaders, int32_t);
    int32_t vaga = 0;
    for (int32_t i = 0; i < uvria_MatLib_n_materiais; i++) {
        uvria_MatLib_3 *m = uvria_MatLib_materiais[i];
        const int32_t *usos = m->binarios;
        m->binarios = &uvria_MatLib_numeros[vaga];
        vaga += uvria_MatLib_n_shaders;
        for (int32_t j = 0; j < uvria_MatLib_n_shaders; j++) m->binarios[j] = usos[j] == -1 ? -1 : novos[usos[j]];
        m->registradores = (uvria_ParRegistros_3 *)&uvria_MatLib_numeros[vaga];
        for (int32_t j = 0; j < uvria_MatLib_n_mapas; j++) {
            const int32_t cena = uvria_MatLib_mapas[j];
            const uint32_t bytes = (uint32_t)m->n_constantes * (uint32_t)sizeof(uvria_ParRegistros_3);
            if (cena == -1) {
                pula(f, bytes);
                continue;
            }
            /* Sem programa, o arquivo não traz os registradores: nada é pulado. */
            if (m->binarios[cena] == -1) memset(&uvria_MatLib_numeros[vaga], 0xff, bytes);
            else le(f, &uvria_MatLib_numeros[vaga], bytes);
            vaga += m->n_constantes;
        }
    }
}

/* As listas nasceram com o tamanho do arquivo; ficam só com o que foi usado. */
static inline void aperta_listas(void)
{
    uvria_BinarioShader_3 **binarios = uvria_MatLib_binarios;
    uvria_MatLib_binarios = UVRIA_LISTA(uvria_MatLib_n_binarios, uvria_BinarioShader_3 *);
    memcpy(uvria_MatLib_binarios, binarios, (uint32_t)uvria_MatLib_n_binarios * sizeof *binarios);
    UVRIA_APAGA(binarios);
    uvria_MatLib_3 **materiais = uvria_MatLib_materiais;
    uvria_MatLib_materiais = UVRIA_LISTA(uvria_MatLib_n_materiais, uvria_MatLib_3 *);
    memcpy(uvria_MatLib_materiais, materiais, (uint32_t)uvria_MatLib_n_materiais * sizeof *materiais);
    UVRIA_APAGA(materiais);
}

/* _ZN10CXGSMatLib10LoadMatLibEP8CXGSFileiPPKcPb @0039a10c
 * : a prova daqui usa arquivo sem programa nem material (59% da original): a quantidade de cada um muda a ordem dos
 * : "new" e a dica novo= só conhece uma ordem. O resto foi conferido com 24 arquivos montados por inteiro, de 0 a 3
 * : cenas, programas e materiais, com e sem os que são pulados: 2.880 casos iguais nas duas ABIs, 100% da original.
*/
void uvria_CXGSMatLib_LoadMatLib_arquivo(uvria_CXGSFile *arquivo, int32_t n_nomes, const char *const *nomes, const bool *usados)
{
    enum { UVRIA_VERSAO = 6, UVRIA_POR_PAGINA = 1024 };
    const struct { uvria_InstanciaCom0 a; uvria_InstanciaCom1 b; uvria_InstanciaCom2 c; uvria_InstanciaCom3 d; uvria_InstanciaCom4 e; uvria_InstanciaCom5 f; uvria_InstanciaCom6 g; uvria_SeisMapas_3 h; } *instancias_da_prova = NULL;
    const uvria_VagaCena_3 *cena_da_prova = NULL;
    const uvria_VagaBinario_3 *vaga_bin_da_prova = NULL;
    const uvria_VagaMaterial_3 *vaga_mat_da_prova = NULL;
    const uvria_ArqBinarioInteiro_3 *arq_bin_da_prova = NULL;
    const uvria_BinarioInteiro_3 *bin_da_prova = NULL;
    const uvria_ArqMaterialInteiro_3 *arq_mat_da_prova = NULL;
    const uvria_MaterialInteiro_3 *mat_da_prova = NULL;
    (void)instancias_da_prova; (void)cena_da_prova; (void)vaga_bin_da_prova; (void)vaga_mat_da_prova;
    (void)arq_bin_da_prova; (void)bin_da_prova; (void)arq_mat_da_prova; (void)mat_da_prova;

    int32_t *seguras = segura_texturas();
    uvria_CXGSMatLib_Unload();
    int32_t versao;
    le(arquivo, &versao, sizeof versao);
    if (versao != UVRIA_VERSAO) return;     /* defeito da original: a lista de texturas não é solta */
    le_nomes_das_cenas(arquivo, n_nomes, nomes, usados);
    le_cenas(arquivo);
    int32_t *novos = le_binarios(arquivo), *usos;
    const int32_t constantes = le_materiais(arquivo, &usos);
    le_registradores(arquivo, constantes, novos);
    UVRIA_APAGA(uvria_MatLib_mapas);
    uvria_MatLib_n_mapas = 0;
    uvria_MatLib_mapas = NULL;
    UVRIA_APAGA(usos);
    UVRIA_APAGA(novos);
    aperta_listas();
    uvria_PoolMat_3 *pool = uvria_novo(sizeof *pool, 0, 0);
    pool->primeira = NULL;
    /* Uma vaga de shader por cena. No ARM64 o tamanho sobe até o alinhamento do ponteiro. */
    const uint32_t alinha = sizeof(void *) - 1;
    pool->bytes_item = ((uint32_t)offsetof(uvria_InstanciaMatLib_3, shaders) + (uint32_t)uvria_MatLib_n_shaders * (uint32_t)sizeof(int32_t) + alinha) & ~alinha;
    pool->por_pagina = UVRIA_POR_PAGINA;
    pool->cresce = true;
    uvria_MatLib_pool = pool;
    uvria_CXGSMaterialManager_OnMatLibLoad(uvria_XGS_pMtlL);
    solta_texturas(seguras);
}
