/* Monta, compila e guarda um programa de shader a partir dos fragmentos pedidos. */
#include "uvria_XGSCreate_3.h"
#include "uvria_ShaderUsuario.h"
typedef struct { char nome[32]; } uvria_PedidoFragmento_3;
typedef struct { const uvria_FragmentoShader *fragmento; } uvria_ItemFragmento_3;
typedef struct { uint32_t vertice, ponto, programa; int32_t lugares_vertice[64], lugares_ponto[80]; uint32_t formato, tamanho_vertice; } uvria_Programa_3;
UVRIA_TAMANHO_FIXO(uvria_Programa_3, 0x254);
typedef struct { uint32_t vertice[2], ponto[2]; } uvria_ConstantesUsadas_3;
UVRIA_JOGO(XGS_Shaders) extern uvria_Programa_3 uvria_XGS_Shaders[416];
UVRIA_JOGO(g_tUserShaders) extern uvria_ShaderUsuario uvria_g_tUserShaders[384];
UVRIA_JOGO(g_iShaderHash) extern uint32_t uvria_g_iShaderHash[416];
UVRIA_JOGO(g_tShaderConstantFlags) extern uvria_ConstantesUsadas_3 uvria_g_tShaderConstantFlags[416];
UVRIA_JOGO(g_pFragmentManager) extern uvria_GestorFragmentos *uvria_g_pFragmentManager;
UVRIA_JOGO(g_bBloomEnabled) extern uint8_t uvria_g_bBloomEnabled;
UVRIA_JOGO(g_bShadowLightingEnabled) extern uint8_t uvria_g_bShadowLightingEnabled;
UVRIA_JOGO(dado_006cfd50) extern const char *const uvria_nomesConstantesVertice[64];
UVRIA_JOGO(dado_006cfe50) extern const char *const uvria_nomesConstantesPonto[64];
UVRIA_JOGO(_Z7XGSHashPKvi) extern uint32_t uvria_XGSHash_dados(const void *dados, int n);
UVRIA_JOGO(_ZN16CFragmentManager15GenerateLibHashEv) extern void uvria_CFragmentManager_GenerateLibHash(uvria_GestorFragmentos *este);
UVRIA_JOGO(_ZN16CFragmentManager11GetFragmentEPKc) extern const uvria_FragmentoShader *uvria_CFragmentManager_GetFragment(uvria_GestorFragmentos *este, const char *nome);
UVRIA_JOGO(_Z23XGSGetFVFFromDescriptorPK20TXGSVertexDescriptor) extern uint32_t uvria_XGSGetFVFFromDescriptor(const void *descritor);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);
UVRIA_JOGO(_ZN17CXGSShaderBuilderC2EPPK15TShaderFragmentib) extern uvria_ConstrutorShader *uvria_CXGSShaderBuilder_cria(uvria_ConstrutorShader *este, uvria_ItemFragmento_3 *fragmentos, int quantos, bool opcao);
UVRIA_JOGO(_ZN17CXGSShaderBuilder21ConstructVertexShaderEPc) extern void uvria_CXGSShaderBuilder_ConstructVertexShader(uvria_ConstrutorShader *este, char *texto);
UVRIA_JOGO(_ZN17CXGSShaderBuilder20ConstructPixelShaderEPcb) extern void uvria_CXGSShaderBuilder_ConstructPixelShader(uvria_ConstrutorShader *este, char *texto, bool opcao);
UVRIA_JOGO(_Z31XGSGraphics_CalculateVertexSizeiPiS_) extern int uvria_XGSGraphics_CalculateVertexSize(uint32_t formato, int *indices, int *passo);
UVRIA_JOGO(_Z30XGSShaders_GetUniformLocationsiPPKcS1_) extern void uvria_XGSShaders_GetUniformLocations(int programa, const char *const *vertice, const char *const *ponto);
UVRIA_JOGO(glCreateShader) extern uint32_t uvria_glCreateShader(uint32_t tipo);
UVRIA_JOGO(glShaderSource) extern void uvria_glShaderSource(uint32_t shader, int partes, const char *const *textos, const int *tamanhos);
UVRIA_JOGO(glCreateProgram) extern uint32_t uvria_glCreateProgram(void);
UVRIA_JOGO(glAttachShader) extern void uvria_glAttachShader(uint32_t programa, uint32_t shader);
UVRIA_JOGO(glBindAttribLocation) extern void uvria_glBindAttribLocation(uint32_t programa, uint32_t lugar, const char *nome);
UVRIA_JOGO(glGetProgramiv) extern void uvria_glGetProgramiv(uint32_t programa, uint32_t qual, int32_t *valor);
UVRIA_JOGO(glValidateProgram) extern void uvria_glValidateProgram(uint32_t programa);
UVRIA_JOGO(func_0038bc6c) extern void uvria_XGSShaders_compila(uint32_t shader);
UVRIA_JOGO(func_0038bd04) extern void uvria_XGSShaders_liga(uint32_t programa);
UVRIA_JOGO(func_0038bd9c) extern void uvria_XGSShaders_ligaSamplers(int32_t lugar);
enum { UVRIA_PRIMEIRO_MONTADO = 8, UVRIA_PRIMEIRO_MATERIAL = 32, UVRIA_TEXTO_SHADER = 0x10000 };

