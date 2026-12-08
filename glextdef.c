#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif
#include <stddef.h>
#include <gl/gl.h>
#include <gl/glu.h>
#include "glext.h"

PFNGLACTIVETEXTUREARBPROC             glActiveTextureARB            ;
PFNGLCLIENTACTIVETEXTUREARBPROC       glClientActiveTextureARB      ;
PFNGLMULTITEXCOORD2FPROC              glMultiTexCoord2f             ;
PFNGLMULTITEXCOORD3FPROC              glMultiTexCoord3f             ;
PFNGLMULTITEXCOORD2FVPROC             glMultiTexCoord2fv            ;
PFNGLMULTITEXCOORD3FVPROC             glMultiTexCoord3fv            ;
PFNGLDELETEOBJECTARBPROC              glDeleteObjectARB             ;
PFNGLCREATEPROGRAMOBJECTARBPROC       glCreateProgramObjectARB      ;
PFNGLUSEPROGRAMOBJECTARBPROC          glUseProgramObjectARB         ;
PFNGLCREATESHADEROBJECTARBPROC        glCreateShaderObjectARB       ;
PFNGLSHADERSOURCEARBPROC              glShaderSourceARB             ;
PFNGLCOMPILESHADERARBPROC             glCompileShaderARB            ;
PFNGLGETINFOLOGARBPROC                glGetInfoLogARB               ;
PFNGLATTACHOBJECTARBPROC              glAttachObjectARB             ;
PFNGLLINKPROGRAMARBPROC               glLinkProgramARB              ;
PFNGLGETOBJECTPARAMETERIVARBPROC      glGetObjectParameterivARB     ;
PFNGLGETUNIFORMLOCATIONARBPROC        glGetUniformLocationARB       ;
PFNGLUNIFORM1IARBPROC                 glUniform1iARB                ;
PFNGLUNIFORM1FARBPROC                 glUniform1fARB                ;
PFNGLUNIFORM2FVARBPROC                glUniform2fvARB               ;
PFNGLUNIFORM3FVARBPROC                glUniform3fvARB               ;
PFNGLPROGRAMSTRINGARBPROC             glProgramStringARB            ;
PFNGLGETPROGRAMSTRINGARBPROC          glGetProgramStringARB         ;
PFNGLBINDPROGRAMARBPROC               glBindProgramARB              ;
PFNGLDELETEPROGRAMSARBPROC            glDeleteProgramsARB           ;
PFNGLGENPROGRAMSARBPROC               glGenProgramsARB              ;
PFNGLISPROGRAMARBPROC                 glIsProgramARB                ;
PFNGLGETPROGRAMIVARBPROC              glGetProgramivARB             ;
PFNGLPROGRAMENVPARAMETER4FARBPROC     glProgramEnvParameter4fARB    ;
PFNGLPROGRAMENVPARAMETER4FVARBPROC    glProgramEnvParameter4fvARB   ;
PFNGLPROGRAMLOCALPARAMETER4FARBPROC   glProgramLocalParameter4fARB  ;
PFNGLPROGRAMLOCALPARAMETER4FVARBPROC  glProgramLocalParameter4fvARB ;


