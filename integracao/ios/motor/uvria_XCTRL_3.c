/* Estado adicional da tela de toque. Campos separados conforme o ARM. */
#include "uvria_CTRL_3.h"
typedef struct {
    uvria_TPoint inicio,atual;
    uint8_t gesto,soltou,apertou,tocando,duplo,resto[3];int tempo,intervalo;
} uvria_ToqueIndividual_3;
UVRIA_TAMANHO_FIXO(uvria_ToqueIndividual_3,0x20);
typedef struct {
    uvria_ToqueIndividual_3 principal,analogico,terceiro,extra;
} uvria_Toques_3;
UVRIA_TAMANHO_FIXO(uvria_Toques_3,0x80);
UVRIA_LAYOUT_FIXO(uvria_Toques_3,extra,0x60);
typedef struct {
  int16_t rot,forca;uint8_t baixo[8],novo[8],solto[8];uvria_TPoint toque,inicio;uint8_t tocando,largou,apertou,d2f;int drible;uint8_t destino,d35[3];
} uvria_EntradaToque_3;
UVRIA_TAMANHO_FIXO(uvria_EntradaToque_3,0x38);
typedef struct {
 uint8_t d0[0x14 + UVRIA_PONTEIROS(3)];uvria_CPlayer_3 *elenco[2][11];uint8_t d6c[0x8640-0x6c + UVRIA_PONTEIROS(49)];uvria_ControlePartida_3 *controle;
 uint8_t d8644[0x8a3c-0x8644 + UVRIA_PONTEIROS(18)];int numero,lado;uint8_t d8a44[0x8afc-0x8a44 + UVRIA_PONTEIROS(2)], bola_parada, d8afd[0x8c3c-0x8afd];
 uvria_CPlayer_3 *pressao[2];
} uvria_PartidaToque_3;
UVRIA_LAYOUT32(uvria_PartidaToque_3,pressao,0x8c3c);
typedef struct {uvria_TPoint3D posicao;uint8_t d0c[0x18];int rapidez;} uvria_BolaToque_3;
UVRIA_JOGO(dado_00714370) extern uvria_Toques_3 uvria_touch_hardware;
UVRIA_JOGO(s_tHWInputData) extern uvria_EntradaToque_3 uvria_s_tHWInputData[2];
UVRIA_JOGO(XCTRL_tTouchButtonRects) extern uvria_TRect uvria_XCTRL_tTouchButtonRects[8];
UVRIA_JOGO(XCTRL_vAnalogueTouchPointCentre) extern uvria_TPoint uvria_XCTRL_vAnalogueTouchPointCentre;
UVRIA_JOGO(XCTRL_iAnalogueTouchPointRadius) extern int uvria_XCTRL_iAnalogueTouchPointRadius;
UVRIA_JOGO(_ZN8CContext16s_fViewportWidthE) extern float uvria_CContext_s_fViewportWidth;
UVRIA_JOGO(_ZN8CContext17s_fViewportHeightE) extern float uvria_CContext_s_fViewportHeight;
UVRIA_JOGO(_ZN9CGameLoop14s_eDisplayHelpE) extern int uvria_CGameLoop_s_eDisplayHelp;
UVRIA_JOGO(tGame) extern uvria_PartidaToque_3 uvria_tGame;
UVRIA_JOGO(cBall) extern uvria_BolaToque_3 uvria_cBall;
UVRIA_JOGO(_Z12XMATH_ArcTanii) extern int uvria_XMATH_ArcTan(int y,int x);
UVRIA_JOGO(_Z14XMATH_DistancePK6TPointS1_) extern int uvria_XMATH_Distance(const uvria_TPoint *a,const uvria_TPoint *b);
UVRIA_JOGO(_Z22XMATH_InterpolateClampiiiii) extern int uvria_XMATH_InterpolateClamp(int v,int de,int ate,int min,int max);
UVRIA_JOGO(_Z22GFXCAMERA_ScreenToGameP8TPoint3DP6TPointi) extern void uvria_GFXCAMERA_ScreenToGame(uvria_TPoint3D *jogo,uvria_TPoint *tela,int altura);
UVRIA_JOGO(_Z22GFXCAMERA_GameToScreenP6TPointP8TPoint3D) extern void uvria_GFXCAMERA_GameToScreen(uvria_TPoint *tela,uvria_TPoint3D *jogo);
static int dif_toque(int a,int b){return (int)((uint32_t)a-(uint32_t)b);}
static int abs_toque(int a){return a<0?(int)(0u-(uint32_t)a):a;}
static int quadrado_toque(int a,int b){return (int)((uint32_t)a*(uint32_t)a+(uint32_t)b*(uint32_t)b);}
static int trunc_toque(double v){if(v!=v)return 0;if(v>=2147483647.0)return INT32_MAX;if(v<=-2147483648.0)return INT32_MIN;return (int)v;}
static void gesto_toque(uvria_Toques_3 *t){
    t->principal.gesto=0;
    if(t->principal.soltou){
      int x=dif_toque(t->principal.atual.x,t->principal.inicio.x),y=dif_toque(t->principal.atual.y,t->principal.inicio.y);
      int raio=trunc_toque(uvria_CContext_s_fViewportWidth*0.125f);
      if(quadrado_toque(x,y)>quadrado_toque(raio,0))t->principal.gesto=abs_toque(y)<abs_toque(x)?(x<1?3:4):(y<1?1:2);
    }
    t->extra.gesto=t->principal.gesto;
}
static void botoes_toque(uvria_Toques_3 *t,uvria_EntradaToque_3 *e){
    for(int i=0;i<8;i++){
      uvria_TRect *r=&uvria_XCTRL_tTouchButtonRects[i];
      if(r->largura==0.f)continue;
      if(!t->principal.tocando){e->solto[i]=e->baixo[i];e->novo[i]=0;e->baixo[i]=0;}
      else{
        uint8_t dentro=t->principal.atual.x>=r->x&&t->principal.atual.x<=r->x+r->largura&&t->principal.atual.y>=r->y&&t->principal.atual.y<=r->y+r->altura&&
        t->principal.inicio.x>=r->x&&t->principal.inicio.x<=r->x+r->largura&&t->principal.inicio.y>=r->y&&t->principal.inicio.y<=r->y+r->altura;
        e->novo[i]=!e->baixo[i]?dentro:0;e->baixo[i]=dentro;e->solto[i]=0;
      }
    }
}
static void analogico_toque(uvria_Toques_3 *t,uvria_EntradaToque_3 *e){
    e->rot=-1;e->forca=0;
    if(t->analogico.tocando){
      int x=dif_toque(t->analogico.atual.x,uvria_XCTRL_vAnalogueTouchPointCentre.x),y=dif_toque(t->analogico.atual.y,uvria_XCTRL_vAnalogueTouchPointCentre.y);
      int d=trunc_toque(sqrt((double)(float)quadrado_toque(x,y)));
      int raio=uvria_XCTRL_iAnalogueTouchPointRadius;
      if(d>=raio/12){
         e->rot=uvria_XMATH_ArcTan(x,y)&0x3fff;
         int f=(int)((uint32_t)d<<14)/raio;e->forca=(int16_t)(f>0x4000?0x4000:f);
      }
    }
    e->baixo[3]=e->forca>=0x3000;
}
static void posicao_toque(uvria_Toques_3 *t,uvria_EntradaToque_3 *e){
    e->tocando=t->principal.tocando;e->largou=t->principal.soltou;e->apertou=t->principal.apertou;
    e->toque.x=trunc_toque((float)(int)((uint32_t)t->principal.atual.x*480u)/uvria_CContext_s_fViewportWidth);
    e->toque.y=trunc_toque((float)(int)((uint32_t)t->principal.atual.y*320u)/uvria_CContext_s_fViewportHeight);
    if(t->principal.apertou)e->inicio=e->toque;
    e->novo[4]=0;
    if(t->principal.duplo){e->novo[4]=1;e->drible=6;}
    else if(t->principal.gesto&&(float)((int)((uint32_t)t->principal.atual.x+(uint32_t)t->principal.inicio.x)/2)>uvria_CContext_s_fViewportWidth*0.5f){
       e->novo[4]=1;
       switch(t->principal.gesto){case 1:e->drible=1;break;case 2:e->drible=0;break;case 3:e->drible=4;break;case 4:e->drible=5;break;default:e->novo[4]=0;break;}
    }
}
static void alvo_toque(uvria_Toques_3 *t,uvria_EntradaToque_3 *e,bool parada){
    if(t->extra.apertou)e->destino=0;
    if(!t->extra.tocando||t->extra.tempo<6||parada)return;
    uvria_TPoint atual=t->extra.atual,inicio=t->extra.inicio;
    int d=uvria_XMATH_Distance(&atual,&inicio);
    if(t->extra.tempo<20&&!((float)d/(float)t->extra.tempo<10.f))return;
    if(!e->destino){atual=inicio;e->novo[3]=1;e->destino=1;}
    uvria_TPoint3D jogo;uvria_GFXCAMERA_ScreenToGame(&jogo,&atual,0);
    e->toque=(uvria_TPoint){jogo.x/256,jogo.y/256};e->baixo[3]=1;
}
static void passe_toque(uvria_CPlayer_3 *j,uvria_TPoint3D jogo,uvria_EntradaToque_3 *e,bool duplo){
    uvria_TPoint pos={j->posicao.x,j->posicao.y},futura=j->ponto_tomada;
    int d=uvria_XMATH_Distance(&pos,&futura);
    if(d>(int)((uint32_t)uvria_cBall.rapidez*(duplo?30u:60u)))futura=pos;
    uvria_TPoint ponto={jogo.x,jogo.y};d=uvria_XMATH_Distance(&futura,&ponto);
    int f=uvria_XMATH_InterpolateClamp(d,0,duplo?0x190000:0xf0000,duplo?0:6,30);
    e->rot=(int16_t)uvria_XMATH_ArcTan(dif_toque(futura.y,jogo.y),dif_toque(jogo.x,futura.x));
    e->novo[duplo?2:1]=1;e->forca=(int16_t)((uint32_t)f<<4);
}
static void jogo_toque(uvria_Toques_3 *t,uvria_EntradaToque_3 *e,uvria_ControlePartida_3 *c){
    bool parada=uvria_tGame.bola_parada&&c->jogador==uvria_tGame.elenco[uvria_tGame.lado][uvria_tGame.numero];
    memset(e->baixo,0,5);memset(e->novo,0,5);memset(e->solto,0,5);
    alvo_toque(t,e,parada);
    if(t->extra.duplo){
       uvria_CPlayer_3 *j=c->fixo<0?uvria_tGame.pressao[c->lado]:c->jogador;
       uvria_TPoint inicio=t->extra.inicio,tela;uvria_TPoint3D jogo;
       uvria_GFXCAMERA_ScreenToGame(&jogo,&inicio,0);uvria_GFXCAMERA_GameToScreen(&tela,&j->posicao);
       if(uvria_XMATH_Distance(&inicio,&tela)<32&&j->cabeca_presa){e->novo[4]=1;e->drible=6;return;}
       passe_toque(j,jogo,e,true);return;
    }
    if(!t->extra.soltou)return;
    uvria_TPoint inicio=t->extra.inicio,atual;
    if(t->extra.tempo<6){atual=t->extra.atual;}
    if(t->extra.tempo<6&&uvria_XMATH_Distance(&inicio,&atual)<32){
       uvria_TPoint tela;uvria_TPoint3D jogo;
       uvria_GFXCAMERA_GameToScreen(&tela,&c->jogador->posicao);uvria_GFXCAMERA_ScreenToGame(&jogo,&inicio,0);
       if(uvria_XMATH_Distance(&tela,&atual)>=32||(c->fixo>=0&&!c->jogador->cabeca_presa))passe_toque(c->jogador,jogo,e,false);
       e->novo[3]=1;e->toque=(uvria_TPoint){jogo.x/256,jogo.y/256};
    }
    if(t->extra.tempo>19||!t->extra.gesto)return;
    inicio=t->extra.inicio;atual=t->extra.atual;
    if(parada){uvria_TPoint tela;uvria_GFXCAMERA_GameToScreen(&tela,&uvria_cBall.posicao);
      if(abs_toque(dif_toque(tela.x,inicio.x))>64||inicio.y<dif_toque(tela.y,32))return;}
    uvria_TPoint3D de,ate;
    uvria_GFXCAMERA_ScreenToGame(&de,&inicio,0);uvria_GFXCAMERA_ScreenToGame(&ate,&atual,1);
    int d=uvria_XMATH_Distance(&inicio,&atual);
    int f=uvria_XMATH_InterpolateClamp(d,48,192,0,30);
    if(f<5)return;
    e->rot=(int16_t)uvria_XMATH_ArcTan(dif_toque(de.y,ate.y),dif_toque(ate.x,de.x));
    e->novo[0]=1;e->forca=(int16_t)((uint32_t)f<<4);
}
/* _Z25XCTRL_TouchProcessHWExtrav @001a71d0
 * Cobertura parcial justificada: o caminho default 0x1a76b4..0x1a76c8 exige gesto fora de 1..4, mas a própria rotina zera o gesto e só pode gravar 1, 2, 3 ou 4; o switch só é alcançado com gesto não nulo. Seis instruções impossíveis. */
