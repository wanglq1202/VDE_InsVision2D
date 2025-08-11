#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include<numeric>
#include <vector>
//
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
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



struct ParamNamesAffineTransform {
	double ScalingX_AffineTransform;
	double ScalingY_AffineTransform;
	int SamplingMode_AffineTransform;       //2:BilinearInterpolation  3:HighPrecision  4:BilinearAccurate
	//
	int ClipMode_AffineTransform;           //2.Error   1:Fill    0:Zeroes
	int ClipFillValue_AffineTransform;
	int ClipFillPlane0Value_AffineTransform;
	int ClipFillPlane1Value_AffineTransform;
	int ClipFillPlane2Value_AffineTransform;
	//
	int IfCreateOutputMask_AffineTransform;
};




class InsAffineTransformTool :protected InsVision2DBase {
public:
	bool IfAVXsurpport = 0;
public:
	InsAffineTransformTool();
	void SetParameters(ParamNamesAffineTransform params);
	bool Run(const cv::Mat& imageInput, cv::Mat& imageResult, cv::Mat& imageResultMask, ccInsAffinedRect ROI, int IfROI);
private:
	bool Run_AVX(const cv::Mat& imageInput, cv::Mat& imageResult, cv::Mat& imageResultMask, ccInsAffinedRect ROI, int IfROI);
	bool Run_SSE(const cv::Mat& imageInput, cv::Mat& imageResult, cv::Mat& imageResultMask, ccInsAffinedRect ROI, int IfROI);
private:
	vector<cv::Point2f>  ComputeVertices1(const ccInsAffinedRect& rect);
	void MapPoint__(float x, float y, float& newx, float& newy, double TranslationX, double TranslationY, double Rotation);
	vector<cv::Point2f>  ComputeVertices(const ccInsAffinedRect& rect);
	void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy, Eigen::Matrix<double, 2, 2> matrixtransform, double translationX, double translationY);
	void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy,
		double matrixtransform00, double matrixtransform01, double matrixtransform10, double matrixtransform11,
		double translationX, double translationY);
	void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy, Eigen::Matrix<double, 2, 2> matrixtransform, Eigen::Matrix<double, 2, 1> transXY);

private:
	double ScalingX;
	double ScalingY;
	int SamplingMode;
	int ClipMode;
	int ClipFillValue;
	int ClipFillPlane0Value;
	int ClipFillPlane1Value;
	int ClipFillPlane2Value;
	int IfCreateOutputMask;
private:
	__m128 all1 = _mm_set_ps1(1);
	__m128 halfones = _mm_set1_ps(0.5);
	__m128 fuones = _mm_set1_ps(-1.0f);
	__m128 highBitsMask = _mm_set1_ps(1.0f);
	__m128 onehalfones = _mm_set1_ps(1.5);
	//
	
private:
	double time0, time1, time2, time3;
};