static bool acha(uint32_t chave, uint32_t formato, int32_t *lugar)     /* já montado, ou o primeiro lugar vago */
{
    for (*lugar = UVRIA_PRIMEIRO_MONTADO; *lugar < UVRIA_PRIMEIRO_MATERIAL; ++*lugar) {
        const uvria_Programa_3 *p = &uvria_XGS_Shaders[*lugar];
        if (uvria_g_iShaderHash[*lugar] == chave && p->formato == formato) return true;
        if (!p->programa) return false;
    }
    return false;
}
static void marca_constantes(uint32_t *usadas, const char lista[32])   /* a lista acaba em 0xff */
{
    for (int32_t i = 0; i < 32 && (uint8_t)lista[i] != 0xff; i++) usadas[(uint8_t)lista[i] >> 5] |= 1u << ((uint8_t)lista[i] & 31);
}
static void envia(uvria_Programa_3 *p, const char *vertice, const char *ponto, const char *const entradas[6])
{
    int32_t valido = 0;
    p->vertice = uvria_glCreateShader(0x8b31);
    p->ponto = uvria_glCreateShader(0x8b30);
    uvria_glShaderSource(p->vertice, 1, &vertice, 0);
    uvria_glShaderSource(p->ponto, 1, &ponto, 0);
    uvria_XGSShaders_compila(p->vertice);
    uvria_XGSShaders_compila(p->ponto);
    p->programa = uvria_glCreateProgram();
    uvria_glAttachShader(p->programa, p->vertice);
    uvria_glAttachShader(p->programa, p->ponto);
    for (uint32_t i = 0; i < 6; i++) uvria_glBindAttribLocation(p->programa, i, entradas[i]);
    uvria_XGSShaders_liga(p->programa);
    uvria_glValidateProgram(p->programa);
    uvria_glGetProgramiv(p->programa, 0x8b83, &valido);
}

