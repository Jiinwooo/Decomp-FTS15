/* Utilidades da interface: escala de fonte, nomes de torneios e textos da temporada. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(FESU_iFont) extern int32_t uvria_FESU_iFont;
UVRIA_JOGO(g_fCurrentFontScaleX) extern float uvria_g_fCurrentFontScaleX;
UVRIA_JOGO(g_fCurrentFontScaleY) extern float uvria_g_fCurrentFontScaleY;
UVRIA_JOGO(_Z16XGSFont_SetScaleff) extern void uvria_XGSFont_SetScale(float x,float y);
UVRIA_JOGO(_Z15XGSFont_SetFontt) extern void uvria_XGSFont_SetFont(uint16_t fonte);
static float fator_fonte(int32_t fonte)
{
    static const float fatores[]={0.1860465109348297f,0.23255814611911774f,0.27906978130340576f,0.3720930218696594f,0.825f,0.825f,0.825f,0.825f};
    return (uint32_t)fonte<8 ? fatores[fonte]:1.0f;
}
/* _Z17FESU_SetFontScaleff @001d27e4
*/
void uvria_FESU_SetFontScale(float x,float y)
{
    float fator=fator_fonte(uvria_FESU_iFont);if(y == -1.0f)y=x;
    uvria_XGSFont_SetScale(x*fator,y*fator);
    uvria_g_fCurrentFontScaleX=x;uvria_g_fCurrentFontScaleY=y;
}
/* _Z12FESU_SetFonti @001d2898
*/
void uvria_FESU_SetFont(int32_t fonte)
{
    uint16_t face=(fonte>=4 && fonte<=7) ? (uint16_t)(fonte-3) : 0;
    uvria_XGSFont_SetFont(face);uvria_FESU_iFont=fonte;
    float escala=fator_fonte(fonte);uvria_XGSFont_SetScale(escala,escala);
    uvria_g_fCurrentFontScaleX=1.0f;uvria_g_fCurrentFontScaleY=1.0f;
}
typedef struct uvria_CTournament uvria_CTournament;
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE16ETournamentIndex) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament(int32_t qual);
UVRIA_JOGO(_ZN7CSeason21GetSpecificTournamentE18EScheduleMatchType) extern uvria_CTournament *uvria_CSeason_GetSpecificTournament_partida(int32_t qual);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(const uvria_CTournament *torneio);
const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto);
/* _Z22FESU_GetTournamentName16ETournamentIndexb @001d2d78 */
const uvria_letra *uvria_FESU_GetTournamentName_indice(int32_t indice,bool curto)
{
    return uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament(indice)),curto);
}
/* _Z22FESU_GetTournamentName18EScheduleMatchTypeb @001d2d94 */
const uvria_letra *uvria_FESU_GetTournamentName_partida(int32_t tipo,bool curto)
{
    return uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetSpecificTournament_partida(tipo)),curto);
}
typedef struct {int32_t nome;uint8_t restante[0x2e4-4];} uvria_Temporada_fesu;
UVRIA_TAMANHO_FIXO(uvria_Temporada_fesu,0x2e4);
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_Temporada_fesu uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
/* _Z18FESU_GetSeasonName9ESeasonID @001d2db0
*/
const uvria_letra *uvria_FESU_GetSeasonName(int32_t temporada)
{return uvria_FTSstring(uvria_MC_tSeasonInfo[temporada].nome);}
/* _Z23FESU_GetPlayerPosStringi @001d2fec
*/
const uvria_letra *uvria_FESU_GetPlayerPosString(int32_t posicao)
{
    static const int32_t textos[]={511,512,513,514,515,516,517,518,520,521,522,525,526,527,528,529,530,531,532,533,534,535,536,1953,1954,1955,1956,1957,1958,1959};
    return uvria_FTSstring(textos[posicao]);
}
/* _Z25FESU_GetTeamAreaPosStringi @001d300c
*/
const uvria_letra *uvria_FESU_GetTeamAreaPosString(int32_t area)
{
    static const int32_t ids[]={589,589,1892,2167,1997,1997,1997,1996};
    return uvria_FTSstring(ids[area]);
}
UVRIA_JOGO(_Z13UnicodeToUTF8PcPKwj) extern void uvria_UnicodeToUTF8(char *saida,const uvria_letra *texto,uint32_t capacidade);
/* _Z19FESU_ExtractIntegerPw @001d3394 : o desvio de guarda da pilha não é alcançável com a conversão limitada. */
int32_t uvria_FESU_ExtractInteger(uvria_letra *texto)
{
    char convertido[256];
    uvria_UnicodeToUTF8(convertido,texto,sizeof convertido);
    return convertido[0] ? atoi(convertido) : -1;
}
/* _Z12FESU_IsAlNumc @001d3858 : apesar do nome, letras retornam falso.
*/
bool uvria_FESU_IsAlNum(uint8_t c)
{return c>='0' && c<='9';}
/* _Z27FESU_GetSeasonCountryString9ESeasonID @001d3c48
*/
const uvria_letra *uvria_FESU_GetSeasonCountryString(int32_t temporada)
{
    static const int32_t ids[]={0x670,0x671,0x672,0x674,0x673,0x678,0x676,0x675,0x677,0x2f1,0x2f2,0x2f5,0x2f5,0x2f3,0x2f1,0x2f2,0x2f5,0x2f5,0x2f3,0x670};
    return (uint32_t)temporada<20 ? uvria_FTSstring(ids[temporada]) : NULL;
}
/* _Z26FESU_GetCurrencyFromLeague7ELeague @001d3e0c
*/
int32_t uvria_FESU_GetCurrencyFromLeague(int32_t liga)
{
    static const int32_t moedas[]={0,0,1,1,1,1,2,0,2};
    return (uint32_t)liga<9 ? moedas[liga] : 1;
}
/* _Z19FESU_GetMonthString6EMonth @001d48d4
*/
const uvria_letra *uvria_FESU_GetMonthString(int32_t mes)
{return (uint32_t)mes<12 ? uvria_FTSstring(0x7a8+mes) : NULL;}
/* _Z24FESU_GetAgentClassString11EAgentClassb @001d52cc
*/
const uvria_letra *uvria_FESU_GetAgentClassString(int32_t classe,bool extensa)
{
    static const int32_t ids[]={0x6ba,0x6b9,0x6b8,0x6d7};
    static const uvria_letra letras[4][2]={{'C',0},{'B',0},{'A',0},{'S',0}};
    if((uint32_t)classe>=4)return uvria_FTSstring(0);
    return extensa ? uvria_FTSstring(ids[classe]) : letras[classe];
}
/* _Z29FESU_GetAgentClassDescription11EAgentClass @001d5354
*/
const uvria_letra *uvria_FESU_GetAgentClassDescription(int32_t classe)
{return uvria_FTSstring((uint32_t)classe<4 ? 0x900+classe : 0);}
/* _Z26FESU_GetTrainingTypeString22EPlayerDevTrainingType @001d5434
*/
const uvria_letra *uvria_FESU_GetTrainingTypeString(int32_t tipo)
{
    static const int32_t ids[]={0x706,0x1a1,0x705,0x95,0x93,0x2f};
    return uvria_FTSstring((uint32_t)tipo<6 ? ids[tipo]:0x706);
}
/* _Z28FESU_GetPlayerStatTextColouriRiS_ @001d5880
*/
void uvria_FESU_GetPlayerStatTextColour(int32_t atributo,int32_t *base,int32_t *sombra)
{
    uint32_t cor=atributo<50 ? 0xffff1e0au : atributo<70 ? 0xffff6000u : atributo<80 ? 0xffffc000u : atributo<90 ? 0xff82cd14u : 0xff00ff00u;
    *sombra=(int32_t)cor;*base=(int32_t)cor;
}
#include "uvria_pontos.h"
UVRIA_JOGO(_Z32XGSFont_GetUnicodeTextDimensionsPKw) extern uvria_CXGSVector32x2 uvria_XGSFont_GetUnicodeTextDimensions(const uvria_letra *texto);
static void escala_texto(float x,float y)
{
    float fator=fator_fonte(uvria_FESU_iFont);
    if(y == -1.0f)y=x;
    uvria_XGSFont_SetScale(x*fator,y*fator);uvria_g_fCurrentFontScaleX=x;uvria_g_fCurrentFontScaleY=y;
}
/* _Z25FESU_SetFontScaleForWidthPKwif @001d2608
*/
float uvria_FESU_SetFontScaleForWidth(const uvria_letra *texto,int32_t largura,float escala)
{
    float y=uvria_g_fCurrentFontScaleY,x=escala == -1.0f ? uvria_g_fCurrentFontScaleX:escala;
    escala_texto(x,y);
    float medida=uvria_XGSFont_GetUnicodeTextDimensions(texto).x;
    if(medida<=0.0f)return 0.0f;
    if(!(medida<=(float)largura)){
        x=x*((float)largura/medida);escala_texto(x,y);
    }
    return x;
}
#include "uvria_CCustomData.h"
UVRIA_JOGO(_ZN9CDataBase19GetCustomLeagueDataEi) extern uvria_TCustomLeagueData *uvria_CDataBase_GetCustomLeagueData(int32_t liga);
UVRIA_JOGO(FE_eMode) extern int32_t uvria_FE_eMode;
UVRIA_JOGO(_ZN7CSeason19GetCurFriendlyIndexEv) extern int32_t uvria_CSeason_GetCurFriendlyIndex(void);
UVRIA_JOGO(_Z21MCU_GetCustomLeagueID13ETournamentID) extern int32_t uvria_MCU_GetCustomLeagueID(int32_t torneio);
UVRIA_JOGO(_ZN9CDataBase21IsLeagueInternationalE13ECustomLeague) extern bool uvria_CDataBase_IsLeagueInternational(int32_t liga);
typedef struct {int32_t prefixo[2];const void *jogos;int32_t nome;uint8_t reservado[0x10 + UVRIA_PONTEIROS(1)];} uvria_InfoTorneio_fesu;
UVRIA_LAYOUT32(uvria_InfoTorneio_fesu,nome,0xc);
UVRIA_TAMANHO32(uvria_InfoTorneio_fesu,0x20);
UVRIA_JOGO(MC_tTournamentHardCodedInfo) extern const uvria_InfoTorneio_fesu uvria_MC_tTournamentHardCodedInfo[64];
const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga,bool curto,bool usa_personalizado);
/* _Z22FESU_GetTournamentName13ETournamentIDb @001d298c
*/
const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t id,bool curto)
{
    if(uvria_FE_eMode==4)return uvria_FTSstring(0xa5b);
    if(id==9){
        if(!curto && !uvria_CSeason_GetCurFriendlyIndex())return uvria_FTSstring(uvria_MC_tTournamentHardCodedInfo[9].nome);
        return uvria_FTSstring(0x9f8);
    }
    int32_t liga=uvria_MCU_GetCustomLeagueID(id);
    if(liga!=-1 && !uvria_CDataBase_IsLeagueInternational(liga))return uvria_FESU_GetLeagueName(liga,true,true);
    return uvria_FTSstring(uvria_MC_tTournamentHardCodedInfo[id].nome);
}
/* _Z18FESU_GetLeagueName13ECustomLeaguebb @001d2a6c
*/
const uvria_letra *uvria_FESU_GetLeagueName(int32_t liga,bool curto,bool usa_personalizado)
{
    if(usa_personalizado){
        uvria_TCustomLeagueData *personalizada=uvria_CDataBase_GetCustomLeagueData(liga);
        if(personalizada)return personalizada->nome;
    }
    static const int32_t ids[]={0x36e,0x36f,0x370,0x371,0x372,0x373,0x374,0x375,0x376,0xacf,0xad3,0xad0,0xad1,0xad2,0x3a6,0x3a7,0x3a8,0x9b3,0,0,0,0,0,0,0x627,0,0,0x377,0x378,0x379,0x37b,0x37a,0x632,0x37d,0x37c,0x37e,0x37f,0x380,0xf0,0xf3,0xf2,0xf1,0xf4,0xe8};
    /* Os oito índices sem texto retornam no switch; o preenchimento zero da tabela não é lido. */
    if((uint32_t)liga>=sizeof ids/sizeof *ids)return NULL;
    switch(liga){
        case 18:case 19:case 20:case 21:case 22:case 23:case 25:case 26:return NULL;
        case 9: if(curto)return uvria_FTSstring(0xeb);break;
        case 10:if(curto)return uvria_FTSstring(0xee);break;
        case 11:if(curto)return uvria_FTSstring(0xed);break;
        case 12:if(curto)return uvria_FTSstring(0xec);break;
        case 13:if(curto)return uvria_FTSstring(0xef);break;
    }
    return uvria_FTSstring(ids[liga]);
}
/* A original conta letras antes do terminador. O destino precisa de espaço para ele também. */
static uint16_t maiuscula_fesu(uint16_t c)
{
    if((c>='a' && c<='z') || (c&0xffe0u)==0x00e0u)return (uint16_t)(c-0x20);
    if((c&0xff80u)==0x0100u){
        bool inverte=c>=0x17a || (c>=0x138 && c<=0x149);
        if(((c&1u)!=0)!=inverte)return (uint16_t)(c-1);
    }
    return c;
}
/* _Z15FESU_CapitalizePwPKwi @001d302c
*/
uvria_letra *uvria_FESU_Capitalize(uvria_letra *destino,const uvria_letra *texto,int32_t limite)
{
    int32_t i=0;
    while(i < limite && texto[i]){destino[i]=maiuscula_fesu(texto[i]);++i;}
    destino[i]=0;return destino;
}
#include "uvria_CTeam.h"
UVRIA_JOGO(_ZN9CDataBase13IsTeamIDValidEi) extern bool uvria_CDataBase_IsTeamIDValid(int32_t time);
UVRIA_JOGO(_ZN9CDataBase11GetTeamByIDEi) extern uvria_CTeam *uvria_CDataBase_GetTeamByID(int32_t time);
typedef struct {uint8_t reserva[0x8be4 + UVRIA_PONTEIROS(6)];int32_t preferencia;} uvria_Perfil_moeda;
UVRIA_LAYOUT32(uvria_Perfil_moeda,preferencia,0x8be4);
UVRIA_JOGO(MP_cMyProfile) extern uvria_Perfil_moeda uvria_MP_cMyProfile;
UVRIA_JOGO(sCurrency) extern uvria_letra uvria_sCurrency[2];
/* _Z25FESU_GetMoneyCurrencyChari @001d3e38 : a tabela do jogo só contém libra, euro e dólar; o desvio para iene é inalcançável.
*/
const uvria_letra *uvria_FESU_GetMoneyCurrencyChar(int32_t time)
{
    int32_t moeda;
    if(uvria_CDataBase_IsTeamIDValid(time)){
        int32_t liga=uvria_CDataBase_GetTeamByID(time)->liga;
        static const int32_t moedas[]={0,0,1,1,1,1,2,0,2};
        moeda=(uint32_t)liga<9 ? moedas[liga] : 1;
    }else{
        int32_t preferencia=uvria_MP_cMyProfile.preferencia;moeda=preferencia==0?0:preferencia==5?2:1;
    }
    uvria_sCurrency[0]=moeda==2?'$':moeda==1?0x20ac:0xa3;
    uvria_sCurrency[1]=0;return uvria_sCurrency;
}
/* _Z25FESU_GetNationalityString8ECountry @001d549c
*/
const uvria_letra *uvria_FESU_GetNationalityString(int32_t pais)
{
    int32_t id=0x917;
    switch(pais){
        case 0:id=0x91a;break;case 1:id=0x919;break;case 2:id=0x91b;break;case 3:id=0x91c;break;
        case 5:id=0x945;break;case 6:id=0x946;break;case 8:id=0x922;break;case 10:id=0x918;break;
        case 14:id=0x91d;break;case 24:id=0x91f;break;case 29:id=0x91e;break;case 31:id=0x921;break;
        case 32:id=0x947;break;case 43:id=0x948;break;case 47:id=0x944;break;case 49:id=0x943;break;
        case 53:id=0x920;break;
    }
    return uvria_FTSstring(id);
}
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *destino,const char *formato,...);
UVRIA_JOGO(_Z7xstrlenPKw) extern int32_t uvria_xstrlen(const uvria_letra *texto);
UVRIA_JOGO(__modsi3) extern int32_t uvria_resto_inteiro(int32_t dividendo,int32_t divisor);
UVRIA_JOGO(sTmp) extern uvria_letra uvria_sTmp[256];
/* _Z28FESU_GetCommaSeperatedStringii @001d3f60 : a original inclui o sinal no comprimento do laço e conta a vírgula na próxima posição de agrupamento.
*/
const uvria_letra *uvria_FESU_GetCommaSeperatedString(int32_t valor,int32_t grupo)
{
    uvria_letra digitos[256];uvria_xsprintf_c(digitos,"%i",valor);
    int32_t n=uvria_xstrlen(digitos),sinal=valor<0,contados=0;
    if(sinal)uvria_sTmp[0]=digitos[0];
    int32_t sem_sinal=n-sinal;
    /* O decimal de um int32_t tem no máximo 11 letras, contando o sinal. */
    for(int32_t i=0;i<n;++i){
        int32_t resto=uvria_resto_inteiro(sem_sinal-contados,grupo);
        if(!resto && sem_sinal!=contados && grupo<sem_sinal && contados!=0)
            uvria_sTmp[sinal+contados++]=',';
        uvria_sTmp[sinal+contados++]=digitos[sinal+i];
    }
    uvria_sTmp[contados]=0;return uvria_sTmp;
}
#include "uvria_CSeasonSchedule.h"
UVRIA_JOGO(_Z30XSYS_GetDateRegionFormatStringPwbiii) extern void uvria_XSYS_GetDateRegionFormatString(uvria_letra *destino,bool ano_longo,int32_t dia,int32_t mes,int32_t ano);
UVRIA_JOGO(_Z24FESU_GetTeamPositionTexttPw) extern uvria_letra *uvria_FESU_GetTeamPositionText(uint16_t posicao,uvria_letra *sufixo);
/* _Z18FESU_GetDateStringPwPK9CDateInfob @001d47fc
*/
uvria_letra *uvria_FESU_GetDateString(uvria_letra *destino,const uvria_CDateInfo *data,bool regional)
{
    if(regional){uvria_XSYS_GetDateRegionFormatString(destino,false,data->dia,data->mes+1,data->ano%1000);}
    else{
        uvria_letra ordinal[8];uvria_FESU_GetTeamPositionText((uint16_t)data->dia,ordinal);
        static const int32_t dias[]={0x7a1,0x7a2,0x7a3,0x7a4,0x7a5,0x7a6,0x7a7};
        const uvria_letra *dia=uvria_FTSstring(dias[data->dia_semana]);
        const uvria_letra *mes=uvria_FTSstring(0x7a8+data->mes);
        uvria_xsprintf_c(destino,"%s %s %s %i",dia,mes,ordinal,data->ano);
    }
    return destino;
}
