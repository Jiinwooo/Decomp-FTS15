/* Decodificação incremental Base64 do motor. */
#include "uvria_fts15_tipos.h"
typedef struct {
    int32_t passo;
    uint8_t parcial;
    uint8_t desconhecido_5[3];
} uvria_Base64DecodeState_2;
UVRIA_LAYOUT32(uvria_Base64DecodeState_2,parcial,4);
UVRIA_TAMANHO32(uvria_Base64DecodeState_2,8);
static uint8_t digito_base64(uint8_t c)
{
    if(c>='A'&&c<='Z')return c-'A';
    if(c>='a'&&c<='z')return c-'a'+26;
    if(c>='0'&&c<='9')return c-'0'+52;
    if(c=='+')return 62;
    if(c=='/')return 63;
    if(c=='=')return 254;
    /* Defeito original: o índice após 'z' lê o primeiro byte da tabela vizinha. */
    if(c=='{')return 65;
    return 255;
}
/* _Z19base64_decode_blockPKciPcP18base64_decodestate @003c55fc
 * Defeitos originais: caracteres fora do alfabeto também avançam o passo; ao encerrar quartetos lê o byte corrente da saída como estado parcial.
*/
int uvria_base64_decode_block(const char *entrada,int tamanho,char *saida,uvria_Base64DecodeState_2 *estado)
{
    uint8_t parcial=estado->parcial;
    saida[0]=(char)parcial;
    if((uint32_t)estado->passo>3)return 0;
    int n=0,passo=estado->passo;
    for(int i=0;i<tamanho;i++){
        uint8_t v=digito_base64((uint8_t)entrada[i]);
        switch(passo){
        case 0:
            parcial=(uint8_t)(v<<2);
            saida[n]=(char)parcial;
            break;
        case 1:
            saida[n++]=(char)(parcial|((v>>4)&3));
            parcial=(uint8_t)(v<<4);
            saida[n]=(char)parcial;
            break;
        case 2:
            saida[n++]=(char)(parcial|((v>>2)&15));
            parcial=(uint8_t)(v<<6);
            saida[n]=(char)parcial;
            break;
        case 3:
            saida[n++]=(char)(parcial|(v&63));
            break;
        }
        passo=(passo+1)&3;
    }
    estado->passo=passo;
    estado->parcial=(uint8_t)saida[n];
    return n;
}
