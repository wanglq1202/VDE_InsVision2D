#pragma once
#include <iostream>
#include <vector>
#include <list>
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
//
using namespace std;
#define PI 3.14159265358979323846
#define to_degree(x) x*180.0/PI
#define to_radian(x) x*PI/180.0

#define _CRT_SECURE_NO_WARNINGS
#define DLL_EXPORTS
#ifdef DLL_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API extern "C" __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API extern "C" __declspec(dllimport)  // 同上
#endif


typedef cv::Vec<double, 8> Vec8d;


enum class Translationcaliper
{
	All = 0,
	Negative,
	Positive
};

enum class Selection
{
	All = 0,
	Fisrt,
	Last,
	Strongest,
	weakest,
};

struct Edge1D_Result
{
	Edge1D_Result(cv::Point2d edgePoint, double gradient) :
		m_pdEdgePoint(edgePoint), m_dGradient(gradient)
	{

	}
	cv::Point2d m_pdEdgePoint;
	double m_dGradient;
};



struct EdgePair {
	int indexEdge0;
	int indexEdge1;
	//
	double distance;
	//
	int IfSelected;
	//
	cv::Point2d center;
};


/*
计分函数内部枚举与界面选项卡对应关系
ScoreFunctions;:
6:对比度
7:位置
8:位置neg

ScoreFunctionsPair:
6:对比度
7:位置
8:位置neg
9:归一化position
10:归一化positionneg
11:远离预设宽度值优先
12:接近预设宽度值优先
13:跨立
*/

struct ParamNamesCaliper_Ins {
	//当前测量目标信息
	 double CaliperCenterx_caliper_Ins;
	 double CaliperCentery_caliper_Ins;
	 double CaliperAngle_caliper_Ins;
	//运行参数
	 double  Width_SearchLength_caliper_Ins;
	 double Height_Projection_caliper_Ins;
	 int Sigma_caliper_Ins;
	 double Threshold_caliper_Ins;
	//边缘对参数
	 int IfEdgePair_caliper_Ins;
	 double EdgePairWidthThreshold_caliper_Ins;
	 int EdgePair0Polarity_caliper_Ins;
	 int EdgePair1Polarity_caliper_Ins;
	 //[打分相关：启动哪个打分函数]
	 //单边缘计分
	 int* ScoreFunctions;                   //0:对比度 ，1：与中点距离  2：与头部位置距离
	 int ScoreFunctionsNum;
	 float* ScoreFunctions_coffes;          //2024.10.31单边计分函数测试新增     int IfOpen， int x0>xc,float x0, float x1, float xc,float y0,float y1
	 //边缘对相关（预留接口）
	 int* ScoreFunctionsPair;               //0:对比度 ，1：与中点距离  2：与头部位置距离，3：归一化与中点距离  4：归一化与头部位置距离 5：（期待宽度-宽度差）/期待宽度 6：边缘对宽度差/期待宽度 7：跨立
	 int ScoreFunctionsPairNum; 
	 float* ScoreFunctionsPair_coffes;     //2024.10.31单边计分函数测试新增    int x0>xc, float x0, float x1, float xc, float y0, float y1
	 //[返回的最大点数]
	 int    MaxPointsnum;
};






struct ccParamNamesCaliper_Ins {
	//当前测量目标信息
	double CaliperCenterx_caliper_Ins;
	double CaliperCentery_caliper_Ins;
	double CaliperAngle_caliper_Ins;
	//运行参数
	double  Width_SearchLength_caliper_Ins;
	double Height_Projection_caliper_Ins;
	int Sigma_caliper_Ins;
	double Threshold_caliper_Ins;
	//边缘对参数
	int IfEdgePair_caliper_Ins;
	double EdgePairWidthThreshold_caliper_Ins;
	int EdgePair0Polarity_caliper_Ins;
	int EdgePair1Polarity_caliper_Ins;
	//[打分相关：启动哪个打分函数]
	//单边缘计分
	vector<int> ScoreFunctions;
	vector<vector<float>> ScoreFunctions_coffes;          //2024.10.31单边计分函数测试新增
	//边缘对相关（预留接口）
	vector<int> ScoreFunctionsPair;
	vector<vector<float>> ScoreFunctionsPair_coffes;         //2024.10.31单边计分函数测试新增
	//[返回的最大点数]
	int    MaxPointsnum;
};







