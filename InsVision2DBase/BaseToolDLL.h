#include "pch.h"
#include "InsVision2DBase.h"

#ifdef INSVISION2DBASE_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define BaseTOOLDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define BaseTOOLDLL_API __declspec(dllimport)  // 同上
#endif

