// Compilar com -fno-objc-arc. As chamadas a UIKit/EAGL ficam confinadas a este arquivo.
#import "headers/apple.h"
#include "identidade.h"
#include <stdio.h>
#include <unistd.h>
#include <math.h>
#include "visor.h"
static EAGLContext *contexto;
static CADisplayLink *relogio;
static BOOL iniciado, suspenso, recebeuQuadro;
static int reservar(void *v){return [contexto renderbufferStorage:GL_RENDERBUFFER fromDrawable:(CAEAGLLayer *)v];}
static int exibir(void *v){(void)v;return [contexto presentRenderbuffer:GL_RENDERBUFFER];}

// O motor escolhe o analógico e os botões pelas coordenadas. O UIKit mantém
// cada contato vivo até a soltura. Enviamos um evento por dedo, inclusive no cancelamento.
typedef struct { UITouch *dedo; float x,y; } Contato;
static Contato contatos[2];
static void soltarContatos(void){
    for(int i=0;i<2;i++)if(contatos[i].dedo){
#if UVRIA_CONTATOS
        uvria_toque(contatos[i].x,contatos[i].y,3+4*i);
#else
        uvria_toque(contatos[i].x,contatos[i].y,1);
#endif
        contatos[i].dedo=nil;
    }
}
@interface UvriaCampo:UIView
@end
@implementation UvriaCampo
+ (Class)layerClass{return [CAEAGLLayer class];}
- (void)enviar:(NSSet *)toques acao:(int)acao{
    if(!iniciado || suspenso || !recebeuQuadro)return;
    NSArray *todos=[toques allObjects];
    for(NSUInteger n=0;n<[todos count];n++){
        UITouch *dedo=[todos objectAtIndex:n];
        Contato *c=NULL;
        for(int i=0;i<2;i++){
            if(contatos[i].dedo==dedo){c=&contatos[i];break;}
            if(!c&&!acao&&!contatos[i].dedo)c=&contatos[i];
        }
        if(!c)continue;
        CGPoint p=[dedo locationInView:self];
        c->x=fmin(LARGURA-1,fmax(0,p.x));c->y=fmin(ALTURA-1,fmax(0,p.y));
        c->dedo=acao==1||acao==3?nil:dedo;
#if UVRIA_CONTATOS
        // O slot acompanha a identidade do UITouch mesmo quando os dedos se cruzam.
        uvria_toque(c->x,c->y,acao+4*(int)(c-contatos));
#else
        uvria_toque(c->x,c->y,acao);
#endif
    }
}
- (void)touchesBegan:(NSSet *)t withEvent:(UIEvent *)e{[self enviar:t acao:0];}
- (void)touchesMoved:(NSSet *)t withEvent:(UIEvent *)e{[self enviar:t acao:2];}
- (void)touchesEnded:(NSSet *)t withEvent:(UIEvent *)e{[self enviar:t acao:1];}
- (void)touchesCancelled:(NSSet *)t withEvent:(UIEvent *)e{[self enviar:t acao:UVRIA_CONTATOS?3:1];}
@end

