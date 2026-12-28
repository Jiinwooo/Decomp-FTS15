/* Uma célula do seletor de time acompanha toque inicial, arrasto e soltura. */
#include "uvria_fts15_tipos.h"
typedef struct {
    float x,y,largura,altura;int32_t reservado,valor;uint8_t reserva_18;bool tocada,ativa;
} uvria_CFETeamSelectGridCell;
UVRIA_LAYOUT32(uvria_CFETeamSelectGridCell,valor,0x14);
UVRIA_LAYOUT32(uvria_CFETeamSelectGridCell,tocada,0x19);
UVRIA_LAYOUT32(uvria_CFETeamSelectGridCell,ativa,0x1a);
UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
/* _ZN21CFETeamSelectGridCell7ProcessEv @0021e510
*/
int32_t uvria_CFETeamSelectGridCell_Process(uvria_CFETeamSelectGridCell *este)
{
    if(!este->ativa)return -1;
    bool soltou=uvria_CFETouchPointer_Released();
    bool mantido=uvria_CFETouchPointer_HeldDown();
    bool iniciou=uvria_CFETouchPointer_PressDown();
    float x,y;uvria_CFETouchPointer_GetPosition_SoftwareViewport(&x,&y);
    bool dentro=x>=este->x && x<=este->x+este->largura && y>=este->y && y<=este->y+este->altura;
    if(dentro && soltou && este->tocada)return este->valor;
    este->tocada=dentro && (iniciou || (mantido && este->tocada));return -1;
}