class CCalipers_Ins:public InsVision2DBase
{
public:
	bool IfAVXsurpport = 1;
public:
	CCalipers_Ins();
	CCalipers_Ins(ParamNamesCaliper_Ins ParamNamesCaliper);
	bool filter_1d(float* ImageInput, float* ImageOutput, vector<double>& kernal, int sizeofImageInput);
	void fitQuadraticCurve(const std::vector<double>& x, const std::vector<double>& y, double& vertexX, double& vertexY);
public:
	bool set_parameters(ParamNamesCaliper_Ins ParamNamesCaliper, double CenterXs, double CenterYs, double Angles,
		double Width_SearchLengths, double Height_Projections);
	//
	bool set_parameters_cc(ccParamNamesCaliper_Ins ParamNamesCaliper, double CenterXs, double CenterYs, double Angles,
		double Width_SearchLengths, double Height_Projections);
	//
	void run(cv::Mat& ImageInput);
public:
	void run(cv::Mat& ImageInput, cv::Point2d pdCenter, double dAngle);
private:
	void CreateCaliper(cv::Point2d pdCenter, double dAngle);
	void FindPoint(cv::Mat& ImageInput, cv::Point2d pdCenter, double dAngle);
public:
	//输出信息
	//[1]当前卡尺信息
	InsRectangleAffine     CaliperResult;       //卡尺框
	vector<double>      ProjectionFilteredValues;    //搜索范围上灰度投影信息
	vector<double>   	GradientValues;
	//[2]单个边缘
	vector<cv::Point2d> EdgePointsAll;         //取点信息
	vector<double>         ContrastsAll;       //对比度信息
	vector<double>         PositionsAll;       //在搜索范围上的索引
	vector<double>         PositionXsAll;       //在搜索范围上的索引
	vector<double>         PositionYsAll;       //在搜索范围上的索引
	//[3]边缘对
	vector<EdgePair>            EdgePairs;
	//[4]计分
	vector<vector<double>>  EachScoresAll;
	vector<double>          ScoresAll;
	//单边缘
	//vector<double>          Scores_Contrast_All;
	//vector<double>          Scores_Position_All;
	//vector<double>          Scores_PositionNeg_All;
	////
	//vector<double>          Scores_ContrastPair_All;
	//vector<double>          Scores_PositionPair_All;
	//vector<double>          Scores_PositionNegPair_All;
	//vector<double>          Scores_ContrastPairNorm_All;
	//vector<double>          Scores_PositionPairNorm_All;
	//vector<double>          Scores_PositionNegPairNorm_All;
	//vector<double>          Scores_SizeDiffNorm_All;
	//vector<double>          Scores_SizeDiff_All;
	//vector<double>          Scores_Straddle_All;
	//是否被选中
	vector<double>             IfEdgeSelected;
	//[4]边缘对信息
	double WidthEdgePair = 0;
private:
	vector<cv::Point2d> EdgePoints_Posi;      //正极性取点信息
	vector<double> EdgeGradient_Posi;         //正极性取点信息
	vector<cv::Point2d> EdgePoints_Nega;      //负极性取点信息
	vector<double> EdgeGradient_Nega;         //正极性取点信息
private:
	vector<double>m_vdEdgeGradient;
public:
	//【输入参数】
	//运行参数
	double	m_dMeasureLength1;
	double	m_dMeasureLength2;
	int	m_dSigma;
	double		m_nThreshold;
	int		m_nPolarity;
	//边缘对参数
	int     m_nIfEdgePair;
	double     m_nEdgePairWidthThreshold;
	int     m_nEdgePair0Translation_caliper;
	int     m_nEdgePair1Translation_caliper;
	//当前卡尺信息
	double     m_nCaliperCenterx;
	double     m_nCaliperCentery;
	double  m_nCaliperAngle;
	//////【0608新增】
    //[打分相关：启动哪个打分函数]
    //单边缘计分
	vector<int> m_ScoreFunctions;
	vector<vector<float>> m_ScoreFunctions_coffes;
	//边缘对相关（预留接口）
	vector<int> m_ScoreFunctionsPair;
	vector<vector<float>> m_ScoreFunctionsPair_coffes;


