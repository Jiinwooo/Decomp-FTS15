/* Leitura, gravação e inicialização dos replays do próprio jogo. */
#include "uvria_disco.h"
#include "uvria_CTeam.h"
#include "uvria_pontos.h"
#include "uvria_CXGSFile.h"

typedef struct {
    uint8_t desconhecido_0[4];int32_t data;
    uint8_t desconhecido_8[8];
    uvria_CTeam times[2];
    uint8_t desconhecido_2200[0x2c6c-0x2200];
    uint32_t excluidos;
    uint8_t desconhecido_2c70[0x3c7c-0x2c70];
} uvria_TReplayInfoMR_2;
UVRIA_LAYOUT32(uvria_TReplayInfoMR_2,times,0x10);
UVRIA_LAYOUT32(uvria_TReplayInfoMR_2,excluidos,0x2c6c);
UVRIA_TAMANHO32(uvria_TReplayInfoMR_2,0x3c7c);
UVRIA_CONFERE_DISCO(uvria_TReplayInfoMR_2,0x3c7c,6);
static const uvria_PonteirosNoBloco uvria_ponteiros_replay[]={
    UVRIA_LISTA_PONTEIROS(uvria_TReplayInfoMR_2,times[0].jogadores,2,sizeof(uvria_CTeam)),
    UVRIA_LISTA_PONTEIROS(uvria_TReplayInfoMR_2,times[0].desconhecido_10f0,2,sizeof(uvria_CTeam)),
    UVRIA_LISTA_PONTEIROS(uvria_TReplayInfoMR_2,times[0].tecnico,2,sizeof(uvria_CTeam)),
};
typedef struct {
    uvria_TReplayInfoMR_2 info;
    char nome[256];
} uvria_EntradaReplayMR_2;
UVRIA_LAYOUT32(uvria_EntradaReplayMR_2,nome,0x3c7c);
UVRIA_TAMANHO32(uvria_EntradaReplayMR_2,0x3d7c);
typedef struct {
    uint32_t quadros[0x2ea40/4];
    int32_t proximo,anterior;
    uint32_t desconhecido_2ea48;
    int32_t total;
    uvria_TPoint posicoes[3];
} uvria_TReplayMR_2;
UVRIA_TAMANHO32(uvria_TReplayMR_2,0x2ea68);
typedef struct {
    uvria_CXGSFile base;
    int32_t erro;
} uvria_ArquivoMR_2;
UVRIA_LAYOUT32(uvria_ArquivoMR_2,erro,4);
typedef struct uvria_SistemaMR_2 uvria_SistemaMR_2;
typedef struct {
    void *destrutores[2],*GetAbsoluteFilename,*Open;
    int (*Delete)(uvria_SistemaMR_2 *este,const char *nome);
    int (*Rename)(uvria_SistemaMR_2 *este,const char *de,const char *para,uvria_SistemaMR_2 *outro);
    int (*Copy)(uvria_SistemaMR_2 *este,const char *de,const char *para,bool sobrescreve);
} uvria_SistemaMRVt_2;
struct uvria_SistemaMR_2 {const uvria_SistemaMRVt_2 *vt;};
UVRIA_LAYOUT32(uvria_SistemaMRVt_2,Copy,0x18);
typedef struct {uint8_t desconhecido_0[0x2e],fora;} uvria_JogadorMR_2;
typedef struct {
    uint8_t desconhecido_0[0x14 + UVRIA_PONTEIROS(3)];
    uvria_JogadorMR_2 *jogadores[22];
    uint8_t desconhecido_6c[0x8abc-0x6c + UVRIA_PONTEIROS(68)], replay;
} uvria_GameMR_2;
UVRIA_LAYOUT32(uvria_GameMR_2,replay,0x8abc);
UVRIA_JOGO(tGame) extern uvria_GameMR_2 uvria_tGame;
UVRIA_JOGO(MR_pCurReplayInfo) extern uvria_TReplayInfoMR_2 uvria_MR_pCurReplayInfo;
UVRIA_JOGO(MR_sReplayName) extern char uvria_MR_sReplayName[256];
UVRIA_JOGO(_ZN7CReplay13s_pReplayPlayE) extern uvria_TReplayMR_2 *uvria_CReplay_s_pReplayPlay;
UVRIA_JOGO(_ZN7CReplay16s_iReplayPlayLenE) extern int32_t uvria_CReplay_s_iReplayPlayLen;
UVRIA_JOGO(_ZN16CFESReplayViewer13s_pReplayInfoE) extern uvria_EntradaReplayMR_2 *uvria_CFESReplayViewer_s_pReplayInfo;
UVRIA_JOGO(_Z24SYSCORE_SetGameDirectory13EFTSDirectory) extern void uvria_SYSCORE_SetGameDirectory(int32_t pasta);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_ArquivoMR_2 *uvria_CXGSFileSystem_fopen(const char *nome,const char *modo,int32_t heap);
UVRIA_JOGO(_ZN14CXGSFileSystem14FindFileSystemEPKc) extern uvria_SistemaMR_2 *uvria_CXGSFileSystem_FindFileSystem(const char *nome);
UVRIA_JOGO(_ZN14CXGSFileSystem10FileExistsEPKc) extern bool uvria_CXGSFileSystem_FileExists(const char *);
UVRIA_JOGO(_ZN5CTeamC2Ev) extern uvria_CTeam *uvria_CTeam_cria(uvria_CTeam *este);
UVRIA_JOGO(_ZN5CTeamD1Ev) extern uvria_CTeam *uvria_CTeam_destroi(uvria_CTeam *este);
UVRIA_JOGO(_ZN7CReplay7SetInfoEP11TReplayInfo) extern void uvria_CReplay_SetInfo(uvria_TReplayInfoMR_2 *info);
UVRIA_JOGO(_ZN7CReplay11RecreateNetEP7TReplay) extern void uvria_CReplay_RecreateNet(uvria_TReplayMR_2 *replay);
UVRIA_JOGO(_ZN7CReplay7SetTypeE11EReplayType) extern void uvria_CReplay_SetType(int tipo);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
UVRIA_JOGO(_Z28SYSCORE_SetDiskErrorNotifierPb) extern void uvria_SYSCORE_SetDiskErrorNotifier(bool *aviso);
UVRIA_JOGO(_ZN16CFESReplayViewer9FindFilesEv) extern int uvria_CFESReplayViewer_FindFiles(void);
UVRIA_JOGO(time) extern intptr_t uvria_time(intptr_t *saida);

