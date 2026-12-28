/* Expressões numéricas do roteiro de cena. */
#include "uvria_CNISExpression.h"
#include "uvria_CNISAct.h"
#include "uvria_CPlayer.h"

typedef struct {
    uvria_CNISExpression base;
    uint8_t flags, eixo, indice_constante, desconhecido_1f;
    float valor;
} uvria_CNISExpInt_2;
UVRIA_LAYOUT32(uvria_CNISExpInt_2,flags,0x1c);
UVRIA_LAYOUT32(uvria_CNISExpInt_2,valor,0x20);
UVRIA_TAMANHO32(uvria_CNISExpInt_2,0x24);

typedef struct {
    uvria_CNISAct *ato;
    uint8_t desconhecido_4[0x98-4 + UVRIA_PONTEIROS(34)];
    uvria_CPlayer **atores;
    uint8_t desconhecido_9c[0x124-0x9c + UVRIA_PONTEIROS(11)];
    int8_t variante;
} uvria_CNISScene_ExpInt_2;
UVRIA_LAYOUT32(uvria_CNISScene_ExpInt_2,atores,0x98);
UVRIA_LAYOUT32(uvria_CNISScene_ExpInt_2,variante,0x124);

UVRIA_JOGO(_ZN14CNISStringUtil15IsStringANumberEPKc) extern bool uvria_CNISStringUtil_IsStringANumber(const char *texto);
UVRIA_JOGO(_ZN14CNISExpression15GetOperatorTypeEPKc) extern int uvria_CNISExpression_GetOperatorType(const char *texto);
UVRIA_JOGO(_ZN10CNISConsts8GetConstEPKcRi) extern bool uvria_CNISConsts_GetConst(const char *texto,int *valor);
UVRIA_JOGO(strtod) extern double uvria_strtod(const char *texto,char **fim);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo,const char *texto);
UVRIA_JOGO(_Z12XSYS_RandomFf) extern float uvria_XSYS_RandomF(float maximo);
UVRIA_JOGO(_ZN14CNISExpression3AddEPKc) extern bool uvria_CNISExpression_Add(uvria_CNISExpression *este,const char *texto);
UVRIA_JOGO(_ZN14CNISExpression15GetRelativeTypeEPKcRa) extern int uvria_CNISExpression_GetRelativeType(const char *texto,int8_t *numero);
UVRIA_JOGO(_ZN14CNISExpression7CleanUpEv) extern void uvria_CNISExpression_CleanUp(uvria_CNISExpression *este);
UVRIA_JOGO(_ZNK14CNISExpression8GetFloatEPK9CNISScene) extern float uvria_CNISExpression_GetFloat(const uvria_CNISExpression *este,const uvria_CNISScene_ExpInt_2 *cena);
UVRIA_JOGO(_ZNK7CNISAct16GetTriggerPlayerEii) extern uvria_CPlayer *uvria_CNISAct_GetTriggerPlayer(const uvria_CNISAct *ato,int indice,int grupo);
UVRIA_JOGO(_ZN18CNISRelativeConsts15GetConstByIndexEhP7CPlayer) extern uvria_TPoint3D uvria_CNISRelativeConsts_GetConstByIndex(uint8_t indice,uvria_CPlayer *jogador);

bool uvria_CNISExpInt_IsRandom(const char *texto,float *valor);

/* _ZN10CNISExpInt10GetIntTypeEPKcRhRf @002eaf78
*/
int uvria_CNISExpInt_GetIntType(const char *texto,uint8_t *eixo,float *valor)
{
    const char *ponto=strchr(texto,'.');
    bool numero=uvria_CNISStringUtil_IsStringANumber(texto);
    *eixo=3;
    *valor=0.0f;
    if (ponto && !numero) {
        if (ponto[1]=='x') *eixo=0;
        if (ponto[1]=='y') *eixo=1;
        if (ponto[1]=='z') *eixo=2;
        if (*eixo!=3) return 2;
    } else {
        if (uvria_CNISExpInt_IsRandom(texto,valor)) return 0;
        int constante=0;
        int operador=uvria_CNISExpression_GetOperatorType(texto);
        if (uvria_CNISConsts_GetConst(operador==4?texto:texto+1,&constante)==1) {
            float v=(float)constante/32768.0f;
            *valor=operador==3?-v:v;
            return 1;
        }
        *valor=(float)uvria_strtod(texto,0);
        if (numero || *valor!=0.0f) return 0;
        uvria_NISError_Print(2,"value not a number or a constant");
    }
    uvria_NISError_Print(2,"Invalid type int");
    return 3;
}

