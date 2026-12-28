/* Contagem de referências e seleção de texturas da tabela. */
#include "uvria_CXGSTextureManager.h"
UVRIA_JOGO(_ZN8XGSMutex4LockEv) extern void uvria_XGSMutex_Lock(void *);
UVRIA_JOGO(_ZN8XGSMutex6UnlockEv) extern void uvria_XGSMutex_Unlock(void *);
UVRIA_JOGO(_ZN18CXGSTextureManager14ReleaseTextureEib) extern void uvria_CXGSTextureManager_ReleaseTexture_indice(uvria_GestorTexturas *,int,bool);
UVRIA_JOGO(_ZN11CXGSTexture8LoadNameEPKcRK18CXGSTexLoadOptionsbb) extern uvria_CXGSTexture *uvria_CXGSTexture_LoadName(const char *,const uvria_OpcoesTextura *,bool,bool);
UVRIA_JOGO(_ZN18CXGSTextureManager16s_pDummyTexturesE) extern uvria_TexturasReserva uvria_texturas_reserva;
UVRIA_JOGO(_Z13XGSSetTextureiP11CXGSTexture) extern void uvria_XGSSetTexture(int,uvria_CXGSTexture *);

/* _ZN18CXGSTextureManager22IncreaseReferenceCountEi @003a73d8
*/
void uvria_CXGSTextureManager_IncreaseReferenceCount(uvria_GestorTexturas *este,int indice)
{
    uvria_XGSMutex_Lock(este->mutex); ++este->entradas[indice].referencias; uvria_XGSMutex_Unlock(este->mutex);
}

/* _ZN18CXGSTextureManager14ReleaseTextureEP11CXGSTextureb @003a752c
*/
bool uvria_CXGSTextureManager_ReleaseTexture(uvria_GestorTexturas *este,uvria_CXGSTexture *textura,bool forcar)
{
    bool achou=false; uvria_XGSMutex_Lock(este->mutex);
    for(int i=0;i<este->total;i++) if(este->entradas[i].estado==2 && este->entradas[i].textura==textura){
        uvria_CXGSTextureManager_ReleaseTexture_indice(este,i,forcar); achou=true; break;
    }
    uvria_XGSMutex_Unlock(este->mutex); return achou;
}

/* _ZN18CXGSTextureManager13CreateTextureEPKcRK18CXGSTexLoadOptions @003a7cc0 */
uvria_CXGSTexture * uvria_CXGSTextureManager_CreateTexture(uvria_GestorTexturas *este,const char *nome,const uvria_OpcoesTextura *opcoes)
{
    (void)este; return uvria_CXGSTexture_LoadName(nome,opcoes,true,false);
}

/* _ZN18CXGSTextureManager10SetTextureEii @003a7df0
*/
void uvria_CXGSTextureManager_SetTexture(uvria_GestorTexturas *este,int unidade,int indice)
{
    uvria_CXGSTexture *textura;
    /* A original aceita inclusive o índice igual ao total. */
    if(indice>=0 && indice<=este->total){ textura=este->entradas[indice].textura; if(!textura) return; }
    else textura=uvria_texturas_reserva.item[0];
    uvria_XGSSetTexture(unidade,textura);
}

/* _ZN18CXGSTextureManager15GetDummyTextureE16EXGSDummyTexture @003a7e44
*/
uvria_CXGSTexture * uvria_CXGSTextureManager_GetDummyTexture(uvria_GestorTexturas *este,int tipo)
{
    (void)este; return uvria_texturas_reserva.item[tipo];
}


