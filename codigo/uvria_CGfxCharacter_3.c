/* Personagem em campo: criação, aparência, amostras da animação e matrizes dos ossos. */
#include "uvria_CGfxCharacter_3.h"
#include "uvria_CMatchSetup.h"
#include "uvria_SAT.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_OSSOS 36
#define UVRIA_PI 3.14159274f
#define UVRIA_GIRO 0.000122070312f          /* 1/8192: meia volta = 0x2000 */
typedef struct {
    uint8_t desconhecido_00[8 + UVRIA_PONTEIROS(2)], tipo, desconhecido_09[3];
    uint32_t marcas;                        /* 0xc: 8 e 0x180 escolhem a corrida, 0x100 e 0x800 o lado espelhado */
    uint8_t desconhecido_10[0x5c - 0x10 + UVRIA_PONTEIROS(2)]; int16_t quadros;
    uint8_t desconhecido_5e[6]; int16_t direcao;                            /* 0x64 */
    uint8_t desconhecido_66[8]; int16_t quadros_ciclo;                      /* 0x6e */
    uint8_t desconhecido_70[0x84 - 0x70];
} uvria_InfoAnimChar_3;
typedef struct { uint8_t desconhecido_0[0x8aab + UVRIA_PONTEIROS(93)], lados_trocados; } uvria_TGameChar_3;
typedef struct {
    uint8_t desconhecido_00[0x18]; uint32_t cores[2][10];                   /* 0x18, por uniforme */
    uint8_t desconhecido_68[0xe0 - 0x68]; int32_t fonte;
} uvria_TimeChar_3;
UVRIA_LAYOUT_FIXO(uvria_TimeChar_3, fonte, 0xe0);
enum { UVRIA_TIPO_FIGURANTE = 2 };
enum { UVRIA_ADERECO_BRACADEIRA = 4, UVRIA_ADERECO_LUVAS = 0x80 };

