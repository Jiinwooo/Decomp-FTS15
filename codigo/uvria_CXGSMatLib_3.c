/* Biblioteca de materiais: soltar tudo, ligar um CXGSMaterial ao material dela e aplicar no desenho. */
#include "uvria_CXGSMatLib_3.h"
enum { UVRIA_VAGAS_VERTICE = 16, UVRIA_ESPELHADO = 5 };
typedef struct { uint32_t formato; } uvria_DescrConstante_3;
typedef struct { int32_t formato, filtro; uint32_t *erro; int32_t desconhecido_0c[3], repeticao, com_mipmap; } uvria_CargaTextura_3;
typedef struct { float ambiente[4], difusa[4], especular[4], posicao[3], posicao_w, direcao[3], cone[2], queda[3]; } uvria_LuzMat_3;
UVRIA_TAMANHO_FIXO(uvria_LuzMat_3, 0x60);
UVRIA_LAYOUT_FIXO(uvria_LuzMat_3, queda, 0x54);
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
UVRIA_JOGO(dado_00890584) extern uvria_PoolRedimensionavel *uvria_MatLib_pool;
UVRIA_JOGO(dado_00890588) extern int32_t uvria_MatLib_n_mapas;
UVRIA_JOGO(dado_0089058c) extern int32_t *uvria_MatLib_mapas;
UVRIA_JOGO(dado_00890590) extern char uvria_MatLib_pasta[512];
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas_mat *uvria_XGS_pTex;
UVRIA_JOGO(XGS_pMtlL) extern void *uvria_XGS_pMtlL;
UVRIA_JOGO(XGS_eGraphicsState) extern int32_t uvria_XGS_eGraphicsState;
UVRIA_JOGO(g_fConstUserCache) extern uvria_Cor4_mat uvria_g_fConstUserCache[96];
UVRIA_JOGO(g_vGlobalAmbient) extern uvria_Cor4_mat uvria_g_vGlobalAmbient;
UVRIA_JOGO(_ZN12CXGSLighting10ms_tLightsE) extern uvria_LuzMat_3 uvria_CXGSLighting_ms_tLights[3];
UVRIA_JOGO(_ZN12CXGSLighting17ms_uEnabledLightsE) extern uint32_t uvria_CXGSLighting_ms_uEnabledLights;
UVRIA_JOGO(_ZN12CXGSLighting15ms_uDirtyLightsE) extern uint32_t uvria_CXGSLighting_ms_uDirtyLights;
UVRIA_JOGO(_ZN10CXGSMatLib20s_bApplyingMatLibMatE) extern bool uvria_CXGSMatLib_aplicando;
UVRIA_JOGO(_ZN19CXGSMaterialManager14OnMatLibUnloadEv) extern void uvria_CXGSMaterialManager_OnMatLibUnload(void *este);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *memoria, int32_t modo);
UVRIA_JOGO(_ZN20CXGSMemPool_Resizing8AllocateEv) extern uvria_InstanciaMatLib_3 *uvria_CXGSMemPool_Resizing_Allocate(uvria_PoolRedimensionavel *este);
UVRIA_JOGO(_Z26UpdateMatrixConstRegistersv) extern void uvria_UpdateMatrixConstRegisters(void);
UVRIA_JOGO(_ZN10CXGSCamera11GetViewportERiS0_) extern void uvria_CXGSCamera_GetViewport(int32_t *largura, int32_t *altura);
UVRIA_JOGO(_Z22XGSSetShadowVSRegisteriPK15CShaderRegister16CShaderConstDesc) extern void uvria_XGSSetShadowVSRegister(int32_t indice, const uvria_Cor4_mat *valor, uvria_DescrConstante_3 descricao);
UVRIA_JOGO(_Z22XGSSetShadowPSRegisteriPK15CShaderRegister16CShaderConstDesc) extern void uvria_XGSSetShadowPSRegister(int32_t indice, const uvria_Cor4_mat *valor, uvria_DescrConstante_3 descricao);
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *texto);
UVRIA_JOGO(_ZN12CXGSMaterial21BuildVertexDescriptorEP20TXGSVertexDescriptori) extern void uvria_CXGSMaterial_BuildVertexDescriptor(uvria_CXGSMaterial_3 *este, uvria_VerticeMat_3 *descritor, int32_t vagas);
UVRIA_JOGO(func_0039c6cc) extern int32_t uvria_CXGSMatLib_func_003ac6cc(const uvria_VerticeMat_3 *descritor);
UVRIA_JOGO(func_0039cd0c) extern void uvria_CXGSMatLib_func_003acd0c(uvria_InstanciaMatLib_3 *instancia);
UVRIA_JOGO(_ZN18CXGSTexLoadOptionsC1Ev) extern uvria_CargaTextura_3 *uvria_CXGSTexLoadOptions_cria(uvria_CargaTextura_3 *este);
UVRIA_JOGO(_ZN18CXGSTextureManager11LoadTextureEPKcRK18CXGSTexLoadOptions) extern int32_t uvria_CXGSTextureManager_LoadTexture(uvria_GestorTexturas_mat *este, const char *caminho, const uvria_CargaTextura_3 *opcoes);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas_mat *este, int32_t textura, bool agora);
UVRIA_JOGO(_ZN18CXGSTextureManager15GetDummyTextureE16EXGSDummyTexture) extern uvria_CXGSTexture *uvria_CXGSTextureManager_GetDummyTexture(uvria_GestorTexturas_mat *este, int32_t qual);
UVRIA_JOGO(_Z19XGSCreateUserShaderP22CXGSMatLibShaderBinaryP20TXGSVertexDescriptorPjS3_PPKcS6_Pv) extern int32_t uvria_XGSCreateUserShader(uvria_BinarioShader_3 *binario, uvria_VerticeMat_3 *descritor, const uint32_t *usados_vs, const uint32_t *usados_ps, const char *const *nomes_vs, const char *const *nomes_ps, void *usuario);
bool uvria_CXGSMatLib_UpdateConsts(const uvria_CXGSMaterial_3 *material);
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int32_t unidade, uvria_CXGSTexture *textura);
UVRIA_JOGO(_Z18XGSSetVertexShaderii) extern void uvria_XGSSetVertexShader(int32_t shader, int32_t modo);
UVRIA_JOGO(_Z17XGSSetPixelShaderi) extern void uvria_XGSSetPixelShader(int32_t shader);
UVRIA_JOGO(_Z20XGSSetShaderConstant15EShaderConstantPKfj) extern void uvria_XGSSetShaderConstant(int32_t qual, const uvria_Cor4_mat *valor, uint32_t quantos);
UVRIA_JOGO(_Z20XGSGraphicsEnableFogb) extern bool uvria_XGSGraphicsEnableFog(bool ligar);
UVRIA_JOGO(_ZN12CXGSLighting7DisableEv) extern void uvria_CXGSLighting_Disable(void);
UVRIA_JOGO(_ZN12CXGSLighting7DisableEj) extern void uvria_CXGSLighting_Disable_luz(uint32_t qual);
UVRIA_JOGO(_ZN12CXGSLighting6EnableEv) extern void uvria_CXGSLighting_Enable(void);
UVRIA_JOGO(_ZN12CXGSLighting5FlushEv) extern void uvria_CXGSLighting_Flush(void);
UVRIA_JOGO(glEnable) extern void uvria_glEnable(uint32_t qual);
UVRIA_JOGO(glDisable) extern void uvria_glDisable(uint32_t qual);
UVRIA_JOGO(glFrontFace) extern void uvria_glFrontFace(uint32_t sentido);
UVRIA_JOGO(glBlendEquation) extern void uvria_glBlendEquation(uint32_t modo);
UVRIA_JOGO(glBlendFunc) extern void uvria_glBlendFunc(uint32_t origem, uint32_t destino);
UVRIA_JOGO(glBlendEquationSeparate) extern void uvria_glBlendEquationSeparate(uint32_t cor, uint32_t alfa);
UVRIA_JOGO(glBlendFuncSeparate) extern void uvria_glBlendFuncSeparate(uint32_t origem, uint32_t destino, uint32_t origem_alfa, uint32_t destino_alfa);

