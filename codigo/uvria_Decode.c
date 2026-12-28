/* Separa a carga do patch em blocos inteiros e, se necessário, uma cauda. */
#include "uvria_CXGSAudio_Patch.h"
UVRIA_JOGO(func_003a3358) extern void uvria_CXGSAudio_Patch_DecodificaBloco(const uvria_PreditoresPatch *,const uint8_t *,int16_t *,int32_t);
UVRIA_JOGO(__divsi3) extern int32_t uvria_divisao_inteira(int32_t,int32_t);
UVRIA_JOGO(__modsi3) extern int32_t uvria_resto_inteiro(int32_t,int32_t);
/* _Z17DecodeADPCMBlocksPsPciP15CXGSAudio_Patch @003a356c
*/
int uvria_DecodeADPCMBlocks(int16_t *saida,const uint8_t *origem,int bytes,const uvria_CXGSAudio_Patch *patch)
{
    if(patch->meta.tipo!=4)return 0;
    uvria_PreditoresPatch cfg;
    int passo=(int)patch->meta.bytes_bloco,amostras=patch->amostras_bloco;
    cfg.canais=patch->meta.canais;cfg.bytes_bloco=passo;cfg.amostras_bloco=amostras;cfg.n_coeficientes=patch->n_coeficientes;
    for(unsigned i=0;i<cfg.n_coeficientes;i++)cfg.coef[i]=patch->coef[i];
    int completos=uvria_divisao_inteira(bytes,passo),sobra=uvria_resto_inteiro(bytes,passo);
    int total=completos*amostras+sobra*2,restam=total,n=amostras;
    while(restam>0){uvria_CXGSAudio_Patch_DecodificaBloco(&cfg,origem,saida,n);restam-=n;
        n=uvria_divisao_inteira(restam,amostras)?amostras:uvria_resto_inteiro(restam,amostras);
        origem+=passo;saida+=amostras;}
    return 2*total;
}
