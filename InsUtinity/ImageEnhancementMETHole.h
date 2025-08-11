#pragma once
#include <stdlib.h>
#include <memory.h>
#include <math.h>
#include<opencv2/opencv.hpp>
#include <iostream>
#include<numeric>
#include <vector>
#include <Windows.h>
#include <mutex>
#include <vector>

#define IM_STATUS_OK				0						//	处理成功
#define IM_STATUS_INVALIDPARAMETER	1						//	参数不在有效范围内或者不合理
#define IM_STATUS_OUTOFMEMORY		2						//	内存溢出
#define IM_STATUS_NULLREFRENCE		3						//	空值引用
#define IM_STATUS_NOTIMPLEMENTED	4						//	尚未实现
#define IM_STATUS_NOTSUPPORTED		5						//	不支持的参数
#define IM_STATUS_UNKNOWNERROR		6						//	未知错误
#define IM_Max(a, b) (((a) > (b)) ? (a): (b))				//	求a和b的最大值
#define IM_Min(a, b) (((a) > (b)) ? (b): (a))				//	求a和b的最小值
#define WIDTHBYTES(bytes) (((bytes * 8) + 31) / 32 * 4)		//	由一行像素理论字节数计算四字节对齐后的最小字节数，比如bytes等于9，则返回12。

struct BGR_F
{
	float	Blue;
	float	Green;
	float	Red;
};


#ifdef INSUTINITY_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif

class DLL_API ImageEnhancementMETHole {
public:
	/// 基于顶帽变换和底帽变换的图像增强算法，适用于对比度非常差的图像，即直方图非常集中的图。
	int IM_EnhanceContrastBasedonTopBotHat_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius, bool Smooth);
	/// 基于局部极值的图像对比度增强。
	int IM_EnhanceBasedOnErodeAndDilate_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int ErodeRadius, int ErodeAmount, int DilateRadius, int DialteAmount);


	//
	int  IM_EnhanceContrastBasedonTopBotHat_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius, bool Smooth);
	int  IM_EnhanceBasedOnErodeAndDilate_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int ErodeRadius, int ErodeAmount, int DilateRadius, int DialteAmount);

private:
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////基础数学处理
	int IM_GetTilePos(int Length, int Pos);
	int IM_GetMirrorPos(int Length, int Pos);						
	void IM_FillLeftAndRight_MirrorF_PureC(float* Array, int Length, int Radius);
	void IM_FillLeftAndRight_BGR_MirrorF_PureC(float* Array, int Length, int Radius);
	float IM_SumofArrayF_PureC(float* Array, int Length);
	BGR_F IM_SumofArray_BGR_PureC(BGR_F* Array, int Length);
	//
	void IM_FillLeftAndRight_MirrorF_PureC_v(std::vector<float>& Array, int Length, int Radius);
	void IM_FillLeftAndRight_BGR_MirrorF_PureC_v(std::vector<float>& Array, int Length, int Radius);
	float IM_SumofArrayF_PureC_v(std::vector<float> Array, int Length);
	BGR_F IM_SumofArray_BGR_PureC_v(std::vector<BGR_F> Array, int Length);
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////辅助函数
private:
	int IM_SubtractImage_PureC(unsigned char* Src1, unsigned char* Src2, unsigned char* Dest, int Width, int Height, int Stride);
	int IM_AddImage_PureC(unsigned char* Src1, unsigned char* Src2, unsigned char* Dest, int Width, int Height, int Stride);
	//
	int IM_SubtractImage_PureC_mat(cv::Mat Src1, cv::Mat Src2, cv::Mat Dest, int Width, int Height, int Stride);
	int IM_AddImage_PureC_mat(cv::Mat Src1, cv::Mat Src2, cv::Mat Dest, int Width, int Height, int Stride);



	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////图像反色
private:
	int IM_Invert_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride);
	//
	int IM_Invert_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride);
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////导向滤波
public:
	int IM_BoxBlurI_PureC_F(float* Src, float* Dest, int Width, int Height, int Stride, int Radius);
	int IM_BoxBlurF_PureC_F(float* Src, float* Dest, int Width, int Height, int Stride, float Radius);
	/// 将图像缩小到（最近邻插值）指定大小后，并将数据直接转换为浮点数，这样做可以避免导向时分配临时的浮点数组，节省内存。
	int IM_NearestNeighborZoomOut8U2F(unsigned char* Src, float* Dest, int SrcW, int SrcH, int DstW, int DstH, int StrideS);
	/// 依据下采样的计算结果MeanA、MeanB以及导向图，同时进行了MeanA和MeanB的放大，共享一些中间的数据，加快速度上采样（放大）输出最后的导向滤波结果。
	int IM_GF_BilinearZoomInAndCombineF8U_PureC(unsigned char* Guide, float* MeanA, float* MeanB, unsigned char* Dest, int SmallW, int SmallH, int Width, int Height, int Stride);
	/// 字节版本的快速引导滤波去噪算法，支持In-Place操作。
	int IM_GuidedFilter_PureC(unsigned char* Src, unsigned char* Guide, unsigned char* Dest, int Width, int Height, int Stride, int Radius, int Ratio, float eps);
	//
	int IM_BoxBlurI_PureC_F_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius);
	int IM_BoxBlurF_PureC_F_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, float Radius);
	int IM_NearestNeighborZoomOut8U2F_mat(cv::Mat Src, cv::Mat Dest, int SrcW, int SrcH, int DstW, int DstH, int StrideS);
	int IM_GF_BilinearZoomInAndCombineF8U_PureC_mat(cv::Mat  Guide, cv::Mat MeanA, cv::Mat  MeanB, cv::Mat  Dest, int SmallW, int SmallH, int Width, int Height, int Stride);
	int IM_GuidedFilter_PureC_mat(cv::Mat  Src, cv::Mat Guide, cv::Mat  Dest, int Width, int Height, int Stride, int Radius, int Ratio, float eps);
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////最小值最大值
public:
	int IM_Vert_MinFilter_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius);
	int IM_Hori_MinFilter_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius);
	/// 图像的最小值滤波（类似于CV的erode函数）
	int IM_MinFilter_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius);
	/// 图像的最大值滤波（类似于CV的dilate函数）
	int IM_MaxFilter_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius);
	//
	int IM_Vert_MinFilter_PureC_mat(cv::Mat  Src, cv::Mat   Dest, int Width, int Height, int Stride, int Radius);
	int IM_Hori_MinFilter_PureC_mat(cv::Mat  Src, cv::Mat   Dest, int Width, int Height, int Stride, int Radius);
	int IM_MinFilter_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius);
	int IM_MaxFilter_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius);


	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////开闭操作
public:
	int IM_Open_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius);
	int IM_Close_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius);
	//
	int IM_Open_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius);
	int IM_Close_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius);

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////积分图
public:
	int IM_GetDiffPowerIntegralImage_PureC(unsigned char* Src1, unsigned char* Src2, float* Integral, int Width, int Height, int Stride);
	int IM_BlockEuclidDistFilter_PureC(unsigned char* Src1, unsigned char* Src2, unsigned char* Dest, int Width, int Height, int Stride, int Radius);
	//
	int IM_GetDiffPowerIntegralImage_PureC_mat(cv::Mat Src1, cv::Mat Src2, cv::Mat Integral, int Width, int Height, int Stride);
	int IM_BlockEuclidDistFilter_PureC_mat(cv::Mat  Src1, cv::Mat  Src2, cv::Mat  Dest, int Width, int Height, int Stride, int Radius);

};