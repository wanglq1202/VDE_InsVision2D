#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include<numeric>
#include <vector>
#include <Windows.h>
#include <mutex>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsMath.h"
#include "GetContours.h"
//
using namespace std;

struct contour {
	ccInsPoint* contour;
	int contourlength;

};


struct InsDetectMETHoleResult {
	ccInsPoint* RightCenters;
	int* RightCenters_labels;
	int* RightCenters_indexes;
	int RightCentersnum;
	//
	ccInsPoint* LossCenters;
	int* LossCenters_labels;
	int LossCentersnum;
	//
	ccInsPoint* WrongCenters;
	int* WrongCenters_indexes;
	int WrongCentersnum;
	//
	ccInsPoint* StandardCenters;
	int* StandardCenters_labels;
	int StandardCentersnum;
	//
	ccInsLine* lines;
	int linesnum;
	//
	ccInsCircle* fitcircles;
	int fitcirclesnum;
	//
	ccInsCircle* outercircles;
	int outercirclesnum;
	//
	ccInsCircle* innercircles;
	int innercirclesnum;
	//
	ccInsRotatedRect* minareaboundingboxes;
	int minareaboundingboxesnum;
	//
	ccInsRectangle* boundingboxes;
	int boundingboxessnum;
	//
	contour* contours;
	int* Labelsofcontours;
	int contoursnum;
};




struct InsDetectMETMoldResult {
	ccInsPoint* RightCenters;
	int* RightCenters_labels;
	int* RightCenters_indexes;
	int RightCentersnum;
	//
	ccInsPoint* LossCenters;
	int* LossCenters_labels;
	int LossCentersnum;
	//
	ccInsPoint* WrongCenters;
	int* WrongCenters_indexes;
	int WrongCentersnum;
	//
	ccInsPoint* StandardCenters;
	int* StandardCenters_labels;
	int StandardCentersnum;
	//
	ccInsLine* lines;
	int linesnum;
	//
	contour* contours;
	contour* contours_inner;
	//
	int* Labelsofcontours;
	int contoursnum;
};





struct ccGapResult {
	int xory;
	ccInsLine line1result;
	ccInsLine line2result;
	ccInsPoint point1result;
	ccInsPoint point2result;
	double IntervalWidth;
};

struct GapResult {
	int xory;
	InsLine line1result;
	InsLine line2result;
	cv::Point point1result;
	cv::Point point2result;
	double IntervalWidth;
};

#ifdef INSUTINITY_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define CoreDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define CoreDLL_API __declspec(dllimport)  // 同上
#endif



class CoreDLL_API InsDetectMETHole {
public:
	bool Run_union(cv::Mat inputimage, int binarythreshlow, int binarythreshhigh, int areathresh, int disthrelow, int disthrehigh, double radiusreference, double angleReference, int bordershieldsize, int resultacceptrange, int unionsize,
		vector<vector<cv::Point>>& contoursselect, vector<int>& Labelsofcontours,
		vector<cv::Point2d>& RightCenters, vector<cv::Vec2i>& RightCenters_labels, vector<int>& RightCentersIndex,
		vector<cv::Point2d>&LossCenters, vector<cv::Vec2i>& LossCenters_labels,
		vector<cv::Point2d>&WrongCenters, vector<int>& WrongCentersIndex,
		vector<cv::Point2d>&StandardCenters, vector<cv::Vec2i>& StandardCenters_labels,
		vector<InsLine>& lines,
		int Ifcountfitcircle, vector<InsCircle>& fitcircles,
		int Ifcountoutercircle, vector<InsCircle>& outercircles,
		int Ifcountinnercircle, vector<InsCircle>& innercircles,
		int Ifcountminareaboundingboxes, vector<InsRectangleAffine>& minareaboundingboxes,
		int Ifcountboundingboxes, vector<InsRectangle>& boundingboxes

	);
	bool Run_union(cv::Mat inputimage, int binarythreshlow, int binarythreshhigh,
		int areathresh, int disthrelow, int disthrehigh, double radiusreference, double angleReference_1, double angleReference_2, int bordershieldsize, int resultacceptrange, int unionsize,
		vector<vector<cv::Point>>& contoursselect, vector<int>& Labelsofcontours,
		vector<cv::Point2d>& RightCenters, vector<cv::Vec2i>& RightCenters_labels, vector<int>& RightCentersIndex,
		vector<cv::Point2d>&LossCenters, vector<cv::Vec2i>& LossCenters_labels,
		vector<cv::Point2d>&WrongCenters, vector<int>& WrongCentersIndex,
		vector<cv::Point2d>&StandardCenters, vector<cv::Vec2i>& StandardCenters_labels,
		vector<InsLine>& lines,
		int Ifcountfitcircle, vector<InsCircle>& fitcircles,
		int Ifcountoutercircle, vector<InsCircle>& outercircles,
		int Ifcountinnercircle, vector<InsCircle>& innercircles,
		int Ifcountminareaboundingboxes, vector<InsRectangleAffine>& minareaboundingboxes,
		int Ifcountboundingboxes, vector<InsRectangle>& boundingboxes
	);
	bool Run_union_metmold(cv::Mat inputimage, int binarythreshlow, int binarythreshhigh,
		int areathresh, int disthrelow, int disthrehigh, double radiusreference, double angleReference, int bordershieldsize, int resultacceptrange, int unionsize,
		vector<vector<cv::Point>>& contoursselect, vector<vector<cv::Point>>& contoursselect_inner, vector<int>& Labelsofcontours,
		vector<cv::Point2d>& RightCenters, vector<cv::Vec2i>& RightCenters_labels, vector<int>& RightCentersIndex,
		vector<cv::Point2d>&LossCenters, vector<cv::Vec2i>& LossCenters_labels,
		vector<cv::Point2d>&WrongCenters, vector<int>& WrongCentersIndex,
		vector<cv::Point2d>&StandardCenters, vector<cv::Vec2i>& StandardCenters_labels,
		vector<InsLine>& lines,
		int Ifcountfitcircle, vector<InsCircle>& fitcircles,
		int Ifcountoutercircle, vector<InsCircle>& outercircles,
		int Ifcountinnercircle, vector<InsCircle>& innercircles,
		int Ifcountminareaboundingboxes, vector<InsRectangleAffine>& minareaboundingboxes,
		int Ifcountboundingboxes, vector<InsRectangle>& boundingboxes
	);