#define UVRIA_LARGA(ponteiro) do { \
    if (ponteiro) { \
        uvria_apaga_vetor(ponteiro); \
        (ponteiro) = NULL; \
    } \
} while (0)

/* _ZN10CXGSMatLib6UnloadEv @00399d48
*/
void uvria_CXGSMatLib_Unload(void)
{
    uvria_CXGSMaterialManager_OnMatLibUnload(uvria_XGS_pMtlL);
    uvria_estado_cena.indice = 0;
    uvria_avisos_mat = (uvria_AvisosMat_3){NULL, NULL, NULL, NULL};
    for (int32_t i = 0; i < uvria_MatLib_n_materiais; i++)
        if (uvria_MatLib_materiais[i]) uvria_apaga_vetor(uvria_MatLib_materiais[i]);
    UVRIA_LARGA(uvria_MatLib_materiais);
    uvria_MatLib_n_materiais = 0;
    uvria_CXGSMem_Free_Internal(uvria_MatLib_registros.itens, 0);
    uvria_MatLib_registros.itens = NULL;
    uvria_MatLib_registros.total = 0;
    UVRIA_LARGA(uvria_MatLib_dados_cenas);
    UVRIA_LARGA(uvria_MatLib_cenas);
    uvria_MatLib_n_shaders = 0;
    UVRIA_LARGA(uvria_indices_cenas);
    uvria_MatLib_n_nomes = 0;
    UVRIA_LARGA(uvria_MatLib_numeros);
    UVRIA_LARGA(uvria_MatLib_tamanhos);
    for (int32_t i = 0; i < uvria_MatLib_n_binarios; i++)
        if (uvria_MatLib_binarios[i]) uvria_apaga_vetor(uvria_MatLib_binarios[i]);
    UVRIA_LARGA(uvria_MatLib_binarios);
    uvria_MatLib_n_binarios = 0;
    uvria_PoolRedimensionavel *pool = uvria_MatLib_pool;
    if (!pool) return;
    for (uvria_PaginaPool *p; (p = pool->primeira);) {
        pool->primeira = p->seguinte;
        if (p->propria) uvria_CXGSMem_Free_Internal(p->memoria, 0);
        uvria_apaga(p);
    }
    uvria_apaga(pool);
    uvria_MatLib_pool = NULL;
}

