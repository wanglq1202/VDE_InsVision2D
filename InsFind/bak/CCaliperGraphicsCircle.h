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
using namespace cv;
#pragma once
class CCaliperGraphicsCircle: public InsMath
{
protected:
	Mat		m_mInputMat;
	Point2d m_pdCenter;
	double	m_dRadius;
	double	m_dMeasureLength;
	double	m_dMeasureHeight;
	double	m_dSigma;
	int		m_nThreshold;
	int		m_nTranslation;
	int		m_nMeasureNums;
	int		m_nSampleDirecion;//1: from center to outer;0: from outer to center.
	vector<Point2d>m_vpdEquinoxPoints;
	vector<double>m_vdMeasureAngle;
	vector<Point2d>m_vpdExcepetEdgePoints;
	vector<double>m_vdEdgeGradient;

	Point2d m_pdSampleLineEnd;
	Point2d m_pdSampleLineCenter;

private:
	bool IsPointInCircle(Point2d pdCenter, Point2d pdPoint);
	int m_nCircleSize = 0;
public:
	void FitCircleWithHype(vector<Point2d>pdPoints, Point2d& pdCenter, double& dRadius);
	bool FitCircleWithLeastSquare(vector<Point2d>pdPoints, Point2d& pdCenter, double& dRadius);
	void RansacCircleFiler(const vector<Point2d>& points, vector<Point2d>& vpdExceptPoints, double sigma, int Maxiterations);
public:
	CCaliperGraphicsCircle();
	void CreateCaliper(Mat& InputMat, Point2d pdCenter, double dRadius, double d_angleStart, double d_angleEnd, double dMeasureLength, double dMeasureHeight,
		double dSigma, int nThreshold, int nTranslation, int nMesureNums, int nSampleDirection);
public:
	bool MissingPointsCircleFilter_ForceSave3Points(const vector<Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<Point2d>& pointsused);
	bool MissingPointsCircleFilter(const vector<Point2d>& points, InsCircle& circle, int m_nMissingPoints, vector<Point2d>& pointsused);
	bool LeastSquareCircleFilter(const vector<Point2d>& points, InsCircle& circle);



public:
	vector<cv::RotatedRect> Calipers;
	vector<Point2d>m_vpdEdgePoints;
};

