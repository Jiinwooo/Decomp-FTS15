/* Memória, ordenação e capacidade das seções de torcida. */
#include "uvria_pontos.h"
typedef struct {
    uint8_t desconhecido_00[0x18];uvria_CXGSVector32 centro,deslocamento;
    uint8_t desconhecido_30[4];float altura;
    uint8_t desconhecido_38[0x24 + UVRIA_PONTEIROS(1)];float distancia;
    uint8_t desconhecido_60[16];int32_t colunas,linhas,ocupacao;
    uint8_t desconhecido_7c[0x18 + UVRIA_PONTEIROS(1)];
} uvria_SecaoCrowd_2;
UVRIA_TAMANHO32(uvria_SecaoCrowd_2,0x94);
UVRIA_LAYOUT_FIXO(uvria_SecaoCrowd_2,altura,0x34);
UVRIA_LAYOUT32(uvria_SecaoCrowd_2,distancia,0x5c);
UVRIA_LAYOUT32(uvria_SecaoCrowd_2,colunas,0x70);
typedef struct { uint32_t tamanho,total;uvria_SecaoCrowd_2 itens[]; } uvria_ListaSecoes_2;
typedef struct {
    uint8_t desconhecido_00[0x3c];uvria_SecaoCrowd_2 *secoes;int32_t total;
    void *dados;int32_t capacidade;void *malhaA,*malhaB;
    uint8_t desconhecido_54[8];void *malhaC;uint8_t desconhecido_60[16];
} uvria_CrowdStandSecao_2;
UVRIA_TAMANHO32(uvria_CrowdStandSecao_2,0x70);
UVRIA_LAYOUT32(uvria_CrowdStandSecao_2,secoes,0x3c);
typedef struct { uint32_t tipo;char nome[32];uint8_t restante[48]; } uvria_DescStand_2;
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_ZN12CXGSMatrix3213s_matIdentityE) extern const uvria_CXGSMatrix32 uvria_matriz_identidade;
UVRIA_JOGO(_ZN14CGfxCrowdStand8AddModelEP9CXGSModel12CXGSMatrix32PK20TEnvModelDescription) extern void uvria_CGfxCrowdStand_AddModel(uvria_CrowdStandSecao_2 *,void *,uvria_CXGSMatrix32,const uvria_DescStand_2 *desc);
/* _ZN14CGfxCrowdStand14SetNumSectionsEi @00162360 : defeito da original: se total=0, mantém o valor do ponteiro antigo após liberar. Complemento nativo confirma cabeçalho de 8 bytes, elementos 148 bytes e limpeza completa em três seções.
 * O vetor inclui o cabeçalho e cada seção cresce dois ponteiros em ARM64.
*/
void uvria_CGfxCrowdStand_SetNumSections(uvria_CrowdStandSecao_2 *este,int total)
{
    este->total=total;
    if(este->secoes)uvria_apaga_vetor(UVRIA_DONO_DE(este->secoes,uvria_ListaSecoes_2,itens));
    if(este->total!=0){
        uint64_t bytes=(uint64_t)(uint32_t)total*sizeof(uvria_SecaoCrowd_2)+sizeof(uvria_ListaSecoes_2);
        uvria_ListaSecoes_2 *v=uvria_novo_vetor(bytes>UINT32_MAX?UINT32_MAX:(uint32_t)bytes,0,0);
        v->tamanho=sizeof(uvria_SecaoCrowd_2);v->total=(uint32_t)total;
        este->secoes=v->itens;
    }
    if(este->secoes&&este->total)memset(este->secoes,0,(size_t)este->total*sizeof *este->secoes);
}


int uvria_CGfxCrowdStand_GetStandCapacity(uvria_CrowdStandSecao_2 *este,void *modelo,const uvria_DescStand_2 *desc)
{
    uvria_CGfxCrowdStand_AddModel(este,modelo,uvria_matriz_identidade,desc);
    return este->capacidade;
}

UVRIA_JOGO(_Z19CrowdSectionComparePKvS0_) extern int uvria_CrowdSectionCompare(const uvria_SecaoCrowd_2 *,const uvria_SecaoCrowd_2 *);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_SecaoCrowd_2 *,size_t,size_t,int (*)(const uvria_SecaoCrowd_2 *,const uvria_SecaoCrowd_2 *));
/* _ZN14CGfxCrowdStand12SortSectionsEv @0016287c
*/
void uvria_CGfxCrowdStand_SortSections(uvria_CrowdStandSecao_2 *este)
{
    for(int i=0;i<este->total;){
        uvria_SecaoCrowd_2 *s=&este->secoes[i];
        if(!s->linhas||!s->colunas){
            memmove(s,s+1,(size_t)(este->total-i-1)*sizeof *s);
            --este->total;
        }else ++i;
    }
    for(int i=0;i<este->total;i++){
        uvria_SecaoCrowd_2 *s=&este->secoes[i];
        float x=s->centro.x+s->deslocamento.x,y=s->centro.y+s->deslocamento.y,z=s->centro.z+s->deslocamento.z;
        s->distancia=sqrtf(x*x+y*y+z*z);
    }
    if(este->total>=0)uvria_qsort(este->secoes,(size_t)este->total,sizeof *este->secoes,uvria_CrowdSectionCompare);
}
