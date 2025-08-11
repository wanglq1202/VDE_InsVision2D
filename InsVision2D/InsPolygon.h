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
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include <limits>
#define MIN_DOUBLE std::numeric_limits<double>::lowest()
#include "InsMath.h"


using namespace std;


#ifdef INSVISION2D_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define CoreDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define CoreDLL_API __declspec(dllimport)  // 同上
#endif


class CoreDLL_API InsCorePolygon {
public:
	//[1]正交外接矩形（rectangle1）
	cv::Rect CountBoundingBoxVertical(const vector<cv::Point2d>& polygon);
	//[2]旋转外接矩形（rectangle2）
	cv::RotatedRect CountBoundingBoxRotate(const vector<cv::Point2d>& polygon);
	//[3]旋转外接矩形角度
	double CountAngle(const vector<cv::Point2d>& polygon);
	//[4]质心
	cv::Point2d CountMedian(const vector<cv::Point2d>& polygon);
	//[5]质心X
	double CountMedianX(const vector<cv::Point2d>& polygon);
	//[6]质心Y
	double CountMedianY(const vector<cv::Point2d>& polygon);
	//[7]计算属性为孔的轮廓面积
	double CountAreaHole(const vector<cv::Point2d>& polygon);
	//[8]计算属性为斑点的轮廓面积
	double CountAreaBlob(const vector<cv::Point2d>& polygon);
	//[9]圆度1(Perimeter^2 / (4 x PI x Area))
	double CountAcircularity(const vector<cv::Point2d>& polygon);
	//[10]圆度2
	double CountAcircularityRms(const vector<cv::Point2d>& polygon);
	//[11]最小外接圆
	InsCircle CountOuterCircle(const vector<cv::Point2d>& polygon);
	//[12]最大内接圆
	InsCircle CountInnerCircle(const vector<cv::Point2d>& polygon);
	//[13]周长
	double  CountBoundaryLength(const vector<cv::Point2d>& polygon);
private:
	InsMath  insmath;
};