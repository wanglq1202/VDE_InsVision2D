#pragma once
#include "stdlib.h"
//#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include "CCaliperGraphics_Ins.h"
#include "CCaliperGraphicsLine.h"
#include "Generic.h"
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
//
#include"MetrologyLineIns.h"

using namespace std;



#define _CRT_SECURE_NO_WARNINGS
#define DLL_EXPORTS
#ifdef DLL_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif




struct ParamNamesFindCorner_Ins {
	//当前测量目标信息0
	double Startx_line_Ins_0;
	double Starty_line_Ins_0;
	double Endx_line_Ins_0;
	double Endy_line_Ins_0;
	double MeasureAngle_line_Ins_0;
	//当前测量目标信息1
	double Startx_line_Ins_1;
	double Starty_line_Ins_1;
	double Endx_line_Ins_1;
	double Endy_line_Ins_1;
	double MeasureAngle_line_Ins_1;
	//运行参数
	double Width_SearchLength_caliper_Ins;
	double Height_Projection_caliper_Ins;
	double Sigma_caliper_Ins;
	double Threshold_caliper_Ins;
	int CalipersNum_line_Ins;
	//边缘对参数
	int IfEdgePair_line_Ins;
	double EdgePairWidthThreshold_line_Ins;
	int EdgePair0Polarity_line_Ins;
	int EdgePair1Polarity_line_Ins;
	//拟合参数
	double SigmaFitting_line_Ins;
	int Maxiterations_line_Ins;
	int IgnorePointsnum_line_Ins;
	//[打分相关：启动哪个打分函数]
    //单边缘计分
	int* ScoreFunctions;                   //0:对比度 ，1：与中点距离  2：与头部位置距离
	int ScoreFunctionsNum;
	float* ScoreFunctions_coffes;          //2024.10.31单边计分函数测试新增     int IfOpen， int x0>xc,float x0, float x1, float xc,float y0,float y1
	//边缘对相关（预留接口）
	int* ScoreFunctionsPair;               //0:对比度 ，1：与中点距离  2：与头部位置距离，3：归一化与中点距离  4：归一化与头部位置距离 5：（期待宽度-宽度差）/期待宽度 6：边缘对宽度差/期待宽度 7：跨立
	int ScoreFunctionsPairNum;
	float* ScoreFunctionsPair_coffes;     //2024.10.31单边计分函数测试新增    int x0>xc, float x0, float x1, float xc, float y0, float y1

	//【拟合模式】
	int FittingType = 1;
};



class MetrologyCornerIns : public InsVision2DBase {
public:
	MetrologyCornerIns();
public:
	bool run(cv::Mat& ImageInput);
	bool set_parameters(ParamNamesFindCorner_Ins ParamNamesFindLine, vector<double> CenterXs_0, vector<double> CenterYs_0, vector<double> Angles_0,
		vector<double> Width_SearchLengths_0, vector<double> Height_Projections_0, vector<double> CenterXs_1, vector<double> CenterYs_1, vector<double> Angles_1,
		vector<double> Width_SearchLengths_1, vector<double> Height_Projections_1);
public:
	MetrologyLineIns findlinetool0;
	MetrologyLineIns findlinetool1;
public:
	bool IfLine0;
	InsLine lineresult0;
	InsLineSegment segmentresult0;
	bool IfLine1;
	InsLine lineresult1;
	InsLineSegment segmentresult1;
	//
	bool IfCorner;
	cv::Point2d cornerresult;
private:
	InsMath insmatobject;
};




struct ccInsFindCornerResult {
	// 
	ccInsFindLineResult lineresult0;
	ccInsFindLineResult lineresult1;
	// 
	double cornerx;
	double cornery;
	//
	int IfLine0;
	int IfLine1;
	int IfCorner;
};


