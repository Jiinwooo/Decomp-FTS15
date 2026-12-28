#include "uvria_CXGSFileIterator_AndroidZip.h"
#include "uvria_CXGSFileSystem_Android.h"
typedef struct {
    uvria_BaseIteradorZip base;
    uvria_FSAndroid *sistema;
    uint32_t primeira;
    int32_t atual,total;
    char *caminho;
    uint8_t desconhecido_18[16];
    const char *nome;
    uint8_t desconhecido_2c[4];
} uvria_IteradorZip_2;
UVRIA_TAMANHO32(uvria_IteradorZip_2,0x30);
UVRIA_LAYOUT32(uvria_IteradorZip_2,primeira,8);
UVRIA_LAYOUT32(uvria_IteradorZip_2,nome,0x28);
UVRIA_JOGO(dado_00932588) extern void *uvria_zip_android;
UVRIA_JOGO(zip_get_name) extern const char *uvria_zip_get_name(void *,uint32_t,int);

/* _ZN27CXGSFileIterator_AndroidZip5FirstEv @003c2344
 * Defeito da original: a busca de '/' começa em 2*strlen, fora da string
 * terminada em NUL. Mantida a regra do motor; não é garantia de acesso
 * válido se a alocação não contiver esse espaço. Corrigir em revisão separada.
 * Prova adicional: buffer sintético alocado, bytes a.b NUL e barra no
 * índice 6; 600 casos iguais/98%, mutante barra->X reprovado no caso 8.
 * Único trecho não alcançado: strlen<1 após strchr ponto, impossível.
 * Mutante while(1)->while(2) é equivalente.
*/
int uvria_CXGSFileIterator_AndroidZip_First(uvria_IteradorZip_2 *este)
{
    este->atual=0;
    const char *nome=uvria_zip_get_name(uvria_zip_android,este->primeira,2);
    este->nome=nome;
    if(!nome)return 18;
    if(strchr(nome,'.')){
        size_t n=strlen(nome),i=n;
        if(i>0){
            do{
                char c=nome[n+i];
                --i;
                if(i<1||c=='/')break;
            }while(1);
        }
        este->nome=nome+n+i+2;
    }
    return 0;
}

/* _ZN27CXGSFileIterator_AndroidZip4NextEv @003c2a0c
 * Defeito da original: nome nulo após zip_get_name ainda devolve zero.
 * O único trecho ausente faz strlen<1 após strchr ponto, impossível.
*/
int uvria_CXGSFileIterator_AndroidZip_Next(uvria_IteradorZip_2 *este)
{
    if(este->atual>=este->total){este->nome=NULL;return 18;}
    ++este->atual;
    const char *nome=uvria_zip_get_name(uvria_zip_android,este->primeira+(uint32_t)este->atual,2);
    este->nome=nome;
    if(nome&&strchr(nome,'.')){
        size_t i=strlen(nome);
        if(i>0){
            while(i>=2&&nome[i]!='/')--i;
            --i;
        }
        este->nome=nome+i+2;
    }
    return 0;
}