/* De onde sai o valor da constante. */
enum { UVRIA_VALOR_AVISO = 1, UVRIA_VALOR_DIFUSA, UVRIA_VALOR_BRILHO, UVRIA_VALOR_AMBIENTE, UVRIA_VALOR_GUARDA, UVRIA_VALOR_FIXO = 38, UVRIA_VALOR_TELA };

static inline void grava_registradores(uvria_ParRegistros_3 par, int32_t linha, const uvria_ConstanteMat_3 *c, const uvria_Cor4_mat *valor)
{
    const uvria_DescrConstante_3 d = {(uint32_t)c->linhas | (uint32_t)c->formato << 16 | (uint32_t)linha << 8};
    if (par.vertice != UVRIA_SEM_REGISTRO) uvria_XGSSetShadowVSRegister(par.vertice + linha, valor, d);
    if (par.pixel != UVRIA_SEM_REGISTRO) uvria_XGSSetShadowPSRegister(par.pixel + linha, valor, d);
}

/* _ZN10CXGSMatLib12UpdateConstsEPK12CXGSMaterial @0039b944
*/
bool uvria_CXGSMatLib_UpdateConsts(const uvria_CXGSMaterial_3 *material)
{
    if (!material->instancia) return false;
    uvria_UpdateMatrixConstRegisters();
    const uvria_MatLib_3 *m = material->instancia->material;
    const int32_t n = m->n_constantes;
    const uvria_ParRegistros_3 *pares = m->registradores;
    const uvria_ConstanteMat_3 *c = m->constantes;
    const int32_t primeira = uvria_estado_cena.indice * n;
    for (int32_t i = 0; i < n; i++, c++) {
        const uvria_ParRegistros_3 par = pares[primeira + i];
        if (par.vertice == UVRIA_SEM_REGISTRO && par.pixel == UVRIA_SEM_REGISTRO) continue;
        uvria_Cor4_mat valor;
        if (c->tipo == UVRIA_VALOR_DIFUSA) {
            valor = material->difusa;
        } else if (c->tipo == UVRIA_VALOR_BRILHO) {
            valor = material->brilho;
        } else if (c->tipo == UVRIA_VALOR_AMBIENTE) {
            valor = material->ambiente;
        } else if (c->tipo == UVRIA_VALOR_TELA) {
            int32_t largura, altura;
            uvria_CXGSCamera_GetViewport(&largura, &altura);
            const float l = (float)largura, a = (float)altura;
            valor = (uvria_Cor4_mat){1.0f / l, uvria_XGS_eGraphicsState == UVRIA_ESPELHADO ? 1.0f / a : -(1.0f / a), l, a};
        } else if (c->tipo >= UVRIA_VALOR_GUARDA && c->tipo < UVRIA_VALOR_FIXO) {
            /* "guarda" conta em floats, e cada linha tem quatro. */
            const float *guarda = &uvria_g_fConstUserCache[0].x;
            for (int32_t linha = 1; linha < c->linhas; linha++) {
                memcpy(&valor, &guarda[c->guarda + 4 * linha], sizeof valor);
                grava_registradores(par, linha, c, &valor);
            }
            memcpy(&valor, &guarda[c->guarda], sizeof valor);
        } else {
            valor = c->valor;
            if (c->tipo == UVRIA_VALOR_AVISO && uvria_avisos_mat.constante) uvria_avisos_mat.constante(m, c, &valor, uvria_avisos_mat.ctx);
        }
        grava_registradores(par, 0, c, &valor);
    }
    return true;
}

