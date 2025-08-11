#pragma once
#include <iostream>
#include <vector>
#include <list>
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
using namespace std;



struct ParamNamesFittingLine {
	double Sigma_FittingLine;
	int Maxiterations_FittingLine;
	int MissingPoints_FittingLine;
	//
	int FittingType_FittingLine;
};




class FittingLine : public InsVision2DBase
{
public:
	void RansacLineFilter(const vector<cv::Point2d>& points, vector<cv::Point2d>& vpdExceptPoints);
	bool run();
	bool SetParameters(vector<cv::Point2d> points, ParamNamesFittingLine param);
private:
	//[20230609]VP：基于丢失点数的直线拟合算法
	//当丢失点数大于给进点数时，强制保留两点拟合一条直线
	bool MissingPointsLineFilter_ForceSave2Points(const vector<cv::Point2d>& points, InsLine& line, vector<cv::Point2d>& pointsused);
	//和vp一样的拟合方式
	bool MissingPointsLineFilter(const vector<cv::Point2d>& points, InsLine& line, vector<cv::Point2d>& pointsused);
private:
	bool LeastSquareLineFilter(const vector<cv::Point2d>& points, InsLine& lineresult);
	void fitLine2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsLine>& lineresults, vector<float>& rmss);
	void fitLine2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations,  vector<float>& rmss);


	void fitLine2D_wods_save(const std::vector<cv::Point2d>& points, vector<vector<int>>save_permutations, vector<InsLine>& lineresults, vector<float>& rmss);
	void fitLine2D_wods_save(const std::vector<cv::Point2d>& points, vector<vector<int>> save_permutations, vector<float>& rmss);


	void fitLine2D(const std::vector<cv::Point2d>& points, vector<float>& line);
	void fitLine2D(const std::vector<cv::Point2d>& points, InsLine& lineresult);


	void  generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations);
	void  generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start);

	double distancepointline_pow(double x, double y, InsLine line);
	void distancepointline_pow(const std::vector<cv::Point2d>& points, InsLine line, double linek, float& distancepows);
	void distancepointline_pow_select(const std::vector<cv::Point2d>& points, vector<int>& missingindexed, InsLine line,
		double linek, float& distancepows, double minrms);
	void distancepointline_pow_select(const std::vector<cv::Point2d>& points, vector<int>& missingindexed, double linestartx, double linestarty,
		double linek, float& distancepows, double minrms);
	void distancepointline_pow_select_save(const std::vector<cv::Point2d>& points, vector<int>& saveindexed, InsLine line,
		double linek, float& distancepows, double minrms);


public:
	FittingLine();
	FittingLine(ParamNamesFittingLine param);
	bool fiterror();
private:
	double m_dSigma=1.0;
	int m_nMaxiterations=2500;
	int m_nMissingPoints = -1;
	int m_nFittingType = 0;
public:
	vector<cv::Point2d> PointsInput;
	int PointsInputNums;
public:
	InsLine lineresult;
	//
	vector <int>  IfOnLineresult;
	//拟合信息
	vector<double>   Distances;
	double RMS;
private:
	double time1, time2, time3;
};



//typedef struct _CFitLineResult_Ins
//{
//	ccInsLine lineresult;
//	//
//	ccInsPoint* points;
//	double* xs;
//	double* ys;
//	double* Distances;
//	int* used;
//	//
//	double RMS;
//	int numPoints;
//	
//
//}CFitLineResult_Ins;





typedef struct _CFitLineResult_Ins
{
	ccInsLine lineresult;
	//
	double* Distances;
	int* used;
	//
	double RMS;

}CFitLineResult_Ins;