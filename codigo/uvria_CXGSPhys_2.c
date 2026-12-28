/* Objetos de física, listas de partículas e células espaciais. */
#include "uvria_CXGSPhys.h"
typedef struct {
    int32_t *indices;
    uint32_t total,capacidade;
} uvria_CelulaFisica_2;
/* Layout confirmado pelo corpo RigidBody neste lote: passo é float,
 * modelo e ponteiros de malha pertencem ao hull. */
typedef struct {
    uint8_t desconhecido_0[0x2c];
    float raio;
    void *vertices,*arestas,*triangulos,*esferas,*modelo;
    char nome[32];
    uvria_CXGSVector32 posicao;
    uvria_CXGSVector32 eixos[3];
    uint8_t desconhecido_94[12];
    void *malhas[6];
    uint8_t desconhecido_b8[0x20];
    void *vertices_mundo,*triangulos_mundo,*esferas_mundo;
    uint8_t desconhecido_e4[0x24];
} uvria_HullCorpoFisica_2;
typedef struct {
    uvria_CXGSVector32 posicao;
    float q[4];
    uvria_CXGSVector32 velocidade,angular,gravidade;
    float desconhecido_40[4];
    float inercia,massa,arrasto,desconhecido_5c,passo;
    uvria_CXGSVector32 deslocamento_modelo;
    uvria_HullCorpoFisica_2 hull;
    uint8_t dorme,renderiza,desconhecido_17a,limita,desconhecido_17c,desconhecido_17d[3];
    uvria_CXGSVector32 escala;
    float desconhecido_18c[12];
    uvria_CXGSVector32 deslocamento_colisao;
    float coef_angular1,coef_angular2,coef_angular3;
    int32_t material;
    uint8_t desconhecido_1d8,pede_precalc,desconhecido_1da[2];
    float inv_massa;
    uvria_CXGSVector32 gravidade_passo;
    float inv_inercia,coef_passo1,coef_passo2,arrasto_passo,limite_passo,limite2;
    uvria_CXGSVector32 impulso;
    float desconhecido_210[3];
    uvria_CXGSVector32 impulso_extra;
    float desconhecido_228,distancia_choque,distancia_parede,desconhecido_234;
    uint8_t desconhecido_238,desconhecido_239[3];
    uvria_CelulaFisica_2 *celula;
    uint32_t desconhecido_240; uintptr_t desconhecido_244, desconhecido_248, desconhecido_24c, desconhecido_250;
} uvria_CorpoFisica_2;
typedef struct {
    uvria_CXGSVector32 posicao,velocidade,gravidade;
    uint8_t desconhecido_24[0xc];
    void *corpo;
    float massa,arrasto,passo,raio;
    uint32_t material;
    uint8_t desconhecido_48,fixa,especial,desconhecido_4b,desconhecido_4c[3];
    float gravidade_passo[3],arrasto_passo,inverso_massa,inverso_passo;
} uvria_ParticulaFisica_2;
typedef struct {uvria_CorpoFisica_2 *item;} uvria_EntradaCorpo_2;
typedef struct {uvria_ParticulaFisica_2 *item;} uvria_EntradaParticula_2;
typedef struct {uvria_Mola *item;} uvria_EntradaMola_2;
typedef struct {uvria_Tecido *item;} uvria_EntradaTecido_2;
typedef struct {uvria_CXGSVector32 posicao; float peso;} uvria_ObservadorFisica_2;
typedef struct {
    uintptr_t desconhecido_0; uint32_t contador1, contador2, contador3;
    float passo;
    uint32_t desconhecido_14,desconhecido_18,desconhecido_1c,desconhecido_20,desconhecido_24;
    uvria_MatFisico *materiais;
    int n_mat;
    uvria_EntradaCorpo_2 *corpos,*corpos_render;
    int n_corpos,n_corpos_render,max_corpos;
    uvria_EntradaParticula_2 *particulas,*particulas_ativas;
    int n_particulas,n_particulas_ativas,max_particulas;
    uvria_EntradaParticula_2 *particulas_especiais;
    int n_particulas_especiais;
    uvria_EntradaMola_2 *molas,*molas_ativas;
    int n_molas,n_molas_ativas,max_molas;
    uvria_EntradaTecido_2 *tecidos,*tecidos_render;
    int n_tecidos,n_tecidos_render,max_tecidos;
    uvria_ObservadorFisica_2 observadores[8];
    int n_observadores;
    uvria_CelulaFisica_2 celulas[8];
    float escala;
} uvria_Phys_2;
typedef struct {uvria_CXGSVector32 centro; float raio,raio2;} uvria_EsferaFisica_2;
typedef struct {
    uvria_CXGSVector32 posicao;
    float massa,raio,arrasto;
    unsigned material;
    uint8_t fixa,especial,reusar,desconhecido_1f;
    uvria_CXGSVector32 velocidade,gravidade;
} uvria_ParamsParticula_2;
UVRIA_LAYOUT32(uvria_Phys_2,particulas,0x44);
UVRIA_LAYOUT32(uvria_Phys_2,molas,0x60);
UVRIA_LAYOUT32(uvria_Phys_2,observadores,0x88);
UVRIA_LAYOUT32(uvria_Phys_2,n_observadores,0x108);
UVRIA_LAYOUT32(uvria_Phys_2,celulas,0x10c);
UVRIA_LAYOUT32(uvria_Phys_2,escala,0x16c);
UVRIA_TAMANHO32(uvria_Phys_2,0x170);
UVRIA_LAYOUT32(uvria_CorpoFisica_2,hull.raio,0x9c);
UVRIA_LAYOUT32(uvria_CorpoFisica_2,passo,0x60);
UVRIA_TAMANHO32(uvria_HullCorpoFisica_2,0x108);
UVRIA_LAYOUT32(uvria_CorpoFisica_2,celula,0x23c);
UVRIA_TAMANHO32(uvria_CorpoFisica_2,0x254);
UVRIA_LAYOUT32(uvria_ParticulaFisica_2,especial,0x4a);
UVRIA_TAMANHO32(uvria_ParticulaFisica_2,0x68);
UVRIA_TAMANHO32(uvria_ParamsParticula_2,0x38);

UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_Znwj13EXGSMemHeapIDi) extern void *uvria_novo(uint32_t,int32_t,int32_t);
UVRIA_JOGO(_ZN7CXGSMem13Free_InternalEPv16EXGSMemAllocMode) extern void uvria_CXGSMem_Free_Internal(void *,int32_t);
UVRIA_JOGO(_ZN7CXGSMem19Reallocate_InternalEPv13EXGSMemHeapIDj) extern void *uvria_CXGSMem_Reallocate_Internal(void *,int,uint32_t);
UVRIA_JOGO(_ZN10CXGSSpringD1Ev) extern uvria_Mola *uvria_CXGSSpring_destroi(uvria_Mola *);
UVRIA_JOGO(_ZN16CXGSPhysParticleD2Ev) extern uvria_ParticulaFisica_2 *uvria_CXGSPhysParticle_destroi(uvria_ParticulaFisica_2 *);
UVRIA_JOGO(_ZN13CXGSRigidBodyD2Ev) extern uvria_CorpoFisica_2 *uvria_CXGSRigidBody_destroi(uvria_CorpoFisica_2 *);
UVRIA_JOGO(_ZN9CXGSClothD2Ev) extern uvria_Tecido *uvria_CXGSCloth_destroi(uvria_Tecido *);
UVRIA_JOGO(_ZN16CXGSPhysParticleC1EfR27CXGSPhysParticle_InitParams) extern uvria_ParticulaFisica_2 *uvria_CXGSPhysParticle_cria(uvria_ParticulaFisica_2 *,float,uvria_ParamsParticula_2 *);
UVRIA_JOGO(_ZN16CXGSPhysParticle7SetMassEf) extern void uvria_CXGSPhysParticle_SetMass(uvria_ParticulaFisica_2 *,float);
UVRIA_JOGO(_ZN16CXGSPhysParticle7SetDragEf) extern void uvria_CXGSPhysParticle_SetDrag(uvria_ParticulaFisica_2 *,float);
UVRIA_JOGO(_ZN13CXGSRigidBodyC2EfP9CXGSModelPKc) extern uvria_CorpoFisica_2 *uvria_CXGSRigidBody_cria(uvria_CorpoFisica_2 *,float,void *,const char *);