/* _Z15XGSCreateShaderPK16TFragmentRequestiP20TXGSVertexDescriptorbb @0038c1b8
 * : defeito da original: com os 24 lugares ocupados, o programa novo cai no 32, que é o primeiro dos materiais.
*/
int32_t uvria_XGSCreateShader(const uvria_PedidoFragmento_3 *pedidos, int32_t quantos, const void *descritor, bool opcao, bool sem_uso)
{
    (void)sem_uso;
    static const char *const ENTRADAS[6] = {"i_vPosition", "i_vNormal", "i_vColour0", "i_vTexCoord0", "i_vTexCoord1", "i_vTangent"};
    uint32_t chave = uvria_XGSHash_dados(pedidos, quantos * (int)sizeof *pedidos);
    uvria_GestorFragmentos *gestor = uvria_g_pFragmentManager;
    chave += uvria_g_bShadowLightingEnabled + uvria_g_bBloomEnabled * 2;
    if (gestor->alterado) uvria_CFragmentManager_GenerateLibHash(gestor);
    chave += gestor->chave;
    uint32_t formato = uvria_XGSGetFVFFromDescriptor(descritor);
    int32_t lugar;
    if (acha(chave, formato, &lugar)) return lugar;

    uvria_g_iShaderHash[lugar] = chave;
    uvria_ItemFragmento_3 *fragmentos = uvria_novo_vetor(quantos * sizeof *fragmentos, 0, 0);
    for (int32_t i = 0; i < quantos; i++) {
        fragmentos[i].fragmento = uvria_CFragmentManager_GetFragment(uvria_g_pFragmentManager, pedidos[i].nome);
        marca_constantes(uvria_g_tShaderConstantFlags[lugar].vertice, fragmentos[i].fragmento->entradas);
        marca_constantes(uvria_g_tShaderConstantFlags[lugar].ponto, fragmentos[i].fragmento->saidas);
    }
    char *vertice = uvria_novo_vetor(UVRIA_TEXTO_SHADER, 0, 0), *ponto = uvria_novo_vetor(UVRIA_TEXTO_SHADER, 0, 0);
    memcpy(vertice, UVRIA_CONSTANTES_VERTICE_3, sizeof UVRIA_CONSTANTES_VERTICE_3);
    strcpy(ponto, "#ifdef GL_FRAGMENT_PRECISION_HIGH\nprecision highp float;\n#else\nprecision mediump float;\n#endif\n\n");
    memcpy(ponto + strlen(ponto), UVRIA_CONSTANTES_PONTO_3, sizeof UVRIA_CONSTANTES_PONTO_3);
    uvria_ConstrutorShader construtor;
    uvria_CXGSShaderBuilder_cria(&construtor, fragmentos, quantos, opcao);
    uvria_CXGSShaderBuilder_ConstructVertexShader(&construtor, vertice);
    uvria_CXGSShaderBuilder_ConstructPixelShader(&construtor, ponto, false);
    uvria_Programa_3 *p = &uvria_XGS_Shaders[lugar];
    p->formato = formato;
    p->tamanho_vertice = uvria_XGSGraphics_CalculateVertexSize(formato, 0, 0);
    envia(p, vertice, ponto, ENTRADAS);
    uvria_XGSShaders_GetUniformLocations(lugar, uvria_nomesConstantesVertice, uvria_nomesConstantesPonto);
    uvria_XGSShaders_ligaSamplers(lugar);
    if (fragmentos) uvria_apaga_vetor(fragmentos);
    if (ponto) uvria_apaga_vetor(ponto);
    if (vertice) uvria_apaga_vetor(vertice);
    return lugar;
}

/* _Z24PlatformCreateUserShaderP22CXGSMatLibShaderBinaryiPPKcS3_Pv @0038ccf4 : programa de um material, com os textos já prontos
*/
void uvria_PlatformCreateUserShader(const uvria_BinarioShader *binario, int32_t qual, const char *const *nomes_vs, const char *const *nomes_ps, void *usuario)
{
    static const char *const ENTRADAS[6] = {"i_vPosition", "i_vNormal", "i_vColour", "i_vTex0", "i_vTex1", "i_vTangent"};
    (void)binario; (void)usuario;
    const uvria_ShaderUsuario *s = &uvria_g_tUserShaders[qual];
    const int32_t lugar = UVRIA_PRIMEIRO_MATERIAL + qual;
    uvria_Programa_3 *p = &uvria_XGS_Shaders[lugar];
    p->formato = uvria_XGSGetFVFFromDescriptor(s->descritor);
    p->tamanho_vertice = (uint32_t)uvria_XGSGraphics_CalculateVertexSize(p->formato, 0, 0);
    envia(p, s->texto_vertice, s->texto_pixel, ENTRADAS);
    uvria_XGSShaders_GetUniformLocations(lugar, nomes_vs, nomes_ps);
    uvria_XGSShaders_ligaSamplers(lugar);
}
