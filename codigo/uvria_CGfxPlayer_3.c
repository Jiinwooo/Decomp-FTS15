/* Jogadores em campo: criação dos personagens, detalhe pela distância da câmera e posição de um osso. */
#include "uvria_CGfxCharacter_3.h"
#pragma STDC FP_CONTRACT OFF
#define UVRIA_PERSONAGENS 33        /* 22 titulares, 3 do trio de arbitragem e 4 fora do campo por equipe */
#define UVRIA_ADERECO_BRACADEIRA 0x80u
#define UVRIA_ADERECO_BANDEIRA 1u
typedef struct {
    uint8_t desconhecido_000[2]; uint16_t direcao; uvria_TPoint3D posicao;                  /* 0x04 */
    uint8_t desconhecido_010[0x2e - 0x10], fora; uint8_t desconhecido_02f[0x38 - 0x2f];
    int32_t animacao, tempo; uint8_t desconhecido_040[4]; int32_t animacao_1, tempo_1;      /* 0x38 */
    uint8_t desconhecido_04c[4]; int16_t angulo_mistura, peso_mistura;                      /* 0x50 */
    uint8_t desconhecido_054[0x102 - 0x54 + UVRIA_PONTEIROS(1)]; uint16_t altura; uint8_t desconhecido_104[0x174 - 0x104];
} uvria_JogadorGfx_3;
UVRIA_LAYOUT_FIXO(uvria_JogadorGfx_3, animacao, 0x38);
UVRIA_LAYOUT_FIXO(uvria_JogadorGfx_3, angulo_mistura, 0x50);
UVRIA_TAMANHO32(uvria_JogadorGfx_3, 0x174);
typedef struct { int32_t id; uint8_t desconhecido_0004[0x10ec - 0x4]; uvria_FichaChar_3 *fichas, *tecnico; uint8_t desconhecido_10f4[4 + UVRIA_PONTEIROS(1)]; } uvria_EquipeGfx_3;
UVRIA_TAMANHO32(uvria_EquipeGfx_3, 0x10f8);
typedef struct {
    uint8_t desconhecido_0000[0x14 + UVRIA_PONTEIROS(3)]; uvria_JogadorGfx_3 *titulares[2][11]; uint8_t desconhecido_006c[0x2840 - 0x6c + UVRIA_PONTEIROS(10)];
    uvria_EquipeGfx_3 equipes[2];
    uvria_JogadorGfx_3 lista[UVRIA_PERSONAGENS];                                            /* 0x4a30 */
} uvria_JogoGfx_3;
UVRIA_LAYOUT32(uvria_JogoGfx_3, lista, 0x4a30);
typedef struct { float detalhe, detalhe_parado; } uvria_EspecificacaoGfx_3;
typedef struct { uvria_CXGSVector32 centro; float raio, raio_quadrado; } uvria_EsferaGfx_3;
typedef struct { uint8_t desconhecido_00[0x5c + UVRIA_PONTEIROS(4)]; int16_t quadros; uint8_t desconhecido_5e[0x84 - 0x5e]; } uvria_DadosAnimGfx_3;
UVRIA_TAMANHO32(uvria_DadosAnimGfx_3, 0x84);
typedef struct uvria_AnimSAT uvria_AnimSAT;
typedef struct { int16_t x, y, z; } uvria_OssoGfx_3;