static float distancia2(uvria_CXGSVector32 a,uvria_CXGSVector32 b)
{
    float x=a.x-b.x,y=a.y-b.y,z=a.z-b.z;
    return (x*x+y*y)+z*z;
}

/* _ZN8CXGSPhys15GetApparentAreaERK12CXGSSphere32i @0043f7c0
*/
float uvria_CXGSPhys_GetApparentArea(uvria_Phys_2 *este,const uvria_EsferaFisica_2 *esfera,int indice)
{
    if(este->n_observadores<1)return __builtin_inff();
    if(indice!=-1){
        uvria_ObservadorFisica_2 *o=&este->observadores[indice];
        return esfera->raio2*o->peso/distancia2(esfera->centro,o->posicao);
    }
    float maior=0;
    for(int i=0;i<este->n_observadores;i++){
        uvria_ObservadorFisica_2 *o=&este->observadores[i];
        float area=esfera->raio2*o->peso/distancia2(esfera->centro,o->posicao);
        maior=area<maior?maior:area;
    }
    return maior;
}

/* _ZN8CXGSPhys12RemoveSpringEP10CXGSSpring @004403e4
 * Dica de alias aponta as entradas a uma mola válida. Prova complementar
 * de 600 casos, segundo argumento amostrado também nulo sem alias, igual;
 * os destrutores não foram alcançados nela, já cobertos pela prova principal.
*/
void uvria_CXGSPhys_RemoveSpring(uvria_Phys_2 *fisica,uvria_Mola *este)
{
    for(int i=0;i<fisica->n_molas_ativas;i++)if(fisica->molas_ativas[i].item==este){
        fisica->molas_ativas[i]=fisica->molas_ativas[--fisica->n_molas_ativas]; break;
    }
    for(int i=0;i<fisica->n_molas;i++)if(fisica->molas[i].item==este){
        if(este){uvria_CXGSSpring_destroi(este);uvria_apaga(este);}
        fisica->molas[i]=fisica->molas[--fisica->n_molas]; return;
    }
}

/* _ZN8CXGSPhys18RemovePhysParticleEP16CXGSPhysParticle @004400c8
*/
void uvria_CXGSPhys_RemovePhysParticle(uvria_Phys_2 *fisica,uvria_ParticulaFisica_2 *este)
{
    if(este->especial){
        --fisica->n_particulas_especiais;
        for(int i=0;i<fisica->n_particulas_especiais;i++)if(fisica->particulas_especiais[i].item==este){
            fisica->particulas_especiais[i]=fisica->particulas_especiais[fisica->n_particulas_especiais];break;
        }
    }
    for(int i=0;i<fisica->n_particulas_ativas;i++)if(fisica->particulas_ativas[i].item==este){
        fisica->particulas_ativas[i]=fisica->particulas_ativas[--fisica->n_particulas_ativas];break;
    }
    for(int i=0;i<fisica->n_particulas;i++)if(fisica->particulas[i].item==este){
        if(este){uvria_CXGSPhysParticle_destroi(este);uvria_apaga(este);}
        fisica->particulas[i]=fisica->particulas[--fisica->n_particulas];return;
    }
}

