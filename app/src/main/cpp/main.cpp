#include <android_native_app_glue.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <time.h>
#include "core/log.hpp"
#include "render/renderer.hpp"
#include "scene/world.hpp"

namespace {
struct App {
    android_app* app{};
    EGLDisplay display{EGL_NO_DISPLAY};
    EGLSurface surface{EGL_NO_SURFACE};
    EGLContext context{EGL_NO_CONTEXT};
    Renderer renderer;
    World world;
    bool initialized{false};
    int width{0}, height{0};
};
void handleCommand(android_app* app, int32_t cmd) {
    auto* state = static_cast<App*>(app->userData);
    if (!state) return;
    if (cmd == APP_CMD_INIT_WINDOW && app->window) {
        state->display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        eglInitialize(state->display, nullptr, nullptr);
        const EGLint configAttrs[] = {EGL_RENDERABLE_TYPE,EGL_OPENGL_ES3_BIT,
            EGL_SURFACE_TYPE,EGL_WINDOW_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,
            EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_DEPTH_SIZE,16,EGL_NONE};
        EGLConfig config; EGLint count=0;
        eglChooseConfig(state->display,configAttrs,&config,1,&count);
        const EGLint contextAttrs[] = {EGL_CONTEXT_CLIENT_VERSION,3,EGL_NONE};
        state->context=eglCreateContext(state->display,config,EGL_NO_CONTEXT,contextAttrs);
        state->surface=eglCreateWindowSurface(state->display,config,app->window,nullptr);
        eglMakeCurrent(state->display,state->surface,state->surface,state->context);
        state->width=ANativeWindow_getWidth(app->window);
        state->height=ANativeWindow_getHeight(app->window);
        state->renderer.initialize();
        state->renderer.resize(state->width,state->height);
        state->initialized=true;
        log(LogLevel::Info,"DCE native runtime initialized");
    } else if (cmd == APP_CMD_TERM_WINDOW) {
        state->initialized=false;
        if (state->display != EGL_NO_DISPLAY) {
            eglMakeCurrent(state->display,EGL_NO_SURFACE,EGL_NO_SURFACE,EGL_NO_CONTEXT);
            if(state->surface!=EGL_NO_SURFACE) eglDestroySurface(state->display,state->surface);
            if(state->context!=EGL_NO_CONTEXT) eglDestroyContext(state->display,state->context);
            eglTerminate(state->display);
        }
        state->display=EGL_NO_DISPLAY; state->surface=EGL_NO_SURFACE; state->context=EGL_NO_CONTEXT;
    }
}
}
void android_main(android_app* app) {
    App state; state.app=app;
    app->userData=&state; app->onAppCmd=handleCommand;
    app->onInputEvent=[](android_app*, AInputEvent* event)->int {
        if (AInputEvent_getType(event)==AINPUT_EVENT_TYPE_MOTION) return 1;
        return 0;
    };
    World& world=state.world;
    world.createEntity("Stage");
    world.createEntity("Player");
    struct timespec start{}; clock_gettime(CLOCK_MONOTONIC,&start);
    while(true) {
        int events; android_poll_source* source;
        while(ALooper_pollOnce(state.initialized?0:-1,nullptr,&events,(void**)&source)>=0) {
            if(source) source->process(app,source);
            if(app->destroyRequested) return;
        }
        if(state.initialized) {
            struct timespec now{}; clock_gettime(CLOCK_MONOTONIC,&now);
            float seconds=float(now.tv_sec-start.tv_sec)+float(now.tv_nsec-start.tv_nsec)*1e-9f;
            state.renderer.draw(seconds);
            eglSwapBuffers(state.display,state.surface);
        }
    }
}
