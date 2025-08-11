#pragma once
#include"FittingLine.h"
#include"FittingCircle.h"
#include"FittingEllipse.h"
#include"LicenseChecker.h"
#define _CRT_SECURE_NO_WARNINGS
#define DLL_EXPORTS
#ifdef DLL_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif




//【1】拟合直线
DLL_API RUNTYPE CreateFittingLineInstance(FittingLine  *& fittinglinetool);

DLL_API void DestroyFittingLineInstance(FittingLine * fittinglinetool);
DLL_API void SetFittingLinePoints(FittingLine * fittinglinetool, double* PointsInputx, double* PointsInputy, int numPoints);
DLL_API bool RunFittingLineTool(FittingLine * fittinglinetool, CFitLineResult_Ins& fitlineresult);
DLL_API bool SetFittingLineParameters(FittingLine * fittinglinetool, double* points_x, double* points_y, int numPoints, ParamNamesFittingLine paramname);
DLL_API void DestroyFittingLineResultInstance(CFitLineResult_Ins result);

