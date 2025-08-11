#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <list>
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsMath.h"
//
using namespace std;
#pragma once
class CCaliperGraphicsCircle: public InsMath
{
protected:
	cv::Mat		m_mInputMat;
	cv::Point2d m_pdCenter;
	double	m_dRadius;
	double	m_dMeasureLength;
	double	m_dMeasureHeight;
	double	m_dSigma;
	int		m_nThreshold;
	int		m_nTranslation;
	int		m_nMeasureNums;
	int		m_nSampleDirecion;//1: from center to outer;0: from outer to center.
	vector<cv::Point2d>m_vpdEquinoxPoints;
	vector<double>m_vdMeasureAngle;
	vector<cv::Point2d>m_vpdExcepetEdgePoints;
	vector<double>m_vdEdgeGradient;

	cv::Point2d m_pdSampleLineEnd;
	cv::Point2d m_pdSampleLineCenter;

private:
	bool IsPointInCircle(cv::Point2d pdCenter, cv::Point2d pdPoint);
	int m_nCircleSize = 0;
public:
	void FitCircleWithHype(vector<cv::Point2d>pdPoints, cv::Point2d& pdCenter, double& dRadius);
	bool FitCircleWithLeastSquare(vector<cv::Point2d>pdPoints, cv::Point2d& pdCenter, double& dRadius);
	void RansacCircleFiler(const vector<cv::Point2d>& points, vector<cv::Point2d>& vpdExceptPoints, double sigma, int Maxiterations);
public:
	CCaliperGraphicsCircle();
	void CreateCaliper(cv::Mat& InputMat, cv::Point2d pdCenter, double dRadius, double d_angleStart, double d_angleEnd, double dMeasureLength, double dMeasureHeight,
		double dSigma, int nThreshold, int nTranslation, int nMesureNums, int nSampleDirection);
public:
	bool MissingPointsCircleFilter_ForceSave3Points(const vector<cv::Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<cv::Point2d>& pointsused);
	bool MissingPointsCircleFilter(const vector<cv::Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<cv::Point2d>& pointsused);
	bool LeastSquareCircleFilter(const vector<cv::Point2d>& points, InsCircle& circle);

	void fitCircle2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss);
	void fitCircle2D_wods_save(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss);


	void  generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations);
	void  generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start);

	double distancepointcircle_pow(double x, double y, InsCircle circle);
	void fitCircle2D_wods(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsCircle>& circleresults, vector<float>& rmss);

	static double distance_pp(cv::Point2d p1, cv::Point2d p2);
	vector<double> binaryEquationGetkb(double x1, double y1, double x2, double y2);
	vector<double> quadEquationGetx(double a, double  b, double  c);
	bool pointOnLineSegment(double x1, double y1, double x2, double y2, double x, double y);
	bool onsegment(cv::Point2f Q, InsLine L);
	bool IntersectLineCircleTool(InsLine line, InsCircle circle, vector<cv::Point2f>& pointsintersection);
	bool IntersectSegmentCircleTool(InsLine segment, InsCircle circle, vector<cv::Point2f>& pointsintersection);
	double DistancePointCircleTool(cv::Point2f Point, InsCircle circle);






public:
	vector<cv::RotatedRect> Calipers;
	vector<cv::Point2d>m_vpdEdgePoints;
};