static inline char *nome_registrador(const char *molde, const uvria_ConstanteMat_3 *c, size_t letras)
{
    char *nome = uvria_novo_vetor((uint32_t)letras + 8, 0, 0);
    sprintf(nome, molde, c->linhas > 1 ? "g_" : "g_v", c->nome);
    return nome;
}
static inline void marca_usados(uint32_t *usados, int32_t primeiro, int32_t linhas)
{
    for (int32_t i = primeiro; i < primeiro + linhas; i++) usados[i >> 5] |= 1u << (i & 31);
}

/* FUN_003ac870 @0039c870
 * : a instância do material para um formato de vértice. Na primeira vez cria um shader para cada passe.
*/
uvria_InstanciaMatLib_3 *uvria_CXGSMatLib_func_003ac870(uvria_MatLib_3 *este, int32_t formato)
{
    enum { UVRIA_NOMES_VS = 64, UVRIA_NOMES_PS = 80, UVRIA_PALAVRAS_VS = 2, UVRIA_PALAVRAS_PS = 3 };
    uvria_InstanciaMatLib_3 **vaga = &este->primeira;
    for (; *vaga; vaga = &(*vaga)->proxima) {
        if ((*vaga)->formato != formato) continue;
        (*vaga)->referencias++;
        return *vaga;
    }
    uvria_InstanciaMatLib_3 *nova = uvria_CXGSMemPool_Resizing_Allocate(uvria_MatLib_pool);
    *vaga = nova;
    nova->material = este;
    nova->proxima = NULL;
    nova->referencias = 1;
    nova->formato = formato;
    if (formato == -1) {
        memset(nova->shaders, 0xff, (uint32_t)uvria_MatLib_n_shaders * sizeof nova->shaders[0]);
        return *vaga;
    }
    for (int32_t passe = 0; passe < uvria_MatLib_n_shaders; passe++) {
        const char *nomes_vs[UVRIA_NOMES_VS], *nomes_ps[UVRIA_NOMES_PS];
        uint32_t usados_vs[UVRIA_PALAVRAS_VS] = {0}, usados_ps[UVRIA_PALAVRAS_PS] = {0};
        memset(nomes_vs, 0, sizeof nomes_vs);
        memset(nomes_ps, 0, sizeof nomes_ps);
        const uvria_ParRegistros_3 *pares = este->registradores;
        const int32_t primeira = este->n_constantes * passe;
        for (int32_t i = 0; i < este->n_constantes; i++) {
            const uvria_ConstanteMat_3 *c = &este->constantes[i];
            const uvria_ParRegistros_3 *par = &pares[primeira + i];
            const size_t letras = c->nome ? strlen(c->nome) : 0;
            if (par->vertice != UVRIA_SEM_REGISTRO) {
                if (letras) nomes_vs[par->vertice] = nome_registrador("%s%s_VSC", c, letras);
                marca_usados(usados_vs, par->vertice, c->linhas);
            }
            if (par->pixel != UVRIA_SEM_REGISTRO) {
                if (letras) nomes_ps[par->pixel] = nome_registrador("%s%s_PSC", c, letras);
                marca_usados(usados_ps, par->pixel, c->linhas);
            }
        }
        const int32_t qual = este->binarios[passe];
        if (qual != -1) {
            uvria_BinarioShader_3 *b = uvria_MatLib_binarios[qual];
            if (!b->numero_vertice) {
                b->numero_vertice = b->vertice;
                b->numero_pixel = b->pixel;
            }
            nova->shaders[passe] = uvria_XGSCreateUserShader(b, &uvria_MatLib_registros.itens[formato], usados_vs, usados_ps, nomes_vs, nomes_ps, NULL);
        } else {
            nova->shaders[passe] = -1;
        }
        for (int i = 0; i < UVRIA_NOMES_VS; i++)
            if (nomes_vs[i]) uvria_apaga_vetor((void *)nomes_vs[i]);
        for (int i = 0; i < UVRIA_NOMES_PS; i++)
            if (nomes_ps[i]) uvria_apaga_vetor((void *)nomes_ps[i]);
    }
    return *vaga;
}

