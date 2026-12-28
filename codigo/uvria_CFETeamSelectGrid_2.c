/* Seleção de clubes e ligas. */
#include "uvria_CFEComponent.h"
typedef struct {
    uvria_TRect area;
    int32_t tipo,id;
    bool alternativa,destaque,ativo;
    uint8_t desconhecido_1b;
} uvria_CelulaGrid_2;
UVRIA_TAMANHO32(uvria_CelulaGrid_2,0x1c);
typedef struct {
    uvria_CFEComponent peca;
    uvria_CelulaGrid_2 *celulas;
    int32_t total,liga,subdivisao,time;
    bool alternativa;
    uint8_t desconhecido_b9[3];
    int32_t modo;
    int32_t ligas[33],subdivisoes[33],times[100];
    int32_t ligas_inativas,times_inativos,total_ligas,total_times;
    uint32_t flags;
    bool selecao_ativa;
    uint8_t desconhecido_36d[3];
    float toque_x,toque_y;
} uvria_Grid_2;
UVRIA_LAYOUT32(uvria_Grid_2,celulas,0xa4);
UVRIA_LAYOUT32(uvria_Grid_2,modo,0xbc);
UVRIA_LAYOUT32(uvria_Grid_2,ligas,0xc0);
UVRIA_LAYOUT32(uvria_Grid_2,subdivisoes,0x144);
UVRIA_LAYOUT32(uvria_Grid_2,times,0x1c8);
UVRIA_LAYOUT32(uvria_Grid_2,flags,0x368);
/* _ZN17CFETeamSelectGrid19GetSelectedPositionEv @0021f454
*/
uvria_TRect uvria_CFETeamSelectGrid_GetSelectedPosition(uvria_Grid_2 *este)
{
    int32_t indice=0;
    if(este->modo==0) {
        for(int32_t i=0;i<33;++i)
            if(este->liga==este->ligas[i] && (este->subdivisao==-1 || este->subdivisao==este->subdivisoes[i])) {
                indice=i; break;
            }
    } else if(este->modo==1) {
        for(int32_t i=0;i<100;++i)
            if(este->time==este->times[i]) { indice=i; break; }
    }
    return este->celulas[indice].area;
}
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *);
/* _ZN17CFETeamSelectGrid11SetCellRectEi @0021df88
*/
void uvria_CFETeamSelectGrid_SetCellRect(uvria_Grid_2 *este,int32_t indice)
{
    if(!este->peca.painel) return;
    int32_t modo=este->modo;
    float h=uvria_CFEComponent_GetDrawH((uvria_CFEComponent *)este->peca.painel);
    float y0=uvria_CFEComponent_GetDrawY(&este->peca);
    uvria_TRect area=uvria_CFEComponent_GetDrawRect((uvria_CFEComponent *)este->peca.painel);
    int32_t altura=(int32_t)(((h-20.0f)-30.0f)-2.0f);
    int32_t linhas=altura/44,altura_celula=altura/linhas;
    int32_t colunas=modo==1?4:2,linha=indice/colunas;
    float y=(float)((linha%linhas)*altura_celula+(linha/linhas)*altura+(int32_t)y0+51);
    int32_t dif=linhas-linha;
    if(dif>0) {
        int32_t resto=altura-altura_celula*linhas;
        if(resto>=dif) {
            if(resto>dif) y+=(float)(resto-dif);
            ++altura_celula;
        }
    }
    float largura=(area.largura-1.0f)/(float)colunas-1.0f;
    este->celulas[indice].area=(uvria_TRect){(area.x+1.0f)+(largura+1.0f)*(float)(indice%colunas),y,largura,(float)altura_celula};
}
void uvria_CFETeamSelectGrid_RenderLeagueSelection(uvria_Grid_2 *,float,float,float,float,bool);
void uvria_CFETeamSelectGrid_RenderTeamSelection(uvria_Grid_2 *,float,float,float,float,bool);
/* _ZN17CFETeamSelectGrid22RenderCurrentSelectionEv @0021e9a0 */
void uvria_CFETeamSelectGrid_RenderCurrentSelection(uvria_Grid_2 *este)
{
    bool destaque=!este->alternativa;
    float w=uvria_CFEComponent_GetDrawW((uvria_CFEComponent *)este->peca.painel);
    float y=uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)este->peca.painel);
    (void)uvria_CFEComponent_GetDrawX(&este->peca);
    float largura=w-2.0f;
    y+=20.0f;
    float x=uvria_CFEComponent_GetDrawX(&este->peca);
    float segundo=uvria_CFEComponent_GetDrawX(&este->peca);
    uvria_CFETeamSelectGrid_RenderLeagueSelection(este,x,y,largura,29.0f,destaque);
    largura*=0.5f;
    segundo=largura+segundo;
    if(destaque) segundo-=largura;
    uvria_CFETeamSelectGrid_RenderTeamSelection(este,segundo,y,largura,29.0f,destaque);
}
typedef struct { uint8_t desconhecido_0[8]; int32_t total; uint8_t desconhecido_c[4]; uint16_t times[144]; } uvria_TorneioGrid_2;
UVRIA_TAMANHO32(uvria_TorneioGrid_2,0x130);
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_TorneioGrid_2 uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(dado_00606fa4) extern const int32_t uvria_torneios_reduzidos[10];
UVRIA_JOGO(_ZN7CSeason9GetActiveEv) extern bool uvria_CSeason_GetActive(void);
UVRIA_JOGO(_ZN7CSeason13GetUserTeamIDEv) extern int32_t uvria_CSeason_GetUserTeamID(void);
UVRIA_JOGO(_ZN9CDataBase32IsTeamExcludedFromExhibitionModeEi) extern bool uvria_CDataBase_IsTeamExcludedFromExhibitionMode(int32_t);
UVRIA_JOGO(_ZN9CDataBase13GetTeamRatingEi) extern int32_t uvria_CDataBase_GetTeamRating(int32_t);
static int32_t torneio_da_liga(int32_t liga)
{
    int32_t i;
    switch(liga) {
      case 0:i=0;break;case 1:i=1;break;case 2:i=2;break;case 3:i=3;break;
      case 5:i=4;break;case 4:i=5;break;case 24:i=6;break;case 7:i=7;break;
      case 6:i=8;break;case 8:i=9;break;default:return -1;
    }
    return uvria_torneios_reduzidos[i];
}
/* _ZN17CFETeamSelectGrid14GetIsTeamValidEi @0021dc18
*/
bool uvria_CFETeamSelectGrid_GetIsTeamValid(uvria_Grid_2 *este,int32_t equipe)
{
    uint32_t flags=este->flags;
    if(flags&0x300u) return true;
    if(flags&0x40u) {
        uvria_TorneioGrid_2 *t=&uvria_MC_tTournamentGeneratedInfo[torneio_da_liga(este->liga)];
        for(int32_t i=0;i<t->total;++i) if((int32_t)t->times[i]==equipe) return true;
        return false;
    }
    if(flags&0x80u) {
        uvria_TorneioGrid_2 *t=&uvria_MC_tTournamentGeneratedInfo[torneio_da_liga(este->liga)];
        int32_t total=t->total,nota=uvria_CDataBase_GetTeamRating(equipe),piores=0;
        bool achou=false;
        for(int32_t i=0;i<total;++i) {
            int32_t id=t->times[i],outra=uvria_CDataBase_GetTeamRating(id);
            if(id==equipe) achou=true;
            else if(outra<nota) { if(piores>1) return false; ++piores; }
            else if(outra==nota) { if(!achou) ++piores; if(piores>2) return false; }
        }
        return achou;
    }
    if((flags&4u) && uvria_CSeason_GetActive() && uvria_CSeason_GetUserTeamID()==equipe) return false;
    return !uvria_CDataBase_IsTeamExcludedFromExhibitionMode(equipe);
}
typedef struct { void *textura,*atlas; uint32_t indice; uint16_t flags; uint8_t desconhecido_e[2]; int32_t largura,altura; } uvria_GridImagem_2;
UVRIA_TAMANHO32(uvria_GridImagem_2,0x18);
typedef struct { uvria_CFEComponent peca; uint8_t desconhecido_a4[8]; float alfa; } uvria_GridStars_2;
UVRIA_LAYOUT32(uvria_GridStars_2,alfa,0xac);
UVRIA_JOGO(_Z11FEBU_ButtonffffPwjbb) extern void uvria_FEBU_Button(float,float,float,float,uvria_letra *,uint32_t,bool,bool);
UVRIA_JOGO(_Z18FETU_GetLeagueLogoP6TImageiiPc) extern void uvria_FETU_GetLeagueLogo(uvria_GridImagem_2 *,int32_t,int32_t,char *);
UVRIA_JOGO(_Z16FETU_GetTeamLogoP6TImageibiii) extern void uvria_FETU_GetTeamLogo(uvria_GridImagem_2 *,int32_t,bool,int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t,uint32_t);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t,uint32_t,float);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
UVRIA_JOGO(_Z15FESU_CapitalizePwPKwi) extern void uvria_FESU_Capitalize(uvria_letra *,const uvria_letra *,int32_t);
UVRIA_JOGO(_Z33XGSFont_GetUnicodeTextDimensionsfPKwz) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensionsf(const uvria_letra *,...);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *);
UVRIA_JOGO(_Z17FESU_SetFontScaleff) extern void uvria_FESU_SetFontScale(float,float);
UVRIA_JOGO(_Z18FTS2D_DrawTexScaleP6TImageffff) extern void uvria_FTS2D_DrawTexScale_imagem(uvria_GridImagem_2 *,float,float,float,float);
UVRIA_JOGO(_Z18FESU_GetLeagueName13ECustomLeaguebb) extern const uvria_letra *uvria_FESU_GetLeagueName(int32_t,bool,bool);
UVRIA_JOGO(_ZN9CDataBase11GetTeamNameEi15ETeamNameLengthbi) extern const uvria_letra *uvria_CDataBase_GetTeamName(int32_t,int32_t,bool,int32_t);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *,int32_t,float);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float,float,const uvria_letra *,...);
UVRIA_JOGO(_ZN8CFEStarsC2Eiffif) extern uvria_GridStars_2 *uvria_CFEStars_cria(uvria_GridStars_2 *,int32_t,float,float,int32_t,float);
UVRIA_JOGO(_ZN8CFEStars6RenderEv) extern void uvria_CFEStars_Render(uvria_GridStars_2 *);
UVRIA_JOGO(_ZN12CFEComponentD2Ev) extern void uvria_CFEComponent_destroi(uvria_CFEComponent *);
/* _ZN17CFETeamSelectGrid21RenderLeagueSelectionEffffb @0021edf0
*/
void uvria_CFETeamSelectGrid_RenderLeagueSelection(uvria_Grid_2 *este,float x,float y,float w,float h,bool direita)
{
    bool pressionado=este->selecao_ativa || este->liga<0;
    float desloc=pressionado?2.0f:0.0f;
    uvria_FEBU_Button(x,y,w,h,NULL,0xff2171bbu,pressionado,false);
    uvria_letra texto[256];
    if(este->liga<0) {
        float meio=w*0.25f;
        if(direita) meio*=3.0f;
        uvria_XGSFont_SetAlign(2);
        uvria_FESU_SetFont(1);
        uint32_t cor=uvria_XMixCol(0xff1c619fu,0xff000000u,0.5f);
        uvria_XGSFont_SetColour(cor,0);
        uvria_FESU_Capitalize(texto,uvria_FTSstring(0x66f),256);
        uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
        uvria_XGSFont_PrintfUnicode(meio+x,desloc+((h-dim.y)*0.5f+y),texto);
    } else {
        uvria_GridImagem_2 img;
        uvria_FETU_GetLeagueLogo(&img,este->liga,3,NULL);
        uvria_FESU_SetFont(1);
        uvria_XGSFont_SetColour(UINT32_MAX,0);
        float tx,ix;
        if(direita) {
            uvria_XGSFont_SetAlign(1);
            float base=(x+w)-24.0f;
            tx=base-5.0f;
            ix=base-2.0f;
        } else {
            uvria_XGSFont_SetAlign(0);
            ix=x+2.0f;
            tx=(x+24.0f)+4.0f;
        }
        uint32_t flags=este->flags;
        uvria_FTS2D_DrawTexScale_imagem(&img,ix,((h-24.0f)*0.5f+y)+desloc,24.0f,24.0f);
        uvria_FESU_SetFontScale(1.0f,-1.0f);
        uvria_xsprintf_c(texto,"%s",uvria_FESU_GetLeagueName(este->liga,(flags&0x100u)!=0,true));
        uvria_FESU_SetFontScaleForWidth(texto,(int32_t)((w*0.5f-24.0f)-12.0f),-1.0f);
        uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(texto);
        uvria_XGSFont_PrintfUnicode(tx,desloc+((h-dim.y)*0.5f+y),texto);
    }
}
/* _ZN17CFETeamSelectGrid19RenderTeamSelectionEffffb @0021f070
*/
void uvria_CFETeamSelectGrid_RenderTeamSelection(uvria_Grid_2 *este,float x,float y,float w,float h,bool direita)
{
    float desloc=este->selecao_ativa || este->liga<0 ? 2.0f:0.0f;
    uvria_letra texto[256];
    if(este->time<0) {
        uvria_XGSFont_SetAlign(2);
        uvria_FESU_SetFont(1);
        uint32_t cor=uvria_XMixCol(0xff1c619fu,0xff000000u,0.5f);
        uvria_XGSFont_SetColour(cor,0);
        uvria_FESU_Capitalize(texto,uvria_FTSstring(0x887),256);
        uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
        uvria_XGSFont_PrintfUnicode(w*0.5f+x,desloc+((h-dim.y)*0.5f+y),texto);
    } else {
        uvria_GridImagem_2 img;
        uvria_FETU_GetTeamLogo(&img,este->time,false,-1,-2,3);
        uvria_FESU_SetFont(1);
        uvria_XGSFont_SetColour(UINT32_MAX,0);
        float tx,ix,sx;
        if(direita) {
            uvria_XGSFont_SetAlign(1);
            float base=(x+w)-24.0f;
            sx=base-65.0f;
            tx=base-6.0f;
            ix=base-2.0f;
        } else {
            uvria_XGSFont_SetAlign(0);
            ix=x+2.0f;
            tx=(x+24.0f)+6.0f;
            sx=tx;
        }
        uvria_FTS2D_DrawTexScale_imagem(&img,ix,((h-24.0f)*0.5f+y)+desloc,24.0f,24.0f);
        uvria_xsprintf_c(texto,"%s",uvria_CDataBase_GetTeamName(este->time,2,true,-1));
        uvria_FESU_SetFontScaleForWidth(texto,(int32_t)((w-24.0f)-8.0f),-1.0f);
        uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensionsf(texto);
        uvria_XGSFont_PrintfUnicode(tx,desloc+((h*0.5f-dim.y)*0.5f+y),texto);
        uvria_GridStars_2 estrelas;
        uvria_CFEStars_cria(&estrelas,este->time,sx,((y+30.0f)-4.5f)+desloc,1,-1.0f);
        estrelas.alfa=1.0f;
        uvria_CFEStars_Render(&estrelas);
        uvria_CFEComponent_destroi(&estrelas.peca);
    }
}

