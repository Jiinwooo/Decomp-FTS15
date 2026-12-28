#include "uvria_CXGSFileSystem_Android.h"
typedef struct {
    uvria_CXGSFile base;
    int32_t erro;
    bool aberto;
    uint8_t desconhecido_09[3];
    uint32_t modo;
    int32_t operacao;
    uvria_FSAndroid *sistema;
    uvria_AtributosArquivo atributos;
    void *arquivo;
    uint8_t folga_do_fim[4];
} uvria_ArquivoDocs_2;
UVRIA_LAYOUT32(uvria_ArquivoDocs_2,arquivo,0x28);
UVRIA_TAMANHO32(uvria_ArquivoDocs_2,0x30);
UVRIA_JOGO(_ZTV20CXGSFile_AndroidDocs) extern const void *const uvria_vt_CXGSFile_AndroidDocs[];
UVRIA_JOGO(_ZdlPv) extern void uvria_apaga(void *);
UVRIA_JOGO(fclose) extern int uvria_fclose(void *);
UVRIA_JOGO(ftell) extern int32_t uvria_ftell(void *);
UVRIA_JOGO(fseek) extern int uvria_fseek(void *,int32_t,int);
UVRIA_JOGO(fread) extern uint32_t uvria_fread(void *,uint32_t,uint32_t,void *);
UVRIA_JOGO(fwrite) extern uint32_t uvria_fwrite(const void *,uint32_t,uint32_t,void *);
UVRIA_JOGO(feof) extern int uvria_feof(void *);

/* _ZN20CXGSFile_AndroidDocs5CloseEv @003c2e4c */
bool uvria_CXGSFile_AndroidDocs_Close(uvria_ArquivoDocs_2 *este)
{
    if(este->aberto){uvria_fclose(este->arquivo);este->aberto=false;}
    return true;
}

/* _ZN20CXGSFile_AndroidDocs6GetPosEv @003c2db4 */
int64_t uvria_CXGSFile_AndroidDocs_GetPos(uvria_ArquivoDocs_2 *este)
{
    if(este->aberto)return uvria_ftell(este->arquivo);
    este->erro=14;return -1;
}

/* _ZN20CXGSFile_AndroidDocsD0Ev @003c2be0 */
void uvria_CXGSFile_AndroidDocs_destroi_e_apaga(uvria_ArquivoDocs_2 *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidDocs+2);
    if(este->aberto)uvria_fclose(este->arquivo);
    uvria_apaga(este);
}

/* _ZN20CXGSFile_AndroidDocsD2Ev @003c2b94 */
uvria_ArquivoDocs_2 *uvria_CXGSFile_AndroidDocs_destroi(uvria_ArquivoDocs_2 *este)
{
    este->base.vt=(const uvria_CXGSFile_vt *)(uvria_vt_CXGSFile_AndroidDocs+2);
    if(este->aberto){uvria_fclose(este->arquivo);este->aberto=false;}
    return este;
}

/* _ZN20CXGSFile_AndroidDocs4SeekExi @003c2de8
 * Defeito original: fseek recebe a palavra baixa do deslocamento.
*/
int64_t uvria_CXGSFile_AndroidDocs_Seek(uvria_ArquivoDocs_2 *este,int64_t deslocamento,int origem)
{
    if(este->aberto){
        este->operacao=0;
        if(uvria_fseek(este->arquivo,(int32_t)deslocamento,origem)==0)return uvria_ftell(este->arquivo);
    }
    este->erro=14;return -1;
}

/* _ZN20CXGSFile_AndroidDocs5WriteEPKvx @003c2d00
*/
int64_t uvria_CXGSFile_AndroidDocs_Write(uvria_ArquivoDocs_2 *este,const void *origem,int64_t pedido)
{
    if(pedido<0||!este->aberto||(este->modo&3)==1){este->erro=14;return -1;}
    if(este->operacao==1&&este->base.vt->buscar(&este->base,0,1)==-1)return -1;
    este->operacao=2;
    return uvria_fwrite(origem,1,(uint32_t)pedido,este->arquivo);
}

/* _ZN20CXGSFile_AndroidDocs4ReadEPvx @003c2c28
 * Defeito original: a repetição não acumula bytes, repete a leitura
 * inteira sobre o mesmo destino enquanto fread for curto e não houver EOF.
*/
int64_t uvria_CXGSFile_AndroidDocs_Read(uvria_ArquivoDocs_2 *este,void *destino,int64_t pedido)
{
    if(pedido<0||!este->aberto||(este->modo&3)==2){este->erro=14;return -1;}
    if(este->operacao==2&&este->base.vt->buscar(&este->base,0,1)==-1)return -1;
    este->operacao=1;
    uint32_t n=(uint32_t)pedido,r;
    do{r=uvria_fread(destino,1,n,este->arquivo);}
    while(r!=n&&!uvria_feof(este->arquivo));
    return r;
}
