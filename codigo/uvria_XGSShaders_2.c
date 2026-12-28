/* Compilação, localização de uniformes e ciclo dos programas gráficos. */
#include "uvria_fts15_tipos.h"
typedef struct {
    uint32_t vertice,pixel,programa;
    int32_t uniforms_vertice[64],uniforms_pixel[80];
    uint32_t fvf,tamanho_vertice;
} uvria_ShaderGL_2;
UVRIA_TAMANHO_FIXO(uvria_ShaderGL_2,0x254);
UVRIA_JOGO(XGS_Shaders) extern uvria_ShaderGL_2 uvria_XGS_Shaders[416];
UVRIA_JOGO(g_iShaderHash) extern uint32_t uvria_g_iShaderHash[416];
UVRIA_JOGO(g_tShaderConstantFlags) extern uint32_t uvria_g_tShaderConstantFlags[416][4];
UVRIA_JOGO(g_uVertexShaderRegister) extern int32_t uvria_g_uVertexShaderRegister[39];
UVRIA_JOGO(g_uPixelShaderRegister) extern int32_t uvria_g_uPixelShaderRegister[39];
UVRIA_JOGO(glCompileShader) extern void uvria_glCompileShader(uint32_t);
UVRIA_JOGO(glGetShaderiv) extern void uvria_glGetShaderiv(uint32_t,uint32_t,int *resposta);
UVRIA_JOGO(glGetProgramiv) extern void uvria_glGetProgramiv(uint32_t,uint32_t,int *resposta);
UVRIA_JOGO(glGetShaderInfoLog) extern void uvria_glGetShaderInfoLog(uint32_t,int,int *,char *);
UVRIA_JOGO(glGetProgramInfoLog) extern void uvria_glGetProgramInfoLog(uint32_t,int,int *,char *);
UVRIA_JOGO(glLinkProgram) extern void uvria_glLinkProgram(uint32_t);
UVRIA_JOGO(glDeleteShader) extern void uvria_glDeleteShader(uint32_t);
UVRIA_JOGO(glDeleteProgram) extern void uvria_glDeleteProgram(uint32_t);
UVRIA_JOGO(glUseProgram) extern void uvria_glUseProgram(uint32_t);
UVRIA_JOGO(glUniform1i) extern void uvria_glUniform1i(int,int);
UVRIA_JOGO(glGetUniformLocation) extern int uvria_glGetUniformLocation(uint32_t,const char *);
UVRIA_JOGO(_Znaj13EXGSMemHeapIDi) extern void *uvria_novo_vetor(uint32_t,int,int);
UVRIA_JOGO(_ZdaPv) extern void uvria_apaga_vetor(void *);