@interface UvriaControle:UIViewController { UvriaCampo *campo; UIImageView *marca; unsigned apresentados; }
@end
@implementation UvriaControle
- (BOOL)prefersStatusBarHidden{return YES;}
#if UVRIA_CONTATOS
// O primeiro gesto é entregue ao jogo. Um segundo gesto continua acessível ao sistema.
- (UIRectEdge)preferredScreenEdgesDeferringSystemGestures{return UIRectEdgeLeft|UIRectEdgeRight|UIRectEdgeBottom;}
- (BOOL)prefersHomeIndicatorAutoHidden{return NO;}
#else
- (BOOL)prefersHomeIndicatorAutoHidden{return YES;}
#endif
- (void)viewDidLoad{
    [super viewDidLoad];
    [[self view] setBackgroundColor:[UIColor blackColor]];
#if UVRIA_NORMAL
    CGRect limites=[[UIScreen mainScreen] bounds];
    double maior=fmax(limites.size.width,limites.size.height);
    double menor=fmin(limites.size.width,limites.size.height);
    if(menor>0)uvria_largura=2*(int)(0.5+fmin(1024.,fmax(480.,360.*maior/menor)));
#endif
    campo=[[UvriaCampo alloc] initWithFrame:(CGRect){{0,0},{LARGURA,ALTURA}}];
    [campo setOpaque:YES];
    [campo setMultipleTouchEnabled:YES];
    [[self view] addSubview:campo];
    [campo setContentScaleFactor:1];
    [[campo layer] setContentsScale:1];
    // A assinatura fica visível enquanto o motor já carrega os recursos.
    marca=[[UIImageView alloc] initWithImage:[UIImage imageNamed:@"UvriaMarca.png"]];
    [marca setContentMode:UIViewContentModeScaleAspectFit];
    [marca setBackgroundColor:[UIColor blackColor]];
    [[self view] addSubview:marca];
}
- (void)viewDidLayoutSubviews{
    [super viewDidLayoutSubviews];
    CGRect r=[[self view] bounds];
    if(marca)[marca setFrame:r];
#if UVRIA_NORMAL
    if(r.size.width<=0||r.size.height<=0)return;
#if UVRIA_CONTATOS
    if(!iniciado && r.size.width>r.size.height){
        extern float uvria_rodape_ios;
        UIEdgeInsets area=[[self view] safeAreaInsets];
        double altura=area.bottom*320./r.size.height;
        uvria_rodape_ios=area.bottom>0?(float)fmin(16.,fmax(8.,(int)(altura+0.5)-4)):0.f;
    }
#endif
    [campo setCenter:(CGPoint){r.origin.x+r.size.width*.5,r.origin.y+r.size.height*.5}];
    [campo setTransform:(CGAffineTransform){r.size.width/LARGURA,0,0,r.size.height/ALTURA,0,0}];
#else
    UIEdgeInsets borda=[[self view] safeAreaInsets];
    double w=r.size.width-borda.left-borda.right,h=r.size.height-borda.top-borda.bottom;
    if(w<=0||h<=0)return;
    double k=fmin(w/LARGURA,h/ALTURA);
    [campo setCenter:(CGPoint){r.origin.x+borda.left+0.5*w,r.origin.y+borda.top+0.5*h}];
    [campo setTransform:(CGAffineTransform){k,0,0,k,0,0}];
#endif
}
- (void)falha:(int)n{
    [relogio setPaused:YES];
    uvria_log("Falha da apresentação %d",n);
    FILE *log=fopen("inicio.txt","a");
    if(log){fprintf(log,"Falha %d\n",n);fclose(log);}
    NSString *texto=[NSString stringWithFormat:@"Código %d. Confira o diagnóstico em Arquivos > No Meu iPhone > Uvria 15.",n];
    [self presentViewController:[UIAlertController alertControllerWithTitle:@"O jogo não pôde continuar" message:texto preferredStyle:1] animated:YES completion:nil];
}
- (void)viewDidAppear:(BOOL)a{
    [super viewDidAppear:a];
    if(relogio)return;
    NSString *docs=[NSHomeDirectory() stringByAppendingPathComponent:@"Documents"];
    if(chdir([docs fileSystemRepresentation])){[self falha:30];return;}
#if UVRIA_CONTATOS
#if UVRIA_HISTORICO
    (void)rename("inicio-anterior.txt","inicio-anterior-2.txt");
#endif
    (void)rename("inicio.txt","inicio-anterior.txt");
#endif
    FILE *log=fopen("inicio.txt","w");
    if(log){fprintf(log,UVRIA_APP " • " UVRIA_MOTOR " " UVRIA_VERSAO " • abrindo o contexto gráfico\n");fclose(log);}
    contexto=[[EAGLContext alloc] initWithAPI:kEAGLRenderingAPIOpenGLES2];
    if(!contexto||![EAGLContext setCurrentContext:contexto]){[self falha:31];return;}
    [campo setContentScaleFactor:1];[[campo layer] setContentsScale:1];
    unsigned fb=0;
    int erro=uvria_visor_criar([campo layer],reservar,exibir,&fb);
    if(erro){[self falha:erro];return;}
    NSString *bundle=[[[NSBundle mainBundle] bundlePath] stringByAppendingPathComponent:@"Jogo"];
#if UVRIA_NORMAL
    BOOL novo=![[NSUserDefaults standardUserDefaults] boolForKey:@"PerfilAnterior"];
#else
    BOOL novo=[[NSUserDefaults standardUserDefaults] boolForKey:@"PerfilLimpo"];
#endif
#if UVRIA_EFEITOS
    extern void uvria_silenciar(int);
    uvria_silenciar([[NSUserDefaults standardUserDefaults] boolForKey:@"SemEfeitos"]);
#endif
    erro=uvria_abrir([bundle fileSystemRepresentation],novo?"Carreira":"Teste",fb,!novo);
    if(erro){[self falha:erro];return;}
    iniciado=YES;
    relogio=[[CADisplayLink displayLinkWithTarget:self selector:@selector(atualizar:)] retain];
    [relogio setPreferredFramesPerSecond:60];
    [relogio addToRunLoop:[NSRunLoop mainRunLoop] forMode:NSRunLoopCommonModes];
}
- (void)atualizar:(CADisplayLink *)sender{
    if(!iniciado||suspenso)return;
    if(![EAGLContext setCurrentContext:contexto]||!uvria_visor_desenhar()){[self falha:32];return;}
    if(marca && ++apresentados>=60){
        [marca removeFromSuperview];[marca release];marca=nil;
    }
    recebeuQuadro=marca==nil;
}
@end

@interface UvriaApp:NSObject<UIApplicationDelegate>
@property(nonatomic,retain) UIWindow *window;
@end
@implementation UvriaApp
@synthesize window;
- (BOOL)application:(UIApplication *)app didFinishLaunchingWithOptions:(NSDictionary *)opcoes{
    window=[[UIWindow alloc] initWithFrame:[[UIScreen mainScreen] bounds]];
    UvriaControle *controle=[[UvriaControle alloc] init];
    [window setRootViewController:controle];[controle release];
    [window makeKeyAndVisible];return YES;
}
- (void)applicationWillResignActive:(UIApplication *)app{
    if(iniciado)soltarContatos();
    suspenso=YES;
    [relogio setPaused:YES];
    if(iniciado){[EAGLContext setCurrentContext:contexto];uvria_ativo(0);glFinish();[EAGLContext setCurrentContext:nil];}
}
- (void)applicationDidBecomeActive:(UIApplication *)app{
    if(iniciado){[EAGLContext setCurrentContext:contexto];uvria_ativo(1);}
    suspenso=NO;
    [relogio setPaused:NO];
}
- (void)applicationWillTerminate:(UIApplication *)app{
    [relogio invalidate];
    if(iniciado&&!suspenso){[EAGLContext setCurrentContext:contexto];uvria_fechar();uvria_visor_liberar();}
}
@end
int main(int argc,char **argv){
    @autoreleasepool{return UIApplicationMain(argc,argv,nil,@"UvriaApp");}
}
