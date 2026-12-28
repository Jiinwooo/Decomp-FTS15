/* Geometria da placa da borda do campo. */
#include "uvria_Add_3.h"
static uvria_CXGSVector32 uvria_normal_placa_3(uvria_CXGSVector32 v)
{
    float q=v.z*v.z+(v.x*v.x+v.y*v.y);
    float inv=1.0f/sqrtf(q);
    return (uvria_CXGSVector32){v.x*inv,v.y*inv,v.z*inv};
}
static void uvria_indices_placa_3(uint16_t *indices,uvria_ContadorPlaca_3 *total,int base)
{
    static const uint8_t faces[30]={0,1,3,1,2,3,5,4,6,4,7,6,4,0,7,0,3,7,1,5,2,5,6,2,0,4,1,4,5,1};
    for(int i=0;i<30;++i)indices[total->valor++]=(uint16_t)(base+faces[i]);
}
/* _Z8AddBoardP12CXGSVector32S0_PfRiPtS2_iiiiffff @0015acbc
 * Os caminhos de NaN das primeiras três raízes são impossíveis: dx,dz são diferenças de inteiros convertidos em float e escalados por 2^-15; as somas de quadrados são finitas e não negativas. A placa degenerada preserva o comportamento original.
*/
void uvria_AddBoard(uvria_CXGSVector32 *pos,uvria_CXGSVector32 *normais,float *uv,uvria_ContadorPlaca_3 *vertices,uint16_t *indices,uvria_ContadorPlaca_3 *total,int x1,int y1,int x2,int y2,float u,float v0,float reservado,float v1)
{
    (void)reservado;
    float x[2]={x1*(-0x1p-15f),x2*(-0x1p-15f)},z[2]={y1*0x1p-15f,y2*0x1p-15f};
    float dx=x[1]-x[0],dz=z[1]-z[0];
    float comp=sqrtf((dx*dx+0.f)+dz*dz),inv=1.f/comp;
    float fim=u+(float)(int)((comp/0.666656494140625f)*0.125f+0.5f)*0.25f;
    float inv2=1.f/sqrtf(dx*dx+(dz*dz+0.f));
    float tx=dx*inv*0.5f;
    /* Mutação equivalente: (0*inv)*1 dá o mesmo zero ou NaN que (0*inv)*0.5. */
    float ty=(0.f*inv)*0.5f;
    float tz=dz*inv*0.5f;
    float lx=-(dz*inv2),ly=0.f*inv2,lz=dx*inv2;
    uvria_CXGSVector32 n1=uvria_normal_placa_3((uvria_CXGSVector32){(lx-tx)+0.f,(ly-ty)+0.5f,(lz-tz)+0.f});
    uvria_CXGSVector32 n2=uvria_normal_placa_3((uvria_CXGSVector32){(tx+lx)+0.f,(ty+ly)+0.5f,(tz+lz)+0.f});
    uvria_CXGSVector32 esp={lx*0.0625f*0.5f,ly*0.0625f*0.5f,lz*0.0625f*0.5f};
    int base=vertices->valor;
    for(int i=0;i<8;++i){
        int j=base+i;bool direita=i==1 || i==2 || i==4 || i==7;
        uv[2*j]=direita?fim:u;uv[2*j+1]=(i&2)?v1:v0;
    }
    for(int i=0;i<8;++i){
        int j=base+i;bool outro=(i&3)==1 || (i&3)==2;
        uvria_CXGSVector32 n=outro?n2:n1;
        normais[j]=i<4?(uvria_CXGSVector32){-n.x,-n.y,-n.z}:n;
    }
    for(int i=0;i<8;++i){
        int j=base+i;bool outro=(i&3)==1 || (i&3)==2;
        float px=x[outro],pz=z[outro];bool alto=!(i&2);
        if(alto){px+=0.f;pz+=0.f;}
        float py=alto?0.6766357421875f:0.009979248046875f;
        pos[j]=i<4?(uvria_CXGSVector32){px-esp.x,py-esp.y,pz-esp.z}:(uvria_CXGSVector32){px+esp.x,py+esp.y,pz+esp.z};
    }
    vertices->valor=base+8;
    uvria_indices_placa_3(indices,total,base);
}
