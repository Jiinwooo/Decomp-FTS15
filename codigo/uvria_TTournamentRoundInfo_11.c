/* Uma rodada do torneio: times, gols, quem passou e quem marcou. */
#include "uvria_Torneio_11.h"

UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t bytes, int32_t heap, int32_t marca);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *memoria);

static void aloca_listas(uvria_Rodada_11 *este)
{
    este->times = uvria_novo_vetor(este->cabem_times * sizeof *este->times, 0, 0);
    este->gols = uvria_novo_vetor(este->total, 0, 0);
    este->resultado = uvria_novo_vetor(este->total, 0, 0);
    este->times_por_grupo = uvria_novo_vetor(este->grupos, 0, 0);
    este->autores = uvria_novo_vetor(este->total * sizeof *este->autores, 0, 0);
}

static void aloca_gols(uvria_Rodada_11 *este, int32_t time)
{
    este->autores[time].gols = uvria_novo_vetor(UVRIA_GOLS_POR_TIME_11 * sizeof(uvria_Gol_11), 0, 0);
    for (int32_t g = 0; g < UVRIA_GOLS_POR_TIME_11; g++) este->autores[time].gols[g] = (uvria_Gol_11){ .jogador = 0xffff };
}

/* _ZN20TTournamentRoundInfoC2Ev @0034be2c : a rodada vazia, com 48 times e 12 grupos
*/
uvria_Rodada_11 *uvria_TTournamentRoundInfo_cria_vazia(uvria_Rodada_11 *este)
{
    este->cabem_times = este->total = UVRIA_TIMES_NO_TORNEIO_11;
    este->cabem_grupos = este->grupos = UVRIA_GRUPOS_NO_TORNEIO_11;
    aloca_listas(este);
    for (int32_t i = 0; i < este->total; i++) {
        este->times[i] = UVRIA_SEM_TIME_11;
        este->gols[i] = este->resultado[i] = 0;
        aloca_gols(este, i);
    }
    for (int32_t g = 0; g < este->grupos; g++) este->times_por_grupo[g] = 0;
    return este;
}

/* _ZN20TTournamentRoundInfoC2Ehhb @0034bf74 : sem alocar, a original deixa resultado como estava na memória
*/
uvria_Rodada_11 *uvria_TTournamentRoundInfo_cria(uvria_Rodada_11 *este, uint8_t times, uint8_t grupos, bool aloca)
{
    este->cabem_times = este->total = times;
    este->cabem_grupos = este->grupos = grupos;
    if (!aloca) {
        este->times = NULL;
        este->gols = este->times_por_grupo = NULL;
        este->autores = NULL;
        return este;
    }
    aloca_listas(este);
    for (int32_t i = 0; i < este->total; i++) aloca_gols(este, i);
    return este;
}

/* _ZN20TTournamentRoundInfoD1Ev @0034c090
*/
uvria_Rodada_11 *uvria_TTournamentRoundInfo_destroi(uvria_Rodada_11 *este)
{
    if (este->times) { uvria_apaga_vetor(este->times); este->times = NULL; }
    if (este->gols) { uvria_apaga_vetor(este->gols); este->gols = NULL; }
    if (este->resultado) { uvria_apaga_vetor(este->resultado); este->resultado = NULL; }
    if (este->times_por_grupo) { uvria_apaga_vetor(este->times_por_grupo); este->times_por_grupo = NULL; }
    if (!este->autores) return este;
    for (int32_t i = 0; i < este->cabem_times; i++)
        if (este->autores[i].gols) { uvria_apaga_vetor(este->autores[i].gols); este->autores[i].gols = NULL; }
    uvria_apaga_vetor(este->autores);
    este->autores = NULL;
    return este;
}