void uvria_XCTRL_TouchProcessHWExtra(void){
    uvria_Toques_3 *t=&uvria_touch_hardware;uvria_EntradaToque_3 *e=&uvria_s_tHWInputData[0];
    gesto_toque(t);botoes_toque(t,e);analogico_toque(t,e);posicao_toque(t,e);
    uvria_ControlePartida_3 *c=uvria_tGame.controle;
    if(c&&c->opcoes[0]&&uvria_CGameLoop_s_eDisplayHelp==-1)jogo_toque(t,e,c);
}

#include "uvria_XGSInput.h"
UVRIA_JOGO(dado_007143f0) extern uvria_TPoint uvria_touch_zoom[2];
UVRIA_JOGO(XCTRL_vAnalogueTouchPointDefault) extern uvria_TPoint uvria_XCTRL_vAnalogueTouchPointDefault;
UVRIA_JOGO(_ZN8CContext16s_fHardwareWidthE) extern float uvria_CContext_s_fHardwareWidth;
UVRIA_JOGO(_ZN8CContext17s_fHardwareHeightE) extern float uvria_CContext_s_fHardwareHeight;
UVRIA_JOGO(_Z22XGSInput_GetTouchEventv) extern void uvria_XGSInput_GetTouchEvent(uvria_EventoToque *saida);
static void reseta_zoom_toque(void){
    uvria_touch_zoom[0]=(uvria_TPoint){-1,-1};uvria_touch_zoom[1]=(uvria_TPoint){-1,-1};
}
static void zoom_toque(const uvria_EventoToque *ev,int *total,int *lado,bool *limpa){
    uvria_TPoint p={trunc_toque(ev->x),trunc_toque(ev->y)};
    if((ev->tipo|2)==3){*limpa=true;return;}
    if(*total==1){
       if(*lado==0||*lado==1){
          uvria_TPoint q=uvria_touch_zoom[*lado];
          if((float)abs_toque(trunc_toque((float)q.x-ev->x))>=250.f||
             (float)abs_toque(trunc_toque((float)q.y-ev->y))>=250.f){
             *total=2;uvria_touch_zoom[*lado^1]=p;
          }
       }
    }else if(*total==0){
       const volatile uvria_TPoint *z=uvria_touch_zoom;
       int x=z[0].x,y=0;
       if(x>=0)y=z[0].y;
       if(x>=0&&y!=0&&(float)abs_toque(trunc_toque((float)x-ev->x))<250.f&&trunc_toque((float)y-ev->y)!=0)*lado=0;
       else {uvria_TPoint b=z[1];
          if((b.x|b.y)>=0&&(float)abs_toque(trunc_toque((float)b.x-ev->x))<250.f)*lado=trunc_toque((float)b.y-ev->y)!=0;
          else *lado=0;
       }
       *total=1;uvria_touch_zoom[*lado]=p;
    }
}
static uvria_TPoint escala_toque(uvria_TPoint p){
    const volatile float *vw=&uvria_CContext_s_fViewportWidth,*vh=&uvria_CContext_s_fViewportHeight,*hw=&uvria_CContext_s_fHardwareWidth,*hh=&uvria_CContext_s_fHardwareHeight;
    return (uvria_TPoint){
        trunc_toque((float)p.x*(*vw)/(float)trunc_toque(*hw)),
        trunc_toque((float)p.y*(*vh)/(float)trunc_toque(*hh))};
}
static uvria_ToqueIndividual_3 *individual_toque(uvria_Toques_3 *t,int i){
    if(i==0)return &t->principal;if(i==1)return &t->analogico;return &t->terceiro;
}
static uvria_TPoint padrao_toque(void){const volatile uvria_TPoint *p=&uvria_XCTRL_vAnalogueTouchPointDefault;return *p;}
static int seleciona_toque(uvria_Toques_3 *t,uvria_TPoint *p,bool analogico,int tipo){
    if(analogico&&tipo==0){
       int i=0;
       if(!t->analogico.tocando&&uvria_XMATH_Distance(p,&uvria_XCTRL_vAnalogueTouchPointDefault)<128){
          uvria_ControlePartida_3 *c=uvria_tGame.controle;
          uvria_XCTRL_vAnalogueTouchPointCentre=c&&c->extra?padrao_toque():*p;i=1;
       }
       individual_toque(t,i)->tocando=1;return i;
    }
    if(!analogico&&!t->principal.tocando)return 0;
    if(!analogico&&tipo==0){t->terceiro.tocando=1;return 2;}
    int melhor=INT32_MAX,i=0;
    if(t->principal.tocando)melhor=uvria_XMATH_Distance(p,&t->principal.atual);
    if(t->analogico.tocando){int d=uvria_XMATH_Distance(p,&t->analogico.atual);if(d<melhor){i=1;melhor=d;}}
    if(t->terceiro.tocando&&uvria_XMATH_Distance(p,&t->terceiro.atual)<melhor)i=2;
    return i;
}
static void resume_individual_toque(uvria_ToqueIndividual_3 *t,int i,const uvria_EventoToque eventos[10],int n){
    uint8_t tipos[4]={0};
    int x=0,y=0;
    for(int j=0;j<n;j++){
       /* Defeito da original: o tipo do evento é usado diretamente como índice; os eventos enviados pelo produtor têm tipo entre 0 e 3. */
       tipos[eventos[j].tipo]=1;
       x=trunc_toque((float)x+eventos[j].x);y=trunc_toque((float)y+eventos[j].y);
    }
    if(n)t->atual=escala_toque((uvria_TPoint){x/n,y/n});
    t->soltou=0;t->apertou=0;t->duplo=0;
    if(tipos[0]){t->tocando=1;t->soltou=0;t->apertou=1;t->tempo=0;}
    if(tipos[2]){t->tocando=1;t->soltou=0;t->apertou=tipos[0];}
    if(tipos[1])t->soltou=1;
    if(tipos[1]||tipos[3]){
       t->tocando=0;t->apertou=0;reseta_zoom_toque();
       if(tipos[1]&&t->intervalo<10)t->duplo=1;
       // Um gesto interrompido pelo sistema encerra a janela do toque duplo.
       if(tipos[3])t->intervalo=10;
       else if(t->tempo<6)t->intervalo=0;
       if(i==1)uvria_XCTRL_vAnalogueTouchPointCentre=padrao_toque();
    }
    if(tipos[0])t->inicio=t->atual;
    if(t->tocando)t->tempo=(int)((unsigned)t->tempo+1u);
    t->intervalo=(int)((unsigned)t->intervalo+1u);
}
static void agrega_toque(uvria_Toques_3 *t){
    if(t->principal.tocando&&t->analogico.tocando){
       t->extra=t->analogico;
       t->extra.atual.x=(int)((unsigned)t->analogico.atual.x+(unsigned)t->principal.atual.x)/2;
       t->extra.atual.y=(int)((unsigned)t->analogico.atual.y+(unsigned)t->principal.atual.y)/2;
       if(t->principal.tempo>t->extra.tempo)t->extra.tempo=t->principal.tempo;
       if(t->principal.gesto>t->extra.gesto)t->extra.gesto=t->principal.gesto;
    }else if(t->principal.tocando||t->principal.apertou||t->principal.soltou)t->extra=t->principal;
    else t->extra=t->analogico;
}
/* _Z20XCTRL_TouchProcessHWv @001a63d0
 * Mutantes equivalentes: dimensões [3] ou [10] acrescidas em um não criam novos grupos/amostras, pois os limites das iterações continuam 3 e 10. O sentinela lado=-1 ou -2 é substituído antes de total passar de zero; nenhum dos dois sentinelas é usado como índice.
 * Cobertura 98% justificada: 0x1a6878 (5 instruções) procura o terceiro toque quando o analógico está ativo; o terceiro é zerado no início e só ativado na modalidade sem analógico. 0x1a68e8 (8 instruções) procura o toque analógico na modalidade sem analógico; nessa modalidade ele é zerado no início e não pode ser ativado. A modalidade é calculada uma única vez antes da fila e permanece constante. */
