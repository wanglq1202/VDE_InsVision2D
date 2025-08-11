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

using namespace std;



#define _CRT_SECURE_NO_WARNINGS

#define DLL_EXPORTS

#ifdef DLL_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif




struct ParamNamesFindLine_Ins {
	//当前测量目标信息
	double Startx_line_Ins;
	double Starty_line_Ins;
	double Endx_line_Ins;
	double Endy_line_Ins;
	double MeasureAngle_line_Ins;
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




struct ccParamNamesFindLine_Ins {
	//当前测量目标信息
	double Startx_line_Ins;
	double Starty_line_Ins;
	double Endx_line_Ins;
	double Endy_line_Ins;
	double MeasureAngle_line_Ins;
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
	vector<int> ScoreFunctions;
	vector<int> ScoreFunctionsPair;
	//【拟合模式】
	int FittingType = 1;
};






class MetrologyLineIns : public InsVision2DBase {
public:
	MetrologyLineIns();
	MetrologyLineIns(ParamNamesFindLine_Ins ParamNamesFindLine);
	bool run(cv::Mat& ImageInput,cv::Point2d start, cv::Point2d end);
	bool run(cv::Mat& ImageInput);
	bool set_parameters(ParamNamesFindLine_Ins ParamNamesFindLine, vector<double> CenterXs, vector<double> CenterYs, vector<double> Angles,
		vector<double> Width_SearchLengths, vector<double> Height_Projections);
	bool set_parameters(ccParamNamesFindLine_Ins ParamNamesFindLine, vector<double> CenterXs, vector<double> CenterYs, vector<double> Angles,
		vector<double> Width_SearchLengths, vector<double> Height_Projections);
public:
	CCaliperGraphics caliperGraphicsline;
	//CCalipers_Ins caliperGraphics;
public:
	//输出信息
	//[1]当前卡尺信息
	vector<InsRectangleAffine>     CaliperResults;       //卡尺框
	vector <vector<double>>      ProjectionFilteredValues;    //搜索范围上灰度投影信息
	vector <vector<double>>   	GradientValues;
	//[2]各个卡尺按分值选中的点信息
	vector <int>                 IfOnLineresult;

	//[3]各个卡尺所有取点信息
	vector <cv::Point2d>       startPointsAll;       //各个卡尺起始点位置
	vector <cv::Point2d>       centerPointsAll;       //各个卡尺中点位置

	//
	vector <vector<cv::Point2d>>  EdgePointsAll;         //取点信息
	vector<vector<double>>           IfEdgeSelected;
	vector <vector<double>>       ContrastsAll;       //对比度信息
	vector <vector<double>>       PositionsAll;       //在搜索范围上的索引
	vector <vector<double>>       PositionXsAll;       //在搜索范围上的索引
	vector <vector<double>>       PositionYsAll;       //在搜索范围上的索引
	//
	vector<vector<EdgePair>>        EdgePairsAll;
	//[4]计分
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
	vector <InsLine> lineResult;
	vector <InsLineSegment> linesegmentResult;

	//[6]拟合信息
	vector<double>   Distances;
	double RMS;


public:
	//【输入参数】
    //运行参数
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
	double  m_dSigmaFitting;
	int     m_nMaxiterations;
	int     m_nIgnorePointsnum;
	int     m_nFittingType;
	//单边缘计分
	vector<int> m_ScoreFunctions;
	vector<vector<float>> m_ScoreFunctions_coffes;
	//边缘对相关（预留接口）
	vector<int> m_ScoreFunctionsPair;
	vector<vector<float>> m_ScoreFunctionsPair_coffes;
public:
	//当前计算卡尺信息
	double m_dStartx_line_Ins;
	double m_dStarty_line_Ins;
	double m_dEndx_line_Ins;
	double m_dEndy_line_Ins;
	double m_dMeasureAngle_line_Ins = PI/2;
	//c#端直接计算出的卡尺信息
	vector<ccInsSearchRegion> calipersInputins;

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



struct ccInsFindLineResultcc {
	// 输出拟合直线 Vec4d(x, y, theta, 0)
	std::vector<cv::Vec4d> VecPtrToFoundLines;

	// 输出拟合线段 Vec4d(x1, y1, x2, y2)
	std::vector<cv::Vec4d> VecPtrToFoundSegments;

	// CaliperResult数组，NumCalipers指定了长度
	double RMS;
	vector<ccInsCaliperResultcc> ArrPtrToCaliperResults;
};