/* instancia = 1 marca um material que ficou de fora da biblioteca de propósito. */
static inline bool instancia_de_verdade(const uvria_InstanciaMatLib_3 *i) { return (uintptr_t)i > 1; }

static inline int32_t formato_do_material(uvria_CXGSMaterial_3 *material)
{
    uvria_VerticeMat_3 descritor[UVRIA_VAGAS_VERTICE];
    uvria_CXGSMaterial_BuildVertexDescriptor(material, descritor, UVRIA_VAGAS_VERTICE);
    return uvria_CXGSMatLib_func_003ac6cc(descritor);
}

/* O nome até o "~" diz qual material da biblioteca usar. A lista está em ordem de chave. */
static inline uvria_MatLib_3 *acha_material(const uvria_CXGSMaterial_3 *material)
{
    uint32_t chave = material->chave;
    const char *til = strchr(material->nome, '~');
    if (til) {
        char nome[sizeof material->nome * 8];
        const size_t n = (size_t)(til - material->nome);
        memcpy(nome, material->nome, n);
        nome[n] = 0;
        chave = uvria_XGSHash(nome);
    }
    int32_t menor = 0, maior = uvria_MatLib_n_materiais;
    while (menor < maior) {
        const int32_t meio = menor + (maior - menor) / 2;
        if (uvria_MatLib_materiais[meio]->chave < chave) menor = meio + 1;
        else maior = meio;
    }
    if (menor >= uvria_MatLib_n_materiais) return NULL;
    uvria_MatLib_3 *m = uvria_MatLib_materiais[menor];
    return m->chave == chave ? m : NULL;
}

