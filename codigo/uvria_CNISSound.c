/* Evento de áudio disparado uma única vez pela linha de tempo de uma cena. */
#include "uvria_CNISSound.h"

UVRIA_JOGO(SNDGEN_fVolume) extern const float uvria_SNDGEN_fVolume[4];
UVRIA_JOGO(_Z18SNDGAME_Crowd_Playif) extern void uvria_SNDGAME_Crowd_Play(int32_t canto, float volume);
UVRIA_JOGO(_Z26SNDGAME_Crowd_PlayReactioni) extern void uvria_SNDGAME_Crowd_PlayReaction(int32_t reacao);
UVRIA_JOGO(_Z15SNDGAME_PlaySFXib) extern void uvria_SNDGAME_PlaySFX(int32_t som, bool b);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int32_t comentario, int32_t prioridade, int32_t indice, bool repetir);

/* _ZN9CNISSound7ProcessEi @002e3a60
*/
int32_t uvria_CNISSound_Process(uvria_CNISSound *este, int32_t quadro_atual)
{
    if (este->quadro > quadro_atual || este->disparado)
        return 0;
    este->disparado = 1;

    switch (este->tipo) {
    case 3:
        if (este->indice >= 9 && este->indice <= 13)
            uvria_SNDGAME_Crowd_Play(este->indice, uvria_SNDGEN_fVolume[3] * 0.8f);
        else
            uvria_SNDGAME_Crowd_PlayReaction(este->indice);
        break;
    case 1:
        uvria_SNDGAME_PlaySFX(este->indice, false);
        break;
    case 0:
        uvria_COMM_PlayCommentary(este->comentario, 64, este->indice, false);
        break;
    }
    return 0;
}
