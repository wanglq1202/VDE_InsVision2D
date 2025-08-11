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
#include <random>
#include <limits>


using namespace std;



#define _CRT_SECURE_NO_WARNINGS

#define DLL_EXPORTS

#ifdef DLL_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif




struct ParamNamesFindLine3D_Ins {
	//
	int inputflag;             //0:二维散点  1：二维直线
	int countZflag;            //0:深度图    1：平面方程
	//拟合参数
	double DistanceTolerance;
	int Maxiterations;
};







class MetrologyLine3DIns : public InsVision2DBase {
public:
	MetrologyLine3DIns();
	bool set_parameters(ParamNamesFindLine3D_Ins ParamNamesFindLine);
public:
	bool set_image(cv::Mat& inputimage, cv::Mat& inputmaskimage);
	bool set_plane(InsPlane3D& inputplane);
	bool set_line(InsLineSegment& InputLine);
	bool set_points(vector<cv::Point2d>& inputpoints);
public:
	bool run(InsLine3D& lineresult);
private:
	//拟合参数
	double  m_dDistanceToleranceFitting;
	int     m_nMaxiterationsFitting;
	int     m_ninputflag;     //0:二维散点  1：二维直线
	int     m_ncountZflag;    //0:深度图    1：平面方程
private:
	//16range图
	int ifimagein;
	cv::Mat InputImage;
	cv::Mat InputMaskImage;
	//三维平面
	int ifplanein;
	InsPlane3D InputPlane;
private:
	//二维直线
	int iflinein;
	InsLineSegment InputLine;
	//二维散点
	int ifpointsin;
	vector<cv::Point2d> InputPoints;
};




struct ccInsFindLineResult {
	// 输出拟合直线 Vec4d(x, y, theta, 0)
	std::vector<cv::Vec4d>* VecPtrToFoundLines;

	// 输出拟合线段 Vec4d(x1, y1, x2, y2)
	std::vector<cv::Vec4d>* VecPtrToFoundSegments;

	// CaliperResult数组，NumCalipers指定了长度
	double RMS;
	int NumCalipers;
	ccInsCaliperResult* ArrPtrToCaliperResults;
};


