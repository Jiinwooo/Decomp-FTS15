/* Confirma a avaliação do jogo. As chamadas da plataforma são simuladas na prova. */
#include "uvria_CMyProfile.h"
typedef struct uvria_JNIReview uvria_JNIReview;
typedef struct {void *antes_metodo[113];void *(*GetStaticMethodID)(uvria_JNIReview *,void *,const char *,const char *);
 void *antes_string[53];void *(*NewStringUTF)(uvria_JNIReview *,const char *);} uvria_VTReview;
struct uvria_JNIReview {const uvria_VTReview *vt;};
UVRIA_LAYOUT32(uvria_VTReview,NewStringUTF,0x29c);
UVRIA_JOGO(MP_cMyProfile) extern uvria_CMyProfile uvria_MP_cMyProfile;
UVRIA_JOGO(_ZN7CConfig6GetVarE20EConfigGameVariables) extern int uvria_CConfig_GetVar(int);
UVRIA_JOGO(_ZN8CCredits10AddCreditsEibbb) extern void uvria_CCredits_AddCredits(int,bool,bool,bool);
UVRIA_JOGO(_ZN10CMyProfile4SaveEv) extern bool uvria_CMyProfile_Save(uvria_CMyProfile *);
UVRIA_JOGO(_Z17AndroidApp_GetJNIv) extern uvria_JNIReview *uvria_AndroidApp_GetJNI(void);
UVRIA_JOGO(_Z24AndroidApp_FindJavaClassPKc) extern void *uvria_AndroidApp_FindJavaClass(const char *);
UVRIA_JOGO(_ZN7_JNIEnv20CallStaticVoidMethodEP7_jclassP10_jmethodIDz) extern void uvria__JNIEnv_CallStaticVoidMethod(uvria_JNIReview *,void *,void *,...);
extern int sprintf(char *,const char *,...);
/* _Z15ReviewRequestCBiPv @0018ed60 : o caminho de erro do protetor de pilha não é um fluxo válido.
*/
int uvria_ReviewRequestCB(int escolha,void *dados)
{
    (void)dados;if(escolha)return 0;
    if(uvria_CConfig_GetVar(21))uvria_CCredits_AddCredits(uvria_CConfig_GetVar(21),false,false,true);
    uvria_MP_cMyProfile.desconhecido_8a88 = 0x82a;
    uvria_CMyProfile_Save(&uvria_MP_cMyProfile);
    char endereco[128];sprintf(endereco,"%s/appreview.html","http://s3.ftpub.net/fts15a");
    uvria_JNIReview *jni=uvria_AndroidApp_GetJNI();uvria_AndroidApp_FindJavaClass("MainActivity");
    void *cls=uvria_AndroidApp_FindJavaClass("URLManager");
    void *id=jni->vt->GetStaticMethodID(jni,cls,"OpenWebpage","(Ljava/lang/String;Z)V");
    void *texto=jni->vt->NewStringUTF(jni,endereco);uvria__JNIEnv_CallStaticVoidMethod(jni,cls,id,texto,1);return 0;
}