void uvria_XCTRL_TouchProcessHW(void){
    uvria_Toques_3 *t=&uvria_touch_hardware;
    uvria_ControlePartida_3 *c=uvria_tGame.controle;
    bool analogico=c&&!c->opcoes[0]&&(!uvria_tGame.bola_parada||c->jogador!=uvria_tGame.elenco[uvria_tGame.lado][uvria_tGame.numero]);
    t->terceiro.tocando=t->terceiro.apertou=t->terceiro.soltou=0;t->terceiro.inicio=(uvria_TPoint){0,0};t->terceiro.atual=(uvria_TPoint){0,0};
    if(!analogico){t->analogico.tocando=t->analogico.apertou=t->analogico.soltou=0;uvria_XCTRL_vAnalogueTouchPointCentre=padrao_toque();}
    uvria_EventoToque eventos[3][10],ev;int quantos[3]={0};int total=0,lado=-1;bool limpa=false;
    uvria_XGSInput_GetTouchEvent(&ev);
    while(ev.tipo!=-1){
       zoom_toque(&ev,&total,&lado,&limpa);
       uvria_TPoint p=escala_toque((uvria_TPoint){trunc_toque(ev.x),trunc_toque(ev.y)});
       static int canal[2]={-1,-1};
       unsigned origem=(unsigned)ev.reservado_10-1u;
       int i;
       if(origem<2){
          if(ev.tipo==0) {
             i=seleciona_toque(t,&p,analogico,0);
             if(i==canal[origem^1] && i==0)i=2;
             canal[origem]=i;
          }else{
             i=canal[origem];
             if(i<0){uvria_XGSInput_GetTouchEvent(&ev);continue;}
             if(ev.tipo==1||ev.tipo==3)canal[origem]=-1;
          }
       }else i=seleciona_toque(t,&p,analogico,ev.tipo);
       if(quantos[i]<10)eventos[i][quantos[i]++]=ev;
       uvria_XGSInput_GetTouchEvent(&ev);
    }
    if(limpa)reseta_zoom_toque();
    for(int i=0;i<3;i++)resume_individual_toque(individual_toque(t,i),i,eventos[i],quantos[i]);
    agrega_toque(t);
}