	//[返回的最大点数]
	int     m_nMaxPointsnum;
	//c#端直接计算出的卡尺信息
	ccInsSearchRegion calipersInputins;
private:
	int				m_nCircleSize;
	bool			IsPointInCircle(cv::Point2d pdCenter, cv::Point2d pdPoint);
	//Extract1DEdge	extract1DEdge;
public:
	//Mat ImageInput;
	cv::Mat kernal;
	cv::Mat kernal3;
	vector<double> kernal_v;
	vector<double> kernal3_v;

//【2】集成Extract1DEdge类的属性和方法
public:
	cv::Point2d m_pdStart;
private:
	cv::Point2d m_pdEnd;
	int newStartIndex;
	int newEndIndex;
	double	m_dK;
	double	m_dB;
	vector<cv::Point2d>m_vpCandidate;
	vector<Edge1D_Result>m_vEdgesResult;
	void	GetEdgeFromCaliper_AVX(cv::Mat& ImageInput, Translationcaliper traslation, Selection selection, double dAngle);
	void	GetEdgeFromCaliper_SSE(cv::Mat& ImageInput, Translationcaliper traslation, Selection selection, double dAngle);
	void	GetEdgeFromCaliper(cv::Mat& ImageInput, Translationcaliper traslation, Selection selection, double dAngle);

	//
	__m128 all1 = _mm_set_ps1(1);
	__m128 halfones = _mm_set1_ps(0.5);
	__m128 fuones = _mm_set1_ps(-1.0f);
	__m128 highBitsMask = _mm_set1_ps(1.0f);
	__m128 onehalfones = _mm_set1_ps(1.5);
};



//
struct ccInsCaliperResult
{
	//【卡尺投影信息】投影信息/梯度信息
	cv::Mat* ProjectionValues;        //搜索长度（列）*2（行）
	//【全部取点信息】x/y/contrast/position/positionx/positiony
	cv::Mat* AllEdges;                //6*全部取点个数（行）
	//【计分函数相关】是否选中+总分+各个计分函数分值
	cv::Mat* AllScoresInfo;           //（1 + 1 + 计分函数个数）*全部结果个数（行） 
	//【边缘对特有】宽度/indexEdge0/indexEdge1/centerx/centery
	cv::Mat* AllPairEdgeInfos;        //4*边缘对模式下结果个数（行）
	//
	double Distances;
	int Flag;
};




struct ccInsCaliperResultcc
{
	//【卡尺投影信息】投影信息/梯度信息
	cv::Mat ProjectionValues;        //搜索长度（列）*2（行）
	//【全部取点信息】x/y/contrast/position/positionx/positiony
	cv::Mat AllEdges;                //6*全部取点个数（行）
	//【计分函数相关】是否选中+总分+各个计分函数分值
	cv::Mat AllScoresInfo;           //（1 + 1 + 计分函数个数）*全部结果个数（行） 
	//【边缘对特有】宽度/indexEdge0/indexEdge1/centerx/centery
	cv::Mat AllPairEdgeInfos;        //4*边缘对模式下结果个数（行）
	//
	double Distances;
	int Flag;

};