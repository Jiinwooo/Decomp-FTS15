/* Exibição das melhorias de atributos após treino. */
#include "uvria_CFETableCell.h"
#include "uvria_CDataBase.h"
typedef struct { int32_t id; } uvria_PlayerDeltaCell_2;
typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)];
    uvria_PlayerDeltaCell_2 *dados;
    int32_t parametro;
    uvria_letra *rotulo;
    uvria_CFETable *tabela;
    int32_t conteudo,opcoes;
    uint8_t desconhecido_c0[8];
    float desvio_x;
} uvria_CellCoach_2;
UVRIA_LAYOUT32(uvria_CellCoach_2,desvio_x,0xc8);
UVRIA_JOGO(_ZN12CFEComponent11GetDrawRectEv) extern uvria_TRect uvria_CFEComponent_GetDrawRect(uvria_CFEComponent *este);
UVRIA_JOGO(_Z28XGSColour_AddPercentileAlphajf) extern uint32_t uvria_XGSColour_AddPercentileAlpha(uint32_t cor,float alpha);
UVRIA_JOGO(_Z12FESU_SetFonti) extern void uvria_FESU_SetFont(int32_t fonte);
UVRIA_JOGO(_Z16XGSFont_SetAlign10EFontAlign) extern void uvria_XGSFont_SetAlign(int32_t alinhamento);
UVRIA_JOGO(_Z17XGSFont_SetColourjj) extern void uvria_XGSFont_SetColour(uint32_t frente,uint32_t sombra);
UVRIA_JOGO(_ZN9CDataBase13GetPlayerInfoER11TPlayerInfoiibP10TPlayerROMi) extern bool uvria_CDataBase_GetPlayerInfo(uvria_TPlayerInfo *sai,int32_t jogador,int32_t time,bool completo,uvria_TPlayerROM *rom,int32_t indice);
UVRIA_JOGO(_Z18FESU_GetPlayerNamePwP11TPlayerInfof) extern void uvria_FESU_GetPlayerName(uvria_letra *destino,uvria_TPlayerInfo *info,float largura);
UVRIA_JOGO(_ZN8CFEPitch25GetPlayerPosColourFromPosEh) extern uint32_t uvria_CFEPitch_GetPlayerPosColourFromPos(uint8_t setor);
UVRIA_JOGO(_Z7XMixColjjf) extern uint32_t uvria_XMixCol(uint32_t a,uint32_t b,float peso);
UVRIA_JOGO(_Z15FEBU_RoundedBoxffffjbfifbj) extern void uvria_FEBU_RoundedBox_coordenadas(float x,float y,float largura,float altura,uint32_t cor,bool arredonda,float raio,int32_t estilo,float escala,bool contorno,uint32_t cor_contorno);
UVRIA_JOGO(_Z23FESU_GetPlayerPosStringi) extern const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao);
UVRIA_JOGO(_Z7xstrcpyPwPKw) extern void uvria_xstrcpy(uvria_letra *destino,const uvria_letra *origem);
UVRIA_JOGO(_ZN18CPlayerDevelopment11GetNumStatsEP17TPlayerStatDeltas) extern int32_t uvria_CPlayerDevelopment_GetNumStats(uvria_PlayerDeltaCell_2 *dados);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *fmt,...);
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
UVRIA_JOGO(_Z25FESU_SetFontScaleForWidthPKwif) extern void uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float limite);
UVRIA_JOGO(_Z21XGSFont_PrintfUnicodeffPKwz) extern void uvria_XGSFont_PrintfUnicode(float x,float y,const uvria_letra *texto,...);

