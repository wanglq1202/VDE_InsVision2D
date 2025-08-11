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
using namespace cv;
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


typedef Vec<double, 8> Vec8d;


enum class Translation
{
	All = 0,
	Negative,
	Poisitive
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
	Edge1D_Result(Point2d edgePoint, double gradient) :
		m_pdEdgePoint(edgePoint), m_dGradient(gradient)
	{

	}
	Point2d m_pdEdgePoint;
	double m_dGradient;
};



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
	 int* ScoreFunctions;
	 int ScoreFunctionsNum;

	 //边缘对相关（预留接口）
	 int* ScoreFunctionsPair;
	 int ScoreFunctionsPairNum;

	 //[返回的最大点数]
	 int    MaxPointsnum;
};




class CCalipers_Ins:public InsVision2DBase
{

public:
	CCalipers_Ins();
	CCalipers_Ins(ParamNamesCaliper_Ins ParamNamesCaliper);

public:
	bool set_parameters(ParamNamesCaliper_Ins ParamNamesCaliper, vector<double> CenterXs, vector<double> CenterYs, vector<double> Angles,
		vector<double> Width_SearchLengths, vector<double> Height_Projections);
	bool set_parameters(ParamNamesCaliper_Ins ParamNamesCaliper, double CenterXs, double CenterYs, double Angles,
		double Width_SearchLengths, double Height_Projections);
	void run(Mat& ImageInput);
private:
	void run(Mat& ImageInput,Point2d pdCenter, double dAngle);
private:
	void CreateCaliper(Point2d pdCenter, double dAngle);
	void FindPoint(Mat& ImageInput, Point2d pdCenter, double dAngle);
public:
	//输出信息
	//[1]当前卡尺信息
	InsRectangleAffine     CaliperResult;       //卡尺框
	vector<double>      ProjectionFilteredValues;    //搜索范围上灰度投影信息
	vector<double>   	GradientValues;
	//[2]
	vector<cv::Point2d> EdgePointsAll;         //取点信息
	vector<double>         ContrastsAll;       //对比度信息
	vector<double>         PositionsAll;       //在搜索范围上的索引
	vector<double>         PositionXsAll;       //在搜索范围上的索引
	vector<double>         PositionYsAll;       //在搜索范围上的索引
	//[3]2023.06.07计分
	//单边缘计分
	vector<double>          ScoresConstrastAll;
	vector<double>          ScoresPositionAll;
	vector<double>          ScoresPositionNegAll;
	vector<double>          ScoresPositionPosiAll;
	//边缘对相关（预留接口）
	vector<double>          ScoresPositionPairAll;
	vector<double>          ScoresPositionPairNegAll;
	vector<double>          ScoresSizeDiffPairAll;
	vector<double>          ScoresSizeDiffPairAsymAll;
	vector<double>          ScoresSizePairAll;
	vector<double>          ScoresStrobePairAll;
	//最终得分
	vector<double>          ScoresAll;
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
private:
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
	//int     m_nIfOpenScoresConstrast;
	//int     m_nIfOpenScoresPosition;
	//int     m_nIfOpenScoresPositionNeg;
	//int     m_nIfOpenScoresPositionPosi;

	//边缘对相关（预留接口）
	vector<int> m_ScoreFunctionsPair;
	//int     m_nIfOpenScoresPositionNorm;
	//int     m_nIfOpenScoresPositionNormNeg;
	//int     m_nIfOpenScoresSizeDiffNorm;
	//int     m_nIfOpenScoresSizeDiffNormAsym;
	//int     m_nIfOpenScoresSizeNorm;
	//int     m_nIfOpenScoresStrobe;


	//[返回的最大点数]
	int     m_nMaxPointsnum;
	//c#端直接计算出的卡尺信息
	vector<ccInsSearchRegion> calipersInputins;
private:
	int				m_nCircleSize;
	bool			IsPointInCircle(Point2d pdCenter, Point2d pdPoint);
	//Extract1DEdge	extract1DEdge;
public:
	//Mat ImageInput;

//【2】集成Extract1DEdge类的属性和方法
private:
	Point2d m_pdStart;
	Point2d m_pdEnd;
	int newStartIndex;
	int newEndIndex;
	double	m_dK;
	double	m_dB;
	vector<Point2d>m_vpCandidate;
	vector<Edge1D_Result>m_vEdgesResult;
	void	GetEdgeFromCaliper(Mat& ImageInput,Translation traslation, Selection selection, double dAngle);
	vector<Edge1D_Result> Get1DEdge(Mat& ImageInput, Translation traslation, Selection selection, double dAngle);

};



//
struct ccInsCaliperResult
{
	//【灰度投影信息】
	// ProjectionValues(ProjectionFilteredValues,GradientValues,Reserved...)
	vector<Vec2d> *ProjectionValues;

	//【全部取点信息】
	// AllEdges(Point.X,Point.Y,Contrasts,Positions,PositionXs,PositionYs)
	// AllScores(ScoresAll,ScoresConstrast,ScoresPositionPosi,ScoresPositionNeg,ScoresPosition)
	// AllScoresPair(ScoresAllPair,ScoresPositionPair,ScoresPositionPairNeg,ScoresSizeDiffPair,ScoresSizeDiffPairAsym,ScoresSizePair,ScoresStrobePair)
	vector<Vec6d> *AllEdges;
	vector<Vec6d> *AllScores;
	vector<Vec8d> *AllPairScores;
	vector<Vec2d>   *IfSelect;

	////【最终取点结果信息】
	//// FinalEdges(Point.X,Point.Y,Contrasts,Positions,PositionXs,PositionYs)
	//// FinalScores(ScoresConstrast,ScoresPosition,ScoresPositionNeg,ScoresPositionPosi)
	//// FinalScoresPair(ScoresPositionNorm,ScoresPositionNormNeg,ScoresSizeDiffNorm,ScoresSizeDiffNormAsym,ScoresSizeNorm,ScoresStrobe)
	//vector<Vec6d> *FoundEdges;
	//vector<Vec6d> *FoundScores;
	//vector<Vec6d> *FoundPairScores;


	//【几何Finder】
	double Distances; // 用于几何Finder，表示与前边缘点的距离
	int Flag;         // 用于几何Finder，表示边缘点类型，当前0x01表示有效拟合点

};