/* _ZN20TTournamentRoundInfo4SaveEP8CXGSFile @0034c168
*/
bool uvria_TTournamentRoundInfo_Save(uvria_Rodada_11 *este, uvria_CXGSFile *arquivo)
{
    bool certo = arquivo->vt->Write(arquivo, este->times, este->cabem_times * 2) == este->cabem_times * 2;
    certo &= arquivo->vt->Write(arquivo, este->gols, este->cabem_times) == este->cabem_times;
    certo &= arquivo->vt->Write(arquivo, este->resultado, este->cabem_times) == este->cabem_times;
    certo &= arquivo->vt->Write(arquivo, este->times_por_grupo, este->grupos) == este->grupos;
    for (int32_t i = 0; i < este->cabem_times; i++)
        for (int32_t g = 0; g < UVRIA_GOLS_POR_TIME_11; g++)
            certo &= arquivo->vt->Write(arquivo, este->autores[i].gols + g, sizeof(uvria_Gol_11)) == sizeof(uvria_Gol_11);
    return certo;
}

/* _ZN20TTournamentRoundInfo4LoadEP8CXGSFile @0034c2c4 : os tamanhos já vieram antes, lidos pelo torneio
*/
bool uvria_TTournamentRoundInfo_Load(uvria_Rodada_11 *este, uvria_CXGSFile *arquivo)
{
    este->times = uvria_novo_vetor(este->cabem_times * sizeof *este->times, 0, 0);
    este->gols = uvria_novo_vetor(este->cabem_times, 0, 0);
    este->resultado = uvria_novo_vetor(este->cabem_times, 0, 0);
    este->times_por_grupo = uvria_novo_vetor(este->grupos, 0, 0);
    este->autores = uvria_novo_vetor(este->cabem_times * sizeof *este->autores, 0, 0);
    for (int32_t i = 0; i < este->cabem_times; i++)
        este->autores[i].gols = uvria_novo_vetor(UVRIA_GOLS_POR_TIME_11 * sizeof(uvria_Gol_11), 0, 0);
    arquivo->vt->Read(arquivo, este->times, este->cabem_times * 2);
    arquivo->vt->Read(arquivo, este->gols, este->cabem_times);
    arquivo->vt->Read(arquivo, este->resultado, este->cabem_times);
    arquivo->vt->Read(arquivo, este->times_por_grupo, este->grupos);
    for (int32_t i = 0; i < este->cabem_times; i++)
        for (int32_t g = 0; g < UVRIA_GOLS_POR_TIME_11; g++)
            arquivo->vt->Read(arquivo, este->autores[i].gols + g, sizeof(uvria_Gol_11));
    return true;
}

static void aloca_basica(uvria_RodadaBasica_11 *este)
{
    este->times = uvria_novo_vetor(este->total * sizeof *este->times, 0, 0);
    este->gols = uvria_novo_vetor(este->total, 0, 0);
    este->times_por_grupo = uvria_novo_vetor(este->grupos, 0, 0);
}

/* _ZN25TTournamentRoundInfoBasicC2Ev @0034c440
*/
uvria_RodadaBasica_11 *uvria_TTournamentRoundInfoBasic_cria_vazia(uvria_RodadaBasica_11 *este)
{
    este->cabem_times = este->total = UVRIA_TIMES_NO_TORNEIO_11;
    este->cabem_grupos = este->grupos = UVRIA_GRUPOS_NO_TORNEIO_11;
    aloca_basica(este);
    return este;
}

/* _ZN25TTournamentRoundInfoBasicC2Ehhb @0034c498
*/
uvria_RodadaBasica_11 *uvria_TTournamentRoundInfoBasic_cria(uvria_RodadaBasica_11 *este, uint8_t times, uint8_t grupos, bool aloca)
{
    este->cabem_times = este->total = times;
    este->cabem_grupos = este->grupos = grupos;
    if (aloca) { aloca_basica(este); return este; }
    este->times = NULL;
    este->gols = este->times_por_grupo = NULL;
    return este;
}

/* _ZN25TTournamentRoundInfoBasicD2Ev @0034c50c */
uvria_RodadaBasica_11 *uvria_TTournamentRoundInfoBasic_destroi(uvria_RodadaBasica_11 *este)
{
    if (este->times) { uvria_apaga_vetor(este->times); este->times = NULL; }
    if (este->gols) { uvria_apaga_vetor(este->gols); este->gols = NULL; }
    if (este->times_por_grupo) { uvria_apaga_vetor(este->times_por_grupo); este->times_por_grupo = NULL; }
    return este;
}
