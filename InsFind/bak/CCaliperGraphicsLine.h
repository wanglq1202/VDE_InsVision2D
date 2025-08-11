//#include<opencv2/opencv.hpp>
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
#pragma once


class CCaliperGraphics:public InsVision2DBase
{
protected:
	enum class AdjustType
	{
		None=0,
		AdjustCenter,
		AdjustStart,
		AdjustEnd,
		AdjustMeasureLength,
		AdjustMeasureHeight,
		AdjustMeasureNums,
	};
	Mat		m_mInputMat;
	Point2d m_pdStart;
	Point2d m_pdEnd;
	Point2d m_pdCenter;
	double	m_dAngle;
	double	m_dLength;

	Point2d m_pdSampleLineStart;
	Point2d m_pdSampleLineEnd;

	vector<Point2d>m_vpdSampleLineEndPoints;
	vector<Point2d>m_vpdEquinoxPoints;
	vector<Point2d>m_vpTempPoints;
	vector<Point2d>m_vpdExcepetEdgePoints;
	vector<double>m_vdEdgeGradient;

	double	m_dMeasureAngle;
	double	m_dMeasureLength;
	double	m_dMeasureHeight;
	double	m_dSigma;
	int		m_nThreshold;
	int		m_nTranslation;
	int		m_nMeasureNums;
private:
	int				m_nCircleSize;
	bool			IsPointInCircle(Point2d pdCenter, Point2d pdPoint);
	AdjustType		m_eAdjustType;
public:
	void RansacLineFiler(const vector<Point2d>& points, vector<Point2d>& vpdExceptPoints, double sigma, int Maxiterations);
public:
	CCaliperGraphics();
	void CreateCaliper(Mat& InputMat, Point2d pdStart, Point2d pdEnd, double dMeasureLength, double dMeasureHeight, double dSigma, int nThreshold, int nTranslation, int nMesureNums);
public:
	vector<cv::RotatedRect> Calipers;
	vector<Point2d>m_vpdEdgePoints;

public:
	bool MissingPointsLineFilter_ForceSave2Points(const vector<Point2d>& points, InsLine& line, int m_nMissingPoints, vector<Point2d>& pointsused);
	bool MissingPointsLineFilter(const vector<Point2d>& points, InsLine& line, int m_nMissingPoints, vector<Point2d>& pointsused);
	bool LeastSquareLineFilter(const vector<Point2d>& points, InsLine& lineresult);
};

