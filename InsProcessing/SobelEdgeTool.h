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

static const float atan2_p1 = 0.9997878412794807f;
static const float atan2_p3 = -0.3258083974640975f;
static const float atan2_p5 = 0.1555786518463281f;
static const float atan2_p7 = -0.04432655554792128f;

#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif


struct ParamNamesSobel {
	//1.Sobel处理
	double Amplitudescaling_Sobel;

	//2.全像素峰值
	double FullPixelThreshold_Sobel;

	//3.滞后阈值
	double HysteresisThresholdLow_Sobel;
	double HysteresisThresholdHigh_Sobel;
	int HysteresisEdgeGrayval_Sobel;
	int HysteresisNonEdgeGrayval_Sobel;

	//4.Sobel后处理
	int AftertreatmentType_Sobel;               //<0:全像素峰值  ==0:无后续处理  >0：滞后阈值

};



class SobelEdgeTool:public InsVision2DBase {
public:
	bool IfAVXsurpport = 0;
public:
	SobelEdgeTool();
	SobelEdgeTool(ParamNamesSobel param);
	bool SetParameters(ParamNamesSobel param);
	__m128i movesobel = _mm_setr_epi8(0, 4, 8, 12, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
public:
	bool RunSobel(cv::Mat& EdgeMagnitudeImage, cv::Mat& EdgeAngleImage);
	bool RunAfterSobel(const cv::Mat& EdgeMagnitudeImage, cv::Mat& FinalMagnitudeImage);
private:
	//
	void Sobelfilter(cv::Mat &src, cv::Mat& result, int  flag);
	void Sobelfilter(cv::Mat &src, cv::Mat& mask, cv::Mat& result);
	void Sobelfilter_angle(cv::Mat &imageinput, cv::Mat& result, cv::Mat& resultangle);
	//
	void Sobelfilter_angle_AVX(cv::Mat &imageinput, cv::Mat& result, cv::Mat& resultangle);
	void Sobelfilter_angle_SSE(cv::Mat &imageinput, cv::Mat& result, cv::Mat& resultangle);
	//
	bool IfEightNeighbor(int x, int y);
	bool intersection(cv::Mat &input, cv::Mat &mask, cv::Mat &result);
	bool intersection(cv::Mat &input, cv::Mat &mask);
private:
	void ThresholdTraverve_128(const cv::Mat& ImageInput, cv::Mat& ImageThresh,
		int ThreshLow);
	cv::Point RT = cv::Point(1, -1);
	cv::Point R = cv::Point(1, 0);
	cv::Point RB = cv::Point(1, 1);
	cv::Point B = cv::Point(0, 1);
	cv::Point LB = cv::Point(-1, 1);
	cv::Point L = cv::Point(-1, 0);
	cv::Point LT = cv::Point(-1, -1);
	cv::Point T = cv::Point(0, -1);
	vector<cv::Point> Neighbers8 = { RT,R,RB,B,LB,L,LT,T };
private:
	__m128 _mm_atan_f32_return(const __m128 &y, const __m128 & x);
	__m128 m128P1 = _mm_set1_ps(atan2_p1);
	__m128 m128P3 = _mm_set1_ps(atan2_p3);
	__m128 m128P5 = _mm_set1_ps(atan2_p5);
	__m128 m128P7 = _mm_set1_ps(atan2_p7);
	__m128 m128SignMask = _mm_set1_ps(-0.0f);
	__m128 m128SignMask1 = _mm_set1_ps(-2);
	__m128 m128SignMinus1 = _mm_set1_ps(-1);
	__m128 m128Epsilon = _mm_set1_ps((float)DBL_EPSILON);
	__m128 m128PI4 = _mm_set1_ps((float)(-PI / 4));
	__m128 m128Zero = _mm_set1_ps(0.0f);
	__m128 m128One = _mm_set1_ps(1.0f);
	__m128 m128Futwo = _mm_set1_ps(-2.f);
	__m128 m128PI = _mm_set1_ps(PI);
	__m128 m128Step = _mm_set1_ps(255.f / (PI * 2));
	//




public:
	cv::Mat ImageInput;
	//cv::Mat EdgeMagnitudeImage;    //ImageResult
	//cv::Mat FinalMagnitudeImage;      //ImageResultSobel
	//cv::Mat EdgeAngleImage;

private:
	cv::Mat element = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3,3));
private:
	//【1】Sobel处理参数
	double m_dAmplitudescaling;
	//【2】Sobel后处理参数
	//0.后处理模式
	int m_iAftertreatmentType;
	//1.全像素峰值
	double m_dFullPixelThreshold;
	//2.滞后阈值
	double m_dHysteresisThresholdLow;
	double m_dHysteresisThresholdHigh;
	int m_dHysteresisEdgeGrayval;
	int m_dHysteresisNonEdgeGrayval;
};



