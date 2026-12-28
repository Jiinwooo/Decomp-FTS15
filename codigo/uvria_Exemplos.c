#include "uvria_CFEStatsBox.h"

/* ---- quem termina o programa: a prova para no exit */
UVRIA_JOGO(_Z17SYSSG_AppShutDownv) extern void uvria_SYSSG_AppShutDown(void);
UVRIA_JOGO(_Z11Soccer_Killv) extern void uvria_Soccer_Kill(void);
UVRIA_JOGO(_ZN7CXGSMem8ShutdownEv) extern void uvria_CXGSMem_Shutdown(void);
UVRIA_JOGO(exit) extern void uvria_exit(int32_t codigo);
/* _Z16AppWillTerminatePv @003720d8 */
void uvria_AppWillTerminate(void *contexto)
{
    (void)contexto;
    uvria_SYSSG_AppShutDown();
    uvria_Soccer_Kill();
    uvria_CXGSMem_Shutdown();
    uvria_exit(0);
}

/* ---- size_t: 4 bytes no ARM32 e 8 no ARM64, comparado pelo valor */
UVRIA_JOGO(malloc) extern void *uvria_malloc(uint32_t bytes);
UVRIA_JOGO(memalign) extern void *uvria_memalign(size_t alinhamento, size_t bytes);
/* _ZN14CXGSMemPrivate20Platform_SystemAllocEjiR10EAllocType @003c3408
*/
void *uvria_CXGSMemPrivate_Platform_SystemAlloc(uint32_t bytes, int32_t alinhamento, int32_t *tipo)
{
    *tipo = 0;
    if ((uint32_t)alinhamento >= 9) return uvria_memalign((uint32_t)alinhamento, bytes);
    return uvria_malloc(bytes);
}

/* ---- parâmetro de saída que é ponteiro: uvria_X.parametro=! */
typedef struct uvria_CXGSAudio_SoundPlayer uvria_CXGSAudio_SoundPlayer;
typedef struct uvria_EfeitoSom_FE uvria_EfeitoSom_FE;
UVRIA_JOGO(SNDGEN_bInitialised) extern bool uvria_SNDGEN_bInitialised;
UVRIA_JOGO(SNDGAME_ChantReaction_pSource) extern uvria_CXGSAudio_SoundPlayer *uvria_SNDGAME_ChantReaction_pSource[4];
UVRIA_JOGO(SNDGAME_pCrowdBank) extern void *uvria_SNDGAME_pCrowdBank;
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int limite);
UVRIA_JOGO(_ZN14CXGSAudio_Bank8GetPatchEj) extern uvria_EfeitoSom_FE *uvria_CXGSAudio_Bank_GetPatch(void *banco, uint32_t id);
UVRIA_JOGO(_ZN9CXGSAudio9GetPlayerEPP21CXGSAudio_SoundPlayerP15CXGSAudio_Patch) extern void uvria_CXGSAudio_GetPlayer(uvria_CXGSAudio_SoundPlayer **destino, uvria_EfeitoSom_FE *efeito);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer4PlayEfb) extern void uvria_CXGSAudio_SoundPlayer_Play(uvria_CXGSAudio_SoundPlayer *canal, float volume, bool repetir);
UVRIA_JOGO(_ZN21CXGSAudio_SoundPlayer13ReleasePlayerEv) extern void uvria_CXGSAudio_SoundPlayer_ReleasePlayer(uvria_CXGSAudio_SoundPlayer *este);
UVRIA_JOGO(_Z16XMATH_ClampFloatfff) extern float uvria_XMATH_ClampFloat(float valor, float minimo, float maximo);
/* _Z18SNDGAME_Crowd_Playif @00364534
*/
void uvria_SNDGAME_Crowd_Play(int32_t canto, float volume)
{
    if (!uvria_SNDGEN_bInitialised) return;
    uvria_CXGSAudio_SoundPlayer **fontes = uvria_SNDGAME_ChantReaction_pSource;
    int32_t vaga = !fontes[0] ? 0 : !fontes[1] ? 1 : !fontes[2] ? 2 : 3;
    if (vaga == 3 && fontes[3]) {       /* todas ocupadas: tira uma ao acaso */
        vaga = uvria_XSYS_RandomNoSync(4);
        uvria_CXGSAudio_SoundPlayer_ReleasePlayer(fontes[vaga]);
        fontes[vaga] = NULL;
    }
    uvria_CXGSAudio_GetPlayer(&fontes[vaga], uvria_CXGSAudio_Bank_GetPatch(uvria_SNDGAME_pCrowdBank, (uint32_t)canto));
    volume = uvria_XMATH_ClampFloat(volume, 0.0f, 1.0f);
    if (fontes[vaga]) uvria_CXGSAudio_SoundPlayer_Play(fontes[vaga], volume, false);
}

