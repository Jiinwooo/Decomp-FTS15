/* Conversão de ordem de bytes descrita pelo formato da estrutura. */
#include "uvria_fts15_tipos.h"

static uint8_t *inverte_blocos_2(uint8_t *dados,int total,int largura)
{
    for(int i=0;i<total;i++) {
        for(int j=0;j<largura/2;j++) {
            uint8_t a=dados[j];
            dados[j]=dados[largura-1-j];
            dados[largura-1-j]=a;
        }
        dados+=largura;
    }
    return dados;
}

/* _Z18EndianSwitchWorkerPvS_PKciPS1_ @003aacb0
 * A original devolve o ponteiro corrente em r0, inclusive na recursão.
*/
uint8_t *uvria_EndianSwitchWorker(uint8_t *dados,void *reserva,const char *formato,int repeticoes,const char **resto)
{
    for(int r=0;r<repeticoes;r++) {
        const char *p=formato;
        while (*p && *p!=')') {
            int n=1;
            if (*p>='0' && *p<='9') {
                n=0;
                do {
                    n=(int32_t)((uint32_t)n*10+(uint8_t)*p-'0');
                    p++;
                } while (*p>='0' && *p<='9');
            }
            switch(*p) {
                case '(':
                    dados=uvria_EndianSwitchWorker(dados,reserva,p+1,n,&p);
                    continue;
                case 'c': case 'p':
                    dados+=n; break;
                case 'd': case 'q':
                    dados=inverte_blocos_2(dados,n,8); break;
                case 'f': case 'i': case 'n':
                    dados=inverte_blocos_2(dados,n,4); break;
                case 's':
                    dados=inverte_blocos_2(dados,n,2); break;
            }
            p++;
        }
        if (*p==')' && r==repeticoes-1) {
            if (resto) *resto=p+1;
            return dados;
        }
    }
    if (resto) *resto=formato;
    return dados;
}
