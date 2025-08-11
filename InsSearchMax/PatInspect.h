#pragma once
#include<opencv2/opencv.hpp>
#include "opencv2/core/hal/hal.hpp"
#include "opencv2/core.hpp"
#include<iostream>
#include<math.h>
#include <time.h>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//
#include <Eigen/Dense>
#include <Eigen/Core>

using namespace std;
using namespace Eigen;


struct ParamNamesPatInspect_Train {
	//单个图像模式参数
	int SobelScale_Train = 1;
	int SobelOffset_Train = 0;
	//多个图像模式参数
	int ThresholdScale_Train = 1;
	int ThresholdOffset_Train = 0;
	//通用参数
	int Interpolation_type_Train = 0;        //0:compatibility   1:bilinear
};

struct ParamNamesPatInspect_Run {
	int NormalizeType_Run = 0;                 //0:Identity  1:Histogram Equalization 2:Match Tails 3:Mean and Standard Deviation 4:Robust Line Fit 5:Local Correction 6:LocalCorrectionEnhanced 
	int tailpercentlow_MatchTails_Run = 10;
	int tailpercenthigh_MatchTails_Run = 10;
	int kernalheight_LocalCorrection_Run = 101;
	int kernalwidth_LocalCorrection_Run = 101;
	//
	int IfCount_DifferenceImageAbsolute_Run = 0;
	int IfCount_DifferenceImageBrighter_Run = 0;
	int IfCount_DifferenceImageDarker_Run = 0;
	int IfCount_DifferenceImageRawAbsolute_Run = 0;
	int IfCount_DifferenceImageRawBrighter_Run = 0;
	int IfCount_DifferenceImageRawDarker_Run = 0;
};

struct PosePatInspect {
	double scaling_pose;
	double aspect_pose;
	double rotation_pose;
	double skew_pose;
	double translationX_pose;
	double translationY_pose;
};


class PatInspect :public InsVision2DBase {
public:
	PatInspect();
	//
	void SetParameter_Train(ParamNamesPatInspect_Train params);
	void SetParameter_Run(ParamNamesPatInspect_Run params);
public:
	bool TrainNewPattern(cv::Mat& ImageTrain, cv::Mat& ImageMask,  ccInsAffinedRect ROI, int ROIMode);
	bool TrainAddPattern(cv::Mat& ImageTrain, PosePatInspect pose, int DoneNums, ccInsAffinedRect ROI, int ROIMode);
	//
	void ClearPattern();
	//
	bool RunMatch(cv::Mat& ImageRun, PosePatInspect pose, ccInsAffinedRect ROI, int ROIMode);                    //
public:
	cv::Rect TrainROI;
	cv::Mat Mat_TrainROI;
	//
	cv::Mat TrainImage_0;
	cv::Mat TrainMaskImage_0;                 //掩膜图像
	//
	cv::Mat TrainedPatternImage;
	cv::Mat TrainedThresholdImage;          //标准差/sobel+(Ax+b)
	//
	cv::Mat MatchImage;
	cv::Mat MatchImageNormalized;
	cv::Mat MatchImage_mask;                //用于标记结果里相对TrainedPatternImage出界的像素
	cv::Mat DifferenceImageAbsolute;
	cv::Mat DifferenceImageBrighter;
	cv::Mat DifferenceImageDarker;
	cv::Mat DifferenceImageRawAbsolute;
	cv::Mat DifferenceImageRawBrighter;
	cv::Mat DifferenceImageRawDarker;
public:
	////////////////////////////////////////////////////训练参数
	//单个图像模式参数
	int SobelScale = 1;
	int SobelOffset = 0;
	//多个图像模式参数
	int ThresholdScale = 1;
	int ThresholdOffset = 0;
	//通用参数
	int Interpolation_type = 0;        //0:compatibility   1:bilinear
	////////////////////////////////////////////////////匹配参数
	int NormalizeType = 0;                 //0:Identity  1:Histogram Equalization 2:Match Tails 3:Mean and Standard Deviation 4:Robust Line Fit 5:Local Correction 6:LocalCorrectionEnhanced 
	int tailpercentlow_MatchTails = 10;
	int tailpercenthigh_MatchTails = 10;
	int kernalheight_LocalCorrection = 101;
	int kernalwidth_LocalCorrection = 101;
	//
	int IfCount_DifferenceImageAbsolute = 0;
	int IfCount_DifferenceImageBrighter = 0;
	int IfCount_DifferenceImageDarker = 0;
	int IfCount_DifferenceImageRawAbsolute = 0;
	int IfCount_DifferenceImageRawBrighter = 0;
	int IfCount_DifferenceImageRawDarker = 0;

private:
	//sobel相关
	__m128i zero = _mm_setzero_si128();
	__m128 twof = _mm_set1_ps(2.0f);
	__m128 onehalf = _mm_set1_ps(1.5f);
	__m128 zerof = _mm_setzero_ps();
	__m128i fuone = _mm_set1_epi8(-1);
	__m128i one = _mm_set1_epi8(1);
	__m128i ones_ = _mm_set1_epi8(1);
	__m128i Invones_ = _mm_set1_epi8(-1);
	__m128i Inv254_ = _mm_set1_epi16(2 | (-2 << 8));
	__m128 zeros_ = _mm_setzero_ps();
	__m128i tocompare = _mm_set_epi8(0, 0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1);
	bool is_first_8bytes_all_ones_(__m128i value);
	bool IM_SobelTable_Gray_sqrt_SSE(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride);
	bool IM_SobelTable_Gray_sqrt_SSE(unsigned char *Src, unsigned char *Mask, unsigned char *Dest, int Width, int Height, int Stride);
private:
	void MapPoint__(float x, float y, float& newx, float& newy, double TranslationX, double TranslationY, double Rotation);
	void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy,
		double matrixtransform00, double matrixtransform01, double matrixtransform10, double matrixtransform11,
		double translationX, double translationY);
	vector<cv::Point2f>  ComputeVertices(const ccInsAffinedRect& rect);
	bool AffineTransform_SSE(const cv::Mat& imageInput, cv::Mat& imageResult, cv::Mat& imageResultMask, ccInsAffinedRect ROI, float ScalingX, float ScalingY,
		int IfROI, int IfCreateOutputMask, int ClipMode, int ClipFillValue);
	ccInsAffinedRect ComputeAffinedRectFromQuad(const cv::Point2d& p0, const cv::Point2d& p1, const cv::Point2d& p2, const cv::Point2d& p3);
	//
	__m128 abs_m128(__m128 x);
	__m128 all1 = _mm_set_ps1(1);
	__m128 halfones = _mm_set1_ps(0.5);
	__m128 fuones = _mm_set1_ps(-1.0f);
	__m128 highBitsMask = _mm_set1_ps(1.0f);
	__m128 onehalfones = _mm_set1_ps(1.5);
private:
	void  MapRectangleAffine(InsRectangleAffine inputrectangleAffine, InsRectangleAffine& outputRectangleAffine,
		double scaling_pose, double aspect_pose, double rotation_pose, double skew_pose, double translationX_pose, double translationY_pose);
};