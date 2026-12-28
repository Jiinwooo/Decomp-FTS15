/* Tabela de quantos quadros um atleta leva para cobrir cada distância. */
#include "uvria_Partida_12.h"
#include "uvria_CXGSFile.h"

UVRIA_JOGO(INTERCEPTLOOKUP_FILE) extern const char *uvria_INTERCEPTLOOKUP_FILE;
UVRIA_JOGO(GM_iInterceptLookUp) extern int16_t uvria_GM_iInterceptLookUp[129][17];
UVRIA_JOGO(cBall) extern uvria_Bola_12 uvria_cBall;
UVRIA_JOGO(_Z18XSYS_RandomSetSeedi) extern void uvria_XSYS_RandomSetSeed(int semente);
UVRIA_JOGO(_ZN7CPlayer6SetRotEib) extern void uvria_CPlayer_SetRot(const uvria_Atleta_12 *j, int rot, bool direto);
UVRIA_JOGO(_ZN7CPlayer11SetMoveDestE6TPoint) extern void uvria_CPlayer_SetMoveDest_ponto(const uvria_Atleta_12 *j, uvria_TPoint p);
UVRIA_JOGO(_ZN7CPlayer10SetUrgencyEi) extern void uvria_CPlayer_SetUrgency(const uvria_Atleta_12 *j, int ritmo);
UVRIA_JOGO(_ZN7CPlayer7SetFaceE6TPoint) extern void uvria_CPlayer_SetFace_ponto(const uvria_Atleta_12 *j, uvria_TPoint alvo);
UVRIA_JOGO(_ZN7CPlayer6UpdateEv) extern void uvria_CPlayer_Update(uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN14CXGSFileSystem5fopenEPKcS1_13EXGSMemHeapID) extern uvria_CXGSFile *uvria_CXGSFileSystem_fopen(const char *nome, const char *modo, int32_t heap);
UVRIA_JOGO(_ZN7CPlayer13SetupStandardEv) extern void uvria_CPlayer_SetupStandard(uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN7CPlayer5ResetEv) extern void uvria_CPlayer_Reset(uvria_Atleta_12 *este);
UVRIA_JOGO(_ZN7CPlayer6SetPosEiii) extern void uvria_CPlayer_SetPos(uvria_Atleta_12 *este, int x, int y, int z);
UVRIA_JOGO(_ZN7CPlayer20SetAnimFromStateLocoEiii) extern void uvria_CPlayer_SetAnimFromStateLoco(uvria_Atleta_12 *este, int tipo, int rot, int mascara);
UVRIA_JOGO(_ZN7CPlayer10ClearBlendEv) extern void uvria_CPlayer_ClearBlend(uvria_Atleta_12 *j);
UVRIA_JOGO(_ZN7CPlayer18SetAverageRunSpeedEi) extern void uvria_CPlayer_SetAverageRunSpeed(uvria_Atleta_12 *este, int32_t velocidade);


enum { UVRIA_RITMOS_12 = 17, UVRIA_DISTANCIAS_12 = 129, UVRIA_LARGADA_12 = 0x128000, UVRIA_CHEGADA_12 = 0xd8000 };

/* Corre do ponto de largada até a bola e conta os quadros. */
static int16_t uvria_quadros_ate_a_bola(const uvria_Atleta_12 *modelo, int distancia, int ritmo)
{
    const int linha = UVRIA_LARGADA_12 - distancia * 0x4000;
    const uvria_TPoint destino = {0, UVRIA_CHEGADA_12 - distancia * 0x4000};
    int16_t quadros = 0;
    uvria_XSYS_RandomSetSeed(0);
    uvria_Atleta_12 corredor = *modelo;
    uvria_CPlayer_SetRot(&corredor, 0, true);
    corredor.velocidade.x = 0;
    corredor.velocidade.y = -ritmo;
    uvria_cBall.posicao.x = 0;
    uvria_cBall.posicao.y = linha;
    uvria_CPlayer_SetMoveDest_ponto(&corredor, destino);
    corredor.urgencia = 0;
    uvria_CPlayer_SetUrgency(&corredor, 0x800);
    do {
        uvria_CPlayer_SetMoveDest_ponto(&corredor, destino);
        uvria_CPlayer_SetFace_ponto(&corredor, destino);
        uvria_CPlayer_Update(&corredor);
        quadros++;
    } while (corredor.posicao.y > linha);
    return quadros;
}

/* _Z24GINT_InterceptLookupInitv @00309bf4
 * No teste, os três primeiros números do atleta (rumos, x, y) são o que cada quadro da corrida muda.
 * Lê do arquivo a tabela pronta; sem ele, simula a corrida para 17 ritmos e 129 distâncias.
*/
void uvria_GINT_InterceptLookupInit(void)
{
    uvria_CXGSFile *arquivo = uvria_CXGSFileSystem_fopen(uvria_INTERCEPTLOOKUP_FILE, "rb", 0);
    if (arquivo && arquivo->vt->aberto(arquivo)) {
        arquivo->vt->Read(arquivo, uvria_GM_iInterceptLookUp, sizeof uvria_GM_iInterceptLookUp);
        arquivo->vt->destroi_e_apaga(arquivo);
        return;
    }
    uvria_Atleta_12 modelo = {0};
    uvria_CPlayer_SetupStandard(&modelo);
    uvria_CPlayer_Reset(&modelo);
    uvria_CPlayer_SetPos(&modelo, 0, UVRIA_LARGADA_12, modelo.posicao.z);
    modelo.estado = 4;
    uvria_CPlayer_SetAnimFromStateLoco(&modelo, 0x28, 0, 0);
    uvria_CPlayer_ClearBlend(&modelo);
    for (int r = 0; r < UVRIA_RITMOS_12; r++) {
        const int ritmo = 0xc84 + r * 33;
        uvria_CPlayer_SetAverageRunSpeed(&modelo, ritmo);
        for (int d = 0; d < UVRIA_DISTANCIAS_12; d++)
            uvria_GM_iInterceptLookUp[d][r] = uvria_quadros_ate_a_bola(&modelo, d, ritmo);
    }
    if (arquivo)
        arquivo->vt->destroi_e_apaga(arquivo);
}