/* _ZN8CXGSPhys15AddPhysParticleER27CXGSPhysParticle_InitParams @0043feb8
 * Prova complementar: posições/velocidades/gravidade zero, raio novo 0,
 * raio preexistente 0..0,2; 600 casos/100%, mutante 0,01->0,51
 * reprovado por retorno distinto no caso 8.
*/
uvria_ParticulaFisica_2 *uvria_CXGSPhys_AddPhysParticle(uvria_Phys_2 *este,uvria_ParamsParticula_2 *p)
{
    if(p->reusar)for(int i=0;i<este->n_particulas;i++){
        uvria_ParticulaFisica_2 *q=este->particulas[i].item;
        if(distancia2(q->posicao,p->posicao)<0.0001f &&
           distancia2(q->velocidade,p->velocidade)<0.0001f &&
           __builtin_fabsf(q->raio-p->raio)<0.01f &&
           q->fixa==p->fixa && q->especial==p->especial &&
           distancia2(q->gravidade,p->gravidade)<0.0001f){
            uvria_CXGSPhysParticle_SetMass(q,q->massa+p->massa);
            q=este->particulas[i].item;
            uvria_CXGSPhysParticle_SetDrag(q,q->arrasto+p->arrasto);
            return este->particulas[i].item;
        }
    }
    if(este->n_particulas>=este->max_particulas)return NULL;
    uvria_ParticulaFisica_2 *q=uvria_CXGSPhysParticle_cria(uvria_novo(sizeof *q,0,0),este->passo,p);
    este->particulas_ativas[este->n_particulas_ativas++].item=q;
    este->particulas[este->n_particulas++].item=q;
    if(p->especial)este->particulas_especiais[este->n_particulas_especiais++].item=q;
    return q;
}

static void limpa_celulas(uvria_Phys_2 *este)
{
    for(int i=0;i<8;i++){
        uvria_CelulaFisica_2 *c=&este->celulas[i];
        c->total=c->capacidade=0;
        if(c->indices){uvria_CXGSMem_Free_Internal(c->indices,0);c->indices=NULL;}
    }
}
static unsigned paridade(float v)
{
    int32_t i=v!=v?0:v>=2147483648.0f?INT32_MAX:v<=-2147483648.0f?INT32_MIN:(int32_t)v;
    return ((uint32_t)i+(v<0))&1;
}
static void insere_celula(uvria_Phys_2 *este,uvria_CorpoFisica_2 *corpo,int indice,float escala)
{
    unsigned pos=4*paridade(corpo->posicao.x*escala)+2*paridade(corpo->posicao.y*escala)+paridade(corpo->posicao.z*escala);
    uvria_CelulaFisica_2 *c=&este->celulas[pos];
    if(c->total>=c->capacidade){
        c->capacidade=c->capacidade<4?4:4*c->capacidade;
        c->indices=uvria_CXGSMem_Reallocate_Internal(c->indices,0,4*c->capacidade);
    }
    c->indices[c->total++]=indice;
    corpo->celula=c;
}

/* _ZN8CXGSPhys15UpdateGridScaleEv @0043f204
*/
void uvria_CXGSPhys_UpdateGridScale(uvria_Phys_2 *este)
{
    float raio=0;
    for(int i=0;i<este->n_corpos_render;i++){
        float r=este->corpos_render[i].item->hull.raio;if(r>raio)raio=r;
    }
    float escala=0.25f/raio;
    if(escala==este->escala)return;
    limpa_celulas(este);
    este->escala=escala;
    for(int i=0;i<este->n_corpos_render;i++)insere_celula(este,este->corpos_render[i].item,i,este->escala);
}

/* _ZN8CXGSPhys5ResetEv @0043ee74
*/
void uvria_CXGSPhys_Reset(uvria_Phys_2 *este)
{
    este->contador1=este->contador2=este->contador3=0;
    for(int i=0;i<este->n_corpos;i++)if(este->corpos[i].item)uvria_apaga(uvria_CXGSRigidBody_destroi(este->corpos[i].item));
    este->n_corpos=este->n_corpos_render=0;
    for(int i=0;i<este->n_particulas;i++)if(este->particulas[i].item)uvria_apaga(uvria_CXGSPhysParticle_destroi(este->particulas[i].item));
    este->n_particulas=este->n_particulas_ativas=0;
    for(int i=0;i<este->n_molas;i++)if(este->molas[i].item)uvria_apaga(uvria_CXGSSpring_destroi(este->molas[i].item));
    este->n_molas=este->n_molas_ativas=0;
    for(int i=0;i<este->n_tecidos;i++)if(este->tecidos[i].item)uvria_apaga(uvria_CXGSCloth_destroi(este->tecidos[i].item));
    este->n_tecidos=este->n_tecidos_render=0;
    este->n_particulas_especiais=este->n_observadores=0;
    limpa_celulas(este);
}