/* _ZN10CNISExpInt8IsRandomEPKcRf @002eb100
*/
bool uvria_CNISExpInt_IsRandom(const char *texto,float *valor)
{
    int n=(int)strlen(texto);
    *valor=0.0f;
    if (strncmp("RANDOM[",texto,7)!=0 || texto[n-1]!=']') return false;
    char partes[2][1024];
    float valores[2]={0.0f,0.0f};
    int total=0,inicio=7;
    for (int i=7;i<n-1;i++) {
        if (i==n-2 || texto[i]==',') {
            int tam=i-inicio+(i==n-2);
            if (total>=2) {
                uvria_NISError_Print(2,"too many components in RANDOM[..]");
                return false;
            }
            strncpy(partes[total],texto+inicio,(size_t)tam);
            partes[total][tam]=0;
            inicio=i+1;
            total++;
        }
    }
    if (!total) {
        uvria_NISError_Print(2,"not enough components in RANDOM[..]");
        return false;
    }
    uint8_t eixo;
    for(int i=0;i<total;i++) {
        if (uvria_CNISExpInt_GetIntType(partes[i],&eixo,&valores[i])==3) {
            uvria_NISError_Print(2,"invalid component in RANDOM[..]");
            return false;
        }
    }
    *valor=total==1?uvria_XSYS_RandomF(valores[0]):valores[0]+uvria_XSYS_RandomF(valores[1]-valores[0]);
    return true;
}

/* _ZNK10CNISExpInt8GetFloatEPK9CNISScene @002eb2fc
 * Defeito original: eixo z (2) também lê y.
*/
float uvria_CNISExpInt_GetFloat(const uvria_CNISExpInt_2 *este,const uvria_CNISScene_ExpInt_2 *cena)
{
    if (este->base.total) return uvria_CNISExpression_GetFloat(&este->base,cena);
    int tipo=este->base.desconhecido_8;
    uvria_CPlayer *jogador;
    if (tipo==0) jogador=cena->atores[este->base.desconhecido_10];
    else if (tipo==1) jogador=uvria_CNISAct_GetTriggerPlayer(cena->ato,0,0);
    else if (tipo==3) return este->valor*(float)cena->variante;
    else return 0.0f;
    if (!jogador) return 0.0f;
    uvria_TPoint3D pos=tipo==1?uvria_CNISRelativeConsts_GetConstByIndex(este->indice_constante,jogador):jogador->posicao;
    if (este->eixo==0) return (float)pos.x/32768.0f;
    if (este->eixo==1 || este->eixo==2) return (float)pos.y/32768.0f;
    return 0.0f;
}

/* _ZN10CNISExpInt3AddEPKc @002eaea8
*/
bool uvria_CNISExpInt_Add(uvria_CNISExpInt_2 *este,const char *texto)
{
    if (uvria_CNISExpression_Add(&este->base,texto)!=1) return false;
    if (este->base.total) return true;
    int inttipo=uvria_CNISExpInt_GetIntType(texto,&este->eixo,&este->valor)&7;
    este->flags=(este->flags&0xf8)|inttipo;
    uint32_t reltipo=(uint32_t)uvria_CNISExpression_GetRelativeType(texto,&este->base.desconhecido_10);
    este->base.desconhecido_8=(int32_t)reltipo;
    if (reltipo==1) {
        este->indice_constante=(uint8_t)este->base.desconhecido_10;
        este->base.desconhecido_10=0;
    }
    if (inttipo==3 || reltipo==2 || (inttipo==2 && reltipo>=2)) {
        uvria_CNISExpression_CleanUp(&este->base);
        uvria_NISError_Print(2,"Expression Type not valid");
        return false;
    }
    return true;
}
