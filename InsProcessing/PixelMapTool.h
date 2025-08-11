#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//
using namespace std;



#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



//struct ParamNamesPixelMap {
//	//
//	double LowTail_Tails_Auto_PixelMap;
//	double HighTail_Tails_Auto_PixelMap;
//	//
//	double LowScale_MeanStdDev_Auto_PixelMap;
//	double HighScale_MeanStdDev_Auto_PixelMap;
//	//
//	double LowPadFraction_Auto_PixelMap;
//	double HighPadFraction_Auto_PixelMap;
//	double MaxRangeMultiplier_Auto_PixelMap;
//	double Output1Fraction_CustomRelative_Auto_PixelMap;
//	double Output2Fraction_CustomRelative_Auto_PixelMap;
//	//
//	int OuterRange_Auto_PixelMap;            //1full/2fullinvert/3customrelative
//	int CountBasePointsPattern_PixelMap;      //[1线性、2量化、3自动]
//	int BasePointsNum_Linear_Quantification_PixelMap;
//	int CountBasePointsAutoPattern_PixelMap;  //[1MinMax/2Tails/3MeanStdDev/4TypeRange]
//	int IfInvert_PixelMap;
//	//
//	int TransType__PixelMap;
//};



struct PixelMapComputeParams {
	int Algorithm;   //0-minmax,1-tails,2-meanstdder,4-typerange
	//
	double LowPadFraction;
	double HighPadFraction;
	double LowTailFraction;
	double HighTailFraction;
	double LowStdDerMultiplier;
	double HighStdDerMultiplier;
	//
	double MaxRangeMultiplier;
	double Output1Fraction;
	double Output2Fraction;
	//
	int OutputRange;   //0-full,1-fullinverted,2-customrelative
};


struct ParamNamesPixelMap {
	PixelMapComputeParams mapcomputeparams;
	//
	int InputDepth;      //0-8grey,1-16grey,2-16range
	int OutputDepth;     //0-灰八度,1-16grey,2-16range，3-8grey
	int OutputInverted;
	double OutputScale;
	int OutputOffset;
	//
	int DefaultGrayval;
};










class PixelMapTool:public InsVision2DBase {
	////////////////////////////////////////////////////////////////////////【控制函数】
public:
	PixelMapTool();
	PixelMapTool(ParamNamesPixelMap params);
	bool SetParameters(ParamNamesPixelMap params);
private:
	//参数列表：
	int Algorithm;   //0-minmax,1-tails,2-meanstdder,4-typerange
	//
	double LowTailFraction;
	double HighTailFraction;
	double LowPadFraction;
	double HighPadFraction;
	double LowStdDerMultiplier;
	double HighStdDerMultiplier;
	double MaxRangeMultiplier;
	double Output1Fraction;
	double Output2Fraction;
	//
	int OutputRange;            //0-full,1-fullinverted,2-customrelative
	//
	int OutputInverted;
	double OutputScale;
	int OutputOffset;
	//
	int TransType;          //0: 8greyto8grey, 1.16greyto16grey, 2.16greyto八灰度 3.16rangeto16grey 4.16rangeto八灰度 新增5.16greyto8grey  新增6.16rangeto8grey
	//
	int DefaultGrayval;       //16range图的默认值
	////////////////////////////////////////////////////////////////////////【计算灰度直方图】
public:
	bool GetHistogram(vector<int>& histogramoutput);
	bool GetLogHistogram(vector<int>& loghistogramoutput);
public:
	//计算灰度直方图
	bool  StandardHistogram_8();
	bool  StandardHistogram_16();
	//计算对数直方图
	bool  LogHistogram_8();
	bool  LogHistogram_16();