UVRIA_JOGO(tGame) extern uvria_JogoGfx_3 uvria_tGame;
UVRIA_JOGO(GFXSPEC_pSpecification) extern uvria_EspecificacaoGfx_3 *uvria_GFXSPEC_pSpecification;
UVRIA_JOGO(GFXPLAYER_fLODBiasGlobal) extern float uvria_GFXPLAYER_fLODBiasGlobal;
UVRIA_JOGO(GFXPLAYER_iNumCharacters) extern int uvria_GFXPLAYER_iNumCharacters;
UVRIA_JOGO(GFXPLAYER_mPlayerMat) extern uvria_CXGSMatrix32 uvria_GFXPLAYER_mPlayerMat[UVRIA_PERSONAGENS];
UVRIA_JOGO(GFXPLAYER_pPlayer) extern uvria_Char_3 *uvria_placar_jogadores[UVRIA_PERSONAGENS];
UVRIA_JOGO(GFXPLAYER_bPlayerShadowVisible) extern bool uvria_GFXPLAYER_bPlayerShadowVisible[UVRIA_PERSONAGENS];
UVRIA_JOGO(GFXPLAYER_bPlayerVisible) extern bool uvria_GFXPLAYER_bPlayerVisible[UVRIA_PERSONAGENS];
UVRIA_JOGO(GFXCAMERA_fFOV) extern float uvria_GFXCAMERA_fFOV;
UVRIA_JOGO(_ZN12CAnimManager11s_tAnimDataE) extern uvria_DadosAnimGfx_3 *uvria_CAnimManager_s_tAnimData;
UVRIA_JOGO(_ZN13CGfxCharacter10s_pAnimLibE) extern void *uvria_CGfxCharacter_biblioteca_animacao;
UVRIA_JOGO(_ZN8CAnimLib7GetAnimEi) extern const uvria_AnimSAT *uvria_CAnimLib_GetAnim(void *este, int32_t qual);
UVRIA_JOGO(_Z22SAT_GetBonePosExplicitPsP12TSATAnim_TSXif) extern void uvria_SAT_GetBonePosExplicit(uvria_OssoGfx_3 *saida, const uvria_AnimSAT *anim, int osso, float tempo);
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_ZN9CGameLoop8IsPausedEv) extern bool uvria_CGameLoop_IsPaused(void);
UVRIA_JOGO(_ZN13CGfxCharacter12UpdateMatrixEP12CXGSMatrix32) extern void uvria_CGfxCharacter_UpdateMatrix(uvria_Char_3 *, uvria_CXGSMatrix32 *saida);
UVRIA_JOGO(_ZN13CGfxCharacter15UpdateAnimationEb) extern bool uvria_CGfxCharacter_UpdateAnimation(uvria_Char_3 *, bool atualiza);
UVRIA_JOGO(_ZN13CGfxCharacter14UpdateMatricesEP12CXGSMatrix32) extern void uvria_CGfxCharacter_UpdateMatrices(uvria_Char_3 *, uvria_CXGSMatrix32 *);
UVRIA_JOGO(_ZN13CGfxCharacter6SetLODEii) extern void uvria_CGfxCharacter_SetLOD(uvria_Char_3 *, int detalhe, int nivel);
UVRIA_JOGO(_ZN13CGfxCharacter16SetMegaAtlasDimsEiiii) extern void uvria_CGfxCharacter_SetMegaAtlasDims(int largura, int altura, int colunas, int linhas);
UVRIA_JOGO(_ZN13CGfxCharacterC1EiiiP11TPlayerInfoP7CPlayeri) extern uvria_Char_3 *uvria_CGfxCharacter_cria(uvria_Char_3 *, int32_t equipe, int32_t tipo, int32_t numero, uvria_FichaChar_3 *ficha, uvria_JogadorGfx_3 *atleta, int32_t atlas);
UVRIA_JOGO(_ZN10CXGSCamera17IsSphereInFrustumERK12CXGSSphere32Pb) extern bool uvria_CXGSCamera_IsSphereInFrustum(const uvria_EsferaGfx_3 *, bool *);
UVRIA_JOGO(_ZN10CXGSCamera11GetPositionER12CXGSVector32) extern void uvria_CXGSCamera_GetPosition(uvria_CXGSVector32 *olho);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t bytes, int32_t heap, int32_t marca);

static int32_t nivel_de_detalhe(uvria_CXGSVector32 centro, float fator)
{
    uvria_CXGSVector32 camera;
    uvria_CXGSCamera_GetPosition(&camera);
    float x = camera.x - centro.x, y = camera.y - centro.y, z = camera.z - centro.z;
    float tamanho = fator * sqrtf(x * x + y * y + z * z) * uvria_GFXCAMERA_fFOV / 0.529678106f;
    return tamanho > 40.0f ? 4 : tamanho > 20.0f ? 3 : tamanho > 10.0f ? 2 : tamanho > 5.0f ? 1 : 0;
}