void glextdefInit(void)
{
   glActiveTextureARB           = (PFNGLACTIVETEXTUREARBPROC           ) wglGetProcAddress("glActiveTextureARB");
   glClientActiveTextureARB     = (PFNGLCLIENTACTIVETEXTUREARBPROC     ) wglGetProcAddress("glClientActiveTextureARB");
   glMultiTexCoord2f            = (PFNGLMULTITEXCOORD2FPROC            ) wglGetProcAddress("glMultiTexCoord2f");
   glMultiTexCoord3f            = (PFNGLMULTITEXCOORD3FPROC            ) wglGetProcAddress("glMultiTexCoord3f");
   glMultiTexCoord2fv           = (PFNGLMULTITEXCOORD2FVPROC           ) wglGetProcAddress("glMultiTexCoord2fv");
   glMultiTexCoord3fv           = (PFNGLMULTITEXCOORD3FVPROC           ) wglGetProcAddress("glMultiTexCoord3fv");
   glDeleteObjectARB            = (PFNGLDELETEOBJECTARBPROC            ) wglGetProcAddress("glDeleteObjectARB");
   glCreateProgramObjectARB     = (PFNGLCREATEPROGRAMOBJECTARBPROC     ) wglGetProcAddress("glCreateProgramObjectARB");
   glUseProgramObjectARB        = (PFNGLUSEPROGRAMOBJECTARBPROC        ) wglGetProcAddress("glUseProgramObjectARB");
   glCreateShaderObjectARB      = (PFNGLCREATESHADEROBJECTARBPROC      ) wglGetProcAddress("glCreateShaderObjectARB");
   glShaderSourceARB            = (PFNGLSHADERSOURCEARBPROC            ) wglGetProcAddress("glShaderSourceARB");
   glCompileShaderARB           = (PFNGLCOMPILESHADERARBPROC           ) wglGetProcAddress("glCompileShaderARB");
   glGetInfoLogARB              = (PFNGLGETINFOLOGARBPROC              ) wglGetProcAddress("glGetInfoLogARB");
   glAttachObjectARB            = (PFNGLATTACHOBJECTARBPROC            ) wglGetProcAddress("glAttachObjectARB");
   glLinkProgramARB             = (PFNGLLINKPROGRAMARBPROC             ) wglGetProcAddress("glLinkProgramARB");
   glGetObjectParameterivARB    = (PFNGLGETOBJECTPARAMETERIVARBPROC    ) wglGetProcAddress("glGetObjectParameterivARB");
   glGetUniformLocationARB      = (PFNGLGETUNIFORMLOCATIONARBPROC      ) wglGetProcAddress("glGetUniformLocationARB");
   glUniform1iARB               = (PFNGLUNIFORM1IARBPROC               ) wglGetProcAddress("glUniform1iARB");
   glUniform1fARB               = (PFNGLUNIFORM1FARBPROC               ) wglGetProcAddress("glUniform1fARB");
   glUniform2fvARB              = (PFNGLUNIFORM2FVARBPROC              ) wglGetProcAddress("glUniform2fvARB");
   glUniform3fvARB              = (PFNGLUNIFORM3FVARBPROC              ) wglGetProcAddress("glUniform3fvARB");
   glProgramStringARB           = (PFNGLPROGRAMSTRINGARBPROC           ) wglGetProcAddress("glProgramStringARB");
   glGetProgramStringARB        = (PFNGLGETPROGRAMSTRINGARBPROC        ) wglGetProcAddress("glGetProgramStringARB");
   glBindProgramARB             = (PFNGLBINDPROGRAMARBPROC             ) wglGetProcAddress("glBindProgramARB");
   glDeleteProgramsARB          = (PFNGLDELETEPROGRAMSARBPROC          ) wglGetProcAddress("glDeleteProgramsARB");
   glGenProgramsARB             = (PFNGLGENPROGRAMSARBPROC             ) wglGetProcAddress("glGenProgramsARB");
   glIsProgramARB               = (PFNGLISPROGRAMARBPROC               ) wglGetProcAddress("glIsProgramARB");
   glGetProgramivARB            = (PFNGLGETPROGRAMIVARBPROC            ) wglGetProcAddress("glGetProgramivARB");
   glProgramEnvParameter4fARB   = (PFNGLPROGRAMENVPARAMETER4FARBPROC   ) wglGetProcAddress("glProgramEnvParameter4fARB");
   glProgramEnvParameter4fvARB  = (PFNGLPROGRAMENVPARAMETER4FVARBPROC  ) wglGetProcAddress("glProgramEnvParameter4fvARB");
   glProgramLocalParameter4fARB = (PFNGLPROGRAMLOCALPARAMETER4FARBPROC ) wglGetProcAddress("glProgramLocalParameter4fARB");
   glProgramLocalParameter4fvARB= (PFNGLPROGRAMLOCALPARAMETER4FVARBPROC) wglGetProcAddress("glProgramLocalParameter4fvARB");
}
