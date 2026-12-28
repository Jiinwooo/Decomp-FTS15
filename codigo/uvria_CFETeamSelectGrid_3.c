/* Lista de categorias de liga conforme a modalidade já escolhida pela tela. */
#include "uvria_CFEComponent.h"
typedef struct {
    uvria_CFEComponent peca;
    uint8_t desconhecido_a4[8 + UVRIA_PONTEIROS(1)];int32_t liga_atual,torneio_atual;
    uint8_t desconhecido_b4[12];
    int32_t ligas[33],torneios[33];
    uint8_t desconhecido_1c8[0x358-0x1c8];
    int32_t extras,desconhecido_35c,total,desconhecido_364;
    uint32_t flags;
} uvria_CFETeamSelectGrid_3;
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid_3,liga_atual,0xac);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid_3,ligas,0xc0);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid_3,torneios,0x144);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid_3,extras,0x358);
UVRIA_LAYOUT32(uvria_CFETeamSelectGrid_3,flags,0x368);
typedef struct {int32_t id;uint8_t restante_4[8];const char *arte;int32_t arvore;} uvria_TorneioGrid_3;
UVRIA_JOGO(MC_tSingleTournamentInfo) extern const uvria_TorneioGrid_3 uvria_MC_tSingleTournamentInfo[33];
UVRIA_JOGO(dado_00606f7c) extern const int32_t uvria_ligas_reduzidas[10];
UVRIA_JOGO(dado_00606fa4) extern const int32_t uvria_torneios_reduzidos[10];
UVRIA_JOGO(dado_00606fcc) extern const int32_t uvria_ordem_ligas[27];
UVRIA_JOGO(_ZN9CDataBase21IsLeagueInternationalE13ECustomLeague) extern bool uvria_CDataBase_IsLeagueInternational(int32_t);
UVRIA_JOGO(_Z21MCU_GetCustomLeagueID13ETournamentID) extern int32_t uvria_MCU_GetCustomLeagueID(int32_t);
typedef struct {int32_t n,atual;} uvria_ListaGrid_3;

static bool corresponde_tipo(uvria_CFETeamSelectGrid_3 *este,int32_t liga)
{
    bool ok=true;
    if(este->flags&0x200u)ok=uvria_CDataBase_IsLeagueInternational(liga);
    if(este->flags&2u){
        bool internacional=uvria_CDataBase_IsLeagueInternational(liga);
        ok&=!internacional;
    }
    return ok;
}
static bool categoria_geral(uvria_CFETeamSelectGrid_3 *este,int32_t liga,bool tipo)
{
    uint32_t f=este->flags;
    return (liga!=0||!(f&0x80u))&&tipo&&(liga!=17||!(f&0x20u))&&(liga==24||liga<18||(f&0x100u));
}
static void anexa(uvria_CFETeamSelectGrid_3 *este,uvria_ListaGrid_3 *lista,int32_t liga,int32_t torneio)
{
    este->ligas[lista->n]=liga;
    este->torneios[lista->n]=torneio;
    if(este->liga_atual==liga)lista->atual=lista->n;
    ++lista->n;
}
static void liga_internacional(uvria_CFETeamSelectGrid_3 *este,uvria_ListaGrid_3 *lista)
{
    este->total=27;
    for(int32_t i=0;i<este->total;i++){
        bool tipo=corresponde_tipo(este,i);
        if(categoria_geral(este,i,tipo))anexa(este,lista,i,-1);
    }
}
static void torneios(uvria_CFETeamSelectGrid_3 *este,uvria_ListaGrid_3 *lista)
{
    este->total=33;
    for(int32_t i=0;i<este->total;i++){
        int32_t id=uvria_MC_tSingleTournamentInfo[i].id;
        int32_t liga=uvria_MCU_GetCustomLeagueID(id);
        bool tipo=corresponde_tipo(este,liga);
        if(categoria_geral(este,liga,tipo))anexa(este,lista,liga,id);
    }
}
static void ligas_reduzidas(uvria_CFETeamSelectGrid_3 *este,uvria_ListaGrid_3 *lista)
{
    este->total=10;
    for(int32_t i=0;i<este->total;i++){
        bool tipo=corresponde_tipo(este,i);
        if(categoria_geral(este,i,tipo))anexa(este,lista,uvria_ligas_reduzidas[i],uvria_torneios_reduzidos[i]);
    }
    for(int32_t i=0;i<este->total;i++){
        bool tipo=corresponde_tipo(este,i);
        if(!categoria_geral(este,i,tipo)){
            int32_t indice=lista->n+este->extras;
            este->ligas[indice]=uvria_ligas_reduzidas[i];
            este->torneios[indice]=uvria_torneios_reduzidos[i];
            ++este->extras;
        }
    }
}
static void ligas_ordem(uvria_CFETeamSelectGrid_3 *este,uvria_ListaGrid_3 *lista)
{
    este->total=27;
    for(int32_t i=0;i<este->total;i++){
        int32_t liga=uvria_ordem_ligas[i];
        bool tipo=corresponde_tipo(este,liga);
        uint32_t f=este->flags;
        if((i!=0||!(f&0x80u))&&tipo&&(i!=26||!(f&0x20u))&&(i==11||!((0x25d54u>>i)&1u)||(f&0x100u)))
            anexa(este,lista,liga,-1);
    }
}
/* _ZN17CFETeamSelectGrid12SetupLeaguesEv @0021d128
 * Destinos 0x21d2b4–0x21d2c0, 0x21d3f4–0x21d400, 0x21d50c–0x21d518 e 0x21d638–0x21d644 exigem bit 0x200 nas modalidades que já o excluíram. 0x21d748 exige total<=0 no ramo onde total=10; 0x21d720–0x21d724 exige bit 0x80 na modalidade que excluiu 0xc0. IsLeagueInternational e MCU_GetCustomLeagueID só consultam seus argumentos/dados, sem alterar flags ou total.
*/
void uvria_CFETeamSelectGrid_SetupLeagues(uvria_CFETeamSelectGrid_3 *este)
{
    uvria_ListaGrid_3 lista={0,-1};
    este->extras=0;
    if(este->flags&0x200u)liga_internacional(este,&lista);
    else if(este->flags&0x100u)torneios(este,&lista);
    else if(este->flags&0xc0u)ligas_reduzidas(este,&lista);
    else ligas_ordem(este,&lista);
    if(lista.atual==-1||!categoria_geral(este,este->liga_atual,corresponde_tipo(este,este->liga_atual))){
        este->liga_atual=este->ligas[0];este->torneio_atual=este->torneios[0];
    }else este->torneio_atual=este->torneios[lista.atual];
    este->total=lista.n;
    if(este->flags&0x80u)este->total+=este->extras;
}
