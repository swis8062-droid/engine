#include <android_native_app_glue.h>
#include <EGL/egl.h>
#include <GLES3/gl3.h>
#include <cmath>
#include <cstddef>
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
    EGLDisplay display{EGL_NO_DISPLAY};
    EGLSurface surface{EGL_NO_SURFACE};
    EGLContext context{EGL_NO_CONTEXT};
    dce::Renderer renderer;
    dce::World world;
    dce::Registry registry;
    dce::InputState input;
    dce::FrameClock clock;
    bool initialized{false};
    float previousPinchDistance{0.0f};
    bool uiGesture{false};
};

void destroyEgl(AppState& state) {
    state.initialized = false;
    if (state.display != EGL_NO_DISPLAY) {
        eglMakeCurrent(state.display, EGL_NO_SURFACE, EGL_NO_SURFACE, EGL_NO_CONTEXT);
        if (state.surface != EGL_NO_SURFACE) eglDestroySurface(state.display, state.surface);
        if (state.context != EGL_NO_CONTEXT) eglDestroyContext(state.display, state.context);
        eglTerminate(state.display);
    }
    state.display = EGL_NO_DISPLAY;
    state.surface = EGL_NO_SURFACE;
    state.context = EGL_NO_CONTEXT;
}

void onAppCommand(android_app* app, int32_t cmd) {
    auto* state = static_cast<AppState*>(app->userData);
    if (!state) return;

    if (cmd == APP_CMD_INIT_WINDOW && app->window && !state->initialized) {
        state->display = eglGetDisplay(EGL_DEFAULT_DISPLAY);
        if (state->display == EGL_NO_DISPLAY) {
            dce::log(dce::LogLevel::Error, "EGL display unavailable");
            return;
        }

        EGLint major = 0, minor = 0;
        if (!eglInitialize(state->display, &major, &minor)) {
            dce::log(dce::LogLevel::Error, "EGL initialization failed");
            destroyEgl(*state);
            return;
        }

        const EGLint configAttributes[] = {
            EGL_RENDERABLE_TYPE, EGL_OPENGL_ES3_BIT,
            EGL_SURFACE_TYPE, EGL_WINDOW_BIT,
            EGL_RED_SIZE, 8, EGL_GREEN_SIZE, 8, EGL_BLUE_SIZE, 8,
            EGL_DEPTH_SIZE, 16, EGL_NONE
        };
        EGLConfig config{};
        EGLint configCount = 0;
        if (!eglChooseConfig(state->display, configAttributes, &config, 1, &configCount) || configCount < 1) {
            dce::log(dce::LogLevel::Error, "No compatible EGL config");
            destroyEgl(*state);
            return;
        }

        const EGLint contextAttributes[] = {EGL_CONTEXT_CLIENT_VERSION, 3, EGL_NONE};
        state->context = eglCreateContext(state->display, config, EGL_NO_CONTEXT, contextAttributes);
        state->surface = eglCreateWindowSurface(state->display, config, app->window, nullptr);
        if (state->context == EGL_NO_CONTEXT || state->surface == EGL_NO_SURFACE ||
            !eglMakeCurrent(state->display, state->surface, state->surface, state->context)) {
            dce::log(dce::LogLevel::Error, "EGL context/surface setup failed");
            destroyEgl(*state);
            return;
        }

        state->renderer.initialize();
        state->renderer.resize(ANativeWindow_getWidth(app->window), ANativeWindow_getHeight(app->window));
        state->initialized = true;
        dce::log(dce::LogLevel::Info, "DCE runtime initialized");
    } else if (cmd == APP_CMD_TERM_WINDOW) {
        destroyEgl(*state);
    }
}
} // namespace

void android_main(android_app* app) {
    AppState state;
    state.app = app;
    app->userData = &state;
    app->onAppCmd = onAppCommand;

    app->onInputEvent = [](android_app* app, AInputEvent* event) -> int {
        auto* state = static_cast<AppState*>(app->userData);
        if (!state || AInputEvent_getType(event) != AINPUT_EVENT_TYPE_MOTION) return 0;

        const int action = AMotionEvent_getAction(event) & AMOTION_EVENT_ACTION_MASK;
        const bool down = action != AMOTION_EVENT_ACTION_UP && action != AMOTION_EVENT_ACTION_CANCEL;
        if(action==AMOTION_EVENT_ACTION_DOWN) state->uiGesture=state->renderer.uiTap(AMotionEvent_getX(event,0),AMotionEvent_getY(event,0));
        if(action==AMOTION_EVENT_ACTION_UP||action==AMOTION_EVENT_ACTION_CANCEL) state->uiGesture=false;
        state->input.updatePointer(down, AMotionEvent_getX(event, 0), AMotionEvent_getY(event, 0));
        const size_t pointerCount = AMotionEvent_getPointerCount(event);
        if (action == AMOTION_EVENT_ACTION_MOVE && pointerCount >= 2) {
            const float dx = AMotionEvent_getX(event, 1) - AMotionEvent_getX(event, 0);
            const float dy = AMotionEvent_getY(event, 1) - AMotionEvent_getY(event, 0);
            const float distance = std::sqrt(dx * dx + dy * dy);
            if (state->previousPinchDistance > 0.0f) {
                state->renderer.zoomCamera((distance - state->previousPinchDistance) * 0.01f);
            }
            state->previousPinchDistance = distance;
        } else {
            state->previousPinchDistance = 0.0f;
            if (state->input.pointerDown && action == AMOTION_EVENT_ACTION_MOVE && !state->uiGesture) {
                state->renderer.orbitCamera(state->input.pointerDeltaX, state->input.pointerDeltaY);
            }
        }
        return 1;
    };

    state.world.createEntity("Stage");
    state.world.createEntity("Player");
    const dce::EcsId player = state.registry.create();
    state.registry.tag(player).tag = "Player";

    timespec timestamp{};
    clock_gettime(CLOCK_MONOTONIC, &timestamp);
    state.clock.reset(static_cast<double>(timestamp.tv_sec) + static_cast<double>(timestamp.tv_nsec) * 1e-9);

    while (!app->destroyRequested) {
        int events = 0;
        android_poll_source* source = nullptr;
        while (ALooper_pollOnce(state.initialized ? 0 : -1, nullptr, &events, reinterpret_cast<void**>(&source)) >= 0) {
            if (source) source->process(app, source);
            if (app->destroyRequested) break;
        }
        if (!state.initialized) continue;

        clock_gettime(CLOCK_MONOTONIC, &timestamp);
        const float delta = state.clock.tick(static_cast<double>(timestamp.tv_sec) + static_cast<double>(timestamp.tv_nsec) * 1e-9);
        (void)delta;
        state.renderer.draw(state.clock.elapsed());
        eglSwapBuffers(state.display, state.surface);
    }

    destroyEgl(state);
}