/* _ZN10CXGSMatLib14AttachMaterialEP12CXGSMaterialb @0039c258
 * : devolve o erro da última textura que não carregou.
*/
uint32_t uvria_CXGSMatLib_AttachMaterial(uvria_CXGSMaterial_3 *material, bool so_liga)
{
    enum { UVRIA_LETRAS = 516, UVRIA_REPETE = 2, UVRIA_REPETE_1 = 5, UVRIA_REPETE_2 = 6, UVRIA_TIPOS = 10 };
    uint32_t resultado = 0;
    if (!instancia_de_verdade(material->instancia)) {
        uvria_MatLib_3 *m = acha_material(material);
        if (m) {
            const int32_t formato = material->formato ? formato_do_material(material) : -1;
            material->instancia = uvria_CXGSMatLib_func_003ac870(m, formato);
        }
    }
    if (instancia_de_verdade(material->instancia) && material->instancia->formato == -1 && material->formato) {
        const int32_t formato = formato_do_material(material);
        uvria_InstanciaMatLib_3 *velha = material->instancia;
        material->instancia = uvria_CXGSMatLib_func_003ac870(velha->material, formato);
        uvria_CXGSMatLib_func_003acd0c(velha);
    }
    if (!instancia_de_verdade(material->instancia) || so_liga) return resultado;

    const uvria_MatLib_3 *m = material->instancia->material;
    const int32_t n = m->n_texturas;
    uvria_TexturaMat_3 *t = m->texturas;
    bool usadas[UVRIA_MAX_CAMADAS] = {false};
    for (int32_t i = 0; i < n; i++, t++) {
        if (t->tipo) {
            if (t->tipo - 2 >= UVRIA_TIPOS) continue;
            for (uint32_t j = 0; j < material->n_camadas; j++) {
                if (material->tipos[j] != t->tipo - 2) continue;
                usadas[j] = true;
                break;
            }
            continue;
        }
        if (t->textura != -1 || !t->nome) continue;
        const char *caminho = t->nome;
        char texto[UVRIA_LETRAS];
        if (uvria_MatLib_pasta[0]) {
            snprintf(texto, sizeof texto, "%s/%s", uvria_MatLib_pasta, t->nome);
            caminho = texto;
        }
        uvria_CargaTextura_3 carga;
        uvria_CXGSTexLoadOptions_cria(&carga);
        carga.erro = &resultado;
        carga.repeticao = t->repeticao == 1 ? UVRIA_REPETE_1 : t->repeticao == 2 ? UVRIA_REPETE_2 : UVRIA_REPETE;
        carga.com_mipmap = t->repeticao == 1 || t->repeticao == 2;
        t->textura = uvria_CXGSTextureManager_LoadTexture(uvria_XGS_pTex, caminho, &carga);
    }
    for (uint32_t j = 0; j < material->n_camadas; j++) {
        if (usadas[j]) continue;
        material->tipos[j] = UVRIA_SEM_TEXTURA;
        if (material->unidades[j] == UVRIA_SEM_TEXTURA) continue;
        uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_XGS_pTex, material->unidades[j], false);
        material->unidades[j] = UVRIA_SEM_TEXTURA;
    }
    material->shader_vertice = -1;
    material->shader_pixel = -1;
    return resultado;
}

static inline uvria_CXGSTexture *textura_do_gestor(int32_t indice)
{
    return indice >= 0 && indice < uvria_XGS_pTex->capacidade ? uvria_XGS_pTex->entradas[indice].textura : NULL;
}

static inline void aplica_textura(const uvria_CXGSMaterial_3 *material, const uvria_MatLib_3 *m, const uvria_TexturaMat_3 *t)
{
    int32_t indice = t->textura;
    if (t->tipo - 2 < 10) {
        for (uint32_t j = 0; j < material->n_camadas; j++) {
            if (material->tipos[j] != t->tipo - 2) continue;
            indice = material->unidades[j] == UVRIA_SEM_TEXTURA ? -1 : material->unidades[j];
            break;
        }
    } else {
        uvria_CXGSTexture *textura = textura_do_gestor(indice);
        if (t->tipo == 1 && uvria_avisos_mat.textura) uvria_avisos_mat.textura(m, t->registrador, &textura, uvria_avisos_mat.ctx);
        if (textura) {
            uvria_XGSSetTexture(t->registrador, textura);
            return;
        }
    }
    if (material->troca_textura) {
        material->troca_textura(t->registrador, (uint16_t)indice);
        return;
    }
    uvria_CXGSTexture *textura = textura_do_gestor(indice);
    if (!textura) textura = uvria_CXGSTextureManager_GetDummyTexture(uvria_XGS_pTex, 0);
    uvria_XGSSetTexture(t->registrador, textura);
}

