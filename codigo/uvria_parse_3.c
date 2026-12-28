/* Especificador de formato nas duas codificações do jogo. */
#include "uvria_fts15_tipos.h"
typedef struct {char formato[32];int tipo,modificador;uint8_t espaco,sinal,esquerda,alternativo,zero,d2d[3];int largura,precisao;} uvria_TPrintfSpec_3;
UVRIA_TAMANHO_FIXO(uvria_TPrintfSpec_3,0x38);
static unsigned uvria_le_especificador(const void *s,bool larga,int p){return larga?((const uvria_letra *)s)[p]:((const unsigned char *)s)[p];}
static int uvria_tipo_especificador(unsigned c){
    switch(c){case 'X':case 'd':case 'i':case 'o':case 'u':case 'x':return 0;
    case 'C':return 1;case 'c':return 2;case 'A':case 'E':case 'G':case 'a':case 'e':case 'f':case 'g':return 3;
    case 'S':return 5;case 's':return 6;case 'p':return 7;case '%':return 8;case 'n':return 10;default:return 9;}
}
static bool uvria_bandeira_especificador(uvria_TPrintfSpec_3 *e,unsigned c){
    switch(c){case ' ':e->espaco=1;break;case '+':e->sinal=1;break;case '-':e->esquerda=1;break;case '#':e->alternativo=0;break;case '0':e->zero=1;break;default:return false;}return true;
}
static int uvria_parse_especificador(const void *s,bool larga,uvria_TPrintfSpec_3 *e){
    e->tipo=9;e->modificador=0;e->espaco=e->sinal=e->esquerda=e->alternativo=e->zero=0;e->largura=e->precisao=-1;e->formato[0]='%';
    int p=0,n=0,d=1;unsigned c=uvria_le_especificador(s, larga,p);
    /* Defeito da original: copia todas as bandeiras e dígitos para o buffer fixo sem conferir capacidade; se a cadeia termina nesses campos o último caractere copiado não entra no contador. Os modificadores l/ll também não entram. */
    while(uvria_bandeira_especificador(e,c)){e->formato[d++]=(char)c;c=uvria_le_especificador(s,larga,++p);if(!c)break;n++;}
    while(c-'0'<=9u){e->formato[d++]=(char)c;c=uvria_le_especificador(s,larga,++p);if(!c)break;n++;}
    if(c=='.'){e->formato[d++]='.';n++;c=uvria_le_especificador(s,larga,++p);
      while(c-'0'<=9u){e->formato[d++]=(char)c;c=uvria_le_especificador(s,larga,++p);if(!c)break;n++;}}
    if(c=='l'){e->formato[d++]='l';e->modificador=1;c=uvria_le_especificador(s,larga,++p);
      if(c=='l'){e->formato[d++]='l';e->modificador=2;c=uvria_le_especificador(s,larga,++p);}}
    e->formato[d++]=(char)c;e->tipo=uvria_tipo_especificador(c);e->formato[d]=0;return n+1;
}
/* _Z10parse_specPKwP11TPrintfSpec @003b81fc
 * Cobertura 99%: 0x3b8300 e 0x3b8378 só entram se o contador incrementado de dígitos voltar a zero por volta de 2^32; a área local de 32 bytes é ultrapassada muito antes. Não há como alcançá-las dentro da estrutura original.
*/
int uvria_parse_spec_w(const uvria_letra *formato,uvria_TPrintfSpec_3 *e){return uvria_parse_especificador(formato,true,e);}
/* _Z10parse_specPKcP11TPrintfSpec @003b7e58
 * Cobertura 97%: 0x3b7f60..0x3b7f6c e 0x3b7fe8 são as mesmas saídas por estouro do contador de dígitos; a área original de formato tem 32 bytes.
*/
int uvria_parse_spec_c(const char *formato,uvria_TPrintfSpec_3 *e){return uvria_parse_especificador(formato,false,e);}