/* _ZN10CGfxPlayer11SkinPlayersEv @00187c40

 *        uvria_GFXPLAYER_mPlayerMat.m=-9.0..9.0 olho.x=-9.0..9.0 olho.y=0.0..10.0 olho.z=-9.0..9.0 */
void uvria_CGfxPlayer_SkinPlayers(void)
{
    float fator = uvria_GFXPLAYER_fLODBiasGlobal;
    bool parado = uvria_CReplay_Playing() || uvria_CGameLoop_IsPaused();
    if (uvria_GFXPLAYER_iNumCharacters < 1) return;
    fator *= parado ? uvria_GFXSPEC_pSpecification->detalhe_parado : uvria_GFXSPEC_pSpecification->detalhe;
    for (int32_t i = 0; i < uvria_GFXPLAYER_iNumCharacters; i++) {
        uvria_Char_3 *personagem = uvria_placar_jogadores[i];
        uvria_CXGSMatrix32 *matriz = &uvria_GFXPLAYER_mPlayerMat[i];
        const uvria_AtletaChar_3 *atleta = personagem->atleta;
        uvria_CGfxCharacter_UpdateMatrix(personagem, matriz);
        uvria_CXGSVector32 pes = {matriz->m[3][0], matriz->m[3][1], matriz->m[3][2]};
        uvria_EsferaGfx_3 com_sombra = {{pes.x + 0.0f, pes.y + 0.5f, pes.z + 0.0f}, 2.20000005f, 4.84000015f};
        uvria_GFXPLAYER_bPlayerVisible[i] = false;
        uvria_GFXPLAYER_bPlayerShadowVisible[i] = false;
        if (!uvria_CXGSCamera_IsSphereInFrustum(&com_sombra, NULL) || atleta->fora) continue;
        uvria_GFXPLAYER_bPlayerShadowVisible[i] = true;
        uvria_EsferaGfx_3 corpo = {com_sombra.centro, 1.0f, 1.0f};
        if (uvria_CXGSCamera_IsSphereInFrustum(&corpo, NULL)) {
            uvria_GFXPLAYER_bPlayerVisible[i] = true;
            int32_t nivel = nivel_de_detalhe(pes, fator);
            uvria_CGfxCharacter_SetLOD(personagem, nivel, nivel);
        }
        if (uvria_CGfxCharacter_UpdateAnimation(personagem, true)) uvria_CGfxCharacter_UpdateMatrices(personagem, matriz);
    }
}

/* Seno e cosseno em 1/16384. */
typedef struct { int32_t seno, cosseno; } uvria_GiroGfx_3;
static uvria_GiroGfx_3 giro(int32_t angulo)
{
    float radianos = (float)angulo * 3.14159274f * 6.10351562e-05f;
    float seno = sinf(radianos), cosseno = cosf(radianos);
    return (uvria_GiroGfx_3){(int32_t)((double)seno * 16384.0), (int32_t)((double)cosseno * 16384.0)};
}
static int32_t gira_x(uvria_GiroGfx_3 g, int32_t x, int32_t y) { return (g.cosseno * x - g.seno * y) / 16384; }
static int32_t gira_y(uvria_GiroGfx_3 g, int32_t x, int32_t y) { return (g.cosseno * y + g.seno * x) / 16384; }

static void osso_na_animacao(uvria_OssoGfx_3 *saida, int32_t animacao, int32_t tempo, int32_t osso)
{
    float fase = (float)(uvria_CAnimManager_s_tAnimData[animacao].quadros * tempo) / 3932160.0f;
    uvria_SAT_GetBonePosExplicit(saida, uvria_CAnimLib_GetAnim(uvria_CGfxCharacter_biblioteca_animacao, animacao), osso, fase);
}

static int16_t mistura(int32_t a, int32_t b, int32_t peso) { return (int16_t)((a * (0x2000 - peso) + b * peso) / 0x2000); }