/* FUN_0039bc6c @0038bc6c : prova nativa complementar verifica os parâmetros de saída que a API pode deixar intactos e o retorno nulo do alocador, rejeitando as inicializações de status/log diferentes de zero.
*/
void uvria_XGSShaders_compila(uint32_t shader)
{
    int resposta=0;
    uvria_glCompileShader(shader);
    uvria_glGetShaderiv(shader,0x8b81,&resposta);
    if(resposta==0){
        int tamanho=0;uvria_glGetShaderiv(shader,0x8b84,&tamanho);
        if(tamanho>0){
            char *log=uvria_novo_vetor(tamanho,0,0);
            uvria_glGetShaderInfoLog(shader,tamanho,NULL,log);
            if(log)uvria_apaga_vetor(log);
        }
        uvria_glDeleteShader(shader);
    }
}
/* FUN_0039bd04 @0038bd04 : defeito da original: consulta tamanho do log de programa com glGetShaderiv. Prova nativa complementar, 32 casos no conjunto dos dois auxiliares, inclui falha de alocação.
*/
void uvria_XGSShaders_liga(uint32_t programa)
{
    int resposta=0;
    uvria_glLinkProgram(programa);
    uvria_glGetProgramiv(programa,0x8b82,&resposta);
    if(resposta==0){
        int tamanho=0;uvria_glGetShaderiv(programa,0x8b84,&tamanho);
        if(tamanho>0){
            char *log=uvria_novo_vetor(tamanho,0,0);
            uvria_glGetProgramInfoLog(programa,tamanho,NULL,log);
            if(log)uvria_apaga_vetor(log);
        }
        uvria_glDeleteProgram(programa);
    }
}
/* _Z27XGSShaders_PlatformShutdownv @0038bfc0 : Clang/ASan com tabela real de 416 entradas rejeita o mutante que lê a 417ª.
*/
void uvria_XGSShaders_PlatformShutdown(void)
{
    for(unsigned i=0;i<416;i++){
        if(uvria_g_iShaderHash[i]){
            uvria_g_iShaderHash[i]=0;
            uvria_ShaderGL_2 *s=&uvria_XGS_Shaders[i];
            if(i>=8&&s->programa){
                uvria_glDeleteShader(s->pixel);uvria_glDeleteShader(s->vertice);uvria_glDeleteProgram(s->programa);
            }
            s->programa=0;memset(uvria_g_tShaderConstantFlags[i],0,sizeof uvria_g_tShaderConstantFlags[i]);
        }
    }
    memset(uvria_XGS_Shaders,0,sizeof uvria_XGS_Shaders);
}
/* FUN_0039bd9c @0038bd9c : o mutante que aumenta apenas a declaração do vetor de nomes (de 8 para 9) é equivalente, pois a nona posição nunca é usada.
*/
void uvria_XGSShaders_ligaSamplers(int indice)
{
    static const char *const nome[8]={"g_tSampler00","g_tSampler01","g_tSampler02","g_tSampler03","g_tSampler04","g_tSampler05","g_tSampler06","g_tSampler07"};
    uvria_ShaderGL_2 *s=&uvria_XGS_Shaders[indice];
    uvria_glUseProgram(s->programa);
    for(int i=0;i<8;i++){
        int local=uvria_glGetUniformLocation(s->programa,nome[i]);
        if(local!=-1)uvria_glUniform1i(local,i);
    }
}
/* _Z30XGSShaders_GetUniformLocationsiPPKcS1_ @0038b8a4 : Clang/ASan com os vetores exatos de 64 e 80 nomes rejeita leitura do 65º nome de vértice; as tabelas reais de índices da original são somente leitura.
*/
void uvria_XGSShaders_GetUniformLocations(int indice,const char **vertice,const char **pixel)
{
    uvria_ShaderGL_2 *s=&uvria_XGS_Shaders[indice];
    uint32_t programa=s->programa;
    for(int i=0;i<64;i++){
        s->uniforms_vertice[i]=-1;
        if(vertice[i])s->uniforms_vertice[i]=uvria_glGetUniformLocation(programa,vertice[i]);
    }
    for(int i=0;i<80;i++){
        s->uniforms_pixel[i]=-1;
        if(pixel[i])s->uniforms_pixel[i]=uvria_glGetUniformLocation(programa,pixel[i]);
    }
    for(unsigned i=0;i<39;i++){
        unsigned palavra=i>>5;uint32_t bit=1u<<(i&31);
        int v=uvria_g_uVertexShaderRegister[i],p=uvria_g_uPixelShaderRegister[i];
        if(v!=-1&&s->uniforms_vertice[v]!=-1)uvria_g_tShaderConstantFlags[indice][palavra]|=bit;
        if(p!=-1&&s->uniforms_pixel[p]!=-1)uvria_g_tShaderConstantFlags[indice][palavra+2]|=bit;
    }
}

