#include "log.hpp"
#ifdef __ANDROID__
#include <android/log.h>
#endif

namespace dce {
void log(LogLevel level, const std::string& message) {
#ifdef __ANDROID__
    int priority = ANDROID_LOG_INFO;
    const char* tag = "DCE";
    switch (level) {
        case LogLevel::Debug: priority = ANDROID_LOG_DEBUG; break;
        case LogLevel::Info: priority = ANDROID_LOG_INFO; break;
        case LogLevel::Warning: priority = ANDROID_LOG_WARN; break;
        case LogLevel::Error: priority = ANDROID_LOG_ERROR; break;
    }
    __android_log_write(priority, tag, message.c_str());
#else
    (void)level;
    (void)message;
#endif
}
}
