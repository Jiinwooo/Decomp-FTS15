#include "uvria_CMatchSetup.h"
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN11CMatchSetup14IsAnyTournModeEv) extern bool uvria_CMatchSetup_IsAnyTournMode(void);
UVRIA_JOGO(_ZN11CMatchSetup11GetUserSideEi) extern int32_t uvria_CMatchSetup_GetUserSide(int32_t);
UVRIA_JOGO(_ZN10CGameSetup21GetFixedPlayerControlEi) extern bool uvria_CGameSetup_GetFixedPlayerControl(int32_t);
UVRIA_JOGO(_ZN7CSeason19GetActiveTournamentEv) extern void *uvria_CSeason_GetActiveTournament(void);
UVRIA_JOGO(_ZN11CTournament5GetIDEv) extern int32_t uvria_CTournament_GetID(void *);
UVRIA_JOGO(_ZN11CTournament17GetCurRoundStringEb) extern const uvria_letra *uvria_CTournament_GetCurRoundString(void *,bool);
UVRIA_JOGO(_Z22FESU_GetTournamentName13ETournamentIDb) extern const uvria_letra *uvria_FESU_GetTournamentName_id(int32_t,bool);
UVRIA_JOGO(_Z8xsprintfPwPKcz) extern int32_t uvria_xsprintf_c(uvria_letra *,const char *,...);
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t);
static uvria_letra maiuscula(uvria_letra c)
{
    if((uint16_t)(c-0x61)<26 || (c&0xffe0)==0xe0) return c-0x20;
    if((c&0xff80)==0x100) {
        if((c>>1)<0xbd && (uint16_t)(c-0x138)>0x11) {
            if(c&1) return c-1;
        } else if(!(c&1)) return c-1;
    }
    return c;
}
/* _Z19FESU_GetMatchStringPwi @001d340c
*/
uvria_letra *uvria_FESU_GetMatchString(uvria_letra *texto,int32_t limite)
{
    if(uvria_CMatchSetup_IsAnyTournMode()) {
        uint32_t id=(uint32_t)uvria_CTournament_GetID(uvria_CSeason_GetActiveTournament());
        if(id<27 && ((1u<<id)&0x04000380u)) {
            const uvria_letra *nome=uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetActiveTournament()),false);
            uvria_xsprintf_c(texto,"%s",nome);
        } else {
            const uvria_letra *rodada=uvria_CTournament_GetCurRoundString(uvria_CSeason_GetActiveTournament(),false);
            const uvria_letra *nome=uvria_FESU_GetTournamentName_id(uvria_CTournament_GetID(uvria_CSeason_GetActiveTournament()),false);
            uvria_xsprintf_c(texto,"%s - %s",nome,rodada);
        }
        return texto;
    }
    int32_t lado=uvria_CMatchSetup_GetUserSide(0);
    int32_t id=0xa85;
    if(uvria_CMatchSetup_ms_tInfo.modo!=1) id=uvria_CGameSetup_GetFixedPlayerControl(lado)?0x535:0x70e;
    const uvria_letra *s=uvria_FTSstring(id);
    int32_t i=0;
    while(i<limite && s[i]) {texto[i]=maiuscula(s[i]);++i;}
    texto[i]=0;
    return texto;
}
