#pragma once
#include <cstdio>
#include <cstdarg>

namespace verve::log {

enum class Level { Debug, Info, Warn, Error };

inline Level g_minLevel = Level::Debug;

inline void setLevel(Level level) { g_minLevel = level; }

inline void log(Level level, const char* tag, const char* fmt, ...) {
    if (level < g_minLevel) return;

    const char* prefix = "";
    switch (level) {
        case Level::Debug: prefix = "[DEBUG]"; break;
        case Level::Info:  prefix = "[INFO] "; break;
        case Level::Warn:  prefix = "[WARN] "; break;
        case Level::Error: prefix = "[ERROR]"; break;
    }

    std::fprintf(stderr, "%s [%s] ", prefix, tag);
    va_list args;
    va_start(args, fmt);
    std::vfprintf(stderr, fmt, args);
    va_end(args);
    std::fprintf(stderr, "\n");
}

inline void debug(const char* tag, const char* fmt, ...) {
    if (Level::Debug < g_minLevel) return;
    std::fprintf(stderr, "[DEBUG] [%s] ", tag);
    va_list args; va_start(args, fmt); std::vfprintf(stderr, fmt, args); va_end(args);
    std::fprintf(stderr, "\n");
}

inline void info(const char* tag, const char* fmt, ...) {
    if (Level::Info < g_minLevel) return;
    std::fprintf(stderr, "[INFO]  [%s] ", tag);
    va_list args; va_start(args, fmt); std::vfprintf(stderr, fmt, args); va_end(args);
    std::fprintf(stderr, "\n");
}

inline void warn(const char* tag, const char* fmt, ...) {
    if (Level::Warn < g_minLevel) return;
    std::fprintf(stderr, "[WARN]  [%s] ", tag);
    va_list args; va_start(args, fmt); std::vfprintf(stderr, fmt, args); va_end(args);
    std::fprintf(stderr, "\n");
}

inline void error(const char* tag, const char* fmt, ...) {
    std::fprintf(stderr, "[ERROR] [%s] ", tag);
    va_list args; va_start(args, fmt); std::vfprintf(stderr, fmt, args); va_end(args);
    std::fprintf(stderr, "\n");
}

} // namespace verve::log
