#pragma once 
#include "stdlib.h"
//#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <vector>
#include <math.h>
#include <complex>
#include "clipper.h"
#include "clipperdemo.h"
#include "InsDefineBase.h"
//
#include <immintrin.h>
#include <intrin.h>

#define RAD2DEG(x) ((x)*180./3.1415926)  //弧度转角度 
#define DEG2RAD(x) ((x)*3.1415926/180.)  //角度转弧度
#define OUT
#define IN
typedef cv::Point2f Vect;

#ifdef INSVISION2D_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define CoreDLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define CoreDLL_API  __declspec(dllimport)  // 同上
#endif

using namespace std;


extern "C" CoreDLL_API bool supportsAVX();
//extern "C" CoreDLL_API void IterativeCombos(int n, int m, std::vector<std::vector<int>>& combinations);
//extern "C" CoreDLL_API void generateCombinations(int n, int m, std::vector<int>& current, std::vector<std::vector<int>>& combinations, int start=0);
extern "C" CoreDLL_API bool intersection_polygon(vector<cv::Point> c1, vector<cv::Point> c2, vector<vector<cv::Point>> &contoursintersection);
extern "C" CoreDLL_API bool intersection_polygond(vector<cv::Point2f> c1, vector<cv::Point2f> c2, vector<vector<cv::Point>> &contoursintersection);
extern "C" CoreDLL_API double CountMax(vector<double> vec);
extern "C" CoreDLL_API double CountMin(vector<double> vec);
extern "C" CoreDLL_API int FindMaxIndex_i(vector<int> Tuple);
extern "C" CoreDLL_API int FindMaxIndex_d(vector<double> Tuple);
extern "C" CoreDLL_API cv::RotatedRect byRectangleAffinedIns(InsRectangleAffine rectaffine);
extern "C" CoreDLL_API InsRectangleAffine byCVRotatedRect(cv::RotatedRect rectrotate);

//绘制函数
extern "C" CoreDLL_API void DrawCross(cv::Mat& inputMat, cv::Point2d p, double dAngle, double dSize, cv::Scalar color, int nThickness = 1);
extern "C" CoreDLL_API void DrawCrosses(cv::Mat& image, vector<cv::Point2d> centers, double dAngle, double dSize, cv::Scalar color, int nThickness = 1);
//
extern "C" CoreDLL_API bool DrawSegmentIns_gray(cv::Mat& Image, InsLineSegment line, int Gray);
extern "C" CoreDLL_API bool DrawSegmentIns_color(cv::Mat& Image, InsLineSegment line, cv::Scalar color);
//
extern "C" CoreDLL_API bool DrawLineIns_gray(cv::Mat& Image, InsLine line, int Gray);
extern "C" CoreDLL_API bool DrawLineIns_color(cv::Mat& Image, InsLine line, cv::Scalar color);
extern "C" CoreDLL_API bool DrawLineIns_color_thick(cv::Mat& Image, InsLine line, cv::Scalar color, int thickness);
extern "C" CoreDLL_API bool DrawCircleIns_gray(cv::Mat& Image, InsCircle circle, int gray);
extern "C" CoreDLL_API bool DrawCircleIns_color(cv::Mat& Image, InsCircle circle, cv::Scalar color);
extern "C" CoreDLL_API bool DrawEllipseIns_gray(cv::Mat& Image, InsEllipse ellipse, int Gray);
extern "C" CoreDLL_API bool DrawEllipseIns_color(cv::Mat& Image, InsEllipse ellipse, cv::Scalar color);
extern "C" CoreDLL_API void DrawRectangle_gray(cv::Mat& inputMat, cv::RotatedRect rRect, int color, int nThickness);

extern "C" CoreDLL_API void DrawRectangle_color(cv::Mat& inputMat, cv::RotatedRect rRect, cv::Scalar color, int nThickness);

//根据左上、右下、angle计算RotatedRect
extern "C" CoreDLL_API cv::RotatedRect getRotatedrect(cv::Point Plt, cv::Point Pbr, double angle);
extern "C" CoreDLL_API InsRectangleAffine getRectangleAffinedIns(cv::Point Plt, cv::Point Pbr, double angle);
extern "C" CoreDLL_API std::vector<cv::Point2f> points_RotatedRect(cv::RotatedRect rect);
extern "C" CoreDLL_API std::vector<cv::Point2f> points_RotatedRect_3(cv::RotatedRect rect);
extern "C" CoreDLL_API std::vector<cv::Point2f> points_InsRectangleAffine(InsRectangleAffine rect);


extern "C" CoreDLL_API  cv::Mat transMyImagetoMat(ccInsImage myimage);
extern "C" CoreDLL_API   ccInsImage transMattoMyImage(cv::Mat& matimage);


//
extern "C" CoreDLL_API  void GetSegmentPoints(std::vector<cv::Point>& linePixels, const cv::Point2f& start, const cv::Point2f& end);
extern "C" CoreDLL_API   void GetSegmentPoints_offset(std::vector<cv::Point>& linePixels, const cv::Point2f& start, const cv::Point2f& end, int offsetx, int offsety);
extern "C" CoreDLL_API   void ellipse2Poly_ins(cv::Point2d center, cv::Size2d axes, double angle, int arc_start, int arc_end, double delta, std::vector<cv::Point2f>& pts);
extern "C" CoreDLL_API   void GetSegmentPoints_offset_frontback(std::vector<cv::Point>& linePixels, std::vector<cv::Point>& linePixels_frontback, const cv::Point2f& start, const cv::Point2f& end, int offsetx, int offsety);
extern "C" CoreDLL_API   void GetSegmentPoints_offset_frontback_morepoints(std::vector<cv::Point>& linePixels, std::vector<cv::Point>& linePixels_frontback, const cv::Point2f& start, const cv::Point2f& end, int offsetx, int offsety);