/* _ZN12CFETableCell17RenderCoachResultEiif @0021606c : 0x216214 corresponde a coluna fora de 0..2, que lê texto não inicializado na original.
*/
void uvria_CFETableCell_RenderCoachResult(uvria_CellCoach_2 *este,int32_t linha,int32_t coluna,float alpha)
{
    (void)linha;
    uvria_PlayerDeltaCell_2 *dados=este->dados;
    if(!dados) return;
    uvria_TRect r=uvria_CFEComponent_GetDrawRect(&este->peca);
    (void)uvria_XGSColour_AddPercentileAlpha(UINT32_MAX,alpha);
    float dx=este->desvio_x;
    uvria_FESU_SetFont(1);uvria_XGSFont_SetAlign(0);uvria_XGSFont_SetColour(UINT32_MAX,0);
    uvria_TPlayerInfo info;
    if(!uvria_CDataBase_GetPlayerInfo(&info,dados->id,-2,true,NULL,-1)) return;
    uvria_letra texto[256]={0};
    if(coluna==0) { uvria_FESU_GetPlayerName(texto,&info,256.0f);dx+=5.0f; }
    else if(coluna==1) {
        uint32_t cor=uvria_CFEPitch_GetPlayerPosColourFromPos((uint8_t)info.setor);
        cor=uvria_XMixCol(cor,0xff000000u,0.2f);
        cor=uvria_XGSColour_AddPercentileAlpha(cor,1.0f);
        uvria_FEBU_RoundedBox_coordenadas(r.x+2.0f,r.y+2.0f,r.largura-4.0f,r.altura-4.0f,cor,true,0.0f,15,1.0f,false,0xff000000u);
        uvria_xstrcpy(texto,uvria_FESU_GetPlayerPosString(info.posicao));
    } else if(coluna==2) uvria_xsprintf_c(texto,"+%i",uvria_CPlayerDevelopment_GetNumStats(dados));
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(texto);
    uvria_FESU_SetFontScaleForWidth(texto,(int32_t)(r.largura-4.0f),-1.0f);
    if(coluna==0) uvria_XGSFont_SetAlign(0);
    else { uvria_XGSFont_SetAlign(2);dx=r.largura*0.5f; }
    uvria_XGSFont_PrintfUnicode(r.x+dx,(r.y+r.altura*0.5f)-dim.y*0.5f,texto);
}

