#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <list>
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
using namespace std;




struct ParamNamesFittingCircle {
	double Sigma_FittingCircle;
	int Maxiterations_FittingCircle;
	int MissingPoints_FittingCircle;
	int FittingType_FittingCircle;
	//
	double RadiusReference;
};


class FittingCircle : public InsVision2DBase
{
public:
	FittingCircle();
	FittingCircle(ParamNamesFittingCircle param);
	bool fiterror();
public:
	bool SetParameters(vector<cv::Point2d> points, ParamNamesFittingCircle Name);
	bool run();
private:
	void FitCircleWithHype(vector<cv::Point2d>pdPoints, cv::Point2d& pdCenter, double& dRadius);
	bool FitCircleWithLeastSquare(vector<cv::Point2d>pdPoints, cv::Point2d& pdCenter, double& dRadius);
	void RansacCircleFiler(const vector<cv::Point2d>& points, vector<cv::Point2d>& vpdExceptPoints, double sigma, int Maxiterations);
private:
	//[20230609]VP：基于丢失点数的圆拟合算法
	//当丢失点数大于给进点数时，强制保留三个点拟合一个圆
	bool MissingPointsCircleFilter_ForceSave3Points(const vector<cv::Point2d>& points, InsCircle& circle, vector<cv::Point2d>& pointsused);
	//和vp一样的拟合方式
	bool MissingPointsCircleFilter(const vector<cv::Point2d>& points, InsCircle& circle, vector<cv::Point2d>& pointsused);
private:
	bool LeastSquareCircleFilter(const vector<cv::Point2d>& points, InsCircle& circle);
	void fitCircle2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss);
	void fitCircle2D_wods_save(const std::vector<cv::Point2d>& points, vector<vector<int>> save_permutations, vector<InsCircle>& circleresults, vector<float>& rmss);


	void  generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations);
	void  generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start);
	double distancepointcircle_pow(double x, double y, InsCircle circle);
	double distance_pp(cv::Point2d p1, cv::Point2d p2);

	vector<double> binaryEquationGetkb(double x1, double y1, double x2, double y2);
	vector<double> quadEquationGetx(double a, double  b, double  c);
	bool pointOnLineSegment(double x1, double y1, double x2, double y2, double x, double y);
	bool onsegment(cv::Point2f Q, InsLine L);
	bool IntersectLineCircleTool(InsLine line, InsCircle circle, vector<cv::Point2d>& pointsintersection);
	bool IntersectSegmentCircleTool(InsLine segment, InsCircle circle, vector<cv::Point2d>& pointsintersection);
	double DistancePointCircleTool(cv::Point2d Point, InsCircle circle);

	//新增在已知半径的情况下拟合圆
	void fun_h1(double a, double b, double R, const std::vector<double>& U, int N, double& y, double& dy_da, double& dy_db);
	void fun_h2(double a, double b, double R, const std::vector<double>& U, int N, double& y, double& dy_da, double& dy_db);
	bool FitCircleWithReference(vector<cv::Point2d> pdPoints, double& dRadiusReference, int iterNum, double ruslutErrorMax, cv::Point2d& pdCenter);

private:
	double m_dSigma = 1.0;
	int m_nMaxiterations = 2500;
	int m_nMissingPoints = -1;
	int m_nFittingType = 0;
	double m_dRadiusReference = 10;
public:
	vector<cv::Point2d> PointsInput;
public:
	InsCircle circleresult;
	//
	vector <bool>  IfOnCircleresult;
	//拟合信息
	vector<double>   Distances;
	double RMS;
};


//typedef struct _CFitCircleResult_Ins
//{
//	ccInsCircle circleresult;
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
//}CFitCircleResult_Ins;



typedef struct _CFitCircleResult_Ins
{
	ccInsCircle circleresult;
	//
	double* Distances;
	int* used;
	//
	double RMS;

}CFitCircleResult_Ins;