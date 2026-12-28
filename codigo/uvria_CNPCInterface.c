/* Interface dos figurantes das cenas de uma partida. */
#include "uvria_CNPCInterface.h"
typedef struct uvria_CNISInterface_npc uvria_CNISInterface_npc;
typedef struct {
    void (*Start)(uvria_CNISInterface_npc *, int, void *, void *);
    void (*Process)(uvria_CNISInterface_npc *);
    void (*End)(uvria_CNISInterface_npc *);
    void (*Render)(uvria_CNISInterface_npc *);
    bool (*IsActive)(uvria_CNISInterface_npc *);
    bool (*IsLoaded)(uvria_CNISInterface_npc *);
    void (*destroi)(uvria_CNISInterface_npc *);
    void (*destroi_e_apaga)(uvria_CNISInterface_npc *);
    void (*InitActiveAct)(uvria_CNISInterface_npc *, int);
    void (*LoadFileSystem)(uvria_CNISInterface_npc *);
} uvria_CNISInterface_vt_npc;
struct uvria_CNISInterface_npc { const uvria_CNISInterface_vt_npc *vt; };
typedef struct { uint8_t desconhecido_0[12]; int tipo; } uvria_TMatchSetup_npc;
UVRIA_JOGO(_ZN11CMatchSetup8ms_tInfoE) extern uvria_TMatchSetup_npc uvria_CMatchSetup_ms_tInfo;
UVRIA_JOGO(_ZN13CNISInterface11GetInstanceEv) extern uvria_CNISInterface_npc *uvria_CNISInterface_GetInstance(void);
UVRIA_JOGO(_ZN13CNPCInterface6EndAllEv) extern void uvria_CNPCInterface_EndAll(uvria_CNPCInterface *este);
UVRIA_JOGO(_ZN13CNPCInterfaceD1Ev) extern uvria_CNPCInterface *uvria_CNPCInterface_destroi(uvria_CNPCInterface *este);
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *memoria);
/* _ZN13CNPCInterfaceD0Ev @002f3bf4 */
void uvria_CNPCInterface_destroi_e_apaga(uvria_CNPCInterface *este)
{
    uvria_apaga(uvria_CNPCInterface_destroi(este));
}
/* _ZN13CNPCInterface7ProcessEf @002f3c04
*/
void uvria_CNPCInterface_Process(uvria_CNPCInterface *este, float tempo)
{
    (void)tempo;
    if (uvria_CMatchSetup_ms_tInfo.tipo == 7 || uvria_CMatchSetup_ms_tInfo.tipo == 12) return;
    este->vt->ProcessInput(este);
    uvria_CNISInterface_npc *cena = uvria_CNISInterface_GetInstance();
    if (cena->vt->IsActive(cena)) {
        uvria_CNPCInterface_EndAll(este);
    } else {
        este->vt->ProcessInput(este);
        este->vt->ProcessAct(este);
    }
}
/* _ZN13CNPCInterface6RenderEv @002f4468 */
void uvria_CNPCInterface_Render(uvria_CNPCInterface *este) { (void)este; }
