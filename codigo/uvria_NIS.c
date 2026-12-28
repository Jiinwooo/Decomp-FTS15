/* Encaminhamento de cenas e consultas ao ato ativo. */
#include "uvria_CNISAct.h"
typedef struct uvria_Interface_nis uvria_Interface_nis;
typedef struct {
    void (*Start)(uvria_Interface_nis *, int, void *, void *);
    void (*Process)(uvria_Interface_nis *);
    void (*End)(uvria_Interface_nis *);
    int (*Render)(uvria_Interface_nis *);
    bool (*IsActive)(uvria_Interface_nis *);
    bool (*IsLoaded)(uvria_Interface_nis *);
    void (*destroi)(uvria_Interface_nis *);
    void (*destroi_e_apaga)(uvria_Interface_nis *);
    void (*InitActiveAct)(uvria_Interface_nis *, int);
    void (*LoadFileSystem)(uvria_Interface_nis *);
} uvria_InterfaceVT_nis;
struct uvria_Interface_nis { const uvria_InterfaceVT_nis *vt; uint8_t desconhecido_4[4]; uvria_CNISAct *ato; };
UVRIA_LAYOUT32(uvria_Interface_nis,ato,8);
typedef void (*uvria_ReacaoNIS)(int);
typedef void (*uvria_InicioNIS)(uvria_CNISScene *,int);
typedef struct { int tipo, parametro; uvria_ReacaoNIS fim; uvria_InicioNIS inicio; } uvria_Sequencia_nis;
UVRIA_JOGO(_Z9NIS_StartR11TNISSeqDatabb) extern void uvria_NIS_Start_fila(uvria_Sequencia_nis *sequencia,bool fila,bool extra);
UVRIA_JOGO(_ZN13CNISInterface11GetInstanceEv) extern uvria_Interface_nis *uvria_CNISInterface_GetInstance(void);
UVRIA_JOGO(_ZN7CNISAct15GetCurrentSceneEv) extern uvria_CNISScene *uvria_CNISAct_GetCurrentScene(uvria_CNISAct *ato);
UVRIA_JOGO(_ZN7CNISAct14GetTotalLengthEv) extern int uvria_CNISAct_GetTotalLength(uvria_CNISAct *ato);
UVRIA_JOGO(_ZN8CContext12Begin2DSceneEv) extern void uvria_CContext_Begin2DScene(void);
UVRIA_JOGO(_ZN8CContext10End2DSceneEv) extern void uvria_CContext_End2DScene(void);
UVRIA_JOGO(NIS_eLastType) extern int uvria_NIS_eLastType;
/* _Z9NIS_Start8ENISTypePFviEPFvP9CNISSceneiEibb @002dd0dc */
void uvria_NIS_Start(int tipo, uvria_ReacaoNIS fim, uvria_InicioNIS inicio, int parametro, bool fila, bool ignorado)
{
    (void)ignorado;
    uvria_Sequencia_nis sequencia={tipo,parametro,fim,inicio};
    uvria_NIS_Start_fila(&sequencia,fila,false);
}
/* _Z19NIS_GetCurrentScenev @002dd358
*/
uvria_CNISScene * uvria_NIS_GetCurrentScene(void)
{
    if (!uvria_CNISInterface_GetInstance()->ato) return NULL;
    return uvria_CNISAct_GetCurrentScene(uvria_CNISInterface_GetInstance()->ato);
}
/* _Z22NIS_GetCurrentSequencev @002dd380
*/
int uvria_NIS_GetCurrentSequence(void)
{
    uvria_Interface_nis *i=uvria_CNISInterface_GetInstance();
    return i->vt->IsActive(i) ? uvria_NIS_eLastType : -1;
}
/* _Z16NIS_GetActLengthv @002dd3c0
*/
int uvria_NIS_GetActLength(void)
{
    if (!uvria_CNISInterface_GetInstance()->ato) return -1;
    return uvria_CNISAct_GetTotalLength(uvria_CNISInterface_GetInstance()->ato);
}
/* _Z15NIS_GetLastTypev @002dd758 */
int uvria_NIS_GetLastType(void)
{
    return uvria_NIS_eLastType;
}
/* _Z10NIS_Renderv @002dd778 */
int uvria_NIS_Render(void)
{
    if (!uvria_CNISInterface_GetInstance()) return 0;
    uvria_CContext_Begin2DScene();
    uvria_Interface_nis *i=uvria_CNISInterface_GetInstance();
    int resultado=i->vt->Render(i);
    uvria_CContext_End2DScene();
    return resultado;
}
/* Estado persistente da sequência; o símbolo dado_ usa o mapeamento oficial da original. */
typedef struct { uint8_t ativo,segue,desc_2[2];int total,ultimo_quadro;uvria_Sequencia_nis fila[5]; } uvria_ListaNIS;
UVRIA_LAYOUT32(uvria_ListaNIS,fila,12);
UVRIA_JOGO(dado_0076c140) extern uvria_ListaNIS uvria_lista_nis;
UVRIA_JOGO(dado_006c71f4) extern int uvria_indice_nis;
UVRIA_JOGO(_ZN13CNISInterface4InitEv) extern void uvria_CNISInterface_Init(void);
UVRIA_JOGO(_ZN13CNISInterface8ShutdownEv) extern void uvria_CNISInterface_Shutdown(void);
UVRIA_JOGO(_ZNK13CNISInterface7GetTimeEv) extern int uvria_CNISInterface_GetTime(const uvria_Interface_nis *instancia);
static void esvazia_fila_nis(void)
{
    uvria_NIS_eLastType=17;uvria_lista_nis.total=0;uvria_lista_nis.ultimo_quadro=0;
    uvria_lista_nis.ativo=0;uvria_lista_nis.segue=0;uvria_indice_nis=-1;
    memset(uvria_lista_nis.fila,0,sizeof(uvria_lista_nis.fila));
}
/* _Z8NIS_Initv @002dcefc */
void uvria_NIS_Init(void)
{
    esvazia_fila_nis();uvria_CNISInterface_Init();
}
/* _Z12NIS_Shutdownv @002dcf84 */
void uvria_NIS_Shutdown(void)
{
    esvazia_fila_nis();uvria_CNISInterface_Shutdown();
}
/* _Z14NIS_QueueCountv @002dd09c */
int uvria_NIS_QueueCount(void)
{
    return uvria_lista_nis.total;
}
/* _Z18NIS_GetFollowingOnv @002dd0bc */
uint8_t uvria_NIS_GetFollowingOn(void)
{
    return uvria_lista_nis.segue;
}
/* _Z21NIS_AllowReplayRecordv @002dd3e8
*/
bool uvria_NIS_AllowReplayRecord(void)
{
    unsigned tipo=uvria_NIS_eLastType;if(tipo==0 || tipo==4 || tipo==6 || tipo==12)return false;
    if(!uvria_lista_nis.ativo)return false;uvria_Interface_nis *i=uvria_CNISInterface_GetInstance();return i && uvria_CNISInterface_GetTime(i)<40;
}
/* _Z10NIS_Activeb @002dd474 */
uint8_t uvria_NIS_Active(bool ignorado)
{
    (void)ignorado;return uvria_lista_nis.ativo;
}
/* _Z22NIS_GetLastFrameActivev @002dd810 */
int uvria_NIS_GetLastFrameActive(void)
{
    return uvria_lista_nis.ultimo_quadro;
}
/* _Z13NIS_IsInQueue8ENISType @002dd858
*/
bool uvria_NIS_IsInQueue(int tipo)
{
    for(int i=0;i<uvria_lista_nis.total;++i)if(uvria_lista_nis.fila[i].tipo==tipo)return true;
    return uvria_NIS_eLastType==tipo && uvria_lista_nis.ativo!=0;
}
/* _Z8NIS_Killv @002dd91c */
void uvria_NIS_Kill(void)
{
    uvria_Interface_nis *i=uvria_CNISInterface_GetInstance();if(i)i->vt->End(i);
    esvazia_fila_nis();uvria_CNISInterface_Shutdown();
}