/* _ZN8CXGSPhysD1Ev @0043f094 */
uvria_Phys_2 *uvria_CXGSPhys_destroi(uvria_Phys_2 *este)
{
    uvria_CXGSPhys_Reset(este);
    if(este->materiais)uvria_apaga_vetor(este->materiais);
    if(este->corpos)uvria_apaga_vetor(este->corpos);
    if(este->corpos_render)uvria_apaga_vetor(este->corpos_render);
    if(este->particulas)uvria_apaga_vetor(este->particulas);
    if(este->particulas_ativas)uvria_apaga_vetor(este->particulas_ativas);
    if(este->particulas_especiais)uvria_apaga_vetor(este->particulas_especiais);
    if(este->molas)uvria_apaga_vetor(este->molas);
    if(este->molas_ativas)uvria_apaga_vetor(este->molas_ativas);
    if(este->tecidos)uvria_apaga_vetor(este->tecidos);
    if(este->tecidos_render)uvria_apaga_vetor(este->tecidos_render);
    return este;
}
static uint32_t bytes_vetor(int quantidade,size_t item)
{
    uint64_t n=(uint64_t)(uint32_t)quantidade*item;
    return n>UINT32_MAX?UINT32_MAX:(uint32_t)n;
}

uvria_Phys_2 *uvria_CXGSPhys_cria(uvria_Phys_2 *este,float passo,int corpos,int particulas,int molas,int tecidos)
{
    este->passo=passo;
    este->desconhecido_14=este->desconhecido_18=este->n_observadores=este->desconhecido_0=0;
    este->materiais=NULL;este->n_mat=0;
    este->n_corpos=este->n_corpos_render=0;este->max_corpos=corpos;
    este->corpos=uvria_novo_vetor(bytes_vetor(corpos,sizeof *este->corpos),0,0);
    este->corpos_render=uvria_novo_vetor(bytes_vetor(corpos,sizeof *este->corpos_render),0,0);
    este->n_particulas=este->n_particulas_ativas=0;este->max_particulas=particulas;
    este->particulas=uvria_novo_vetor(bytes_vetor(particulas,sizeof *este->particulas),0,0);
    este->particulas_ativas=uvria_novo_vetor(bytes_vetor(particulas,sizeof *este->particulas_ativas),0,0);
    este->n_particulas_especiais=0;
    este->particulas_especiais=uvria_novo_vetor(bytes_vetor(particulas,sizeof *este->particulas_especiais),0,0);
    este->n_molas=este->n_molas_ativas=0;este->max_molas=molas;
    este->molas=uvria_novo_vetor(bytes_vetor(molas,sizeof *este->molas),0,0);
    este->molas_ativas=uvria_novo_vetor(bytes_vetor(molas,sizeof *este->molas_ativas),0,0);
    este->n_tecidos=este->n_tecidos_render=0;este->max_tecidos=tecidos;
    este->tecidos=uvria_novo_vetor(bytes_vetor(tecidos,sizeof *este->tecidos),0,0);
    este->tecidos_render=uvria_novo_vetor(bytes_vetor(tecidos,sizeof *este->tecidos_render),0,0);
    for(int i=0;i<8;i++){este->celulas[i].indices=NULL;este->celulas[i].total=este->celulas[i].capacidade=0;}
    este->escala=1;
    este->desconhecido_20=este->desconhecido_24=0;
    uvria_CXGSPhys_Reset(este);
    return este;
}

/* _ZN8CXGSPhys12AddRigidBodyEP9CXGSModelPKc @0043f498
*/
uvria_CorpoFisica_2 *uvria_CXGSPhys_AddRigidBody(uvria_Phys_2 *este,void *modelo,const char *nome)
{
    if(este->n_corpos>=este->max_corpos)return NULL;
    uvria_CorpoFisica_2 *corpo=uvria_novo(sizeof *corpo,0,0);
    uvria_CXGSRigidBody_cria(corpo,este->passo,modelo,nome);
    insere_celula(este,corpo,este->n_corpos_render,este->escala);
    este->corpos_render[este->n_corpos_render++].item=corpo;
    este->corpos[este->n_corpos++].item=corpo;
    uvria_CXGSPhys_UpdateGridScale(este);
    return corpo;
}
