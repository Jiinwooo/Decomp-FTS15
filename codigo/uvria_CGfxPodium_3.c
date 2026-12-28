/* Textura do pódio e do enfeite com as cores do time campeão. */
#include "uvria_CXGSTextureManager.h"
typedef struct { const char *texto; uint32_t nome; } uvria_IdMaterial_3;
typedef struct { uvria_EntradaTextura *entradas; int32_t total, em_uso; } uvria_GestorTexturas_3;
UVRIA_LAYOUT32(uvria_GestorTexturas_3, em_uso, 8);
typedef struct uvria_CNISScene uvria_CNISScene;
typedef struct { uint8_t desconhecido_0[0x8aab + UVRIA_PONTEIROS(93)], lado_trocado; } uvria_TGamePodio_3;
UVRIA_LAYOUT32(uvria_TGamePodio_3, lado_trocado, 0x8aab);
UVRIA_JOGO(tGame) extern uvria_TGamePodio_3 uvria_tGame;
UVRIA_JOGO(XGS_pTex) extern uvria_GestorTexturas_3 *uvria_XGS_pTex;
UVRIA_JOGO(_ZN10CGfxPodium17ms_iPodiumTextureE) extern int32_t uvria_CGfxPodium_ms_iPodiumTexture;
UVRIA_JOGO(_ZN10CGfxPodium10ms_iTeamIXE) extern int32_t uvria_CGfxPodium_ms_iTeamIX;
UVRIA_JOGO(_ZN7CGfxEnv26ms_pStadiumDressingTextureE) extern uvria_CXGSTexture *uvria_CGfxEnv_ms_pStadiumDressingTexture[4];
UVRIA_JOGO(_Z7XGSHashPKc) extern uint32_t uvria_XGSHash(const char *nome);
UVRIA_JOGO(_Z19NIS_GetCurrentScenev) extern uvria_CNISScene *uvria_NIS_GetCurrentScene(void);
UVRIA_JOGO(_ZNK9CNISScene7GetTeamENS_5ETeamE) extern int uvria_CNISScene_GetTeam(const uvria_CNISScene *este, int tipo);

/* _ZN10CGfxPodium16PodiumMaterialCBEPK12CXGSMatLibIDiRP11CXGSTexturePv @0018bdc8
 * : defeito da original: ms_iTeamIX nasce -1; sem cena, ela lê a tabela uma posição antes do começo. A dica fica dentro da tabela.
*/
void uvria_CGfxPodium_PodiumMaterialCB(const uvria_IdMaterial_3 *material, int32_t passe, uvria_CXGSTexture **textura, void *usuario)
{
    (void)passe; (void)usuario;
    if (uvria_XGSHash("Podium") == material->nome) {
        int32_t qual = uvria_CGfxPodium_ms_iPodiumTexture;
        *textura = qual >= 0 && qual < uvria_XGS_pTex->em_uso ? uvria_XGS_pTex->entradas[qual].textura : NULL;
        return;
    }
    if (uvria_XGSHash("podium_dressing") != material->nome) return;
    const uvria_CNISScene *cena = uvria_NIS_GetCurrentScene();
    if (cena) {
        int32_t lado = uvria_tGame.lado_trocado;
        uvria_CGfxPodium_ms_iTeamIX = lado ^ uvria_CNISScene_GetTeam(cena, 0);
    }
    *textura = uvria_CGfxEnv_ms_pStadiumDressingTexture[uvria_CGfxPodium_ms_iTeamIX];
}
