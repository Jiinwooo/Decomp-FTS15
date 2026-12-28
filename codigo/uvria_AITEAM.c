/* Posicionamento e comportamento tático das duas equipes. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t desconhecido_0[0xdc], setor; } uvria_Jogador_estrategia;
typedef struct { int16_t tempo; uint8_t desconhecido_2, camisa; uint8_t resto[8]; } uvria_Corrida_estrategia;
typedef struct { int16_t tempo; uint8_t fim[6]; } uvria_Marca_estrategia;
typedef struct {
 uvria_Corrida_estrategia corridas[3]; int16_t tempo_ultima_corrida; uint8_t desconhecido_26, camisa_ultima_corrida, desconhecido_28[4];
 uvria_Marca_estrategia marcas[9]; int16_t tempo_ultima_marca;uint8_t desconhecido_76[2];
 int16_t estrategia, avanco;
} uvria_CamposTatica_estrategia;
UVRIA_TAMANHO32(uvria_CamposTatica_estrategia,0x7c);
typedef struct {
 uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)]; uvria_Jogador_estrategia *jogadores[2][11];
 uint8_t desconhecido_6c[0x7f50 - 0x6c + UVRIA_PONTEIROS(49)]; uvria_CamposTatica_estrategia tatica_a;
 uint8_t desconhecido_7fcc[0x608 - 0x7c];uvria_CamposTatica_estrategia tatica_b;
 uint8_t desconhecido_85d4[0x8a40 - 0x85d4 + UVRIA_PONTEIROS(19)];int time;uint8_t desconhecido_8a44[0x44]; uint8_t posse, comportamento;
} uvria_TGame_estrategia;
UVRIA_LAYOUT32(uvria_TGame_estrategia, tatica_a,0x7f50);
UVRIA_LAYOUT32(uvria_TGame_estrategia, tatica_b,0x8558);
UVRIA_LAYOUT32(uvria_TGame_estrategia, time,0x8a40);
UVRIA_JOGO(tGame) extern uvria_TGame_estrategia uvria_tGame;
static uvria_CamposTatica_estrategia *tatica(int time) { return time ? &uvria_tGame.tatica_b : &uvria_tGame.tatica_a; }
UVRIA_JOGO(_Z18AITEAM_TeamProcessiPi) extern void uvria_AITEAM_TeamProcess(int equipe,int *posse);
UVRIA_JOGO(_Z23AIGAME_PossessionChangei) extern void uvria_AIGAME_PossessionChange(int posse);
UVRIA_JOGO(_Z26AITEAM_FormationDynamicSetii) extern void uvria_AITEAM_FormationDynamicSet(int time,int modo);
UVRIA_JOGO(_Z24AITEAM_FormationZonesSetii) extern void uvria_AITEAM_FormationZonesSet(int time,int modo);
UVRIA_JOGO(_Z26AITEAM_FormationZoneAdjustii) extern void uvria_AITEAM_FormationZoneAdjust(int time,int modo);
UVRIA_JOGO(_Z26AITEAM_FormationProcessOOPii) extern void uvria_AITEAM_FormationProcessOOP(int time,int modo);
UVRIA_JOGO(_Z33AITEAM__FormationSecondaryProcessii) extern void uvria_AITEAM__FormationSecondaryProcess(int time,int modo);
UVRIA_JOGO(_Z28AITEAM_FormationProcessAvoidii) extern void uvria_AITEAM_FormationProcessAvoid(int time,int modo);
UVRIA_JOGO(_Z24AITEAM_FormationFinalizei) extern void uvria_AITEAM_FormationFinalize(int time);
UVRIA_JOGO(_Z33AITEAM_FormationBackLineCalculateii) extern void uvria_AITEAM_FormationBackLineCalculate(int time,int modo);
UVRIA_JOGO(_Z34AITEAM_FormationFrontLineCalculateii) extern void uvria_AITEAM_FormationFrontLineCalculate(int time,int modo);
UVRIA_JOGO(_Z32AITEAM_FormationMidLineCalculateii) extern void uvria_AITEAM_FormationMidLineCalculate(int time,int modo);
UVRIA_JOGO(_Z30AITEAM_FormationWidthCalculateii) extern void uvria_AITEAM_FormationWidthCalculate(int time,int modo);
UVRIA_JOGO(_Z17AITEAM_RunProcessi) extern void uvria_AITEAM_RunProcess(int time);
void uvria_AITEAM_FormationDimensionsSet(int time,int modo);
void uvria_AITEAM_FormationAdjust(int time,int modo);
/* _Z20AITEAM_StrategyReseti @002a3064
*/
void uvria_AITEAM_StrategyReset(int time)
{
    uvria_CamposTatica_estrategia *t=tatica(time);t->estrategia=0;t->avanco=0;
}
/* _Z23AITEAM_ProcessBehaviourb @002a309c
*/
void uvria_AITEAM_ProcessBehaviour(bool modo)
{
    int posses[]={uvria_tGame.posse,uvria_tGame.posse};
    uvria_tGame.comportamento=modo;
    uvria_AITEAM_TeamProcess(uvria_tGame.time,&posses[uvria_tGame.time]);
    int outro=1-uvria_tGame.time;uvria_AITEAM_TeamProcess(outro,&posses[outro]);
    int p=posses[0];if(p!=posses[1] && posses[1]!=2)p=p==2 ? posses[1] : 2;
    if((unsigned)p!=uvria_tGame.posse)uvria_AIGAME_PossessionChange(p);
}
/* _Z23AITEAM_PlayerIsDefenderii @002a3ff4
*/
bool uvria_AITEAM_PlayerIsDefender(int time,int camisa)
{
    return uvria_tGame.jogadores[time][camisa]->setor==1;
}
/* _Z22AITEAM_PlayerIsForwardii @002a4068
*/
bool uvria_AITEAM_PlayerIsForward(int time,int camisa)
{
    return uvria_tGame.jogadores[time][camisa]->setor==3;
}
/* _Z20AITEAM_FormationIniti @002a62d4 */
void uvria_AITEAM_FormationInit(int time)
{
    (void)time;
}
/* _Z23AITEAM_FormationProcessii @002a62d8
*/
void uvria_AITEAM_FormationProcess(int time,int modo)
{
    uvria_AITEAM_FormationDynamicSet(time,modo);
    uvria_AITEAM_FormationDimensionsSet(time,modo);
    uvria_AITEAM_FormationZonesSet(time,modo);
    uvria_AITEAM_FormationZoneAdjust(time,modo);
    uvria_AITEAM_FormationProcessOOP(time,modo);
    uvria_AITEAM__FormationSecondaryProcess(time,modo);
    uvria_AITEAM_FormationProcessAvoid(time,modo);
    uvria_AITEAM_FormationAdjust(time,modo);
    uvria_AITEAM_FormationFinalize(time);
}
/* _Z22AITEAM_FormationAdjustii @002a66c4 */
void uvria_AITEAM_FormationAdjust(int time,int modo)
{
    (void)time; (void)modo;
}
/* _Z29AITEAM_FormationDimensionsSetii @002a6f1c */
void uvria_AITEAM_FormationDimensionsSet(int time,int modo)
{
    uvria_AITEAM_FormationBackLineCalculate(time,modo);
    uvria_AITEAM_FormationFrontLineCalculate(time,modo);
    uvria_AITEAM_FormationMidLineCalculate(time,modo);
    uvria_AITEAM_FormationWidthCalculate(time,modo);
}
/* _Z19AITEAM_MarkingReseti @002a7a50
*/
void uvria_AITEAM_MarkingReset(int time)
{
    uvria_CamposTatica_estrategia *t=tatica(time);
    for(size_t i=0;i!=sizeof(t->marcas)/sizeof(*t->marcas);++i)t->marcas[i].tempo=0;t->tempo_ultima_marca=0;
}
/* _Z19AITEAM_RunningReseti @002a8d58
*/
void uvria_AITEAM_RunningReset(int time)
{
    uvria_CamposTatica_estrategia *t=tatica(time);
    for(size_t i=0;i!=sizeof(t->corridas)/sizeof(*t->corridas);++i){t->corridas[i].tempo=0;t->corridas[i].camisa=255;}
    t->tempo_ultima_corrida=0;t->camisa_ultima_corrida=255;
}
/* _Z21AITEAM_RunningProcessii @002a8e30 */
void uvria_AITEAM_RunningProcess(int time,int modo)
{
    if(modo)uvria_AITEAM_RunProcess(time);
}