/* _ZN10CGfxPlayer15GetBonePositionEP8TPoint3DP7CPlayeri @00188018
*/
void uvria_CGfxPlayer_GetBonePosition(uvria_TPoint3D *saida, uvria_JogadorGfx_3 *jogador, int osso)
{
    uvria_OssoGfx_3 p, q;
    osso_na_animacao(&p, jogador->animacao, jogador->tempo, osso);
    if (jogador->peso_mistura) {
        osso_na_animacao(&q, jogador->animacao_1, jogador->tempo_1, osso);
        if (jogador->angulo_mistura) {
            uvria_GiroGfx_3 g = giro(jogador->angulo_mistura * 2);
            int32_t x = gira_x(g, q.x, q.y), y = gira_y(g, q.x, q.y);
            q.x = (int16_t)x;
            q.y = (int16_t)y;
        }
        p.x = mistura(p.x, q.x, jogador->peso_mistura);
        p.y = mistura(p.y, q.y, jogador->peso_mistura);
        p.z = mistura(p.z, q.z, jogador->peso_mistura);
    }
    uvria_GiroGfx_3 g = giro((0x1000 - jogador->direcao) * 2 & 0x7ffe);
    float escala = (float)jogador->altura * 0.0116271973f * 3.05175781e-05f;
    float x = (float)gira_x(g, p.x, p.y) * escala, y = (float)gira_y(g, p.x, p.y) * escala, z = (float)p.z * escala;
    saida->x = (int32_t)-(x * 32768.0f) + jogador->posicao.x;
    saida->y = (int32_t)(y * 32768.0f) + jogador->posicao.y;
    saida->z = (int32_t)(z * 32768.0f) + jogador->posicao.z;
}

static uvria_Char_3 *cria_personagem(int32_t equipe, int32_t tipo, int32_t numero, uvria_FichaChar_3 *ficha, uvria_JogadorGfx_3 *atleta)
{
    return uvria_CGfxCharacter_cria(uvria_novo(sizeof(uvria_Char_3), 0, 0x10), equipe, tipo, numero, ficha, atleta, -1);
}

/* _ZN10CGfxPlayer15InitPlayersGameEv @00187194
*/
void uvria_CGfxPlayer_InitPlayersGame(void)
{
    uvria_Char_3 **lista = uvria_placar_jogadores;
    uvria_CGfxCharacter_SetMegaAtlasDims(-1, -1, -1, -1);
    for (int32_t i = 0; i < 22; i++) {
        int32_t lado = i / 11, n = i % 11, id = uvria_tGame.equipes[lado].id;
        uvria_FichaChar_3 *fichas = uvria_tGame.equipes[lado].fichas;
        uvria_Char_3 *novo = uvria_novo(sizeof *novo, 0, 0x10);
        lista[i] = uvria_CGfxCharacter_cria(novo, id, lado, n, &fichas[n], uvria_tGame.titulares[lado][n], -1);
    }
    lista[0]->aderecos |= UVRIA_ADERECO_BRACADEIRA;
    lista[11]->aderecos |= UVRIA_ADERECO_BRACADEIRA;

    lista[22] = cria_personagem(0, 2, 22, NULL, &uvria_tGame.lista[22]);
    lista[23] = cria_personagem(0, 2, 22, NULL, &uvria_tGame.lista[23]);
    lista[23]->aderecos |= UVRIA_ADERECO_BANDEIRA;
    uvria_Char_3 *bandeirinha = uvria_novo(sizeof *bandeirinha, 0, 0x10);
    lista[24] = uvria_CGfxCharacter_cria(bandeirinha, 0, 2, 22, NULL, &uvria_tGame.lista[24], lista[23]->atlas);
    lista[24]->aderecos |= UVRIA_ADERECO_BANDEIRA;

    for (int32_t lado = 0; lado < 2; lado++)
        for (int32_t n = 11; n < 15; n++) {
            uvria_Char_3 *novo = uvria_novo(sizeof *novo, 0, 0x10);
            const uvria_EquipeGfx_3 *equipe = &uvria_tGame.equipes[lado];
            int32_t qual = 25 + lado * 4 + n - 11;
            lista[qual] = uvria_CGfxCharacter_cria(novo, equipe->id, lado, n, n < 14 ? &equipe->fichas[n] : equipe->tecnico, &uvria_tGame.lista[qual], -1);
        }
    lista[24]->atlas = lista[28]->atlas;
    uvria_GFXPLAYER_iNumCharacters = UVRIA_PERSONAGENS;
}
