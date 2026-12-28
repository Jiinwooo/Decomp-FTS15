/* Time com jogadores de menos perde por desistência; e o que cada tela faz com isso. */
#include "uvria_fts15_tipos.h"
typedef struct { uint8_t desconhecido_0[0x1c + UVRIA_PONTEIROS(6)]; int32_t controle; } uvria_ControleDoLado;
typedef struct {
    uint8_t desconhecido_0[0x863c + UVRIA_PONTEIROS(74)];
    uint8_t lado_local, desconhecido_863d[0x89bc - 0x863d + UVRIA_PONTEIROS(7)];
    uvria_ControleDoLado lados[2];      /* 0x89bc */
    uint8_t desconhecido_89fc[0x8a40 - 0x89fc];
    int32_t lado_lance;                 /* 0x8a40, quem ficou com a bola */
    uint8_t desconhecido_8a44[0x8a91 - 0x8a44], desistencia, desconhecido_8a92[0x8aa1 - 0x8a92];
    uint8_t faltoso;                    /* 0x8aa1, número nos 4 bits de baixo */
} uvria_TGame_desistencia;
UVRIA_LAYOUT32(uvria_TGame_desistencia, desistencia, 0x8a91);
UVRIA_LAYOUT32(uvria_TGame_desistencia, faltoso, 0x8aa1);
UVRIA_JOGO(tGame) extern uvria_TGame_desistencia uvria_tGame;
UVRIA_JOGO(_Z20GL_BookingCardPlayerii) extern bool uvria_GL_BookingCardPlayer(int lado, int numero);
UVRIA_JOGO(_Z23GL_BookingUpdateSentOffv) extern void uvria_GL_BookingUpdateSentOff(void);
UVRIA_JOGO(_Z14GL_ForfeitGamei) extern bool uvria_GL_ForfeitGame(int time);
UVRIA_JOGO(_Z22GL_ForfeitGameSetScorei) extern void uvria_GL_ForfeitGameSetScore(int time);
UVRIA_JOGO(_Z14GL_NewPlayMode9EPlayModeib) extern int uvria_GL_NewPlayMode(int modo, int lado, bool novo);
enum { UVRIA_CENA_TERMINOU = 2, UVRIA_LANCE_FIM = 10, UVRIA_DESISTENCIA_GERAL = 1, UVRIA_DESISTENCIA_NOSSA = 3 };    /* nomes prováveis */

/* _Z20FOUL_BookingCallbacki @002c0a38 : acabou a cena do cartão
*/
void uvria_FOUL_BookingCallback(int32_t aviso)
{
    if (aviso != UVRIA_CENA_TERMINOU) return;
    int32_t punido = 1 - uvria_tGame.lado_lance;
    uvria_GL_BookingCardPlayer(punido, uvria_tGame.faltoso & 15);
    uvria_GL_BookingUpdateSentOff();
    if (!uvria_GL_ForfeitGame(punido)) return;
    uvria_tGame.desistencia = uvria_tGame.lados[uvria_tGame.lado_local].controle == 1 ? UVRIA_DESISTENCIA_NOSSA : UVRIA_DESISTENCIA_GERAL;
    uvria_GL_ForfeitGameSetScore(punido);
    uvria_GL_NewPlayMode(UVRIA_LANCE_FIM, punido, true);
}

/* _Z17fpForfeitCallbackiPv @0022d7a0 */
int32_t uvria_fpForfeitCallback(int32_t opcao, void *dados)
{
    (void)opcao, (void)dados;
    uvria_tGame.desistencia = 0;
    return 0;
}
