#ifndef LOG_HPP
#define LOG_HPP

#include "raylib.h"

#define LOG_INFO(...)  TraceLog(LOG_INFO, __VA_ARGS__)
#define LOG_WARN(...)  TraceLog(LOG_WARNING, __VA_ARGS__)
#define LOG_ERROR(...) TraceLog(LOG_ERROR, __VA_ARGS__)

#endif