/* ---- laço que só acaba porque a função chamada muda o jogo: efeito(...) */
typedef struct { uint8_t desconhecido_0[0x8c + UVRIA_PONTEIROS(16)]; int32_t telas; } uvria_Contexto_pilha;
UVRIA_LAYOUT32(uvria_Contexto_pilha, telas, 0x8c);
UVRIA_JOGO(s_bClearingStack) extern bool uvria_s_bClearingStack;
UVRIA_JOGO(_ZN8CContext8ms_pThisE) extern uvria_Contexto_pilha *uvria_CContext_ms_pThis;
UVRIA_JOGO(_ZN8CContext15DeleteTopScreenEv) extern void uvria_CContext_DeleteTopScreen(uvria_Contexto_pilha *este);
UVRIA_JOGO(_ZN8CContext7ForwardEibPvS0_) extern void uvria_CContext_Forward(uvria_Contexto_pilha *este, int32_t tela, bool animar, void *a, void *b);
/* _Z13FE_SetupStackPii @001a0d10
*/
void uvria_FE_SetupStack(const int32_t *telas, int32_t quantas)
{
    uvria_s_bClearingStack = true;
    while (uvria_CContext_ms_pThis->telas != 0) uvria_CContext_DeleteTopScreen(uvria_CContext_ms_pThis);
    for (int32_t i = 0; i < quantas; ++i) uvria_CContext_Forward(uvria_CContext_ms_pThis, telas[i], false, NULL, NULL);
    uvria_s_bClearingStack = false;
}

/* ---- parâmetro que aponta para um item da lista do próprio objeto: item=&este.itens */
UVRIA_JOGO(_ZN12CFEComponent8GetDrawXEv) extern float uvria_CFEComponent_GetDrawX(const uvria_CFEComponent *este);
/* _ZN11CFEStatsBox11GetStatPosXEP5CStat @00214d64
*/
float uvria_CFEStatsBox_GetStatPosX(const uvria_CFEStatsBox *este, const uvria_Estatistica_caixa *item)
{
    uvria_CFEPanel *painel = este->peca.painel;
    if (este->tipo == 0 || este->tipo == 2) return este->x + 4.0f + painel->peca.vt->GetXOffset(&painel->peca);
    float x = este->x;
    if (este->tipo == 1 && este->direcao == 1) {
        float volta = 0;
        for (int32_t i = 0; i < este->total; ++i) volta = volta + este->itens[i].largura + 14.0f;
        const uvria_Estatistica_caixa *p = este->itens;
        float fim = x + p->largura;
        while (p != item) { x = fim + 14.0f; fim = x + (++p)->largura; }
        if (fim < este->area.x) x = volta + x;
    }
    return x + (uvria_CFEComponent_GetDrawX(&painel->peca) - este->area.x + 6.0f);
}

/* ---- texto que depende do número pedido: ret(uvria_X)@numero=texto:... */
typedef struct { int32_t tipo, meta; } uvria_ObjetivoMensal;
UVRIA_JOGO(_Z9FTSstringi) extern const uvria_letra *uvria_FTSstring(int32_t texto);
UVRIA_JOGO(_Z8xsprintfPwPKwz) extern int32_t uvria_xsprintf(uvria_letra *destino, const uvria_letra *formato, ...);
/* _Z30FESU_GetMonthlyObjectiveStringP17TMonthlyObjectivePw @001d5100
*/
void uvria_FESU_GetMonthlyObjectiveString(const uvria_ObjetivoMensal *objetivo, uvria_letra *destino)
{
    int32_t meta = objetivo->meta;
    switch (objetivo->tipo) {
    case 0: if (meta != 1) uvria_xsprintf(destino, uvria_FTSstring(0x99b), objetivo->meta); else uvria_xsprintf(destino, uvria_FTSstring(0x99a)); break;
    case 1: if (meta != 0) uvria_xsprintf(destino, uvria_FTSstring(0x99d), objetivo->meta); else uvria_xsprintf(destino, uvria_FTSstring(0x99c)); break;
    case 2: if (meta != 0) uvria_xsprintf(destino, uvria_FTSstring(0x99f), objetivo->meta); else uvria_xsprintf(destino, uvria_FTSstring(0x99e)); break;
    case 3: uvria_xsprintf(destino, uvria_FTSstring(0x9a0), objetivo->meta); break;
    case 4: uvria_xsprintf(destino, uvria_FTSstring(0x9a1), objetivo->meta); break;
    case 5: if (meta != 1) uvria_xsprintf(destino, uvria_FTSstring(0x9a3), objetivo->meta); else uvria_xsprintf(destino, uvria_FTSstring(0x9a2)); break;
    case 6: if (meta != 1) uvria_xsprintf(destino, uvria_FTSstring(0x9a5), objetivo->meta); else uvria_xsprintf(destino, uvria_FTSstring(0x9a4)); break;
    case 7: uvria_xsprintf(destino, uvria_FTSstring(0x9a6)); break;
    case 8: uvria_xsprintf(destino, uvria_FTSstring(0x9a7)); break;
    case 9: case 10: case 15: case 16: {       /* contratar um jogador da posição */
        const uvria_letra *formato = uvria_FTSstring(0x9a8);
        int32_t tipo = objetivo->tipo;
        uvria_xsprintf(destino, formato, uvria_FTSstring(tipo <= 10 ? tipo - 9 + 0x78 : tipo - 15 + 0x7a)); break;
    }
    case 11: case 12: case 13: case 14: uvria_xsprintf(destino, uvria_FTSstring(objetivo->tipo - 11 + 0x9a9)); break;
    case 17: uvria_xsprintf(destino, uvria_FTSstring(0x9ad)); break;
    default: break;
    }
}

