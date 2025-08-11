#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//
using namespace std;


#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif

struct circularUnwrappingParams {
	double scalining_x;
	double scalining_y;
	int Interpolation_type;     //0:双线性、1：最近邻
};

class circularUnwrappingTool :public InsVision2DBase {
	////////////////////////////////////////////////////////////////////////////【1】平场矫正、计算图像均值
public:
	circularUnwrappingTool();
    //
	void setparameters(circularUnwrappingParams params);
	//
	bool Run_8grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection circular);
	bool Run_16grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection circular);
	bool Run_16range(cv::Mat& ImageInput, cv::Mat& ImageInputMask, cv::Mat& ImageResult, cv::Mat& ImageResultMask, InsEllipticalAnnulusSection circular);
	//
	bool circularUnwrappingToolRun_8grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection circular);
	bool circularUnwrappingToolRun_16grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection circular);
	bool circularUnwrappingToolRun_16range(cv::Mat& ImageInput, cv::Mat& ImageInputMask, cv::Mat& ImageResult, cv::Mat& ImageResultMask, InsEllipticalAnnulusSection circular);
	//
	bool ellipsearcUnwrappingToolRun_8grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection circular);
	bool ellipsearcUnwrappingToolRun_16grey(cv::Mat& ImageInput, cv::Mat& ImageResult, InsEllipticalAnnulusSection circular);
	bool ellipsearcUnwrappingToolRun_16range(cv::Mat& ImageInput, cv::Mat& ImageInputMask, cv::Mat& ImageResult, cv::Mat& ImageResultMask, InsEllipticalAnnulusSection circular);
private:
	double BilinearInterpolation_uchar(const cv::Mat& image, double x, double y);
	double BilinearInterpolation_ushort(const cv::Mat& image, double x, double y);
private:
	double m_dscalining_x;
	double m_dscalining_y;
	int m_iInterpolation_type;  //0:双线性、1：最近邻
private:
	double getRadiusAtAngle(double ellipseangle, double ellipseRadiusL, double ellipseRadiusS, double angle);
	double normalizeAngle_2PI(double angle);
	void MapPoint_(double x, double y, double& newx, double& newy, double TranslationX, double TranslationY, double Rotation);
	void getPointOnEllipse(InsEllipse ellipse, double theta, double& x, double& y);
	double ellipseArcLength(vector<cv::Point2f>& pointsonellipseArc, double a, double b, double angleStart, double angleSpan, double ellipseRotation, int numSegments = 1000);
	double ellipseArcLength(double a, double b, double angleStart, double angleSpan, double ellipseRotation, int numSegments = 1000);
	void GetSegmentPoints(std::vector<cv::Point>& linePixels, const cv::Point2f& start, const cv::Point2f& end);
	vector<cv::Point> ellipseArcLength_pixels(double a, double b, double angleStart, double angleSpan, double ellipseRotation, int numSegments = 1000);

};
