/* Abertura, leitura e posicionamento de um arquivo dentro do ZIP Android. */
#include "uvria_CXGSFile_AndroidZip.h"
typedef struct {
    const char *nome;
    int32_t indice;
    uint32_t crc;
    int32_t instante,tamanho,compactado;
    uint16_t metodo,cifra;
} uvria_ZipStat_2;
UVRIA_LAYOUT32(uvria_ZipStat_2,instante,0xc);
UVRIA_LAYOUT32(uvria_ZipStat_2,tamanho,0x10);
UVRIA_TAMANHO32(uvria_ZipStat_2,0x1c);
UVRIA_JOGO(_ZTV19CXGSFile_AndroidZip) extern const void *const uvria_vt_CXGSFile_AndroidZip[];
UVRIA_JOGO(dado_00932588) extern void *uvria_zip_android;
UVRIA_JOGO(zip_fread) extern int32_t uvria_zip_fread(void *entrada,void *destino,uint32_t bytes);
UVRIA_JOGO(zip_file_fseek) extern int uvria_zip_file_fseek(void *entrada,uint32_t indice,uint32_t deslocamento,bool absoluto);
UVRIA_JOGO(zip_fclose) extern int uvria_zip_fclose(void *entrada);
UVRIA_JOGO(zip_fopen_index) extern void *uvria_zip_fopen_index(void *zip,uint32_t indice,int flags);
UVRIA_JOGO(zip_name_locate) extern int32_t uvria_zip_name_locate(void *zip,const char *nome,int flags);
UVRIA_JOGO(zip_stat_init) extern void uvria_zip_stat_init(uvria_ZipStat_2 *stat);
UVRIA_JOGO(zip_stat_index) extern int uvria_zip_stat_index(void *zip,uint32_t indice,int flags,uvria_ZipStat_2 *stat);
UVRIA_JOGO(_ZN14CXGSFileSystem13GetModeStringEi) extern const char *uvria_CXGSFileSystem_GetModeString(int flags);

/* _ZN19CXGSFile_AndroidZip4ReadEPvx @003c305c
 * Defeito original: resultado de zip_fread é estendido com zeros mesmo quando negativo.
*/
int64_t uvria_CXGSFile_AndroidZip_Read(uvria_CXGSFile_AndroidZip *este,void *destino,int64_t pedido)
{
    if(pedido<0||!este->aberto||(este->modo&3)==2){este->erro=14;return -1;}
    if(este->operacao==2&&este->base.vt->buscar(&este->base,0,1)==-1)return -1;
    este->operacao=1;
    int32_t n=uvria_zip_fread(este->entrada,destino,(uint32_t)pedido);
    este->posicao+=(uint32_t)n;
    return (uint32_t)n;
}

/* _ZN19CXGSFile_AndroidZip4SeekExi @003c314c
 * Canário da pilha só falharia com corrupção de memória; o fallback de leitura é para deslocamentos válidos não negativos.
*/
int64_t uvria_CXGSFile_AndroidZip_Seek(uvria_CXGSFile_AndroidZip *este,int64_t deslocamento,int origem)
{
    if(!este->aberto){este->erro=14;return -1;}
    este->operacao=0;
    if(uvria_zip_file_fseek(este->entrada,este->indice,(uint32_t)deslocamento,origem==0)){
        este->posicao=(uint32_t)deslocamento+(origem?este->posicao:0);
        return este->posicao;
    }
    if(origem==0){
        if((uint64_t)deslocamento==este->posicao)return deslocamento;
        uvria_zip_fclose(este->entrada);
        este->posicao=0;
        este->entrada=uvria_zip_fopen_index(uvria_zip_android,este->indice,9);
    }
    uint8_t buffer[32];
    uint32_t blocos=(uint32_t)(deslocamento/32);
    for(uint32_t i=0;i<blocos;i++)
        este->posicao+=(uint32_t)uvria_zip_fread(este->entrada,buffer,32);
    for(uint32_t i=(uint32_t)deslocamento&31;i;i--)
        este->posicao+=(uint32_t)uvria_zip_fread(este->entrada,buffer,1);
    return este->posicao;
}

/* _ZN19CXGSFile_AndroidZipC1EP22CXGSFileSystem_AndroidPKcj13EXGSMemHeapID @003c2ea8
 * Defeito original: o erro de abertura 18 é gravado transitoriamente, mas zerado antes do retorno.
*/
uvria_CXGSFile_AndroidZip *uvria_CXGSFile_AndroidZip_cria(uvria_CXGSFile_AndroidZip *este,uvria_FSAndroid *sistema,const char *nome,uint32_t modo)
{
    /* Em 0x3c1a80 o chamador só fornece os quatro registradores. O construtor não lê heap. */
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidZip+2);
    este->aberto=false;
    este->erro=0;
    este->modo=modo;
    este->operacao=0;
    este->sistema=sistema;
    uvria_CXGSFileSystem_GetModeString((int32_t)modo);
    uint32_t indice=(uint32_t)uvria_zip_name_locate(uvria_zip_android,nome,1);
    este->entrada=uvria_zip_fopen_index(uvria_zip_android,indice,9);
    este->indice=indice;
    if(!este->entrada)este->erro=18;
    else {
        uvria_ZipStat_2 stat;
        uvria_zip_stat_init(&stat);
        uvria_zip_stat_index(uvria_zip_android,indice,9,&stat);
        este->posicao=0;
        este->aberto=true;
        este->atributos.tamanho=stat.tamanho;
        este->atributos.instante=stat.instante;
    }
    este->erro=0;
    return este;
}
