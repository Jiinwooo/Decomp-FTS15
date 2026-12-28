/* Rolagem da caixa de estatísticas. */
#include "uvria_CFEComponent.h"

typedef struct {
    uint8_t dados[0x7c04]; /* conteúdo variante, não acessado pela rolagem */
    float tamanho_horizontal,tamanho_vertical;
    int32_t tipo;
} uvria_CStatScroll_2;
UVRIA_LAYOUT_FIXO(uvria_CStatScroll_2,tamanho_horizontal,0x7c04);
UVRIA_TAMANHO_FIXO(uvria_CStatScroll_2,0x7c10);

typedef struct {
    uvria_CFEComponent peca;
    int32_t tipo;
    uvria_CStatScroll_2 *estatisticas;
    int32_t total;
    uvria_TRect area;
    int32_t direcao,espera;
    bool iniciou_vertical,iniciou_horizontal;
    uint8_t desconhecido_ca[2];
    int32_t atual;
    uint8_t desconhecido_d0[8];
    float x,y;
} uvria_CFEStatsBox_scroll_2;
UVRIA_LAYOUT32(uvria_CFEStatsBox_scroll_2,estatisticas,0xa8);
UVRIA_LAYOUT32(uvria_CFEStatsBox_scroll_2,atual,0xcc);
UVRIA_LAYOUT32(uvria_CFEStatsBox_scroll_2,x,0xd8);
UVRIA_TAMANHO32(uvria_CFEStatsBox_scroll_2,0xe0);
UVRIA_JOGO(_ZN11CFEStatsBox14PauseScrollingEv) extern bool uvria_CFEStatsBox_PauseScrolling(uvria_CFEStatsBox_scroll_2 *este);

static float comprimento(uvria_CFEStatsBox_scroll_2 *este,bool vertical)
{
    float soma=0.0f;
    for(int32_t i=0;i<este->total;++i) {
        const uvria_CStatScroll_2 *s=&este->estatisticas[i];
        if(vertical) soma=(soma+s->tamanho_vertical)+14.0f;
        else {
            soma+=s->tamanho_horizontal;
            if(i!=0) soma+=14.0f;
        }
    }
    return soma;
}

/* _ZN11CFEStatsBox16ProcessScrollingEv @0020fa34 : 0x20fe40 exige total <= 0 e largura negativa após passar pelo teste de comprimento; não alcançável com dimensões válidas.
*/
void uvria_CFEStatsBox_ProcessScrolling(uvria_CFEStatsBox_scroll_2 *este)
{
    if(este->direcao==1) {
        if(este->total<1) este->y=este->area.y+este->area.altura*0.5f;
        else este->y=este->area.y+(este->area.altura-este->estatisticas[este->atual].tamanho_horizontal)*0.5f;
        float total=comprimento(este,true);
        if(total<=este->area.largura) {
            este->x=((este->area.largura+14.0f)-comprimento(este,true))*0.5f;
            return;
        }
        if(!este->iniciou_vertical) {
            este->x=(este->area.x+este->area.largura*0.5f)-este->estatisticas[0].tamanho_vertical*0.5f;
            este->iniciou_vertical=true;return;
        }
        if(uvria_CFEStatsBox_PauseScrolling(este)) { este->espera=30;return; }
        if(este->espera>0) {
            if(--este->espera==0) este->x-=1.0f;
            return;
        }
        float anterior=este->x;
        este->x=anterior-1.0f;
        if(!(este->area.x<=comprimento(este,true)+anterior-1.0f)) este->x=este->area.x;
        return;
    }
    este->x=este->area.x;
    if(este->direcao==0) {
        float total=comprimento(este,false);
        float altura=este->area.altura;
        if(altura-8.0f<total) {
            if(!este->iniciou_horizontal) {
                este->y=(este->area.y+altura*0.5f)-este->estatisticas[0].tamanho_horizontal*0.5f;
                este->iniciou_horizontal=true;return;
            }
            if(uvria_CFEStatsBox_PauseScrolling(este)) { este->espera=30;return; }
            if(este->espera>0) {
                if(--este->espera==0) este->y-=1.0f;
                return;
            }
            float anterior=este->y;
            este->y=anterior-1.0f;
            if(!(este->area.y<=comprimento(este,false)+anterior-1.0f)) este->y=este->area.y+14.0f;
            return;
        }
    }
    este->y=((este->area.y+este->area.altura)-comprimento(este,false))-5.0f;
}
