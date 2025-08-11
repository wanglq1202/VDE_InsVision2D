#pragma once

#include <stdint.h>

#ifndef INS_API
#define INS_API __declspec(dllexport)
#endif // !INS_API

#ifndef EXTERN_C
#define EXTERN_C extern "C"
#endif // !EXTERN_C

/// <summary>
/// 日志等级，从 0 -> 5 分别对应 TRACE -> FATAL
/// </summary>
enum { LOG_TRACE = 0, LOG_DEBUG, LOG_INFO, LOG_WARN, LOG_ERROR, LOG_FATAL };

/// <summary>
/// 输出日志函数，请使用 insTrace(), insDebug(), insInfo(),
///  InsWarn(), InsError(), InsFatal() 输出日志
/// </summary>
EXTERN_C INS_API void insLog(int level, const char* file, int line, const char* fmt, ...);

/// <summary>
/// 显示日志流终端
/// </summary>
EXTERN_C INS_API void insShowConsole();

/// <summary>
/// 显示日志监控App
/// </summary>
EXTERN_C INS_API void insShowMonitor();

/// <summary>
/// 获取高精度时间戳，单位毫秒，使用 insTime(0) 获取当前时间戳，
///  否则返回相对时间，用于统计程序耗时
/// </summary>
EXTERN_C INS_API double insTime(double ms);

/// <summary>
/// 获取高精度时间戳，单位毫秒
///  double ms = 0; insTime(\&ms) 获取当前时间戳，
///  ms将重置为当前时间戳
///  否则返回相对时间，用于统计程序耗时
/// </summary>
EXTERN_C INS_API double insTime2(double* ms);

/// 日志输出函数，从 TRACE -> FATAL

#ifdef LOGS_OFF
#define TRACE_OFF
#define DEBUG_OFF
#define INFO_OFF
#define WARN_OFF
#define ERROR_OFF
#define FATAL_OFF
#endif

#ifndef TRACE_OFF
#define insTrace(fmt, ...) insLog(LOG_TRACE, __FILE__, __LINE__, fmt, __VA_ARGS__)
#else
#define insTrace(fmt, ...) ;
#endif

#ifndef DEBUG_OFF
#define insDebug(fmt, ...) insLog(LOG_DEBUG, __FILE__, __LINE__, fmt, __VA_ARGS__)
#else
#define insDebug(fmt, ...) ;
#endif

#ifndef INFO_OFF
#define insInfo(fmt, ...)  insLog(LOG_INFO,  __FILE__, __LINE__, fmt, __VA_ARGS__)
#else
#define insInfo(fmt, ...)  ;
#endif

#ifndef WARN_OFF
#define insWarn(fmt, ...)  insLog(LOG_WARN,  __FILE__, __LINE__, fmt, __VA_ARGS__)
#else
#define insWarn(fmt, ...)  ;
#endif

#ifndef ERROR_OFF
#define insError(fmt, ...) insLog(LOG_ERROR, __FILE__, __LINE__, fmt, __VA_ARGS__)
#else
#define insError(fmt, ...) ;
#endif

#ifndef FATAL_OFF
#define insFatal(fmt, ...) insLog(LOG_FATAL, __FILE__, __LINE__, fmt, __VA_ARGS__)
#else
#define insFatal(fmt, ...) ;
#endif