/* _ZN10CXGSMatLib13ApplyMaterialEPK12CXGSMaterial @0039bd44
*/
bool uvria_CXGSMatLib_ApplyMaterial(const uvria_CXGSMaterial_3 *material)
{
    enum { UVRIA_GL_CORTE = 0xb44, UVRIA_GL_HORARIO = 0x900, UVRIA_GL_ANTIHORARIO = 0x901, UVRIA_GL_MISTURA = 0xbe2 };
    enum { UVRIA_MISTURA_JUNTA = 4, UVRIA_MISTURA_SEPARADA, UVRIA_ESTADO_CORTE = 7 };
    const uvria_InstanciaMatLib_3 *instancia = material->instancia;
    if (!instancia || uvria_estado_cena.indice == -1 || instancia->shaders[uvria_estado_cena.indice] == -1) return false;
    const uvria_MatLib_3 *m = instancia->material;
    uvria_CXGSMatLib_UpdateConsts(material);
    const int32_t n = m->n_texturas;
    for (int32_t i = 0; i < n; i++) aplica_textura(material, m, &m->texturas[i]);
    if (m->mistura.valor == UVRIA_MISTURA_JUNTA) {
        uvria_glEnable(UVRIA_GL_MISTURA);
        uvria_glBlendEquation(m->equacao.valor);
        uvria_glBlendFunc(m->origem.valor, m->destino.valor);
    } else if (m->mistura.valor == UVRIA_MISTURA_SEPARADA) {
        uvria_glEnable(UVRIA_GL_MISTURA);
        uvria_glBlendEquationSeparate(m->equacao.valor, m->equacao_alfa.valor);
        uvria_glBlendFuncSeparate(m->origem.valor, m->destino.valor, m->origem_alfa.valor, m->destino_alfa);
    } else {
        uvria_glDisable(UVRIA_GL_MISTURA);
    }
    /* 0: mostra os dois lados; 1: corta as faces de trás; 2: corta as da frente. */
    uint32_t corte = m->corte;
    if (m->modo_corte == 1) {
        if (uvria_avisos_mat.estado) uvria_avisos_mat.estado(m, UVRIA_ESTADO_CORTE, &corte, uvria_avisos_mat.ctx);
    } else if (m->modo_corte == 2) {
        corte = material->opcoes & 0x40 ? 0 : 2;
    } else {
        corte = corte ? 0 : 2;
    }
    if (corte == 0) {
        uvria_glDisable(UVRIA_GL_CORTE);
    } else if (corte <= 2) {
        uvria_glEnable(UVRIA_GL_CORTE);
        uvria_glFrontFace((uvria_XGS_eGraphicsState == UVRIA_ESPELHADO) == (corte == 2) ? UVRIA_GL_ANTIHORARIO : UVRIA_GL_HORARIO);
    }
    const int32_t shader = instancia->shaders[uvria_estado_cena.indice];
    uvria_XGSSetVertexShader(shader, 4);
    uvria_XGSSetPixelShader(shader);
    uvria_CXGSMatLib_aplicando = true;
    return true;
}

/* Lê os próximos floats da cena. */
static inline const uint32_t *le_floats(float *destino, const uint32_t *p, int quantos)
{
    memcpy(destino, p, (size_t)quantos * sizeof *destino);
    return p + quantos;
}

