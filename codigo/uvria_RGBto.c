/* Conversão das cores sRGB do jogo para XYZ e Lab. */
#include "uvria_pontos.h"
extern double pow(double,double);
static float linear(float canal,bool verde)
{
    if(canal>0.04045f)return (float)pow((double)((canal+0.055f)/1.055f),(double)2.4f);
    return verde?canal/12.92f:(float)((double)canal/12.92);
}

/* _Z8RGBtoXYZj @00307a40
*/
uvria_CXGSVector32 uvria_RGBtoXYZ(uint32_t rgb)
{
    float r=linear((float)((rgb>>16)&255u)/255.0f,false)*100.0f;
    float g=linear((float)((rgb>>8)&255u)/255.0f,true)*100.0f;
    float b=linear((float)(rgb&255u)/255.0f,false)*100.0f;
    return (uvria_CXGSVector32){r*0.4124f+g*0.3576f+b*0.1805f,r*0.2126f+g*0.7152f+b*0.0722f,r*0.0193f+g*0.1192f+b*0.9505f};
}
static float eixo_lab(float v){return v>0.008856f?(float)pow(v,(double)(1.0f/3.0f)):v*7.787f+0.137931034f;}

/* _Z8RGBtoLabj @00307d90 */
uvria_CXGSVector32 uvria_RGBtoLab(uint32_t rgb)
{
    uvria_CXGSVector32 c=uvria_RGBtoXYZ(rgb);
    float x=eixo_lab(c.x/95.047f),y=eixo_lab(c.y/100.0f),z=eixo_lab((float)((double)c.z/108.883));
    return (uvria_CXGSVector32){y*116.0f-16.0f,(x-y)*500.0f,(y-z)*200.0f};
}
