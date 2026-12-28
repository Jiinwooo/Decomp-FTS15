/* Formação da árvore de divisões a partir das tabelas de competição. */
#include "uvria_CSeason.h"
typedef struct { int32_t desconhecido_0, quantas, ligas[3]; uint8_t desconhecido_14[0x2d0]; } uvria_OrigemLigas;
typedef struct { int32_t desconhecido_0, quantos; uint8_t desconhecido_8[8]; uint16_t times[48]; uint8_t desconhecido_70[0xc0]; } uvria_OrigemCompeticao;
typedef struct { int32_t id; } uvria_IdLiga;
typedef struct { uint8_t contagem; } uvria_ContagemLiga;
typedef struct { uint16_t *times; } uvria_PonteiroTimes;
typedef struct { uint16_t time; } uvria_IdTime;
UVRIA_TAMANHO_FIXO(uvria_OrigemLigas,0x2e4);
UVRIA_TAMANHO_FIXO(uvria_OrigemCompeticao,0x130);
UVRIA_JOGO(MC_tSeasonInfo) extern const uvria_OrigemLigas uvria_MC_tSeasonInfo[20];
UVRIA_JOGO(MC_tTournamentGeneratedInfo) extern uvria_OrigemCompeticao uvria_MC_tTournamentGeneratedInfo[64];
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t tamanho,int32_t heap,int32_t marca);
UVRIA_JOGO(_ZN7CSeason18ValidateLeagueTreeE9ESeasonID) extern void uvria_CSeason_ValidateLeagueTree(uvria_CSeason *este,int32_t temporada);

static void uvria_prepara_divisoes(uvria_ArvoreLigas *arvore, const uvria_OrigemLigas *origem)
{
    arvore->quantas = (uint8_t)origem->quantas;
    uvria_IdLiga *ligas=uvria_novo_vetor(arvore->quantas*sizeof(*ligas),0,0);
    arvore->ligas=(int32_t *)(void *)ligas;
    for (unsigned i=0;i<arvore->quantas;++i) ligas[i].id=origem->ligas[i];
    uvria_ContagemLiga *contagens=uvria_novo_vetor(arvore->quantas*sizeof(*contagens),0,0);
    arvore->contagens=(uint8_t *)(void *)contagens;
    for (unsigned i=0;i<arvore->quantas;++i)
        contagens[i].contagem=(uint8_t)uvria_MC_tTournamentGeneratedInfo[arvore->ligas[i]].quantos;
}

/* _ZN7CSeason22SetupInitialLeagueTreeE9ESeasonID @00320ff8
*/
void uvria_CSeason_SetupInitialLeagueTree(uvria_CSeason *este,int32_t temporada)
{
    uvria_ArvoreLigas *arvore=&este->arvores[temporada];
    uvria_prepara_divisoes(arvore,&uvria_MC_tSeasonInfo[temporada]);
    uvria_PonteiroTimes *divisoes=uvria_novo_vetor(arvore->quantas*sizeof(*divisoes),0,0);
    arvore->times=(uint16_t **)(void *)divisoes;
    for (unsigned i=0;i<arvore->quantas;++i) {
        unsigned n=arvore->contagens[i];
        uvria_IdTime *times=uvria_novo_vetor(n*sizeof(*times),0,0);
        divisoes[i].times=(uint16_t *)(void *)times;
        for (unsigned j=0;j<n;++j)
            times[j].time=uvria_MC_tTournamentGeneratedInfo[arvore->ligas[i]].times[j];
    }
    uvria_CSeason_ValidateLeagueTree(este,temporada);
}