/* Uma luz da cena: a primeira palavra diz quais campos vêm depois. */
static inline const uint32_t *le_luz(uint32_t qual, const uint32_t *p)
{
    uvria_LuzMat_3 *luz = &uvria_CXGSLighting_ms_tLights[qual];
    const uint32_t campos = *p++, marca = 1u << qual;
    if (campos & 1) {
        p = le_floats(luz->difusa, p, 4);
        uvria_CXGSLighting_ms_uDirtyLights |= marca;
    }
    if (campos & 2) {
        p = le_floats(luz->especular, p, 4);
        uvria_CXGSLighting_ms_uDirtyLights |= marca;
    }
    if (campos & 4) {
        p = le_floats(luz->posicao, p, 3);
        luz->posicao_w = 1;
        uvria_CXGSLighting_ms_uDirtyLights |= marca;
    } else if (campos & 8) {
        p = le_floats(luz->posicao, p, 3);
        luz->posicao_w = 0;
        luz->queda[0] = 1;
        luz->queda[1] = luz->queda[2] = 0;
        uvria_CXGSLighting_ms_uDirtyLights |= marca;
    }
    if (campos & 0x10) {
        p = le_floats(luz->direcao, p, 3);
        p = le_floats(luz->cone, p, 2);
        uvria_CXGSLighting_ms_uDirtyLights |= marca;
    } else if (campos & 0x20) {
        luz->cone[0] = 0;
        luz->cone[1] = 3.14159274f;
        uvria_CXGSLighting_ms_uDirtyLights |= marca;
    }
    if (campos & 0x40) {
        p = le_floats(luz->queda, p, 3);
        uvria_CXGSLighting_ms_uDirtyLights |= marca;
    } else if (campos & 0x80) {
        luz->queda[0] = 1;
        luz->queda[1] = luz->queda[2] = 0;
        uvria_CXGSLighting_ms_uDirtyLights |= marca;
    }
    return p;
}

/* _ZN10CXGSMatLib18ApplySceneSettingsEv @0039b424
*/
void uvria_CXGSMatLib_ApplySceneSettings(void)
{
    enum { UVRIA_LUZES = 3, UVRIA_CONST_AMBIENTE = 29, UVRIA_CONST_NEVOA_B, UVRIA_CONST_NEVOA_A };
    if (uvria_estado_cena.indice < 0) return;
    const uvria_CenaMat_3 *cena = uvria_MatLib_cenas[uvria_estado_cena.indice];
    const uint32_t opcoes = cena->opcoes;
    const uint32_t *p = cena->palavras;
    if (opcoes & 2) {
        uvria_CXGSLighting_Disable();
        uvria_CXGSLighting_Flush();
    } else {
        const uint8_t luzes = cena->luzes, ligadas = cena->ligadas;
        if (opcoes & 1) uvria_CXGSLighting_Enable();
        if (opcoes & 4) {
            memcpy(&uvria_g_vGlobalAmbient, p, 3 * sizeof(float));
            uvria_XGSSetShaderConstant(UVRIA_CONST_AMBIENTE, &uvria_g_vGlobalAmbient, 1);
            p += 4;
        }
        for (uint32_t i = 0; i < UVRIA_LUZES; i++) {
            if (i >= luzes) {
                uvria_CXGSLighting_Disable_luz(i);
                continue;
            }
            if (i < ligadas && !(uvria_CXGSLighting_ms_uEnabledLights & 1u << i)) uvria_CXGSLighting_ms_uEnabledLights |= 1u << i;
            p = le_luz(i, p);
        }
        uvria_CXGSLighting_Flush();
    }
    if (opcoes & 0x10) {
        uvria_XGSGraphicsEnableFog(false);
    } else if (opcoes & 8) {
        const uvria_Cor4_mat *nevoa = (const uvria_Cor4_mat *)p;
        uvria_XGSGraphicsEnableFog(true);
        uvria_XGSSetShaderConstant(UVRIA_CONST_NEVOA_A, &nevoa[0], 1);
        uvria_XGSSetShaderConstant(UVRIA_CONST_NEVOA_B, &nevoa[1], 1);
    }
    if (opcoes & 0x60) {
        uvria_g_vGlobalAmbient.w = opcoes & 0x40 ? 1.0f : 2.0f;
        uvria_XGSSetShaderConstant(UVRIA_CONST_AMBIENTE, &uvria_g_vGlobalAmbient, 1);
    }
}
