/* Escolha de índices de comentários; nenhuma mídia é acessada por estas rotinas. */
#include "uvria_fts15_tipos.h"
typedef struct { int tipo;uint16_t jogador, extra; } uvria_NomeFala;
typedef struct { uint32_t dados[18224/4];int time,camisa,tipo;uint32_t fim; } uvria_Comentario;
UVRIA_TAMANHO_FIXO(uvria_Comentario,0x4740);
UVRIA_JOGO(X_iComm_CommRef_PlayerID_Count) extern const int uvria_qtd_nomes[8];
UVRIA_JOGO(X_iComm_CommRef_PlayerID_Lookup) extern const uvria_NomeFala *uvria_nomes_comentario[8];
UVRIA_JOGO(COMM_tInfo) extern uvria_Comentario uvria_COMM_tInfo;
UVRIA_JOGO(_Z17XSYS_RandomNoSynci) extern int uvria_XSYS_RandomNoSync(int maximo);
UVRIA_JOGO(_Z19COMM_PlayCommentary9ECommTypeiib) extern void uvria_COMM_PlayCommentary(int tipo,int fala,int variante,bool fila);
UVRIA_JOGO(_Z23SNDGAME_Commentary_Stopv) extern void uvria_SNDGAME_Commentary_Stop(void);
UVRIA_JOGO(_Z26SNDGAME_Commentary_Playingv) extern bool uvria_SNDGAME_Commentary_Playing(void);
/* _Z23COMM_PlayCommentaryNameiii @0036503c
*/
bool uvria_COMM_PlayCommentaryName(int jogador,int lista,int fala)
{
    if(uvria_XSYS_RandomNoSync(100)>=76)return false;
    for(int i=0;i<uvria_qtd_nomes[lista];++i) { const uvria_NomeFala *n=&uvria_nomes_comentario[lista][i];if(n->jogador==jogador){uvria_COMM_PlayCommentary(n->tipo,fala,-1,false);return true;} }
    return false;
}
/* _Z19COMM_StopCommentaryv @003655f8 */
void uvria_COMM_StopCommentary(void)
{
    uvria_SNDGAME_Commentary_Stop();
}
/* _Z10COMM_Resetv @003658ac */
void uvria_COMM_Reset(void)
{
    memset(&uvria_COMM_tInfo,0,sizeof(uvria_COMM_tInfo));uvria_COMM_tInfo.time=-1;uvria_COMM_tInfo.camisa=-1;uvria_COMM_tInfo.tipo=-1;
}
/* _Z14COMM_IsPlayingv @003668bc */
bool uvria_COMM_IsPlaying(void)
{
    return uvria_SNDGAME_Commentary_Playing();
}
/* _Z18COMM_SetTackleInfoiii @00366e30 */
void uvria_COMM_SetTackleInfo(int time,int camisa,int tipo)
{
    uvria_COMM_tInfo.time=time;uvria_COMM_tInfo.camisa=camisa;uvria_COMM_tInfo.tipo=tipo;
}
