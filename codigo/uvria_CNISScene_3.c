/* Seleção de participantes para as cenas. */
#include "uvria_CNISScene.h"
typedef struct {uint8_t d0[0x2d],numero,trava;} uvria_JogadorCena_3;
typedef struct {uint16_t selecao;int16_t numero;} uvria_TSeqPlayerData_3;
typedef struct {uint8_t d0[0x4f],altura,d50[0x24];} uvria_FichaCena_3;
UVRIA_TAMANHO_FIXO(uvria_FichaCena_3,0x74);
typedef struct {uvria_JogadorCena_3 *arbitros[3],*times[2][11],*auxiliares[2],*suplentes[2][4];} uvria_InscritosCena_3;
typedef struct {
    uint8_t d0[8];uvria_InscritosCena_3 inscritos;uvria_FichaCena_3 fichas[2][32];
    uint8_t d1d94[0x1e7c-0x1d94];int distancias[25*25],primeiro_id_time;
} uvria_TGameCena_3;
UVRIA_LAYOUT32(uvria_TGameCena_3,fichas,0x94);
UVRIA_LAYOUT32(uvria_TGameCena_3,distancias,0x1e7c);
typedef struct {uvria_JogadorCena_3 *lista[33];} uvria_AtoresCena_3;
typedef struct {
    uvria_CNISAct *ato;int d4;int16_t inicio,duracao;uint8_t total,principais,dE[2];
    uvria_TSeqPlayerData_3 *sequencias;void *acoes[33];uvria_AtoresCena_3 *atores;
    void *cam,*cam_ini;uint8_t dA4[4];uint32_t reserva_area[2],reserva_outros[2];
} uvria_CNISScene_3;
UVRIA_LAYOUT32(uvria_CNISScene_3,atores,0x98);
UVRIA_LAYOUT32(uvria_CNISScene_3,reserva_area,0xa8);
UVRIA_JOGO(tGame) extern uvria_TGameCena_3 uvria_tGame;
UVRIA_JOGO(_ZNK7CNISAct14GetTriggerTeamEi) extern unsigned uvria_CNISAct_GetTriggerTeam(const uvria_CNISAct *ato,int adversario);
UVRIA_JOGO(_Z11XSYS_Randomi) extern int uvria_XSYS_Random(int limite);
static unsigned time_cena_3(const uvria_CNISScene_3 *este,unsigned seletor){
    switch(seletor){
    case 0:return uvria_CNISAct_GetTriggerTeam(este->ato,0);
    case 1:return 1u-uvria_CNISAct_GetTriggerTeam(este->ato,0);
    case 2:return 2;
    case 3:return 0;
    case 4:return 1;
    default:return (unsigned)-1;
    }
}
static uvria_JogadorCena_3 *jogador_cena_3(unsigned time,unsigned numero){
    if(time==2&&numero<3)return uvria_tGame.inscritos.arbitros[numero];
    if(time>1||numero>14)return NULL;
    if(numero<11)return uvria_tGame.inscritos.times[time][numero];
    return uvria_tGame.inscritos.suplentes[time][numero-11];
}
static uint32_t desl_3(uint32_t v,unsigned n){n&=255;return n<32?v<<n:0;}
static uint32_t direita_3(uint32_t v,unsigned n){n&=255;return n<32?v>>n:0;}
static uint32_t mascara_alta_3(unsigned n){return (int)(n-32)>=0?desl_3(1,n-32):direita_3(1,32-n);}
static bool reservado_3(const uvria_CNISScene_3 *este,unsigned n){
    return (este->reserva_outros[0]&desl_3(1,n))||(este->reserva_outros[1]&mascara_alta_3(n));
}
static void coloca_cena_3(uvria_CNISScene_3 *este,int pos,uvria_JogadorCena_3 *j,unsigned indice){
    if(!j)return;
    for(int k=0;k<pos;k++)if(este->atores->lista[k]==j)return;
    este->atores->lista[pos]=j;
    if(j->numero>10)j->trava=0;
    uint32_t baixa=desl_3(1,indice),alta=mascara_alta_3(indice);
    este->reserva_area[0]|=baixa;este->reserva_area[1]|=alta;
    este->reserva_outros[0]|=baixa;este->reserva_outros[1]|=alta;
}
static void aleatorio_cena_3(uvria_CNISScene_3 *este,int pos,unsigned time,bool requer_positivo){
    int limite=time==2?3:11,quantidade=0;
    for(int n=0;n<limite;n++)
        if(time!=2&&n&&!reservado_3(este,time*15+n))quantidade+=uvria_tGame.inscritos.times[time][n]->trava^1;
    if(requer_positivo?quantidade<=0:quantidade==0)return;
    int alvo=uvria_XSYS_Random(quantidade)+1,contagem=0;
    /* Defeito preservado: também compara a contagem no ramo reservado. */
    for(int n=0;n<limite;n++){
        unsigned i=time*15+n;
        if(!reservado_3(este,i)){
            if(time==2||!n||uvria_tGame.inscritos.times[time][n]->trava)continue;
            ++contagem;
        }
        if(contagem==alvo){coloca_cena_3(este,pos,jogador_cena_3(time,n),i);break;}
    }
}
/* _ZN9CNISScene16SetRandomPlayersEv @002e21e0
 * Mutante do limite: o número de livres é soma não negativa de bytes XOR 1;
 * rejeitar zero ou não-positivo é igual para estes contadores.
 * Cobertura parcial: 2e244c..2e2460 requer time 2, cuja contagem fica sempre 0;
 * 2e2490..2e24a4 requer número acima de 10, mas para time 0/1 o laço termina em 10.
*/
void uvria_CNISScene_SetRandomPlayers(uvria_CNISScene_3 *este){
    for(int i=0;i<este->principais;i++)
        if(!este->atores->lista[i]&&(este->sequencias[i].selecao&0x7e0)==0x80)
            aleatorio_cena_3(este,i,time_cena_3(este,este->sequencias[i].selecao&31),false);
}
typedef struct {uint16_t indice,d2;int valor;} uvria_CandidatoCena_3;
typedef struct {uvria_CandidatoCena_3 itens[15];} uvria_CandidatosCena_3;
UVRIA_TAMANHO_FIXO(uvria_CandidatoCena_3,8);
UVRIA_JOGO(qsort) extern void uvria_qsort(uvria_CandidatosCena_3 *lista,size_t total,size_t tamanho,int (*comparador)(const void *,const void *));
UVRIA_JOGO(_ZN9CNISScene13QSortDistanceEPKvS1_) extern int uvria_CNISScene_QSortDistance(const void *a,const void *b);
UVRIA_JOGO(_ZN9CNISScene18QSortSimilarHeightEPKvS1_) extern int uvria_CNISScene_QSortSimilarHeight(const void *a,const void *b);
UVRIA_JOGO(_ZNK9CNISScene9GetPlayerEPKNS_14TSeqPlayerDataERiS3_) extern bool uvria_CNISScene_GetPlayer(const uvria_CNISScene_3 *este,const uvria_TSeqPlayerData_3 *dados,int *time,int *numero);
static int conta_candidatos_3(const uvria_CNISScene_3 *este,unsigned time,int limite){
    int total=0;
    for(int i=0;i<limite;i++)
        if(time!=2&&!reservado_3(este,time*15+i))total+=uvria_tGame.inscritos.times[time][i]->trava^1;
    return total;
}
static int candidato_cena_3(const uvria_CNISScene_3 *este,unsigned time,int limite,int ordem){
    int contagem=0;
    for(int n=0;n<limite;n++){
        if(!reservado_3(este,time*15+n)){
            if(time==2||uvria_tGame.inscritos.times[time][n]->trava)continue;
            ++contagem;
        }
        if(contagem==ordem+1)return n;
    }
    return -1;
}
/* _ZN9CNISScene17SetClosestPlayersEv @002e1d88
 * Defeito: conta com XOR do byte de trava; o comparador original de distância só retorna 0/1.
 * Mutantes do índice 625: ele coincide fisicamente com o inteiro seguinte ao
 * vetor; os demais índices válidos são os mesmos. sizeof(itens[0/1]) é 8.
 * Aumentar times[2] ou permitir índice 15 não muda saída válida, pois jogador_cena
 * rejeita 15. No primeiro teste o seletor 2 é excluído; alterar essa guarda ou
 * mascarar com 32 só muda seletores que não são membros válidos de quer[2].
 * 2e1fe0 só ocorre se a quantidade de candidatos não corresponder à lista de livres;
 * para trava booleana 0/1 todos os candidatos contados são encontrados.
*/
void uvria_CNISScene_SetClosestPlayers(uvria_CNISScene_3 *este){
    unsigned gatilho=uvria_CNISAct_GetTriggerTeam(este->ato,0);
    unsigned times[2]={gatilho,1-gatilho};
    unsigned jogador=este->ato->grupos[0].primeiro;
    uint8_t quer[2]={0,0};
    for(int i=0;i<este->principais;i++){
        if(!este->atores->lista[i]){
            unsigned s=este->sequencias[i].selecao;
            if((s&0x7e0)==0xa0&&(s&31)!=2)quer[s&31]=1;
        }
    }
    for(unsigned time=0;time<2;time++){
        uvria_CandidatosCena_3 lista;memset(&lista,0xff,sizeof(lista));
        if(!quer[times[time]])continue;
        int total=conta_candidatos_3(este,time,11);
        for(int i=0;i<total;i++){
            int n=candidato_cena_3(este,time,11,i);
            lista.itens[i].indice=(uint16_t)n;
            unsigned distancia=(jogador+gatilho*15)*25+time*15+n;
            /* O índice linear pode alcançar o primeiro inteiro que sucede a matriz. */
            lista.itens[i].valor=distancia==25*25?uvria_tGame.primeiro_id_time:uvria_tGame.distancias[distancia];
        }
        uvria_qsort(&lista,(size_t)total,sizeof(lista.itens[0]),uvria_CNISScene_QSortDistance);
        for(int i=0;i<este->principais;i++){
            if(este->atores->lista[i])continue;
            unsigned s=este->sequencias[i].selecao;
            if((s&0x7e0)!=0xa0||times[s&31]!=time)continue;
            int n=este->sequencias[i].numero;
            if(n>=total)continue;
            unsigned indice=lista.itens[n].indice;
            if(indice<15)coloca_cena_3(este,i,jogador_cena_3(time,indice),time*15+indice);
        }
    }
}
/* _ZN9CNISScene23SetSimilarHeightPlayersEv @002e15d0
 * Mutantes equivalentes: abs(0) não altera o sinal; sizeof(itens[0/1]) é 8;
 * trocar o limite 3 quando time 2 não muda a contagem, sempre zero para oficiais.
 * Cobertura parcial: 2e1730/34 é o seletor 2, excluído antes do switch.
 * 2e18b0 requer contagem de livres incompatível com trava booleana (ver Closest).
 * 2e1950..2e1964 exige time 2 e candidato 0..2; para time 2 a contagem é zero
 * e o primeiro candidato permanece 0xffff, inclusive depois de qsort vazio.
*/
void uvria_CNISScene_SetSimilarHeightPlayers(uvria_CNISScene_3 *este){
    uvria_CNISAct_GetTriggerTeam(este->ato,0);
    for(int i=0;i<este->principais;i++){
        if(este->atores->lista[i])continue;
        uvria_CandidatosCena_3 lista;memset(&lista,0xff,sizeof(lista));
        unsigned s=este->sequencias[i].selecao;
        if((s&0x7e0)!=0x40||(s&31)==2)continue;
        unsigned time=time_cena_3(este,s&31);
        int t,n;
        if(!uvria_CNISScene_GetPlayer(este,&este->sequencias[este->sequencias[i].numero],&t,&n))continue;
        int altura=uvria_tGame.fichas[t][n].altura,limite=time==2?3:11;
        int total=conta_candidatos_3(este,time,limite);
        for(int k=0;k<total;k++){
            int j=candidato_cena_3(este,time,limite,k);
            lista.itens[k].indice=(uint16_t)j;
            if(j==0)lista.itens[k].valor=100;
            else{
                int diferenca=(int)uvria_tGame.fichas[time][j].altura-altura;
                lista.itens[k].valor=diferenca<0?-diferenca:diferenca;
            }
        }
        uvria_qsort(&lista,(size_t)total,sizeof(lista.itens[0]),uvria_CNISScene_QSortSimilarHeight);
        unsigned indice=lista.itens[0].indice;
        coloca_cena_3(este,i,jogador_cena_3(time,indice),time*15+indice);
    }
}
/* _ZN9CNISScene14SetUserPlayersEv @002e27f4
 * Defeito: o contador de tentativas é também o parâmetro de saída de GetPlayer;
 * a original atualiza a sequência mesmo se não encontra jogador.
 * Mutantes equivalentes: 0x34 não contém o bit 6, e a contagem feita por XOR
 * de bytes nunca é negativa (<=0 e ==0 dão a mesma saída).
 * Cobertura parcial: 2e2d0c..2e2d20 requer time 2, que rende zero candidatos;
 * 2e2d50..2e2d64 requer número maior que 10 no laço que termina em 10.
*/
void uvria_CNISScene_SetUserPlayers(uvria_CNISScene_3 *este){
    for(int i=0;i<este->principais;i++){
        uvria_TSeqPlayerData_3 *dados=&este->sequencias[i];
        int time=-100,numero=-100;
        if(uvria_CNISScene_GetPlayer(este,dados,&time,&numero)){
            coloca_cena_3(este,i,jogador_cena_3((unsigned)time,(unsigned)numero),(unsigned)time*15+numero);
        }else{
            unsigned tipo=(dados->selecao&0x7ff)>>5;
            if(tipo>=4||tipo==2)continue;
            int tentativa=10;
            do{
                dados->numero=(int16_t)tentativa;
                if(uvria_CNISScene_GetPlayer(este,dados,&time,&tentativa)){
                    coloca_cena_3(este,i,jogador_cena_3((unsigned)time,(unsigned)tentativa),(unsigned)time*15+tentativa);
                    break;
                }
            }while(tentativa-- > 0);
        }
    }
    for(int i=0;i<este->principais;i++){
        if(este->atores->lista[i])continue;
        unsigned s=este->sequencias[i].selecao,tipo=(s&0x7ff)>>5;
        if(tipo<=5&&(UINT32_C(0x34)&(1u<<tipo)))continue;
        aleatorio_cena_3(este,i,time_cena_3(este,s&31),true);
    }
}
