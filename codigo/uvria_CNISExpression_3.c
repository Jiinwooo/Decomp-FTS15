/* Montagem de uma expressão: preserva o retorno verdadeiro do tipo não composto. */
#include "uvria_CNISExpInt.h"
#include "uvria_CNISExpVector.h"
UVRIA_JOGO(_ZN14CNISStringUtil16RemoveWhiteSpaceEPc) extern bool uvria_CNISStringUtil_RemoveWhiteSpace(char *texto);
UVRIA_JOGO(_ZN14CNISStringUtil19RemoveOuterBracketsEPc) extern bool uvria_CNISStringUtil_RemoveOuterBrackets(char *texto);
UVRIA_JOGO(_ZN14CNISExpression7GetInfoEPKcRiS2_RNS_9EOperatorE) extern int uvria_CNISExpression_GetInfo(const char *texto,int *expressoes,int *operadores,int *operador);
UVRIA_JOGO(_ZN14CNISExpression16GetExpressionEndEPKcRiS2_) extern const char *uvria_CNISExpression_GetExpressionEnd(const char *texto,int *comprimento,int *operador);
UVRIA_JOGO(_ZN14CNISExpression16IsVectorInStringEPKc) extern bool uvria_CNISExpression_IsVectorInString(const char *texto);
UVRIA_JOGO(_Z13NISMem_Mallocj) extern uvria_CNISExpression *uvria_NISMem_Malloc(unsigned tamanho);
UVRIA_JOGO(_ZN13CNISExpVectorC2Ev) extern uvria_CNISExpVector *uvria_CNISExpVector_cria(uvria_CNISExpVector *este);
UVRIA_JOGO(_ZN10CNISExpIntC2Ev) extern uvria_CNISExpInt *uvria_CNISExpInt_cria(uvria_CNISExpInt *este);
UVRIA_JOGO(_Z14NISError_Print13ENISErrorTypePKc) extern void uvria_NISError_Print(int tipo,const char *texto);
static uvria_CNISExpression *parte_3(bool vetor){
    uvria_CNISExpression *p;
    if(vetor){
        p=uvria_NISMem_Malloc(sizeof(uvria_CNISExpVector));
        if(p)uvria_CNISExpVector_cria((uvria_CNISExpVector *)p);
    }else{
        p=uvria_NISMem_Malloc(sizeof(uvria_CNISExpInt));
        if(p)uvria_CNISExpInt_cria((uvria_CNISExpInt *)p);
    }
    return p;
}
/* _ZN14CNISExpression3AddEPKc @002eb93c
 * Defeitos da original: as cópias em 512 e 256 bytes não limitam a entrada;
 * tipo diferente de 2 com uma só expressão retorna sucesso sem montar nada.
 * Cobertura parcial justificada: 2ebbc8..2ebbd0 e 2ebc2c..2ebc30 exigem
 * retorno de IsVectorInString fora de 0/1; a função original retorna bool,
 * logo o XOR de 1 também só pode ser 0 ou 1. São ramos inalcançáveis.
 * O mutante 256->257 é equivalente para nomes de tamanho válido; fora do vetor a leitura original não é definida.
 * Prova complementar da comparação operador 0: forçando RemoveWhiteSpace e GetInfo=1,
 * expressoes=2, operador=0,1, IsVectorInString=1, NISMem_Malloc=! e ret(vt.Add)=1,
 * a nossa passou 255 casos nas duas ABIs. Trocar operador==0 por ==1 falha no caso 9.
 * A prova geral mantém retornos de falha e alocação nula também.
*/
bool uvria_CNISExpression_Add(uvria_CNISExpression *este,const char *texto){
    int expressoes=0,operadores=0,operador=4;
    char inteira[512],primeira[256];
    if(!texto)return false;
    strcpy(inteira,texto);
    if(uvria_CNISStringUtil_RemoveWhiteSpace(inteira)!=1)return false;
    uvria_CNISStringUtil_RemoveOuterBrackets(inteira);
    if(uvria_CNISExpression_GetInfo(inteira,&expressoes,&operadores,&operador)!=1)return false;
    if(expressoes==1){
        if(este->tipo!=2)return true;
        este->total=1;
        uvria_CNISExpression *p=parte_3(uvria_CNISExpression_IsVectorInString(inteira));
        este->partes[0]=p;
        if(p&&p->vt->Add(p,inteira))return true;
    }else{
        este->total=2;
        este->operador=operador;
        int tamanho=0,op=-1;
        const char *fim=uvria_CNISExpression_GetExpressionEnd(inteira,&tamanho,&op);
        strncpy(primeira,inteira,(size_t)tamanho);
        primeira[tamanho]=0;
        const char *partes[2]={primeira,fim+1};
        bool vetores[2]; vetores[0]=uvria_CNISExpression_IsVectorInString(partes[0]);vetores[1]=uvria_CNISExpression_IsVectorInString(partes[1]);
        bool ok=true;
        for(int i=0;i<este->total;i++){
            uvria_CNISExpression *p=parte_3(vetores[i]);
            este->partes[i]=p;
            if(!p||p->vt->Add(p,partes[i])!=1){ok=false;break;}
        }
        if(vetores[0]==vetores[1]){
            if(este->operador==0&&vetores[0])ok=false;
        }else if((este->operador&~1)==2){uvria_NISError_Print(2,"Invalid type");ok=false;}
        if(ok)return true;
    }
    este->partes[0]=NULL;este->partes[1]=NULL;
    return false;
}
