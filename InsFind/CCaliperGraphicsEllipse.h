#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <list>
#include"ransac_ellipse2d.h"
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include"InsMath.h"
//
using namespace std;





class CCaliperGraphicsEllipse:public InsMath
{
protected:
	cv::Mat		m_mInputMat;
	cv::Point2d m_pdCenter;
	double	m_dRadius;
public:
	double	m_dMeasureLength;
	double	m_dMeasureHeight;
	double	m_dSigma;
	int		m_nThreshold;
	int		m_nTranslation;
	int		m_nMeasureNums;
	int		m_nSampleDirecion;//1: from center to outer;0: from outer to center.
	double  m_dthresholdFitting; 
	int     m_nMaxiterations;
protected:
	vector<cv::Point2d>m_vpdEquinoxPoints;
	vector<double>m_vdMeasureAngle;
	vector<cv::Point2d>m_vpdExcepetEdgePoints;
	vector<double>m_vdEdgeGradient;
	cv::Point2d m_pdSampleLineEnd;
	cv::Point2d m_pdSampleLineCenter;
public:
	CCaliperGraphicsEllipse();
	CCaliperGraphicsEllipse(double thresholdFitting, int Maxiterations);
public:
	bool IsPointInEllipse(InsEllipse ellipse, cv::Point2d pdPoint);
	void FitEllipse(vector<cv::Point2d>pdPoints, cv::RotatedRect& rectEllipse);
	void FitEllipseAMS(vector<cv::Point2d>pdPoints, cv::RotatedRect& rectEllipse);
	void FitEllipseDirect(vector<cv::Point2d>& points, cv::RotatedRect& rectEllipse);
	void FitEllipseRansac(vector<cv::Point2d>pdPoints, cv::RotatedRect& rectEllipse);
public:
	sac::ransacModelEllipse2D ransacfitting;
	void CreateCaliper(cv::Mat& InputMat, cv::RotatedRect ellepseInit,double angleStart, double angleEnd, double dMeasureLength, double dMeasureHeight, double dSigma, int nThreshold, int nTranslation, int nMesureNums, int nSampleDirection);
	void CreateCaliper(cv::Mat& InputMat, InsRectangleAffine ellepseInit, double angleStart, double angleEnd, double dMeasureLength, double dMeasureHeight,
		double dSigma, int nThreshold, int nTranslation, int nMesureNums, int nSampleDirection);
	void EllipseRansacFilter(vector<cv::Point2d>pdPoints, vector<cv::Point2d>& PointsWithin);
public:
	vector<cv::RotatedRect> Calipers;
	vector<cv::Point2d>m_vpdEdgePoints;
public:
	bool MissingPointsEllipseFilter_ForceSave5Points(const vector<cv::Point2d>& points, InsEllipse& ellipse, int m_nMissingPoints, vector<cv::Point2d>& pointsused);
	bool MissingPointsEllipseFilter(const vector<cv::Point2d>& points, InsEllipse& ellipse, int m_nMissingPoints, vector<cv::Point2d>& pointsused);
	bool LeastSquareEllipseFilter(const vector<cv::Point2d>& points, InsEllipse& ellipseresult);


	void  generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations);
	void  generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start);
};

