/* Direção absoluta ou relativa de uma expressão de cena. */
#include "uvria_CNISScene.h"

typedef struct { uvria_CNISRelVariable *variavel; } uvria_CNISDirection_2;
typedef struct {
    uvria_CNISScene base;
    uint8_t desconhecido_110[0x14 + UVRIA_PONTEIROS(1)];
    int8_t sinal;
} uvria_CNISScene_Direction_2;
UVRIA_LAYOUT32(uvria_CNISScene_Direction_2,sinal,0x124);
UVRIA_JOGO(_ZNK15CNISRelVariable6GetIntEPK9CNISScenei) extern int uvria_CNISRelVariable_GetInt(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena,int indice);
UVRIA_JOGO(_ZNK15CNISRelVariable5Get3DEPK9CNISScene) extern uvria_TPoint3D uvria_CNISRelVariable_Get3D(const uvria_CNISRelVariable *valor,const uvria_CNISScene *cena);
UVRIA_JOGO(_Z15XMATH_WrapFloatfff) extern float uvria_XMATH_WrapFloat(float valor,float minimo,float maximo);
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);

/* _ZN13CNISDirection11GetRotationEPK9CNISSceneP6TPoint @002ead40
*/
int uvria_CNISDirection_GetRotation(uvria_CNISDirection_2 *este,const uvria_CNISScene_Direction_2 *cena,uvria_TPoint *ponto)
{
    uvria_CNISRelVariable *v=este->variavel;
    if (!v || v->tipo==2) return -1;
    if (v->tipo==0) {
        int graus=uvria_CNISRelVariable_GetInt(v,&cena->base,0)/32768;
        float ang=uvria_XMATH_WrapFloat((float)graus*(float)cena->sinal,0.0f,360.0f);
        return (int)(ang*45.5111122f)&0x3fff;
    }
    uvria_TPoint3D alvo=uvria_CNISRelVariable_Get3D(v,&cena->base);
    return uvria_XMATH_ArcTan((int32_t)((uint32_t)ponto->y-alvo.y),(int32_t)((uint32_t)alvo.x-ponto->x));
}
