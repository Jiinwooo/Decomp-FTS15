/* Sorteios da simulação e do sistema local; a edição Android informa a plataforma fixa. */
#include "uvria_fts15_tipos.h"
UVRIA_JOGO(rand_seed) extern uint32_t uvria_rand_seed;
UVRIA_JOGO(rand_seed_nosync) extern uint32_t uvria_rand_seed_nosync;
UVRIA_JOGO(dado_005ed0ba) extern const uint8_t uvria_tabelaSorteio[16384];
static uint32_t amostra_16(uint32_t semente)
{
    uint32_t janela=0;
    for(unsigned i=0;i<4;++i)janela=(janela<<8)|uvria_tabelaSorteio[(semente+i)&16383u];
    return (uint32_t)(((uint64_t)janela*65535u)>>32);
}

/* _Z17SYS_RandomMinMaxfff @001583b4
*/
float uvria_SYS_RandomMinMaxf(float minimo,float maximo)
{
    float fracao=(float)amostra_16(uvria_rand_seed++)/65535.0f;
    return (maximo-minimo)*fracao+minimo;
}

/* _Z16SYS_RandomMinMaxii @0015845c
*/
int uvria_SYS_RandomMinMax(int minimo,int maximo)
{
    uint32_t faixa=(uint32_t)maximo-(uint32_t)minimo;
    int32_t produto=(int32_t)(faixa*amostra_16(uvria_rand_seed_nosync++));
    return (int32_t)((uint32_t)minimo+(uint32_t)(produto/65535));
}

/* _Z19SYS_GetHardwareTypev @00158c98 */
int uvria_SYS_GetHardwareType(void){return 19;}

/* _Z15SYS_IsIPadIdiomv @00158ca0 */
bool uvria_SYS_IsIPadIdiom(void){return false;}
