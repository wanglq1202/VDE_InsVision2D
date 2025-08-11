#pragma once
#include "stdlib.h"
//#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include "CCaliperGraphics_Ins.h"
#include "CCaliperGraphicsEllipse.h"
#include "Generic.h"
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
//

using namespace std;



#define _CRT_SECURE_NO_WARNINGS

#define DLL_EXPORTS

#ifdef DLL_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif




struct ParamNamesFindEllipse_Ins {
	//当前测量目标信息
	double Centerx_ellipse_Ins;
	double Centery_ellipse_Ins;
	double RadiusL_ellipse_Ins;
	double RadiusS_ellipse_Ins;
	double Angle_ellipse_Ins;
	double AngleStart_ellipse_Ins;
	double AngleEnd_ellipse_Ins;
	//运行参数
	int    SampleDirection_ellipse_Ins;
	double Width_SearchLength_caliper_Ins;
	double Height_Projection_caliper_Ins;
	double Sigma_caliper_Ins;
	double Threshold_caliper_Ins;
	int CalipersNum_ellipse_Ins;
	//边缘对参数
	int IfEdgePair_ellipse_Ins;
	double EdgePairWidthThreshold_ellipse_Ins;
	int EdgePair0Polarity_ellipse_Ins;
	int EdgePair1Polarity_ellipse_Ins;
	//拟合参数
	double ThresholdFitting_ellipse_Ins;	
	int Maxiterations_ellipse_Ins;
	int IgnorePointsnum_ellipse_Ins;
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
	int FittingType;
};



class MetrologyEllipseIns:public InsVision2DBase {
public:
	MetrologyEllipseIns();
	MetrologyEllipseIns(ParamNamesFindEllipse_Ins ParamNamesFindEllipse);
	bool run(cv::Mat& ImageInput,cv::Point2d center, double radiusL, double radiusS, double angle, double angleStart, double angleEnd);
	bool run(cv::Mat& ImageInput);
	bool set_parameters(ParamNamesFindEllipse_Ins ParamNamesFindEllipse, vector<double> CenterXs, vector<double> CenterYs, vector<double> Degrees,
		vector<double> Width_SearchLengths, vector<double> Height_Projections);
public:
	CCaliperGraphicsEllipse caliperGraphicsellipse;
	CCalipers_Ins caliperGraphics;
	//cv::Mat ImageInput;
public:
	//输出信息
	//[1]当前卡尺信息
	vector<InsRectangleAffine>     CaliperResults;       //卡尺框
	vector <vector<double>>      ProjectionFilteredValues;    //搜索范围上灰度投影信息
	vector <vector<double>>   	GradientValues;
	//[2]各个卡尺按分值选中的点信息
	vector <int>                 IfOnEllipseresult;
	//[3]各个卡尺所有取点信息
	vector <vector<cv::Point2d>> EdgePointsAll;         //取点信息
	vector<vector<double>>           IfEdgeSelected;
	//
	vector <vector<double>>       ContrastsAll;       //对比度信息
	vector <vector<double>>       PositionsAll;       //在搜索范围上的索引
	vector <vector<double>>       PositionXsAll;       //在搜索范围上的索引
	vector <vector<double>>       PositionYsAll;       //在搜索范围上的索引
	//[4]2023.06.07计分
	////单边缘计分
	//vector <vector<double>>          ScoresConstrastAll;
	//vector <vector<double>>         ScoresPositionAll;
	//vector <vector<double>>          ScoresPositionNegAll;
	//vector <vector<double>>      ScoresPositionPosiAll;
	////边缘对相关（预留接口）
	//vector <vector<double>>         ScoresPositionPairAll;
	//vector <vector<double>>          ScoresPositionPairNegAll;
	//vector <vector<double>>        ScoresPositionPairPosiAll;
	//vector <vector<double>>        ScoresSizeDiffPairAll;
	//vector <vector<double>>       ScoresSizePairAll;

	vector <vector<double>>         ScoresAll;
	vector <vector <vector<double>>>         EachScoresAll;
	//[4]边缘对信息
	vector<double> WidthEdgePair;



	//[5]最终结果
	vector <InsEllipse> ellipseResult;

	//[6]拟合信息
	vector<double>   Distances;
	double RMS;

private:
	//【输入参数】
	//运行参数
	int     m_nSampleDirection;   //向内搜索还是向外搜索
	double	m_dMeasureLength1;
	double	m_dMeasureLength2;
	double	m_dSigma;
	int		m_nThreshold;
	int		m_nPolarity;
	int     m_nCalipersNum;
	//边缘对参数
	int     m_nIfEdgePair;
	int     m_nEdgePairWidthThreshold;
	int     m_nEdgePair0Translation_caliper;
	int     m_nEdgePair1Translation_caliper;
	//拟合参数
	double  m_dThresholdFitting;
	int     m_nMaxiterations;
	int    m_nIgnorePointsnum;
	int     m_nFittingType;
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	vector<int> m_ScoreFunctions;
	vector<vector<float>> m_ScoreFunctions_coffes;
	//边缘对相关（预留接口）
	vector<int> m_ScoreFunctionsPair;
	vector<vector<float>> m_ScoreFunctionsPair_coffes;
public:
	//当前计算卡尺信息
	double m_dCenterx_ellipse_Ins;
	double m_dCentery_ellipse_Ins;
	double m_dRadiusL_ellipse_Ins;
	double m_dRadiusS_ellipse_Ins;
	double m_dAngle_ellipse_Ins;
	double m_dAngleStart_ellipse_Ins;
	double m_dAngleEnd_ellipse_Ins;

	//c#端直接计算出的卡尺信息
	vector<ccInsSearchRegion> calipersInputins;

};




typedef struct ccInsFindEllipseResult_Ins
{
	//卡尺信息
	ccInsCaliperResult* caliperresults;
	int* IfOnEllipseresult;
	//
	ccInsEllipse* ellipseresult;
	//
	double* Distances;
	double RMS;
	//
	int numCalipers;
	int numEllipses;

}CFindEllipseResult_Ins;