UVRIA_JOGO(_ZN8CContext22GetNativeXFromUniformXEf) extern float uvria_CContext_GetNativeXFromUniformX(float);
UVRIA_JOGO(_ZN8CContext22GetNativeYFromUniformYEf) extern float uvria_CContext_GetNativeYFromUniformY(float);
UVRIA_JOGO(_Z26XGS2D_EnableScissorTestingiiii) extern void uvria_XGS2D_EnableScissorTesting(int32_t,int32_t,int32_t,int32_t);
UVRIA_JOGO(_Z27XGS2D_DisableScissorTestingv) extern void uvria_XGS2D_DisableScissorTesting(void);
UVRIA_JOGO(_ZN21CFETeamSelectGridCell6RenderEib) extern void uvria_CFETeamSelectGridCell_Render(uvria_CelulaGrid_2 *,int32_t,bool);
UVRIA_JOGO(_Z26FEBU_BlurredBackgroundFadeffffff) extern void uvria_FEBU_BlurredBackgroundFade(float,float,float,float,float,float);
/* _ZN17CFETeamSelectGrid6RenderEv @0021e6a4
*/
void uvria_CFETeamSelectGrid_Render(uvria_Grid_2 *este)
{
    if(este->peca.painel) {
        for(int32_t i=0;i<este->total;++i) uvria_CFETeamSelectGrid_SetCellRect(este,i);
        uvria_CFETeamSelectGrid_RenderCurrentSelection(este);
    }
    uvria_CFEComponent *p=(uvria_CFEComponent *)este->peca.painel;
    float x=uvria_CFEComponent_GetDrawX(p),y=uvria_CFEComponent_GetDrawY(p);
    float w=uvria_CFEComponent_GetDrawW(p),h=uvria_CFEComponent_GetDrawH(p);
    float y1=(y+20.0f)+30.0f;
    float y2=y1+(((h-20.0f)-30.0f)-1.5f);
    int32_t ix=(int32_t)uvria_CContext_GetNativeXFromUniformX(x);
    int32_t iy=(int32_t)uvria_CContext_GetNativeYFromUniformY(y1);
    int32_t fx=(int32_t)uvria_CContext_GetNativeXFromUniformX(x+w);
    int32_t fy=(int32_t)uvria_CContext_GetNativeYFromUniformY(y2);
    uvria_XGS2D_EnableScissorTesting(ix,iy,fx,fy);
    int32_t selecao=este->modo==1?este->time:este->liga;
    bool abreviado=(este->flags&0x100u)!=0;
    for(int32_t i=0;i<este->total;++i) uvria_CFETeamSelectGridCell_Render(&este->celulas[i],selecao,abreviado);
    uvria_XGS2D_DisableScissorTesting();
    uvria_CFEScroller *r=este->peca.rolagem;
    if(!r) return;
    if(r->ligada) {
        float dif=r->rolavel.altura-r->tocavel.altura;
        float dy=r->desvio_y;
        if(dif+15.0f>=-dy) {
            x=uvria_CFEComponent_GetDrawX(p);y=uvria_CFEComponent_GetDrawY(p);
            h=uvria_CFEComponent_GetDrawH(p);w=uvria_CFEComponent_GetDrawW(p);
            uvria_FEBU_BlurredBackgroundFade(x+1.0f,((y+h)-18.0f)-1.0f,w-2.0f,18.0f,16.0f,(dy+dif)/15.0f);
            r=este->peca.rolagem;
            if(!r) return;
        }
    }
    if(r->ligada && r->desvio_y<15.0f) {
        float dy=r->desvio_y;
        x=uvria_CFEComponent_GetDrawX(p);y=uvria_CFEComponent_GetDrawY(p);
        w=uvria_CFEComponent_GetDrawW(p);
        uvria_FEBU_BlurredBackgroundFade(x+1.0f,(y+20.0f)+30.0f,w-2.0f,18.0f,-16.0f,dy/-15.0f);
    }
}