double CountMax2(vector<double> vec);
bool IfMatHaveElement(const cv::Mat&image, int element);
bool  If3Neighbor(uchar* ptr, int i);
bool IM_SobelTable(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride);
bool IM_SobelTable_Gray(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride);
bool IM_SobelTable_Gray_sqrt_SSE(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride);
bool IM_SobelTable_Gray_abs_SSE(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride);
bool IM_SobelTable_Gray_abs_AVX(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride);
bool IM_SobelTable_Gray_abs_SSE(unsigned char *Src, unsigned char *Dest_x, unsigned char *Dest_y, int Width, int Height, int Stride);
//
bool IM_SobelTable_Gray_abs_SSE(unsigned char *Src, float *Dest_x, float *Dest_y, int Width, int Height, int Stride);
bool IM_SobelTable_Gray_abs_SSE(unsigned char *Src, short int *Dest_x, short int *Dest_y, int Width, int Height, int Stride);
//
static inline float atan_f32(float y, float x)
{
	float ax = std::abs(x), ay = std::abs(y);
	float a, c, c2;
	if (ax >= ay)
	{
		c = ay / (ax + (float)DBL_EPSILON);
		c2 = c * c;
		a = (((atan2_p7*c2 + atan2_p5)*c2 + atan2_p3)*c2 + atan2_p1)*c;
	}
	else
	{
		c = ax / (ay + (float)DBL_EPSILON);
		c2 = c * c;
		a = PI*2 - (((atan2_p7*c2 + atan2_p5)*c2 + atan2_p3)*c2 + atan2_p1)*c;
	}
	if (x < 0)
		a = PI - a;
	if (y < 0)
		a = -a;
	return a;
}

static inline void _mm_atan_f32(const __m128 &y, const __m128 & x, unsigned char *dataDst)
{
	__m128 m128P1 = _mm_set1_ps(atan2_p1);
	__m128 m128P3 = _mm_set1_ps(atan2_p3);
	__m128 m128P5 = _mm_set1_ps(atan2_p5);
	__m128 m128P7 = _mm_set1_ps(atan2_p7);
	__m128 m128SignMask = _mm_set1_ps(-0.0f);
	__m128 m128SignMask1 = _mm_set1_ps(-2);
	__m128 m128SignMinus1 = _mm_set1_ps(-1);
	__m128 m128Epsilon = _mm_set1_ps((float)DBL_EPSILON);
	__m128 m128PI4 = _mm_set1_ps((float)(-PI / 4));
	__m128 m128Zero = _mm_set1_ps(0.0f);
	__m128 m128One = _mm_set1_ps(1.0f);

	// 求绝对值
	__m128 m128AbsX = _mm_andnot_ps(m128SignMask, x);
	__m128 m128AbsY = _mm_andnot_ps(m128SignMask, y);

	// 求最大最小值
	__m128 m128MaxXY = _mm_max_ps(m128AbsX, m128AbsY);
	__m128 m128MinXY = _mm_min_ps(m128AbsX, m128AbsY);

	// 计算C C^2 以及 a
	__m128 m128C = _mm_div_ps(m128MinXY, _mm_add_ps(m128MaxXY, m128Epsilon));
	__m128 m128C2 = _mm_mul_ps(m128C, m128C);
	__m128 m128A;
	m128A = _mm_add_ps(_mm_mul_ps(m128P7, m128C2), m128P5);
	m128A = _mm_add_ps(_mm_mul_ps(m128A, m128C2), m128P3);
	m128A = _mm_add_ps(_mm_mul_ps(m128A, m128C2), m128P1);
	m128A = _mm_mul_ps(m128A, m128C);

	// 代替if(ax >= ay)
	__m128 m128LessThan1 = _mm_and_ps(_mm_cmplt_ps(m128AbsX, m128AbsY), m128SignMask1);
	__m128 m128LessThan2 = _mm_add_ps(m128LessThan1, m128One);
	m128A = _mm_add_ps(_mm_mul_ps(m128LessThan1, m128PI4), _mm_mul_ps(m128LessThan2, m128A));

	// 代替 if(x < 0) 以及 if(y < 0)
	__m128 m128XLessThan01 = _mm_and_ps(_mm_cmplt_ps(x, m128Zero), m128One);
	__m128 m128XLessThan0 = _mm_and_ps(_mm_cmplt_ps(x, m128Zero), _mm_set1_ps(-2.f));
	__m128 m128YLessThan0 = _mm_and_ps(_mm_cmplt_ps(y, m128Zero), _mm_set1_ps(-2.f));
	m128XLessThan0 = _mm_add_ps(m128XLessThan0, m128One);
	m128YLessThan0 = _mm_add_ps(m128YLessThan0, m128One);
	m128A = _mm_add_ps(_mm_mul_ps(m128XLessThan01, _mm_set1_ps(PI)), _mm_mul_ps(m128XLessThan0, m128A));
	m128A = _mm_mul_ps(m128YLessThan0, m128A);
	m128A = _mm_add_ps(m128A, _mm_set1_ps(PI));
	m128A = _mm_mul_ps(m128A, _mm_set1_ps(255.f / (PI*2)));

	__m128i m128iA = _mm_packus_epi32(_mm_cvtps_epi32(m128A), _mm_setzero_si128());
	m128iA = _mm_packus_epi16(m128iA, _mm_setzero_si128());

	_mm_storeu_si32(dataDst, m128iA);
}





