/* Identificadores internos de recursos: os caminhos não diferenciam caixa ou separador. */
#include "uvria_fts15_tipos.h"
static void mistura(uint32_t *pa,uint32_t *pb,uint32_t *pc)
{
    uint32_t a=*pa,b=*pb,c=*pc;
    a=(a-b-c)^(c>>13);b=(b-c-a)^(a<<8);c=(c-a-b)^(b>>13);
    a=(a-b-c)^(c>>12);b=(b-c-a)^(a<<16);c=(c-a-b)^(b>>5);
    a=(a-b-c)^(c>>3);b=(b-c-a)^(a<<10);c=(c-a-b)^(b>>15);
    *pa=a;*pb=b;*pc=c;
}
static uint32_t palavra_le(const uint8_t *d)
{ return (uint32_t)d[0]|(uint32_t)d[1]<<8|(uint32_t)d[2]<<16|(uint32_t)d[3]<<24; }
uint32_t uvria_XGSHash_conteudo(const uint8_t *dados,unsigned n);

/* _Z7XGSHashPKc @003b185c
 * A única saída não coberta no ARM é a falha do canário: caminho válido não a alcança.
*/
uint32_t uvria_XGSHash(const char *caminho)
{
    if(*caminho=='/' || *caminho=='\\')++caminho;
    uint8_t normalizado[4100];unsigned n=0;
    while(*caminho){
        uint8_t c=(uint8_t)*caminho++;
        if(n==sizeof normalizado-1)return 1;
        normalizado[n++]=c>='a' && c<='z'?c-('a'-'A'):c=='\\'?'/':c;
    }
    normalizado[n]=0;
    uint32_t id=uvria_XGSHash_conteudo(normalizado,n);return id?id:1;
}

/* _Z7XGSHashPKvi @003b1bcc
*/
uint32_t uvria_XGSHash_dados(const void *dados,int n)
{
    uint32_t id=uvria_XGSHash_conteudo(dados,(unsigned)n);return id?id:1;
}

/* FUN_003c1940 @003b1940
*/
uint32_t uvria_XGSHash_conteudo(const uint8_t *dados,unsigned n)
{
    uint32_t a=0x9e3779b9u,b=a,c=0x04c11db7u;unsigned resta=n;
    while(resta>=12){
        a+=palavra_le(dados);b+=palavra_le(dados+4);c+=palavra_le(dados+8);
        mistura(&a,&b,&c);dados+=12;resta-=12;
    }
    c+=n;
    for(unsigned i=0;i<resta;i++){
        if(i<4)a+=(uint32_t)dados[i]<<(8*i);
        else if(i<8)b+=(uint32_t)dados[i]<<(8*(i-4));
        else c+=(uint32_t)dados[i]<<(8*(i-7));
    }
    mistura(&a,&b,&c);return c;
}
