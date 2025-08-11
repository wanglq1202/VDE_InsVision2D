#pragma once
//opencv
#include <iostream>
//#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <mmintrin.h> //MMX
#include <xmmintrin.h> //SSE(include mmintrin.h)
#include <emmintrin.h> //SSE2(include xmmintrin.h)
#include <pmmintrin.h> //SSE3(include emmintrin.h)
#include <tmmintrin.h>//SSSE3(include pmmintrin.h)
#include <smmintrin.h>//SSE4.1(include tmmintrin.h)
#include <nmmintrin.h>//SSE4.2(include smmintrin.h)
#include <wmmintrin.h>//AES(include nmmintrin.h)
//#include <immintrin.h>//AVX(include wmmintrin.h)
//#include <intrin.h>//(include immintrin.h)
#include "FunctionBase.h"
#include <limits>
#define Pai 3.14159265758
#define MaxDouble 1.79769e+308 
#define MinDouble 2.22507e-308
#define MaxFloat std::numeric_limits<float>::max();
#define MinFloat std::numeric_limits<float>::min();
#define Accurateness 1e-16

using namespace std;


#ifdef INSVISION2D_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define CoreDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define CoreDLL_API __declspec(dllimport)  // 同上
#endif



class CoreDLL_API InsMath {
public:
	//构造函数
	InsMath();
	//析构函数
	virtual ~InsMath();

public:
	double AngleLineLine(InsLine lineA, InsLine lineB);
	double AnglePointPoint(double startX, double startY, double endX, double endY);
	InsLine CreateLineBisectingPointPoint(double startX, double startY, double endX, double endY);   //,string selectedSpaceName
	InsLine CreateLineParallel(double x, double y, InsLine line);
	InsLine CreateLinePerpendicular(double x, double y, InsLine line);
	InsLineSegment CreateSegmentByAveragingSegments(InsLineSegment segmentA, InsLineSegment segmentB);
	double DistanceCircleCircle(InsCircle circleA, InsCircle circleB, double& circleAX, double& circleAY, double& circleBX, double& circleBY);
	double DistanceLineCircle(InsLine line, InsCircle circle, double&  lineX, double&  lineY, double&  circleX, double&  circleY);
	double DistanceLineEllipse(InsLine line, InsEllipse ellipse, double& lineX, double& lineY, double& ellipseX, double& ellipseY);
	double DistancePointCircle(double x, double y, InsCircle circle, double& circleX, double& circleY);
	double DistancePointEllipse(double x, double y, InsEllipse ellipse, double& ellipseX, double& ellipseY);
	double DistancePointLine(double x, double y, InsLine line, double& lineX, double& lineY);
	double DistancePointPoint(double startX, double startY, double endX, double endY, double& angle);
	double DistancePointPolygon(double x, double y, InsPolygon polygon, double& polygonX, double& polygonY);
	double DistancePointSegment(double x, double y, InsLineSegment segment, double& segmentX, double& segmentY);
	double DistancePolygonPolygon(InsPolygon polygonA, InsPolygon polygonB, double& polygonAX, double& polygonAY, double& polygonBX, double& polygonBY);
	double DistanceSegmentCircle(InsLineSegment segment, InsCircle circle, double& segmentX, double& segmentY, double& circleX, double& circleY);
	double DistanceSegmentEllipse(InsLineSegment segment, InsEllipse ellipse, double& segmentX, double& segmentY, double& ellipseX, double& ellipseY);
	double DistanceSegmentLine(InsLineSegment segment, InsLine line, double& segmentX, double& segmentY, double& lineX, double& lineY);
	double DistanceSegmentPolygon(InsLineSegment segment, InsPolygon polygon, double& segmentX, double& segmentY, double& polygonX, double& polygonY);
	double DistanceSegmentSegment(InsLineSegment segmentA, InsLineSegment segmentB, double& segmentAX, double& segmentAY, double& segmentBX, double& segmentBY);

	int InsidePointCircle(double x, double y, InsCircle circle);
	int InsidePointEllipse(double x, double y, InsEllipse ellipse);
	int IntersectCircleCircle(InsCircle circleA, InsCircle circleB, int& numPoints, double& x0, double& y0, double& x1, double& y1, double& x2, double& y2, double& x3, double& y3);
	int IntersectLineCircle(InsLine line, InsCircle circle, int& numPoints, double& x0, double& y0, double& x1, double& y1);
	int IntersectLineEllipse(InsLine line, InsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1);
	int IntersectLineLine(InsLine lineA, InsLine lineB, int& numPoints, double& x, double& y, double& angle);
	int IntersectSegmentCircle(InsLineSegment segment, InsCircle circle, int& numPoints, double& x0, double& y0, double& x1, double& y1);
	int IntersectSegmentEllipse(InsLineSegment segment, InsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1);
	int IntersectSegmentLine(InsLineSegment segment, InsLine line, int& numPoints, double& x, double& y);
	int IntersectSegmentSegment(InsLineSegment segmentA, InsLineSegment segmentB, int& numPoints, double& x, double& y);

	int IsCircle(InsEllipse ellipse, double radiothresh, InsCircle& circletrans);