UVRIA_JOGO(_ZN15CFETouchPointer8ReleasedEv) extern bool uvria_CFETouchPointer_Released(void);
UVRIA_JOGO(_ZN15CFETouchPointer8HeldDownEv) extern bool uvria_CFETouchPointer_HeldDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer9PressDownEv) extern bool uvria_CFETouchPointer_PressDown(void);
UVRIA_JOGO(_ZN15CFETouchPointer28GetPosition_SoftwareViewportERfS0_) extern void uvria_CFETouchPointer_GetPosition_SoftwareViewport(float *x,float *y);
void uvria_CFETeamSelectGrid_SetupGrid(uvria_Grid_2 *,int32_t,int32_t);
UVRIA_JOGO(_Z13SNDFE_PlaySFXif) extern void uvria_SNDFE_PlaySFX(int32_t,float);
UVRIA_JOGO(_ZN12CFEComponent26Scroller_Process_ComponentEv) extern bool uvria_CFEComponent_Scroller_Process_Component(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent17Scroller_IsMovingEv) extern bool uvria_CFEComponent_Scroller_IsMoving(uvria_CFEComponent *);
UVRIA_JOGO(_ZN21CFETeamSelectGridCell7ProcessEv) extern int32_t uvria_CFETeamSelectGridCell_Process(uvria_CelulaGrid_2 *);
/* _ZN17CFETeamSelectGrid7ProcessEv @0021e204
*/
bool uvria_CFETeamSelectGrid_Process(uvria_Grid_2 *este)
{
    bool soltou=uvria_CFETouchPointer_Released();
    (void)uvria_CFETouchPointer_HeldDown();
    bool apertou=uvria_CFETouchPointer_PressDown();
    float tx,ty;
    uvria_CFETouchPointer_GetPosition_SoftwareViewport(&tx,&ty);
    if(apertou) {este->toque_x=tx;este->toque_y=ty;}
    uvria_CFEComponent *p=(uvria_CFEComponent *)este->peca.painel;
    float w=uvria_CFEComponent_GetDrawW(p),x=uvria_CFEComponent_GetDrawX(p);
    float y=uvria_CFEComponent_GetDrawY(p);
    x+=0.0f;y+=20.0f;
    float fx=(w-2.0f)+x,fy=y+30.0f;
    bool origem=este->toque_x>=x&&este->toque_x<=fx&&este->toque_y>=y&&este->toque_y<=fy;
    if(este->liga>=0&&tx>=x&&tx<=fx&&ty>=y&&ty<=fy&&origem) {
        if(apertou) este->selecao_ativa=true;
        if(soltou&&este->selecao_ativa) {
            uvria_CFETeamSelectGrid_SetupGrid(este,este->modo!=1,este->liga);
            uvria_SNDFE_PlaySFX(0,1.0f);
            return true;
        }
        return false;
    }
    este->selecao_ativa=false;
    if(origem) return false;
    bool movendo=false;
    if(este->peca.rolagem&&este->peca.rolagem->ligada) {
        movendo=uvria_CFEComponent_Scroller_Process_Component(&este->peca);
        if(!movendo) movendo=uvria_CFEComponent_Scroller_IsMoving(&este->peca);
    }
    for(int32_t i=0;i<este->total;++i) {
        uvria_CelulaGrid_2 *c=&este->celulas[i];
        if(movendo) {c->destaque=false;continue;}
        float cy=c->area.y;
        y=uvria_CFEComponent_GetDrawY(p);
        float h=uvria_CFEComponent_GetDrawH(p);
        if(cy<(y+h)-5.0f) {
            if(este->modo==0) {
                int32_t id=uvria_CFETeamSelectGridCell_Process(c);
                if(id!=-1) {
                    este->subdivisao=este->subdivisoes[i];
                    uvria_CFETeamSelectGrid_SetupGrid(este,1,id);
                    uvria_SNDFE_PlaySFX(0,1.0f);
                    return true;
                }
            } else if(este->modo==1) {
                int32_t id=uvria_CFETeamSelectGridCell_Process(c);
                if(id!=-1) {este->time=id;uvria_SNDFE_PlaySFX(1,1.0f);}
            }
        }
    }
    return false;
}

