/* Seleção de times e posições dos elementos da cena. */
#include "uvria_CNISScene.h"
UVRIA_JOGO(_ZNK7CNISAct14GetTriggerTeamEi) extern unsigned uvria_CNISAct_GetTriggerTeam(const uvria_CNISAct *ato, int adversario);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor, const uvria_CNISScene *cena);
UVRIA_JOGO(_ZN13CNISDirection11GetRotationEPK9CNISSceneP6TPoint) extern int uvria_CNISDirection_GetRotation(uvria_CNISDirection *direcao, const uvria_CNISScene *cena, uvria_TPoint *ponto);

typedef struct { int indice, altura; } uvria_CandidatoAltura;
typedef struct { int indice; uint32_t distancia; } uvria_CandidatoDistancia;

/* _ZNK9CNISScene7GetTeamENS_5ETeamE @002e1354
*/
int uvria_CNISScene_GetTeam(const uvria_CNISScene *este, int tipo)
{
    switch (tipo) {
    case 0: return uvria_CNISAct_GetTriggerTeam(este->ato, 0);
    case 1: return 1u - uvria_CNISAct_GetTriggerTeam(este->ato, 0);
    case 2: return 2;
    case 3: return 0;
    case 4: return 1;
    default: return -1;
    }
}
/* _ZN9CNISScene18QSortSimilarHeightEPKvS1_ @002e1c68 */
int uvria_CNISScene_QSortSimilarHeight(const uvria_CandidatoAltura *a, const uvria_CandidatoAltura *b)
{
    return (int32_t)((uint32_t)a->altura - (uint32_t)b->altura);
}
/* _ZN9CNISScene13QSortDistanceEPKvS1_ @002e21c8 : defeito da original: o comparador não devolve valor negativo.
*/
int uvria_CNISScene_QSortDistance(const uvria_CandidatoDistancia *a, const uvria_CandidatoDistancia *b)
{
    return a->distancia > b->distancia;
}
/* _ZN9CNISScene15GetFireworksPosEv @002e3840 */
uvria_TPoint3D uvria_CNISScene_GetFireworksPos(uvria_CNISScene *este)
{
    return uvria_CNISRelVariable_Get3D(&este->fogos, este);
}
/* _ZN9CNISScene12GetPodiumPosEv @002e3854 */
uvria_TPoint3D uvria_CNISScene_GetPodiumPos(uvria_CNISScene *este)
{
    return uvria_CNISRelVariable_Get3D(&este->podio, este);
}
/* _ZN9CNISScene12GetPodiumRotEv @002e3868 */
int uvria_CNISScene_GetPodiumRot(uvria_CNISScene *este)
{
    return uvria_CNISDirection_GetRotation(&este->direcao_podio, este, NULL);
}
/* _ZN9CNISScene14GetFountainPosEi @002e3878
*/
uvria_TPoint3D uvria_CNISScene_GetFountainPos(uvria_CNISScene *este, int indice)
{
    return uvria_CNISRelVariable_Get3D(&este->fontes[indice], este);
}
/* _ZN9CNISScene14GetConfettiPosEv @002e3898 */
uvria_TPoint3D uvria_CNISScene_GetConfettiPos(uvria_CNISScene *este)
{
    return uvria_CNISRelVariable_Get3D(&este->confete, este);
}
/* _ZN9CNISScene12GetPlinthPosEv @002e38ac */
uvria_TPoint3D uvria_CNISScene_GetPlinthPos(uvria_CNISScene *este)
{
    return uvria_CNISRelVariable_Get3D(&este->base, este);
}
/* _ZN9CNISScene12GetPlinthRotEv @002e38c0 */
int uvria_CNISScene_GetPlinthRot(uvria_CNISScene *este)
{
    return uvria_CNISDirection_GetRotation(&este->direcao_base, este, NULL);
}