	int Boundingbox_Polygon(InsPolygon InputPolygon, InsRectangle&  boundingbox);
	int Boundingbox_RectangleAffine(InsRectangleAffine InputRotatedRect, InsRectangle&  boundingbox);
	int Boundingbox_Ellipse(InsEllipse InputEllipse, InsRectangle&  boundingbox);
	int Boundingbox_CircularAnnulusSection(InsCircularAnnulusSection InputCircularArc, InsRectangle&  boundingbox);
	int Boundingbox_EllipticalAnnulusSection(InsEllipticalAnnulusSection InputEllipticalArc, InsRectangle& boundingbox);

	
public:
	//拖拉拽圆弧相关
	void countnewarc(double directionorin, cv::Point2d orinCenter,
		cv::Point2d Pointnotmove, cv::Point2d Pointmove_orin, cv::Point2d Pointmove_new, cv::Point2d newPoint1, cv::Point2d newPoint2, double angle, double originalThetaextend,
		cv::Point2d& newCenter, double& newRadius);
	void getpointoncircle(InsCircle circle, double angle, cv::Point2d& pointresult);
	void GetNewArcToDisplay(InsCircle originalcircle, double originalTheta1, double originalThetaextend, 
		InsCircle lastcircle, double  lastoriginalTheta1, double  lastoriginalThetaextend,
		cv::Point2d newPoint1, cv::Point2d newPoint2,
		InsCircle& newcircle, double& newTheta1, double& newThetaextend);
	void  optimizeArc1(double arcLength, double distance, double& newRadius, double& newAngle);
public:
	cv::Point2d findfoot(InsLine line, cv::Point2d p);
	bool onsegment(cv::Point2d p, InsLineSegment line);
	double distancepointpoint(double startX, double startY, double endX, double endY);
	double distancepointpoint(cv::Point2d start, cv::Point2d end);
	vector<double> binaryEquationGetKB(double x1, double y1, double x2, double y2);
	vector<double> quadEquationGetX(double a, double  b, double  c);
	bool intersectlinecircle(InsLine line, InsCircle circle, vector<cv::Point2d>& pointsintersection);
	bool intersectcirclecircle(InsCircle circle1, InsCircle circle2, vector<cv::Point2d>& pointsintersection);
	double distancepointline(double x, double y, InsLine line);
	double distancepointsegment(double x, double y, InsLineSegment segment, cv::Point2d& pointonsegment);
	int findMin(vector<double> Nums);
	//计算直线与椭圆是否相交的辅助函数
	bool fun(InsEllipse& e, double x, double y);
	double fun_d(InsEllipse& e, double x, double y);
	cv::Point2d solve_edge_points(InsEllipse& e, double &k, double &b, int flag);
	vector<cv::Point2d> ellipsey(InsEllipse& e, double x);
	bool get_points_on_line(cv::Point start, cv::Point end, OUT vector<cv::Point> &points);
	//计算直线到椭圆距离的辅助函数
	double countK(cv::Point2d p1, cv::Point2d p2);
	double TangentPoint(InsEllipse mellipse, double rot, double x1, double y1);
	void MapPoint(double x, double y, double& newx, double& newy, double TranslationX, double TranslationY, double Rotation);
	void MapPointInvert(double x, double y, double& newx, double& newy, double TranslationX, double TranslationY, double Rotation);
	double distancelinecircle(InsLine line, InsCircle circle, OUT vector<cv::Point2d> &pointsintersection);
public:
	int IfInPolygon(InsPolygon polygon, cv::Point2d point);    //判断点在不在polygon内
	vector<int> IfInPolygon(InsPolygon polygon, vector <cv::Point2d> point);
	vector<int> IfInPolygon_ROI(InsPolygon polygon, const vector <cv::Point>& point, int offsetx, int offsety, int rangewidth, int rangeheight);

public:
	double normalizeAngle(double angle);
	double normalizeAngle_2PI(double angle);
	double normalizeAngle_halfPI(double angle);
	double normalizeAngle_0PI(double angle);
private:
	int intersectlineellipse_ROI(InsLine line, InsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1);
	double DistancePointLine_ROI(double x, double y, InsLine line, double& lineX, double& lineY);
	double distancelineellipse_ROI(InsLine line, InsEllipse ellipse, double& ellipseX, double& ellipseY);

	void ellipse2Polyzy_rad(cv::Point2d center, cv::Size2d axes, double angle, double arc_start, double arc_end, double delta, std::vector<cv::Point>& pts);
private:
	double start, time0, time1, time2, time3;

	////////////////////////////
public:
	double DistancePointPlane3D(InsPlane3D& plane, cv::Point3d& point);
	cv::Point3d FindFootPointPlane3D(InsPlane3D& plane, cv::Point3d& point);
	double DistancePointCylinder3D( InsCylinder3D& cylinder,  cv::Point3d& point);
	double DistancePointSphere3D( InsSphere3D& sphere, cv::Point3d& point);
	double DistancePointLine3D( InsLine3D& line,  cv::Point3d& point);
	double DistancePointLineSegment3D(InsLineSegment3D& linesegment, cv::Point3d& point);
	double AnglePlanePlane3D(InsPlane3D& plane1, InsPlane3D& plane2);
	double DistancePointPoint3D(cv::Point3d& p1, cv::Point3d& p2);
	double DistancePointCircle3D(InsCircle3D& circle, cv::Point3d& point);


};