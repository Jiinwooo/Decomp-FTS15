/* Comportamento do goleiro e composição de cada formação. */
#include "uvria_pontos.h"
typedef struct { uint8_t dados[0xd8]; int estado; uint16_t desconhecido_dc,tempo;uint8_t desconhecido_e0[4];int destino; } uvria_Goleiro_gai;
typedef struct { int defesas,meias,atacantes;int demais[12]; } uvria_Formacao_gai;
typedef struct { uint8_t inicio[0x6c + UVRIA_PONTEIROS(25)]; uvria_Goleiro_gai *goleiro;uint8_t desconhecido_70[0x2931-0x70 + UVRIA_PONTEIROS(9)], formacao_a, desconhecido_2932[0x10f7 + UVRIA_PONTEIROS(3)], formacao_b, desconhecido_3a2a[0x9430-0x3a2a + UVRIA_PONTEIROS(67)], alternativo; } uvria_TGame_gai;
UVRIA_LAYOUT32(uvria_TGame_gai,formacao_b,0x3a29);
UVRIA_LAYOUT32(uvria_TGame_gai,alternativo,0x9430);
UVRIA_JOGO(tGame) extern uvria_TGame_gai uvria_tGame;
UVRIA_JOGO(FS_iFormationInfo) extern const uvria_Formacao_gai uvria_FS_formacoes[21];
static const uvria_Formacao_gai *formacao(int time)
{ return &uvria_FS_formacoes[time ? uvria_tGame.formacao_b : uvria_tGame.formacao_a]; }
/* _Z14GAI_GKSetStateP7CPlayer14TPlayerAIState @0029dc20
*/
void uvria_GAI_GKSetState(uvria_Goleiro_gai *goleiro,int estado)
{
    goleiro->destino=-1;if(goleiro->estado==estado)return;goleiro->estado=estado;
    if(estado==101)goleiro->tempo=uvria_tGame.alternativo?75:45;
    else goleiro->tempo=(estado==102 || estado==103)?120:0;
}
/* _Z17GAI_GKGetPositionP7CPlayer @0029e8b0
*/
uvria_TPoint uvria_GAI_GKGetPosition(uvria_Goleiro_gai *este)
{
    return (uvria_TPoint){0,uvria_tGame.goleiro==este ? -0x1b0000 : 0x1b0000};
}
/* _Z23GAI_GKPenaltyMoveOnLineP7CPlayeri @0029fee4 */
void uvria_GAI_GKPenaltyMoveOnLine(uvria_Goleiro_gai *goleiro,int lado)
{
    (void)goleiro;(void)lado;
}
/* _Z25GAI_FORMATION_ISSTATICDEFii @002a64dc
*/
bool uvria_GAI_FORMATION_ISSTATICDEF(int time,int camisa)
{
    return camisa<=formacao(time)->defesas;
}
/* _Z26GAI_FORMATION_NUMSTATICDEFi @002a652c
*/
int uvria_GAI_FORMATION_NUMSTATICDEF(int time)
{
    return formacao(time)->defesas;
}
/* _Z25GAI_FORMATION_ISSTATICMIDii @002a656c
*/
bool uvria_GAI_FORMATION_ISSTATICMID(int time,int camisa)
{
    const uvria_Formacao_gai *f=formacao(time);return camisa>f->defesas && camisa<=(int32_t)((uint32_t)f->defesas+f->meias);
}
/* _Z26GAI_FORMATION_NUMSTATICMIDi @002a65e4
*/
int uvria_GAI_FORMATION_NUMSTATICMID(int time)
{
    return formacao(time)->meias;
}
/* _Z25GAI_FORMATION_ISSTATICFORii @002a6628
*/
bool uvria_GAI_FORMATION_ISSTATICFOR(int time,int camisa)
{
    return (int32_t)(11u-formacao(time)->atacantes)<=camisa;
}
/* _Z26GAI_FORMATION_NUMSTATICFORi @002a6680
*/
int uvria_GAI_FORMATION_NUMSTATICFOR(int time)
{
    return formacao(time)->atacantes;
}
