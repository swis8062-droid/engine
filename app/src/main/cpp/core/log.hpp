#pragma once
#include <string>

namespace dce {
enum class LogLevel { Debug, Info, Warning, Error };
void log(LogLevel level, const std::string& message);
}
