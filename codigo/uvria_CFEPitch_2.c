/* Configuração das dimensões e do time apresentado no campo. */
#include "uvria_CFEPitch_2.h"
/* _ZN8CFEPitch5SetupEP5CTeamfbb @001fb9e8
*/
void uvria_CFEPitch_Setup(uvria_CFEPitch_2 *este,uvria_CTeam *time,float largura,bool vertical,bool ajusta)
{
    este->time=time;
    este->jogadores=time->jogadores;
    este->vertical=vertical;
    este->ajusta=ajusta;
    memset(este->estado,0,sizeof este->estado);
    if(ajusta==vertical) return;
    este->peca.vt->SetW(&este->peca,largura);
    float altura=ajusta?(largura*1802240.0f)/2424832.0f:(largura*2424832.0f)/3604480.0f;
    este->peca.vt->SetH(&este->peca,altura);
}