UVRIA_JOGO(_ZN13CGfxCharacter19s_pDefaultBodyModelE) extern uvria_ParteChar_3 uvria_modelos_corpo[UVRIA_CORPOS];
UVRIA_JOGO(_ZN13CGfxCharacter19s_pDefaultHairModelE) extern uvria_ParteChar_3 uvria_modelos_cabelo[UVRIA_CABELOS];
UVRIA_JOGO(_ZN13CGfxCharacter19s_pDefaultHeadModelE) extern uvria_ParteChar_3 uvria_modelos_cabeca[UVRIA_CABECAS];
UVRIA_JOGO(_ZN13CGfxCharacter21s_pDefaultShadowModelE) extern uvria_ModeloChar_3 *uvria_modelo_sombra;
UVRIA_JOGO(tGame) extern uvria_TGameChar_3 uvria_tGame;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN8CContext17m_iCurrentContextE) extern int32_t uvria_CContext_m_iCurrentContext;
UVRIA_JOGO(GFXPLAYER_iKitTextureID) extern int32_t uvria_GFXPLAYER_iKitTextureID[7];
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_InfoAnimChar_3 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN12CAnimManager15s_iStandardWalkE) extern int uvria_CAnimManager_s_iStandardWalk[4];
UVRIA_JOGO(_ZN12CAnimManager17s_iStandardSprintE) extern int uvria_CAnimManager_s_iStandardSprint[3];
UVRIA_JOGO(_ZN13CGfxCharacter26s_iWalkDirectionAnimLookUpE) extern int32_t uvria_CGfxCharacter_s_iWalkDirectionAnimLookUp[8];
UVRIA_JOGO(_ZN13CGfxCharacter10s_pAnimLibE) extern void *uvria_CGfxCharacter_biblioteca_animacao;
UVRIA_JOGO(_ZN13CGfxCharacter8s_iCountE) extern int uvria_CGfxCharacter_s_iCount;
UVRIA_JOGO(_ZN13CGfxCharacter13s_iAtlasCountE) extern int32_t uvria_CGfxCharacter_s_iAtlasCount;
UVRIA_JOGO(_ZN13CGfxCharacter15CHAR_MEGA_NUM_XE) extern int uvria_CHAR_MEGA_NUM_X;
UVRIA_JOGO(_ZN13CGfxCharacter15CHAR_MEGA_NUM_YE) extern int uvria_CHAR_MEGA_NUM_Y;
UVRIA_JOGO(_ZN13CGfxCharacter17s_iGlovesTexturesE) extern int32_t uvria_CGfxCharacter_s_iGlovesTextures[5];
UVRIA_JOGO(_ZN13CGfxCharacter21s_iFacialHairTexturesE) extern int32_t uvria_CGfxCharacter_s_iFacialHairTextures[7];
UVRIA_JOGO(_ZN13CGfxCharacter15s_iSkinTexturesE) extern int32_t uvria_CGfxCharacter_s_iSkinTextures[6][3];
UVRIA_JOGO(_ZN13CGfxCharacter16s_iBootsTexturesE) extern int32_t uvria_CGfxCharacter_s_iBootsTextures[11];
UVRIA_JOGO(_ZN13CGfxCharacter15s_iSuitTexturesE) extern int32_t uvria_CGfxCharacter_s_iSuitTextures[7];
UVRIA_JOGO(__modsi3) extern int32_t uvria_resto_inteiro(int32_t dividendo, int32_t divisor);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z18XSYS_RandomGetSeedv) extern int uvria_XSYS_RandomGetSeed(void);
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int32_t semente);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int valor, int a, int b, int c, int d);
UVRIA_JOGO(_ZN8CAnimLib7GetAnimEi) extern const uvria_AnimSAT *uvria_CAnimLib_GetAnim(void *este, int32_t qual);
UVRIA_JOGO(_Z17SAT_CreateSamplesP15TSATFrameSampleP12TSATAnim_TSXf) extern void uvria_SAT_CreateSamples(uvria_AmostraSAT *amostras, const uvria_AnimSAT *anim, float tempo);
UVRIA_JOGO(_Z16SAT_BlendSamplesP15TSATFrameSampleiS0_S0_f) extern void uvria_SAT_BlendSamples(uvria_AmostraSAT *saida, int total, const uvria_AmostraSAT *a, const uvria_AmostraSAT *b, float t);
UVRIA_JOGO(_Z18SAT_CreateMatricesP12TSATAnim_TSXP12CXGSMatrix32P15TSATFrameSampleiP19TXGSHierarchyHeaderS2_) extern void uvria_SAT_CreateMatrices(const uvria_AnimSAT *anim, uvria_CXGSMatrix32 *matrizes, const uvria_AmostraSAT *amostras, int total, struct uvria_HierarquiaChar_3 *h, const uvria_CXGSMatrix32 *base);
UVRIA_JOGO(_Z23SAT_CreateMatrixPartialiiP12CXGSMatrix32P15TSATFrameSampleP19TXGSHierarchyHeader) extern void uvria_SAT_CreateMatrixPartial(int indice, int pai, uvria_CXGSMatrix32 *matrizes, const uvria_AmostraSAT *amostras, struct uvria_HierarquiaChar_3 *h);
UVRIA_JOGO(_Z20VectorMatrixMultiplyR12CXGSVector32RKS_RK12CXGSMatrix32) extern void uvria_VectorMatrixMultiply(uvria_CXGSVector32 *, const uvria_CXGSVector32 *, const uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_TimeChar_3 *uvria_CDataBase_GetTeamByID(int32_t time);
UVRIA_JOGO(_ZN9CGameData15GetRolePlayerIDEi7TTDRole) extern uint32_t uvria_CGameData_GetRolePlayerID(int32_t time, uint32_t papel);
UVRIA_JOGO(_ZN8CGfxKits9GetColourEii11ETeamColourbbi) extern uint32_t uvria_CGfxKits_GetColour(int id, int uniforme, unsigned cor, bool goleiro, bool custom, int lado);
UVRIA_JOGO(_ZN13CGfxCharacter9UpdateUVsEPP9CXGSModeliPP3TUV) extern void uvria_CGfxCharacter_UpdateUVs(uvria_Char_3 *este, uvria_ModeloChar_3 **modelos, int quantidade, uvria_CXGSVector32x2 **uvs);
UVRIA_JOGO(_ZN13CGfxCharacter19CreateAtlasTexturesEP11TPlayerInfoiiii) extern void uvria_CGfxCharacter_CreateAtlasTextures(uvria_Char_3 *este, const uvria_FichaChar_3 *ficha, uint32_t cor_nome, uint32_t cor_numero, uint32_t cor_borda, int32_t fonte);

static bool chance(int por_cento) { return uvria_XSYS_Random(100) < por_cento; }
static void veste(uvria_ModeloChar_3 **parte, const uvria_ParteChar_3 *modelo)
{
    for (int i = 0; i < UVRIA_DETALHES; i++) parte[i] = modelo->nivel[i];
}

static int32_t uniforme_sorteado(const uvria_FichaChar_3 *ficha)      /* 0 e 2 manga curta, 1 e 3 manga comprida */
{
    int32_t corpo = 2;
    if (uvria_CContext_m_iCurrentContext) {                         /* no frio, mais gente de manga comprida */
        int32_t temperatura = uvria_CMatchSetup_ms_tInfo.temperatura, sorte = uvria_XSYS_Random(100);
        if (sorte < uvria_XMATH_InterpolateClamp(temperatura, 0, 35, 90, 10)) corpo = 3;
        if (chance(50)) corpo -= 2;
    }
    if (ficha && ficha->manga == 2) corpo = chance(50) ? 3 : 1;
    else if (ficha && ficha->manga == 1) corpo = chance(50) ? 2 : 0;
    return corpo;
}

static void aparencia_da_ficha(uvria_Char_3 *este, const uvria_FichaChar_3 *ficha)
{
    static const uint32_t CORES_CABELO[8] = {0xff000000, 0xff301710, 0xff644436, 0xff191010, 0xffa57c46, 0xff85673c, 0xff91521b, 0xffb0b0b0};
    int32_t corpo = este->modelo_corpo, cabeca = ficha->cabeca & 7;
    if (este->tecnico) corpo = ficha->roupa_tecnico == 0 ? 4 : ficha->roupa_tecnico == 1 ? 5 : corpo;
    else corpo = ficha->manga == 1 ? 2 : ficha->manga == 2 ? 3 : corpo;
    if (corpo != este->modelo_corpo) {
        veste(este->corpo, &uvria_modelos_corpo[corpo]);
        este->modelo_corpo = corpo;
    }
    if (ficha->cabelo != este->modelo_cabelo) {
        veste(este->cabelo, &uvria_modelos_cabelo[ficha->cabelo]);
        este->modelo_cabelo = ficha->cabelo;
    }
    if (cabeca != este->modelo_cabeca) {
        veste(este->cabeca, &uvria_modelos_cabeca[cabeca]);
        este->modelo_cabeca = cabeca;
    }
    este->textura_barba = ficha->barba ? uvria_CGfxCharacter_s_iFacialHairTextures[ficha->barba - 1] : -1;
    este->cor_barba = CORES_CABELO[ficha->cor_cabelo];
    este->rosto = ficha->rosto;
    este->textura_pele = uvria_CGfxCharacter_s_iSkinTextures[ficha->pele][ficha->rosto];
    este->cor_cabelo = ficha->cor_cabelo;
}
static void aparencia_sorteada(uvria_Char_3 *este)
{
    static const uint8_t ATE[17] = {11, 13, 22, 23, 27, 36, 41, 46, 52, 55, 64, 65, 72, 0, 73, 79, 82};    /* o cabelo 13 nunca sai */
    int32_t sorte = uvria_XSYS_Random(81), cabelo = -1;
    for (int i = 0; i < 17 && cabelo < 0; i++) if (sorte < ATE[i]) cabelo = i;
    if (cabelo != este->modelo_cabelo) {
        veste(este->cabelo, &uvria_modelos_cabelo[cabelo]);
        este->modelo_cabelo = cabelo;
    }
    int32_t cabeca = uvria_XSYS_Random(8);
    if (cabeca != este->modelo_cabeca) {
        veste(este->cabeca, &uvria_modelos_cabeca[cabeca]);
        este->modelo_cabeca = cabeca;
    }
    int32_t barba = uvria_XSYS_Random(8);
    este->textura_barba = barba ? uvria_CGfxCharacter_s_iFacialHairTextures[barba - 1] : -1;
    este->cor_barba = 0xff301710;
    este->rosto = uvria_XSYS_Random(3);
    este->textura_pele = uvria_CGfxCharacter_s_iSkinTextures[uvria_XSYS_Random(6)][este->rosto];
    este->cor_cabelo = 1;
}
static int32_t luvas(uvria_FichaChar_3 *ficha)                       /* sorteadas uma vez por jogador, sem mexer no sorteio do jogo */
{
    if (ficha->luvas == -1 || ficha->luvas >= 5) {
        int32_t semente = uvria_XSYS_RandomGetSeed();
        uvria_XSYS_RandomSetSeed(ficha->id);
        ficha->luvas = (int8_t)uvria_XSYS_Random(5);
        uvria_XSYS_RandomSetSeed(semente);
    }
    return uvria_CGfxCharacter_s_iGlovesTextures[ficha->luvas];
}
static int32_t chuteira(const uvria_Char_3 *este, const uvria_FichaChar_3 *ficha)
{
    if (!ficha) return uvria_CGfxCharacter_s_iBootsTextures[0];
    int32_t semente = uvria_XSYS_RandomGetSeed(), qual = ficha->chuteira;
    uvria_XSYS_RandomSetSeed(ficha->id + este->equipe * 10);
    if (qual == 11) qual = uvria_XSYS_Random(10) <= 4 ? 0 : uvria_XSYS_Random(11);
    int32_t textura = uvria_CGfxCharacter_s_iBootsTextures[qual];
    uvria_XSYS_RandomSetSeed(semente);
    return textura;
}
static void uniforme(uvria_Char_3 *este, const uvria_FichaChar_3 *ficha, const uvria_TimeChar_3 *time, int32_t trocado, int32_t lado)
{
    int32_t cor = este->tipo ^ trocado;
    if (este->tipo == UVRIA_TIPO_FIGURANTE) {
        este->uniforme = uvria_GFXPLAYER_iKitTextureID[4];
        uvria_CGfxCharacter_CreateAtlasTextures(este, NULL, 0, 0, 0, 4);
    } else if (este->goleiro && !este->juiz) {
        bool fora = este->tipo != trocado;
        este->uniforme = uvria_GFXPLAYER_iKitTextureID[fora ? 3 : 2];
        const int32_t *kit = &uvria_CMatchSetup_ms_tInfo.uniformes_goleiro[fora];
        uint32_t nome = uvria_CGfxKits_GetColour(este->equipe, *kit, 2, true, true, lado);
        uint32_t numero = uvria_CGfxKits_GetColour(este->equipe, *kit, 6, true, true, lado);
        uint32_t borda = uvria_CGfxKits_GetColour(este->equipe, *kit, 0, true, true, lado);
        uvria_CGfxCharacter_CreateAtlasTextures(este, ficha, nome, numero, borda, time->fonte + 4);
    } else if (este->tecnico) {
        este->uniforme = uvria_GFXPLAYER_iKitTextureID[cor];
        uvria_CGfxCharacter_CreateAtlasTextures(este, NULL, 0, 0, 0, time ? time->fonte + 4 : 4);
    } else {
        const int32_t *kits = uvria_CMatchSetup_ms_tInfo.uniformes;
        uint32_t nome = uvria_CGfxKits_GetColour(este->equipe, kits[cor], 2, false, true, lado);
        uint32_t numero = uvria_CGfxKits_GetColour(este->equipe, kits[este->tipo ^ trocado], 6, false, true, lado);
        cor = este->tipo ^ trocado;
        este->uniforme = uvria_GFXPLAYER_iKitTextureID[este->juiz ? cor + 5 : cor];
        uvria_CGfxCharacter_CreateAtlasTextures(este, ficha, nome, numero, time->cores[kits[cor]][0], time->fonte + 4);
    }
}
static int32_t terno(bool abrigo)
{
    int sorte = uvria_XSYS_Random(100);
    if (abrigo) return uvria_CGfxCharacter_s_iSuitTextures[sorte <= 32 ? 4 : sorte <= 65 ? 5 : 6];
    return uvria_CGfxCharacter_s_iSuitTextures[sorte <= 31 ? 0 : sorte <= 63 ? 1 : sorte <= 95 ? 3 : 2];
}

/* _ZN13CGfxCharacter11SetupPlayerEP11TPlayerInfobi @0017c294
 * Trecho morto: tirar a braçadeira. Os adereços acabaram de ser zerados (sobra no máximo o das luvas), então ela nunca está lá.

 *        ficha.rosto=0..2 ficha.cor_cabelo=0..7 ficha.cabelo=0..16 ficha.pele=0..5 ficha.barba=0..7 ficha.chuteira=0..11 ficha.luvas=-1..5 ficha.manga=0..2 ficha.roupa_tecnico=0..2 ficha.id=0..3
 *        uvria_tGame.lados_trocados=0,1 uvria_CMatchSetup_ms_tInfo.uniformes=0,1 uvria_CMatchSetup_ms_tInfo.uniformes_goleiro=0,1 ret(uvria_CGameData_GetRolePlayerID)=0..3 ret(uvria_CDataBase_GetTeamByID)=0,1,1,1 ret(uvria_XSYS_Random)=0..arg trecho_morto=0x17c8e0 */
void uvria_CGfxCharacter_SetupPlayer(uvria_Char_3 *este, uvria_FichaChar_3 *ficha, bool sem_bracadeira, int32_t lado)
{
    const uvria_TimeChar_3 *time = uvria_CDataBase_GetTeamByID(este->equipe);
    int32_t trocado = uvria_tGame.lados_trocados & 1;
    este->altura = ficha ? (float)ficha->altura / 182.0f : 0.975000024f;
    este->aderecos = este->goleiro ? UVRIA_ADERECO_LUVAS : 0;
    este->textura_luvas = este->goleiro ? luvas(ficha) : -1;
    if (ficha) aparencia_da_ficha(este, ficha);
    else aparencia_sorteada(este);
    uvria_CGfxCharacter_UpdateUVs(este, este->corpo, UVRIA_DETALHES, este->uvs);
    uvria_CGfxCharacter_UpdateUVs(este, este->cabelo, UVRIA_DETALHES, este->uvs + UVRIA_DETALHES);
    uvria_CGfxCharacter_UpdateUVs(este, este->cabeca, UVRIA_DETALHES, este->uvs + 2 * UVRIA_DETALHES);
    este->textura_chuteira = chuteira(este, ficha);
    uniforme(este, ficha, time, trocado, lado);

    if (ficha && !sem_bracadeira && ficha->id == uvria_CGameData_GetRolePlayerID(este->tipo, 0)) este->aderecos |= UVRIA_ADERECO_BRACADEIRA;
    else if (este->aderecos & UVRIA_ADERECO_BRACADEIRA) este->aderecos = 0;
    if (este->tecnico && este->textura_terno < 0) este->textura_terno = terno(este->modelo_corpo == 5);
}

/* _ZN13CGfxCharacterC1EiiiP11TPlayerInfoP7CPlayeri @0017be3c
*/
uvria_Char_3 *uvria_CGfxCharacter_cria(uvria_Char_3 *este, int32_t equipe, int32_t tipo, int32_t numero, uvria_FichaChar_3 *ficha, uvria_AtletaChar_3 *atleta, int32_t atlas)
{
    este->id = uvria_CGfxCharacter_s_iCount++;
    if (atlas >= 0) este->atlas = atlas;
    else {                                                          /* o próximo lugar livre, dando a volta */
        este->atlas = uvria_CGfxCharacter_s_iAtlasCount++;
        uvria_CGfxCharacter_s_iAtlasCount = uvria_resto_inteiro(uvria_CGfxCharacter_s_iAtlasCount, uvria_CHAR_MEGA_NUM_X * uvria_CHAR_MEGA_NUM_Y);
    }
    este->rosto = -1;
    este->equipe = equipe;
    este->tipo = tipo;
    este->numero = numero;
    este->atleta = atleta;
    este->desconhecido_a8 = tipo == UVRIA_TIPO_FIGURANTE;
    este->goleiro = tipo != UVRIA_TIPO_FIGURANTE && (numero == 0 || numero == 11);
    este->juiz = numero >= 11 && numero < 14;
    este->tecnico = numero == 14;
    memset(este->corpo, 0, sizeof este->corpo + sizeof este->cabelo + sizeof este->cabeca + sizeof este->uvs);
    este->cache_anim = -1;
    int32_t corpo;
    if (este->tecnico) {
        este->goleiro = false;
        corpo = !ficha || !ficha->roupa_tecnico ? 4 : ficha->roupa_tecnico == 1 ? 5 : 0;
        este->textura_terno = -1;
    } else corpo = uniforme_sorteado(ficha);
    este->modelo_corpo = corpo;
    veste(este->corpo, &uvria_modelos_corpo[corpo]);
    veste(este->cabelo, &uvria_modelos_cabelo[0]);
    veste(este->cabeca, &uvria_modelos_cabeca[0]);
    este->modelo_cabelo = este->modelo_cabeca = 0;
    este->aderecos = 0;
    este->sombra = uvria_modelo_sombra;
    este->altura = 1.0f;
    este->detalhe_corpo = 0;
    este->detalhe_cabelo = este->detalhe_cabeca = 1;
    este->principal.animacao = 0;
    este->principal.tempo = 0.0f;
    este->principal.mistura = 0;
    este->segunda.animacao = -1;
    uvria_CGfxCharacter_SetupPlayer(este, ficha, false, tipo);
    return este;
}

static float no_mesmo_ponto(const uvria_AnimSAT *de, const uvria_AnimSAT *para, float tempo)       /* o mesmo ponto do ciclo na outra animação */
{
    return tempo * (float)para->dados.versao / (float)de->dados.versao;
}

/* _ZN13CGfxCharacter15GenerateSamplesEP15TSATFrameSampleP13TCharAnimSpec @0017f8f8
 * A mistura vai de parado (0) a andando (0x100), a animação pedida (0x300 a 0x400) e a corrida (0xc00). O primeiro campo da animação é o total de quadros.

 *        direcao=0,0,0,2048,-2048,16383,-1 marcas=0,8,0x80,0x100,0x180,0x108,0x800,0x808,0x900,0x980 */
void uvria_CGfxCharacter_GenerateSamples(uvria_Char_3 *este, uvria_AmostraSAT *saida, const uvria_AnimacaoChar_3 *pedido)
{
    (void)este;
    const uvria_InfoAnimChar_3 *info = &uvria_CAnimManager_s_tAnimData[pedido->animacao];
    const uvria_AnimSAT *base = uvria_CAnimLib_GetAnim(uvria_CGfxCharacter_biblioteca_animacao, pedido->animacao), *outra;
    if (info->tipo != 4 || info->quadros_ciclo != 0x28) {
        uvria_SAT_CreateSamples(saida, base, pedido->tempo);
        return;
    }
    uint32_t marcas = info->marcas, espelho = marcas >> 11 & 1, segundo = marcas >> 8 & 1;
    int32_t mistura = pedido->mistura;
    float peso;
    if (mistura <= 0x300) {
        int32_t qual = info->direcao ? uvria_CGfxCharacter_s_iWalkDirectionAnimLookUp[info->direcao / 2048 & 7]
                                     : uvria_CAnimManager_s_iStandardWalk[pedido->variante % 4] + (int32_t)espelho;
        outra = uvria_CAnimLib_GetAnim(uvria_CGfxCharacter_biblioteca_animacao, qual);
        peso = mistura <= 0x100 ? 1.0f : (float)(mistura - 0x100) * -0.001953125f + 1.0f;
    } else if (mistura <= 0x400 || info->direcao) peso = 0.0f;
    else {
        int32_t qual = marcas & 8 ? (int32_t)(segundo ^ 0x451) : marcas & 0x180 ? (int32_t)(segundo ^ 0x2dd)
                     : uvria_CAnimManager_s_iStandardSprint[pedido->variante % 3] + (int32_t)espelho;
        outra = uvria_CAnimLib_GetAnim(uvria_CGfxCharacter_biblioteca_animacao, qual);
        peso = mistura > 0xc00 ? 1.0f : ((float)mistura + -1024.0f) * 0.00048828125f;
    }
    if (peso == 0.0f) uvria_SAT_CreateSamples(saida, base, pedido->tempo);
    else if (peso == 1.0f) uvria_SAT_CreateSamples(saida, outra, no_mesmo_ponto(base, outra, pedido->tempo));
    else {
        uvria_AmostraSAT a[UVRIA_OSSOS], b[UVRIA_OSSOS];
        uvria_SAT_CreateSamples(a, base, pedido->tempo);
        uvria_SAT_CreateSamples(b, outra, no_mesmo_ponto(base, outra, pedido->tempo));
        uvria_SAT_BlendSamples(saida, UVRIA_OSSOS, a, b, peso);
    }
}

typedef enum { UVRIA_EIXO_X, UVRIA_EIXO_Z } uvria_EixoChar_3;
static void gira(uvria_AmostraSAT *osso, uvria_EixoChar_3 eixo, float metade)         /* multiplica o quatérnio do osso por um giro */
{
    float s = (float)sin((double)metade), rw = (float)cos((double)metade), rx = eixo == UVRIA_EIXO_X ? s : 0.0f, ry = 0.0f, rz = eixo == UVRIA_EIXO_Z ? s : 0.0f;
    float x = osso->q[0], y = osso->q[1], z = osso->q[2], w = osso->q[3];
    osso->q[0] = ((w * rx + rw * x) + z * ry) - y * rz;
    osso->q[1] = x * rz + (w * ry + (rw * y - z * rx));
    osso->q[2] = w * rz + ((y * rx + rw * z) - x * ry);
    osso->q[3] = ((rw * w - x * rx) - y * ry) - z * rz;
}
static bool vale_girar(float angulo) { return angulo < -0.1f || angulo > 0.1f; }
static int32_t desvio_do_corpo(const uvria_Char_3 *este)             /* quanto o peito está fora da direção do corpo, até 1/8 de volta */
{
    const uvria_CXGSMatrix32 *peito = &este->ossos[2];
    uvria_CXGSVector32 frente = {0.0f, 1.0f, 0.0f}, v;
    uvria_VectorMatrixMultiply(&v, &frente, peito);
    v.x -= peito->m[3][0];
    v.y -= peito->m[3][1];
    v.z -= peito->m[3][2];
    int32_t giro = (int32_t)(atan2((double)v.z, (double)v.x) * 8192.0 / (double)UVRIA_PI);
    giro = ((giro + este->atleta->direcao + este->atleta->direcao_corpo + 0x3000) & 0x3fff) - 0x2000;
    return giro < -0x800 ? -0x800 : giro > 0x800 ? 0x800 : giro;
}

/* _ZN13CGfxCharacter14UpdateMatricesEP12CXGSMatrix32 @0017fda0
 * GenerateSamples não usa o personagem, e a original passa lixo nesse argumento.

 *        vira_corpo=0,0,1,-1,3,7,100,-100,300,-300,1024 direcao=0..16383 direcao_corpo=0..16383 atleta=! */
void uvria_CGfxCharacter_UpdateMatrices(uvria_Char_3 *este, const uvria_CXGSMatrix32 *base)
{
    uvria_AmostraSAT amostras[UVRIA_OSSOS];
    uvria_ModeloChar_3 *modelo = este->corpo[este->detalhe_corpo];
    este->principal.variante = este->segunda.variante = este->atleta->variante;
    if (este->segunda.animacao >= 0) {
        uvria_AmostraSAT a[UVRIA_OSSOS], b[UVRIA_OSSOS];
        uvria_CGfxCharacter_GenerateSamples(este, a, &este->principal);
        uvria_CGfxCharacter_GenerateSamples(este, b, &este->segunda);
        if (vale_girar(este->angulo_mistura)) gira(&b[0], UVRIA_EIXO_Z, este->angulo_mistura * 0.5f);
        uvria_SAT_BlendSamples(amostras, UVRIA_OSSOS, b, a, este->peso_mistura);
    } else uvria_CGfxCharacter_GenerateSamples(este, amostras, &este->principal);

    float inclina = (float)este->atleta->inclina * UVRIA_PI * UVRIA_GIRO;
    if (vale_girar(inclina)) {                                      /* a perna de fora da curva */
        uvria_AmostraSAT *perna = &amostras[inclina > 0.0f ? 24 : 8];
        gira(perna, UVRIA_EIXO_Z, inclina * (inclina > 0.0f ? 0.5f : -0.5f));
        gira(perna, UVRIA_EIXO_X, inclina * 0.5f);
    }
    uvria_SAT_CreateMatrices(uvria_CAnimLib_GetAnim(uvria_CGfxCharacter_biblioteca_animacao, 0), este->ossos, amostras, UVRIA_OSSOS, *modelo->hierarquia, base);

    int32_t vira = este->atleta->vira_corpo;
    if (!vira) return;
    vira = desvio_do_corpo(este) * vira / 8;
    if (!vira) return;
    float angulo = (float)vira * UVRIA_PI * UVRIA_GIRO;
    if (vale_girar(angulo)) gira(&amostras[2], UVRIA_EIXO_X, angulo * 0.5f);
    uvria_SAT_CreateMatrixPartial(2, 17, este->ossos, amostras, *modelo->hierarquia);
}
