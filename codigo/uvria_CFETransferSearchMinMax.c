/* Controle com um valor mínimo e um máximo na tela de transferências. */
#include "uvria_CFETransferSearchMinMax.h"
UVRIA_JOGO(_ZTV23CFETransferSearchMinMax) extern const void *const uvria_vt_CFETransferSearchMinMax[];
UVRIA_JOGO(_ZTV22CFETransferArrowButton) extern const void *const uvria_vt_CFETransferArrowButton[];
UVRIA_JOGO(_ZN12CFEComponentC2Ev) extern uvria_CFEComponent *uvria_CFEComponent_cria(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *este);
UVRIA_JOGO(_ZN9CFEButtonC1Ev) extern void uvria_CFEButton_cria(uvria_CFEButton *este);
UVRIA_JOGO(_ZN9CFEButtonD2Ev) extern uvria_CFEButton *uvria_CFEButton_destroi(uvria_CFEButton *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN23CFETransferSearchMinMaxC1Ev @00224048 */
uvria_CFETransferSearchMinMax *uvria_CFETransferSearchMinMax_cria(uvria_CFETransferSearchMinMax *este)
{
    uvria_CFEComponent_cria(&este->peca);
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETransferSearchMinMax+2);
    for(unsigned i=0;i<4;++i){
        uvria_CFEButton *b=&este->setas[i];
        uvria_CFEButton_cria(b); b->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETransferArrowButton+2);
    }
    este->piso_minimo=este->teto_minimo=este->piso_maximo=este->teto_maximo=0;
    memset(este->passos_e_grades,0,sizeof este->passos_e_grades);
    este->minimo=este->maximo=este->passo_minimo=este->passo_maximo=0;
    este->circular=este->moeda=false;este->opcao_minima=este->opcao_maxima=0;
    return este;
}
static void desmontar(uvria_CFETransferSearchMinMax *este)
{
    este->peca.vt=(const uvria_CFEComponent_vt *)(uvria_vt_CFETransferSearchMinMax+2);
    for(unsigned i=4;i!=0;--i)uvria_CFEButton_destroi(&este->setas[i-1]);
    uvria_CFEComponent_destroi(&este->peca);
}
/* _ZN23CFETransferSearchMinMaxD1Ev @002240f4 */
uvria_CFETransferSearchMinMax *uvria_CFETransferSearchMinMax_destroi(uvria_CFETransferSearchMinMax *este){desmontar(este);return este;}
/* _ZN23CFETransferSearchMinMaxD0Ev @00224158 */
void uvria_CFETransferSearchMinMax_destroi_e_apaga(uvria_CFETransferSearchMinMax *este){desmontar(este);uvria_apaga(este);}
/* _ZN23CFETransferSearchMinMax6GetMinEv @00225110 */
int32_t uvria_CFETransferSearchMinMax_GetMin(const uvria_CFETransferSearchMinMax *este){return este->minimo;}
/* _ZN23CFETransferSearchMinMax6GetMaxEv @00225118 */
int32_t uvria_CFETransferSearchMinMax_GetMax(const uvria_CFETransferSearchMinMax *este){return este->maximo;}

UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *destino,const uvria_letra *texto,int32_t limite);
UVRIA_JOGO(_Z19FESU_GetMoneyStringi16ECurrencyDivisoriib) extern const uvria_letra *uvria_FESU_GetMoneyString(int32_t valor,int32_t divisor,int32_t moeda,int32_t precisao,bool sinal);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *saida,const char *formato,...);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t cor,uint32_t sombra);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float x,float y,const uvria_letra *texto);
/* _ZN23CFETransferSearchMinMax11RenderValueEffffi @00224ed0
*/
void uvria_CFETransferSearchMinMax_RenderValue(uvria_CFETransferSearchMinMax *este,float x,float y,float largura,float altura,int32_t valor)
{
    /* A representação monetária está em sMoneyString do jogo (256 unidades). */
    uvria_letra texto[256];
    if(este->minimo == este->piso_minimo && este->maximo == este->minimo)
        uvria_FESU_Capitalize(texto,uvria_FTSstring(0x67d),32);
    else if(este->moeda)
        uvria_xsprintf_c(texto,"%s",uvria_FESU_GetMoneyString(valor,-1,-1,-1,false));
    else
        uvria_xsprintf_c(texto,"%i",valor);
    uvria_FESU_SetFont(1);uvria_XGSFont_SetAlign(2);uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_CXGSVector32x2 medida=uvria_XGSFont_GetUnicodeTextDimensions(texto);
    uvria_XGSFont_PrintUnicode(largura * 0.5f + x,(altura - medida.y) * 0.5f + y,texto);
}