typedef struct { const char *itens[8],*fim; } uvria_FontesShader_2;      /* os 8 que vêm no jogo, e o fim sempre nulo */
UVRIA_JOGO(XGSVShaderSource) extern uvria_FontesShader_2 uvria_XGSVShaderSource;
UVRIA_JOGO(XGSPShaderSource) extern uvria_FontesShader_2 uvria_XGSPShaderSource;
UVRIA_JOGO(dado_006cfd50) extern const char *uvria_nomesConstantesVertice[64];
UVRIA_JOGO(dado_006cfe50) extern const char *uvria_nomesConstantesPonto[80];
UVRIA_JOGO(g_iCurrentVertexShader) extern int32_t uvria_g_iCurrentVertexShader;
UVRIA_JOGO(_Z31XGSGraphics_CalculateVertexSizeiPiS_) extern int uvria_XGSGraphics_CalculateVertexSize(int,int *,int *);
UVRIA_JOGO(_Z32XGSShader_DirtyConstantRegistersv) extern void uvria_XGSShader_DirtyConstantRegisters(void);
UVRIA_JOGO(glCreateShader) extern uint32_t uvria_glCreateShader(uint32_t);
UVRIA_JOGO(glShaderSource) extern void uvria_glShaderSource(uint32_t,int,const char **,const int *);
UVRIA_JOGO(glCreateProgram) extern uint32_t uvria_glCreateProgram(void);
UVRIA_JOGO(glAttachShader) extern void uvria_glAttachShader(uint32_t,uint32_t);
UVRIA_JOGO(glBindAttribLocation) extern void uvria_glBindAttribLocation(uint32_t,uint32_t,const char *);
UVRIA_JOGO(glValidateProgram) extern void uvria_glValidateProgram(uint32_t);

/* Compila e liga o par de fontes que já vem no jogo. */
static void monta_embutido(int indice)
{
    const int fvf=0x1000111;
    uvria_ShaderGL_2 *s=&uvria_XGS_Shaders[indice];
    s->fvf=(uint32_t)fvf;
    s->tamanho_vertice=(uint32_t)uvria_XGSGraphics_CalculateVertexSize(fvf,NULL,NULL);
    s->vertice=uvria_glCreateShader(0x8b31);
    s->pixel=uvria_glCreateShader(0x8b30);
    uvria_glShaderSource(s->vertice,1,&uvria_XGSVShaderSource.itens[indice],NULL);
    uvria_glShaderSource(s->pixel,1,&uvria_XGSPShaderSource.itens[indice],NULL);
    uvria_XGSShaders_compila(s->vertice);
    uvria_XGSShaders_compila(s->pixel);
    s->programa=uvria_glCreateProgram();
    uvria_glAttachShader(s->programa,s->vertice);
    uvria_glAttachShader(s->programa,s->pixel);
    uvria_glBindAttribLocation(s->programa,0,"vPosition");
    uvria_glBindAttribLocation(s->programa,3,"vTexCoord0");
    uvria_glBindAttribLocation(s->programa,2,"vColour0");
    uvria_XGSShaders_liga(s->programa);
    int resposta=0;
    uvria_glValidateProgram(s->programa);
    uvria_glGetProgramiv(s->programa,0x8b83,&resposta);
    uvria_XGSShaders_GetUniformLocations(indice,uvria_nomesConstantesVertice,uvria_nomesConstantesPonto);
    uvria_XGSShaders_ligaSamplers(indice);
}
/* _Z23XGSShaders_PlatformInitv @0038ba58 : a tabela de fontes termina em nulo; o PlatformShutdown também conta 8 embutidos
*/
void uvria_XGSShaders_PlatformInit(void)
{
    memset(uvria_XGS_Shaders,0,sizeof uvria_XGS_Shaders);
    for(int i=0;i<8&&uvria_XGSVShaderSource.itens[i];i++)monta_embutido(i);
    if(uvria_g_iCurrentVertexShader){
        uvria_g_iCurrentVertexShader=0;
        if(uvria_XGS_Shaders[0].programa){
            uvria_glUseProgram(uvria_XGS_Shaders[0].programa);
            uvria_XGSShader_DirtyConstantRegisters();
        }
    }
}