static void cria_info_mr(uvria_TReplayInfoMR_2 *info)
{uvria_CTeam_cria(&info->times[0]);uvria_CTeam_cria(&info->times[1]);}
static void destroi_info_mr(uvria_TReplayInfoMR_2 *info)
{uvria_CTeam_destroi(&info->times[1]);uvria_CTeam_destroi(&info->times[0]);}
static void apagar_mr(const char *nome)
{
    uvria_SistemaMR_2 *fs=uvria_CXGSFileSystem_FindFileSystem("DOCS:");
    if(fs)fs->vt->Delete(fs,nome);
}

/* _Z16MR_GetReplayInfoP11TReplayInfoPc @0031dd9c
 * A falha de proteção da pilha (__stack_chk_fail) só ocorreria com memória corrompida, não em uma chamada válida.
 * O cabeçalho com CTeam contém ponteiros nativos; interfaces de arquivo ficam com o tamanho nativo como no original. Conversão de arquivos ARM32 antigos não integra esta rotina.
*/
void uvria_MR_GetReplayInfo(uvria_TReplayInfoMR_2 *info,char *nome)
{
    char caminho[256];
    uvria_SYSCORE_SetGameDirectory(2);
    sprintf(caminho,"%s%s","DOCS:",nome);
    uvria_ArquivoMR_2 *f=uvria_CXGSFileSystem_fopen(caminho,"rb",0);
    if(!f->base.vt->aberto(&f->base)) {
        int erro=f->erro;
        if(f)f->base.vt->destroi_e_apaga(&f->base);
        if(erro!=18)apagar_mr(caminho);
    } else {
        uvria_le_bloco(&f->base,info,uvria_ponteiros_replay);
        if(f)f->base.vt->destroi_e_apaga(&f->base);
    }
    uvria_SYSCORE_SetGameDirectory(0);
}

