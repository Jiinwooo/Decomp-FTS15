/* Persistência da partida atual e validação do registro de progresso. */
#include "uvria_CMatchSetup.h"
#include "uvria_CXGSFile.h"
typedef struct {
    uint32_t tamanho_jogo,modo,slot,versao,desconhecido_10,rodada;
    uint32_t desconhecido_18[(0x1120-0x18 + UVRIA_PONTEIROS(5))/4];
    uvria_CTeamManagement times[2];
    uint32_t desconhecido_21f8[(0x19d64-0x21f8 + UVRIA_PONTEIROS(108))/4];
} uvria_SavePartidaCM_2;
UVRIA_LAYOUT32(uvria_SavePartidaCM_2,times,0x1120);
UVRIA_LAYOUT32(uvria_SavePartidaCM_2,times[1],0x198c);
UVRIA_TAMANHO32(uvria_SavePartidaCM_2,0x19d64);
UVRIA_JOGO(CM_tSaveMatchStatus) extern uvria_SavePartidaCM_2 uvria_CM_tSaveMatchStatus;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetupInfo uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(XNET_bAreLinked) extern bool uvria_XNET_bAreLinked;
UVRIA_JOGO(_ZN7CReplay7PlayingEv) extern bool uvria_CReplay_Playing(void);
UVRIA_JOGO(_Z10NIS_Activeb) extern bool uvria_NIS_Active(bool qualquer);
UVRIA_JOGO(_Z14NIS_QueueCountv) extern int32_t uvria_NIS_QueueCount(void);
UVRIA_JOGO(_Z20CM_SetSaveMatchStatev) extern void uvria_CM_SetSaveMatchState(void);
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t pasta);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome,const char *modo,int32_t heap);
UVRIA_JOGO(_ZN7CSeason4LoadE9ESaveSlotb) extern bool uvria_CSeason_Load(int slot,bool nova);
UVRIA_JOGO(_ZN15CTeamManagement7IsValidEv) extern bool uvria_CTeamManagement_IsValid(uvria_CTeamManagement *time);

/* _Z24CM_SaveCurrentMatchStatev @0031a1b4
 * Permanece a gravação da estrutura de jogo nativa, como na original. Migração de arquivos ARM32 para ARM64 não é provada aqui.
*/
bool uvria_CM_SaveCurrentMatchState(void)
{
    if(uvria_CMatchSetup_ms_tInfo.multijogador||uvria_XNET_bAreLinked||uvria_CMatchSetup_ms_tInfo.modo==7)return false;
    if(uvria_CReplay_Playing()||uvria_NIS_Active(true)||uvria_NIS_QueueCount()!=0)return false;
    uvria_CM_SetSaveMatchState();
    uvria_CM_tSaveMatchStatus.versao=0x82a;
    uvria_SYSCORE_SetGameDirectory(2);
    uvria_CXGSFile *f=uvria_CXGSFileSystem_fopen("DOCS:CurrentMatch.dat","wb",0);
    if(f){
        if(f->vt->aberto(f))f->vt->Write(f,&uvria_CM_tSaveMatchStatus,sizeof uvria_CM_tSaveMatchStatus);
        f->vt->destroi_e_apaga(f);
    }
    uvria_SYSCORE_SetGameDirectory(0);
    return true;
}

/* _Z20CM_MatchStateIsValidv @0031a650
*/
bool uvria_CM_MatchStateIsValid(void)
{
    uvria_SavePartidaCM_2 *p=&uvria_CM_tSaveMatchStatus;
    if(p->tamanho_jogo!=0x952c||p->versao!=0x82a||p->modo>3||p->slot>10)return false;
    if(p->slot>0){
        bool carregou=uvria_CSeason_Load(p->slot,false);
        if(p->rodada>10||!carregou)return false;
    }else if(p->rodada>10)return false;
    if(!uvria_CTeamManagement_IsValid(&p->times[0]))return false;
    return uvria_CTeamManagement_IsValid(&p->times[1]);
}
