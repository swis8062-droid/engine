#include <android_native_app_glue.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <time.h>
#include "core/log.hpp"
#include "core/frame_clock.hpp"
#include "core/input.hpp"
#include "render/renderer.hpp"
#include "scene/world.hpp"
#include "scene/ecs.hpp"
namespace {
struct AppState {
 android_app* app{};
 EGLDisplay display{EGL_NO_DISPLAY}; EGLSurface surface{EGL_NO_SURFACE}; EGLContext context{EGL_NO_CONTEXT};
 Renderer renderer; World world; Registry registry; InputState input; FrameClock clock;
 bool initialized{false};
};
void command(android_app* app,int32_t cmd){
 auto* s=static_cast<AppState*>(app->userData); if(!s)return;
 if(cmd==APP_CMD_INIT_WINDOW && app->window){
  s->display=eglGetDisplay(EGL_DEFAULT_DISPLAY);
  EGLint major=0,minor=0; if(!eglInitialize(s->display,&major,&minor)){log(LogLevel::Error,"EGL init failed");return;}
  const EGLint attrs[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,EGL_SURFACE_TYPE,EGL_WINDOW_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_DEPTH_SIZE,16,EGL_NONE};
  EGLConfig cfg{}; EGLint count=0; eglChooseConfig(s->display,attrs,&cfg,1,&count);
  const EGLint ctxAttrs[]={EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
  s->context=eglCreateContext(s->display,cfg,EGL_NO_CONTEXT,ctxAttrs);
  s->surface=eglCreateWindowSurface(s->display,cfg,app->window,nullptr);
  if(s->context==EGL_NO_CONTEXT||s->surface==EGL_NO_SURFACE||!eglMakeCurrent(s->display,s->surface,s->surface,s->context)){log(LogLevel::Error,"EGL context/surface creation failed");return;}
  s->renderer.initialize(); s->renderer.resize(ANativeWindow_getWidth(app->window),ANativeWindow_getHeight(app->window));
  s->initialized=true; log(LogLevel::Info,"DCE runtime initialized");
 }else if(cmd==APP_CMD_TERM_WINDOW){
  s->initialized=false;
  if(s->display!=EGL_NO_DISPLAY){eglMakeCurrent(s->display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);if(s->surface!=EGL_NO_SURFACE)eglDestroySurface(s->display,s->surface);if(s->context!=EGL_NO_CONTEXT)eglDestroyContext(s->display,s->context);eglTerminate(s->display);}
  s->display=EGL_NO_DISPLAY;s->surface=EGL_NO_SURFACE;s->context=EGL_NO_CONTEXT;
 }
}
}
void android_main(android_app* app){
 AppState s; s.app=app; app->userData=&s; app->onAppCmd=command;
 app->onInputEvent=[](android_app* app,AInputEvent* e)->int{
  auto* s=static_cast<AppState*>(app->userData);
  if(AInputEvent_getType(e)==AINPUT_EVENT_TYPE_MOTION){
   const int action=AMotionEvent_getAction(e)&AMOTION_EVENT_ACTION_MASK;
   const bool down=action!=AMOTION_EVENT_ACTION_UP&&action!=AMOTION_EVENT_ACTION_CANCEL;
   s->input.updatePointer(down,AMotionEvent_getX(e,0),AMotionEvent_getY(e,0));\n   if(s->input.pointerDown&&(action==AMOTION_EVENT_ACTION_MOVE)){s->renderer.orbitCamera(s->input.pointerDeltaX,s->input.pointerDeltaY);}\n   return 1;
  }
  return 0;
 };
 s.world.createEntity("Stage");s.world.createEntity("Player");
 const EcsId player=s.registry.create();s.registry.tag(player).tag="Player";
 struct timespec ts{};clock_gettime(CLOCK_MONOTONIC,&ts);s.clock.reset(double(ts.tv_sec)+double(ts.tv_nsec)*1e-9);
 while(!app->destroyRequested){
  int ident,events;android_poll_source* source;
  while((ident=ALooper_pollOnce(s.initialized?0:-1,nullptr,&events,(void**)&source))>=0){if(source)source->process(app,source);if(app->destroyRequested)break;}
  if(!s.initialized)continue;
  clock_gettime(CLOCK_MONOTONIC,&ts);float dt=s.clock.tick(double(ts.tv_sec)+double(ts.tv_nsec)*1e-9);
  (void)dt;s.renderer.draw(s.clock.elapsed());eglSwapBuffers(s.display,s.surface);
 }
}
