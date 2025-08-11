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
	cv::Mat		m_mInputMat;
	cv::Point2d m_pdStart;
	cv::Point2d m_pdEnd;
	cv::Point2d m_pdCenter;
	double	m_dAngle;
	double	m_dLength;

	cv::Point2d m_pdSampleLineStart;
	cv::Point2d m_pdSampleLineEnd;

	vector<cv::Point2d>m_vpdSampleLineEndPoints;
	vector<cv::Point2d>m_vpdEquinoxPoints;
	vector<cv::Point2d>m_vpTempPoints;
	vector<cv::Point2d>m_vpdExcepetEdgePoints;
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
	bool			IsPointInCircle(cv::Point2d pdCenter, cv::Point2d pdPoint);
	AdjustType		m_eAdjustType;
public:
	void RansacLineFiler(const vector<cv::Point2d>& points, vector<cv::Point2d>& vpdExceptPoints, double sigma, int Maxiterations);
	double distancepointline_pow(double x, double y, InsLine line);
	void distancepointline_pow(const std::vector<cv::Point2d>& points, InsLine line, double linek, float& distancepows);
	void fitLine2D_wods(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsLine>& lineresults, vector<float>& rmss);

public:
	CCaliperGraphics();
	void CreateCaliper(cv::Mat& InputMat, cv::Point2d pdStart, cv::Point2d pdEnd, double dMeasureLength, double dMeasureHeight, double dSigma, int nThreshold, int nTranslation, int nMesureNums);
public:
	vector<cv::RotatedRect> Calipers;
	vector<cv::Point2d>m_vpdEdgePoints;

public:
	bool MissingPointsLineFilter_ForceSave2Points(const vector<cv::Point2d>& points, InsLine& line, int m_nMissingPoints, vector<cv::Point2d>& pointsused);
	bool MissingPointsLineFilter(const vector<cv::Point2d>& points, InsLine& line, int m_nMissingPoints, vector<cv::Point2d>& pointsused);
	bool LeastSquareLineFilter(const vector<cv::Point2d>& points, InsLine& lineresult);

	void fitLine2D_wods_except(const std::vector<cv::Point2d>& points, vector<vector<int>> missing_permutations, vector<InsLine>& lineresults, vector<float>& rmss);
	void fitLine2D_wods_save(const std::vector<cv::Point2d>& points, vector<vector<int>> save_permutations, vector<InsLine>& lineresults, vector<float>& rmss);


	void  generateCombinations_forces(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start, int maxCombinations);
	void  generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start);

	vector<int> sort_indexes_as(vector<double> &v);
	vector<int> sort_indexes_ds(vector<double> &v);

	void distancepointline_pow_select(const std::vector<cv::Point2d>& points, vector<int>& missingindexed, InsLine line,
		double linek, float& distancepows, double minrms);
	void distancepointline_pow_select(const std::vector<cv::Point2d>& points, vector<int>& missingindexed, double linestartx, double linestarty,
		double linek, float& distancepows, double minrms);
	void distancepointline_pow_select_save(const std::vector<cv::Point2d>& points, vector<int>& saveindexed, InsLine line,
		double linek, float& distancepows, double minrms);


};