#include "uvria_CSeasonSchedule.h"
typedef struct {int32_t id,tipo,urgencia;bool lido;uint8_t desconhecido_d[3];uvria_CDateInfo data;uvria_letra *titulo,*resumo; } uvria_EmailCellInfo_2;
UVRIA_LAYOUT32(uvria_EmailCellInfo_2,titulo,0x20);
UVRIA_LAYOUT32(uvria_EmailCellInfo_2,resumo,0x24);
typedef struct {uvria_CFEComponent peca;uint8_t desconhecido_a4[4 + UVRIA_PONTEIROS(1)];uvria_EmailCellInfo_2 *dados;int32_t parametro;uvria_letra *rotulo;uvria_CFETable *tabela;} uvria_EmailCell_2;
UVRIA_LAYOUT32(uvria_EmailCell_2,tabela,0xb4);
typedef struct {void *textura,*atlas;uint32_t indice;uint16_t flags;uint8_t desconhecido_e[2];int32_t largura,altura;} uvria_ImagemEmailCell_2;
UVRIA_TAMANHO32(uvria_ImagemEmailCell_2,0x18);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawYEv) extern float uvria_CFEComponent_GetDrawY(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawWEv) extern float uvria_CFEComponent_GetDrawW(uvria_CFEComponent *);
UVRIA_JOGO(_ZN12CFEComponent8GetDrawHEv) extern float uvria_CFEComponent_GetDrawH(uvria_CFEComponent *);
UVRIA_JOGO(_Z17FTS2D_DrawRectColffffj) extern void uvria_FTS2D_DrawRectCol(float,float,float,float,uint32_t);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *,const uvria_letra *,...);
UVRIA_JOGO(_Z13FETU_GetImageP6TImagePKcbibb) extern void uvria_FETU_GetImage(uvria_ImagemEmailCell_2 *,const char *,bool,int32_t,bool,bool);
UVRIA_JOGO(_Z21FTS2D_DrawTexScaleColP6TImageffffj) extern void uvria_FTS2D_DrawTexScaleCol_imagem(uvria_ImagemEmailCell_2 *,float,float,float,float,uint32_t);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *);
UVRIA_JOGO(_Z20XGSFont_PrintUnicodeffPKw) extern void uvria_XGSFont_PrintUnicode(float,float,const uvria_letra *);
UVRIA_JOGO(_Z18FESU_GetDateStringPwPK9CDateInfob) extern void uvria_FESU_GetDateString(uvria_letra *,const uvria_CDateInfo *,bool);
/* _ZN12CFETableCell15RenderEmailInfoEif @002156f4
*/
void uvria_CFETableCell_RenderEmailInfo(uvria_EmailCell_2 *este,int32_t coluna,float alpha)
{
    (void)alpha;
    uvria_EmailCellInfo_2 *d=este->dados;
    float x=uvria_CFEComponent_GetDrawX(&este->peca);
    float y=uvria_CFEComponent_GetDrawY(&este->peca);
    float w=uvria_CFEComponent_GetDrawW(&este->peca);
    float h=uvria_CFEComponent_GetDrawH(&este->peca);
    uvria_letra texto[256]={0};
    if(coluna==0 && d->lido) {
        uvria_CFETable *t=este->tabela;
        uvria_CFETableCell_tabela *s=NULL;
        if(t->celulas) {
            int32_t linha=t->selecao.y==-1?t->linhas:t->selecao.y;
            int32_t i=(t->colunas+1)*linha;
            if(i<0||i>=t->total) i=0;
            s=t->celulas[i];
        }
        if((void *)s!=(void *)este) uvria_FTS2D_DrawRectCol(x,y,uvria_CFEComponent_GetDrawW(&t->peca),h,0x78000000u);
    }
    float dx=0,dy=0;
    if(coluna==2) {
        uvria_FESU_SetFont(0);uvria_XGSFont_SetAlign(1);
        dx=w-16.0f;dy=6.0f;
        if(d->resumo) uvria_xsprintf(texto,d->resumo);
    } else if(coluna==1) {
        uvria_FESU_SetFont(2);uvria_XGSFont_SetAlign(0);
        dx=5.0f;dy=-8.0f;
        if(d->titulo) uvria_xsprintf(texto,d->titulo);
    } else if(coluna==0) {
        uvria_xsprintf_c(texto,"");
        dx=5.0f;
        if(!d->lido) {
            uvria_ImagemEmailCell_2 imagem;
            uvria_FETU_GetImage(&imagem,"fe_circle.png",false,-1,false,false);
            uvria_FTS2D_DrawTexScaleCol_imagem(&imagem,x+((w-10.0f)+5.0f)*0.5f,y+(h-10.0f)*0.5f,10.0f,10.0f,d->urgencia==1?0xffe6293bu:UINT32_MAX);
        }
    }
    uvria_CXGSVector32x2 dim=uvria_XGSFont_GetUnicodeTextDimensions(texto);
    float centro=y+h*0.5f;
    if(uvria_xstrlen(texto)) {
        uvria_XGSFont_SetColour(d->lido?0xffa0a0a0u:UINT32_MAX,0);
        uvria_FESU_SetFontScaleForWidth(texto,(int32_t)(w*1.6f),-1.0f);
        uvria_XGSFont_PrintUnicode(x+dx,dy+(centro-dim.y*0.5f),texto);
        if(coluna==2&&d->urgencia==1) {
            static const uvria_letra alerta[]={33,0};
            uvria_FESU_SetFont(2);
            if(!d->lido) uvria_XGSFont_SetColour(0xffff0000u,0);
            uvria_XGSFont_SetAlign(0);
            uvria_XGSFont_PrintUnicode((x+dx)+2.0f,((centro+dim.y*-0.5f)+dy)-2.0f,alerta);
        }
    }
    if(coluna==1) {
        uvria_letra data[256];
        uvria_CDateInfo dl=d->data;
        uvria_FESU_GetDateString(data,&dl,true);
        dim=uvria_XGSFont_GetUnicodeTextDimensions(data);
        uvria_FESU_SetFont(0);uvria_XGSFont_SetAlign(0);
        uvria_XGSFont_PrintfUnicode(x+5.0f,(centro+dim.y*-0.5f)+8.0f,data);
    }
}