	////////////////////////////////////////////////////////////////////////【计算基准点】
public:
	void  CountLinearBasePoints(int numPts, vector<cv::Point>& MapBasePoints);
	void  CountQuantizedBasePoints(int numPts, vector<cv::Point>& MapBasePoints);
	bool  CountMapBasePoints(vector<cv::Point>& MapBasePoints);
private:
	//线性
	bool CountMapBasePoints_Linear_8to8( int pointsnum);
	bool CountMapBasePoints_Linear_16to16( int pointsnum);
	bool CountMapBasePoints_Linear_16to8(int pointsnum);
	//量化
	bool  CountMapBasePoints_Quantification_8to8(  int pointsnum);
	bool  CountMapBasePoints_Quantification_16to16(  int pointsnum);
	bool  CountMapBasePoints_Quantification_16to8(int pointsnum);
	//自动计算
	bool  CountMapBasePoints_Auto_MinMax_8to8( );
	bool  CountMapBasePoints_Auto_MinMax_16to16( );
	bool  CountMapBasePoints_Auto_MinMax_16to8();
	bool  CountMapBasePoints_Auto_MinMax_16to8grayval();


	bool  CountMapBasePoints_Auto_Tails_8to8(  double LowTail, double HighTail);
	bool  CountMapBasePoints_Auto_Tails_16to16( double LowTail, double HighTail);
	bool  CountMapBasePoints_Auto_Tails_16to8(double LowTail, double HighTail);
	bool  CountMapBasePoints_Auto_Tails_16to8grayval(double LowTail, double HighTail);


	bool  CountMapBasePoints_Auto_MeanStdDev_8to8( double LowScale, double HighScale);
	bool  CountMapBasePoints_Auto_MeanStdDev_16to16(  double LowScale, double HighScale);
	bool  CountMapBasePoints_Auto_MeanStdDev_16to8(double LowScale, double HighScale);
	bool  CountMapBasePoints_Auto_MeanStdDev_16to8grayval(double LowScale, double HighScale);


	bool  CountMapBasePoints_Auto_TypeRange_8to8( );
	bool  CountMapBasePoints_Auto_TypeRange_16to16( );
	bool  CountMapBasePoints_Auto_TypeRange_16to8();
	bool  CountMapBasePoints_Auto_TypeRange_16to8grayval();


	//自动计算后接算法
	void  AfterCountMapBasePointsAuto_8to8(  double LowPadFraction, double HighPadFraction, int OuterRange, double MaxRangeMultiplier,double Output1Fraction,double Output2Fraction);
	void  AfterCountMapBasePointsAuto_16to8(  double LowPadFraction, double HighPadFraction, int OuterRange, double MaxRangeMultiplier, double Output1Fraction, double Output2Fraction);
	void  AfterCountMapBasePointsAuto_16to16(double LowPadFraction, double HighPadFraction, int OuterRange, double MaxRangeMultiplier, double Output1Fraction, double Output2Fraction);

	//点取反
	void  Invert_8( );
	void  Invert_16( );

	////////////////////////////////////////////////////////////////////////【运行pixelmap】
public:
	bool RunPixelMap(vector< cv::Point> pointsinput);
private:
	//	
	void SetPoints_8(vector< cv::Point> pointsinput);
	void SetPoints_16(vector< cv::Point> pointsinput);
	//根据取点计算映射矩阵
	bool CountMap_8( );
	bool CountMap_16(  );
	//执行图像映射 (给RunPixelMap调用)
	bool RunPixelMap_8greyto8grey();
	bool RunPixelMap_16greyto16grey();
	bool RunPixelMap_16greyto8grey();
	bool RunPixelMap_16rangeto16grey();
	bool RunPixelMap_16rangeto8grey();
	////////////////////////////////////////////////////////////////////////【其他】
public:
	cv::Mat ImageInput;
	int ImageInputHeight;
	int ImageInputWidth;
	cv::Mat ImageResult;
public:
	cv::Mat ImageRange_16;   //16range图的range图
private:
	vector<int> histogram;
	vector<int> Loghistogram;
	vector<cv::Point> points_input;
public:
	//vector<int> Map;
	int Map_8[256];
	int Map_16[65536];
};