	bool GetUnionContourFromImage(cv::Mat& imageinput, int binarythreshlow, int binarythreshhigh, int areathresh, double radiusreference,
		int unionsize, vector<vector<cv::Point>>& contoursselect);
	bool GetUnionContourFromImage(cv::Mat& imageinput, int binarythresh, int areathresh, int unionsize, vector<vector<cv::Point>>& contoursselect);
public:
	bool countIntervalWidth(cv::Mat inputimage, int binarythresh, int areathresh, int pitchsize, double radiusreference, double angleReference,
		OUT InsLine&line1result, OUT InsLine&line2result, OUT cv::Point &point1result, OUT  cv::Point &point2result, OUT double& IntervalWidth,
		IN vector<cv::Point2d>& LossCenters_ins, IN vector<cv::Vec2i>& LossCenterLabels_ins,
		IN vector<cv::Point2d>& RightCenters_ins);
	bool countIntervalWidth(cv::Mat inputimage, int binarythresh, int areathresh, int pitchsize, double radiusreference, double angleReference,
		OUT vector<GapResult>& gapresults);
	std::vector<cv::Point> points_RotatedRecti(cv::RotatedRect rect);
	cv::Point2d getPerpendicularDirection(double angle);
	InsLine moveLineAlongPerpendicular_add(InsLine& line, double n);
	InsLine moveLineAlongPerpendicular_sub(InsLine& line, double n);
	vector<InsLine> processPoints(vector<cv::Point> &points_holecenters, vector<cv::Point2d> &points, vector<InsLine>&lines, double tolerance, int headCount, int tailCount, double angle);
	void RansacLineFilter(const vector<cv::Point2d>& points, vector<cv::Point2d>&vpdExceptPoints, int m_nMaxiterations, float m_dSigma);
	void  RansacLineFilterWithRespectAngle(const vector<cv::Point2d>& points, vector<cv::Point2d>&vpdExceptPoints, int m_nMaxiterations, float m_dSigmaThre,
		float m_respectAngle, float m_dSigmaAngle);
	void  RansacLineFilterWithRespectAngle(const vector<cv::Point>& points, vector<cv::Point>&vpdExceptPoints, int m_nMaxiterations, float m_dSigmaThre,
		float m_respectAngle, float m_dSigmaAngle);
	void  RansacLineFilterWithRespectAngle_insidepoints(const vector<cv::Point>& points, vector<cv::Point>&vpdInsidePoints, int m_nMaxiterations, float m_dSigmaThre,
		float m_respectAngle, float m_dSigmaAngle);
	void filterPointsBetweenLines(
		const std::vector<cv::Point>& points,
		const InsLine& line1, const InsLine& line2,
		double threshold, // 设定点到直线的最小距离
		std::vector<cv::Point>& filteredPoints);
private:
	InsMath insmathobject;
	Getcontours insgetcontoursobject;
	void fitLine2D_d(const std::vector<cv::Point2d>& points, InsLine& lineresult);
	void fitLine2D_d_fixedAngle(const std::vector<cv::Point2d>& points,double fixedAngleRad,InsLine& lineresult);
public:
	void fitLine2D_i(const std::vector<cv::Point>& points, InsLine& lineresult);
	void fitLine2D(const std::vector<cv::Point2d>& points, InsLine& lineresult);
	double calculateDistance(const cv::Point2d &p1, const cv::Point2d &p2);
	double calculateMedian(vector<double> data);
	double normalizeRadian_0toPI(double radian);
	void sortPointsAndLinesByX(vector<cv::Point2d> &points, vector<InsLine> &lines);
	void sortPointsAndLinesByY(vector<cv::Point2d> &points, vector<InsLine> &lines);
	vector<InsLine> processPoints(vector<cv::Point2d> &points, vector<InsLine>&lines, double tolerance, int headCount, int tailCount, double angle);
	bool FitCircleWithLeastSquare(vector<cv::Point> pdPoints, cv::Point2d& pdCenter, double& dRadius);
	InsCircle countmaxcircle(vector<cv::Point>& contour);
	int TM_ClearComponentLessThanSpecificSize(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount);
public:
	//计算最小外接圆
	float distance(const cv::Point& p1, const  cv::Point& p2);
	InsCircle circleFrom2Points(const cv::Point& p1, const cv::Point& p2);
	InsCircle circleFrom3Points(const  cv::Point& p1, const  cv::Point& p2, const  cv::Point& p3);
	bool isPointInsideCircle(const cv::Point& p, const cv::Point2f& center, float radius);
	InsCircle welzl(std::vector<cv::Point>& points, std::vector<cv::Point>& boundaryPoints);
	InsCircle findMinEnclosingCircle(std::vector<cv::Point>& points);
private:
	double start, time01, time02, time03, time04, time05, time06, time07, time08, time09, time10, time11, time12, time13, time14, time15, time16, time17, time18, time19, time20;
	double  start00,time001, time002, time003, time004, time005, time006, time007, time008, time009, time04_5;
	double timegap, timegetregionhole;
	//vector<cv::Point2d> LossCenters_ins;
	//vector<cv::Vec2i> LossCenterLabels_ins;
};

