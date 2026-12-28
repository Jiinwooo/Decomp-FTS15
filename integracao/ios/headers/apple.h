// Assinaturas de APIs públicas para a compilação Linux, como no teste EAGL do BP3.
// Em um Mac o SDK fornece os tipos diretamente.
#if __has_include(<UIKit/UIKit.h>)
#import <UIKit/UIKit.h>
#import <QuartzCore/QuartzCore.h>
#import <OpenGLES/EAGL.h>
#import <OpenGLES/ES2/gl.h>
#else
#import <objc/NSObject.h>
#include <GLES2/gl2.h>
typedef unsigned long NSUInteger;
typedef NSUInteger UIRectEdge;
enum { UIRectEdgeLeft=2, UIRectEdgeBottom=4, UIRectEdgeRight=8 };
typedef long NSInteger;
typedef double CGFloat;
typedef struct CGPoint {CGFloat x,y;} CGPoint;
typedef struct CGSize {CGFloat width,height;} CGSize;
typedef struct CGRect {CGPoint origin;CGSize size;} CGRect;
typedef struct CGAffineTransform {CGFloat a,b,c,d,tx,ty;} CGAffineTransform;
typedef struct UIEdgeInsets {CGFloat top,left,bottom,right;} UIEdgeInsets;
@class NSString, NSDictionary, UIApplication, UIEvent, UIWindow, NSSet, UIViewController;
extern int UIApplicationMain(int,char **,NSString *,NSString *);
extern NSString *NSHomeDirectory(void);
extern NSString *const NSRunLoopCommonModes;
@interface NSString:NSObject
+ (instancetype)stringWithFormat:(NSString *)formato,...;
- (const char *)fileSystemRepresentation;
- (NSString *)stringByAppendingPathComponent:(NSString *)item;
@end
@interface NSBundle:NSObject
+ (instancetype)mainBundle;
- (NSString *)bundlePath;
@end
@interface NSRunLoop:NSObject
+ (instancetype)mainRunLoop;
@end
@interface NSUserDefaults:NSObject
+ (instancetype)standardUserDefaults;
- (BOOL)boolForKey:(NSString *)nome;
@end
@interface NSArray:NSObject
- (NSUInteger)count;
- (id)objectAtIndex:(NSUInteger)i;
@end
@interface NSSet:NSObject
- (NSArray *)allObjects;
@end
@interface CALayer:NSObject
- (void)setContentsScale:(CGFloat)v;
@end
@interface CAEAGLLayer:CALayer
@end
@interface CADisplayLink:NSObject
+ (instancetype)displayLinkWithTarget:(id)target selector:(SEL)s;
- (void)addToRunLoop:(NSRunLoop *)loop forMode:(NSString *)modo;
- (void)setPreferredFramesPerSecond:(NSInteger)n;
- (void)setPaused:(BOOL)p;
- (void)invalidate;
@end
@interface EAGLContext:NSObject
+ (BOOL)setCurrentContext:(EAGLContext *)e;
- (instancetype)initWithAPI:(NSUInteger)api;
- (BOOL)renderbufferStorage:(unsigned int)alvo fromDrawable:(CAEAGLLayer *)layer;
- (BOOL)presentRenderbuffer:(unsigned int)alvo;
@end
enum {kEAGLRenderingAPIOpenGLES2=2};
@interface UIColor:NSObject
+ (instancetype)blackColor;
@end
@interface UIScreen:NSObject
+ (instancetype)mainScreen;
- (CGRect)bounds;
@end
@interface UIView:NSObject
+ (Class)layerClass;
- (instancetype)initWithFrame:(CGRect)r;
- (void)setOpaque:(BOOL)o;
- (void)setMultipleTouchEnabled:(BOOL)multi;
- (void)setBackgroundColor:(UIColor *)cor;
- (void)setFrame:(CGRect)r;
- (void)setContentMode:(NSInteger)modo;
- (void)removeFromSuperview;
- (void)setContentScaleFactor:(CGFloat)k;
- (void)setCenter:(CGPoint)c;
- (void)setTransform:(CGAffineTransform)t;
- (CGRect)bounds;
- (UIEdgeInsets)safeAreaInsets;
- (CALayer *)layer;
- (void)addSubview:(UIView *)v;
@end
enum {UIViewContentModeScaleAspectFit=1};
@interface UIImage:NSObject
+ (instancetype)imageNamed:(NSString *)nome;
@end
@interface UIImageView:UIView
- (instancetype)initWithImage:(UIImage *)imagem;
@end
@interface UIViewController:NSObject
- (UIView *)view;
- (void)viewDidLoad;
- (void)viewDidLayoutSubviews;
- (void)viewDidAppear:(BOOL)a;
- (void)presentViewController:(UIViewController *)vc animated:(BOOL)a completion:(void *)b;
@end
@interface UIAlertController:UIViewController
+ (instancetype)alertControllerWithTitle:(NSString *)t message:(NSString *)msg preferredStyle:(NSInteger)e;
@end
@interface UIWindow:UIView
- (void)setRootViewController:(UIViewController *)vc;
- (void)makeKeyAndVisible;
@end
@interface UITouch:NSObject
- (CGPoint)locationInView:(UIView *)view;
@end
@protocol UIApplicationDelegate <NSObject>
@end
#endif