/* _Z13MR_SaveReplayP7TReplay @0031defc
 * A falha de proteção da pilha (__stack_chk_fail) só ocorreria com memória corrompida, não em uma chamada válida.
 * O cabeçalho vai por inteiro, na forma de 32 bits (uvria_disco.h). A data mantém o campo de 32 bits.
*/
bool uvria_MR_SaveReplay(uvria_TReplayMR_2 *replay)
{
    uvria_TReplayInfoMR_2 info;
    char temporario[256],final[256];intptr_t data=0;
    cria_info_mr(&info);
    uvria_CReplay_SetInfo(&info);
    uvria_time(&data);info.data=(int32_t)data;
    uvria_SYSCORE_SetGameDirectory(2);
    uvria_XSYS_Random(100000);
    int id;
    do {
        id=uvria_XSYS_Random(100000);
        sprintf(final,"%s%s%i.rep","DOCS:","fts_replay_",id);
    }while(uvria_CXGSFileSystem_FileExists(final));
    sprintf(temporario,"DOCS:TempReplay%i.rep",id);
    bool aviso=false;uvria_SYSCORE_SetDiskErrorNotifier(&aviso);
    uvria_ArquivoMR_2 *f=uvria_CXGSFileSystem_fopen(temporario,"wb",0);
    if(f) {
        if(f->base.vt->aberto(&f->base)) {
            uvria_grava_bloco(&f->base,&info,uvria_ponteiros_replay);
            f->base.vt->Write(&f->base,replay,sizeof *replay);
        }
        f->base.vt->destroi_e_apaga(&f->base);
    }
    uvria_SistemaMR_2 *fs=uvria_CXGSFileSystem_FindFileSystem("DOCS");
    fs->vt->Copy(fs,temporario,final,false);fs->vt->Delete(fs,temporario);
    uvria_SYSCORE_SetDiskErrorNotifier(0);uvria_SYSCORE_SetGameDirectory(0);
    destroi_info_mr(&info);
    return !aviso;
}

/* _Z16MR_DeleteReplaysv @0031e378
 * A falha de proteção da pilha (__stack_chk_fail) só ocorreria com memória corrompida, não em uma chamada válida.
*/
void uvria_MR_DeleteReplays(void)
{
    int total=uvria_CFESReplayViewer_FindFiles();
    char caminho[256];
    for(int i=0;i<total;i++) {
        uvria_SYSCORE_SetGameDirectory(2);
        sprintf(caminho,"%s%s","DOCS:",uvria_CFESReplayViewer_s_pReplayInfo[i].nome);
        apagar_mr(caminho);
    }
}

/* _Z13MR_LoadReplayP7TReplayPc @0031e1b4
 * A falha de proteção da pilha (__stack_chk_fail) só ocorreria com memória corrompida, não em uma chamada válida.
 * O cabeçalho contém os dois CTeam com ponteiros nativos, a gravação usa o mesmo sizeof do leitor.
*/
void uvria_MR_LoadReplay(uvria_TReplayMR_2 *replay,char *nome)
{
    uvria_TReplayInfoMR_2 info;
    char caminho[256];cria_info_mr(&info);
    uvria_SYSCORE_SetGameDirectory(2);
    sprintf(caminho,"%s%s","DOCS:",nome);
    uvria_ArquivoMR_2 *f=uvria_CXGSFileSystem_fopen(caminho,"rb",0);
    if(!f->base.vt->aberto(&f->base)) {
        if(f)f->base.vt->destroi_e_apaga(&f->base);
        apagar_mr(caminho);
    } else {
        uvria_le_bloco(&f->base,&info,uvria_ponteiros_replay);
        f->base.vt->Read(&f->base,replay,sizeof *replay);
        if(f)f->base.vt->destroi_e_apaga(&f->base);
        uvria_CReplay_RecreateNet(replay);
    }
    uvria_SYSCORE_SetGameDirectory(0);destroi_info_mr(&info);
}

/* _Z17MR_MatchStateInitv @0031e464
*/
void uvria_MR_MatchStateInit(void)
{
    uvria_tGame.replay=1;
    for(int i=0;i<22;i++)uvria_tGame.jogadores[i]->fora=(uvria_MR_pCurReplayInfo.excluidos>>i)&1;
    uvria_MR_LoadReplay(uvria_CReplay_s_pReplayPlay,uvria_MR_sReplayName);
    uvria_TReplayMR_2 *r=uvria_CReplay_s_pReplayPlay;
    r->proximo=(int32_t)((uint32_t)r->total+r->anterior)%240;
    uvria_CReplay_s_iReplayPlayLen=r->total;uvria_CReplay_SetType(8);
}