typedef struct {uint32_t tamanho,total; uvria_CelulaGrid_2 itens[100];} uvria_GridArray_2;
UVRIA_LAYOUT_FIXO(uvria_GridArray_2,itens,8);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN17CFETeamSelectGrid12SetupLeaguesEv) extern void uvria_CFETeamSelectGrid_SetupLeagues(uvria_Grid_2 *);
UVRIA_JOGO(_ZN17CFETeamSelectGrid10SetupTeamsEv) extern void uvria_CFETeamSelectGrid_SetupTeams(uvria_Grid_2 *);
/* _ZN17CFETeamSelectGrid9SetupGridE10eTableModei @0021ce70
*/
void uvria_CFETeamSelectGrid_SetupGrid(uvria_Grid_2 *este,int32_t modo,int32_t liga)
{
    este->modo=modo;este->liga=liga;
    if(este->total_ligas<1) uvria_CFETeamSelectGrid_SetupLeagues(este);
    if(este->celulas) {
        uvria_apaga_vetor(UVRIA_DONO_DE(este->celulas,uvria_GridArray_2,itens));
        este->celulas=NULL;
    }
    bool times=este->modo==1;
    if(!times) {este->time=-1;este->liga=-1;}
    uvria_CFETeamSelectGrid_SetupTeams(este);
    este->total=times?este->total_times:este->total_ligas;
    uint64_t bytes=(uint64_t)(uint32_t)este->total*sizeof(uvria_CelulaGrid_2)+8;
    uint32_t *a=uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,0);
    a[0]=sizeof(uvria_CelulaGrid_2);a[1]=(uint32_t)este->total;
    este->celulas=(uvria_CelulaGrid_2 *)(a+2);
    for(int32_t i=0;i<este->total;++i) {
        uvria_CelulaGrid_2 *c=&este->celulas[i];
        c->tipo=times?1:0;c->id=times?este->times[i]:este->ligas[i];
        c->alternativa=este->alternativa;c->destaque=false;c->ativo=true;
        if(i>=este->total-(times?este->times_inativos:este->ligas_inativas)) c->ativo=false;
        uvria_CFETeamSelectGrid_SetCellRect(este,i);
    }
    float dy=este->peca.rolagem?este->peca.rolagem->desvio_y:0.0f;
    int32_t altura=0;
    for(int32_t i=0;i<este->total;++i) {
        uvria_TRect *r=&este->celulas[i].area;
        int32_t fim=(int32_t)((r->y-dy)+r->altura);
        if(altura<fim) {
            float y=uvria_CFEComponent_GetDrawY((uvria_CFEComponent *)este->peca.painel);
            altura=(int32_t)((float)fim-y);
        }
    }
    este->peca.vt->SetH(&este->peca,(float)altura);
}
