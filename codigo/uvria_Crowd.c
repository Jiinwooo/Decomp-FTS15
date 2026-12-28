/* Comparação da distância das seções da torcida. VCVT trunca com saturação; o cast C não define o resultado de NaN ou fora da faixa. */
#include "uvria_fts15_tipos.h"
#include <arm_neon.h>
typedef struct { uint8_t desc[0x5c + UVRIA_PONTEIROS(1)]; float distancia; } uvria_SecaoTorcida;
/* _Z19CrowdSectionComparePKvS0_ @001629c0 */
int uvria_CrowdSectionCompare(const uvria_SecaoTorcida *a,const uvria_SecaoTorcida *b)
{
    float32x2_t diferenca={b->distancia - a->distancia};
    return vget_lane_s32(vcvt_s32_f32(diferenca),0);
}
