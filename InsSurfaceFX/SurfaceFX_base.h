#pragma once
//
#include <cmath>
#include <ctime>
#include <iostream>
#include <vector>
#include<opencv2/opencv.hpp>
#include <opencv2\highgui\highgui.hpp>  
#include "stdlib.h"
#include <memory.h>
#include <intrin.h>  
//
#include <Eigen/Dense>
#include <Eigen/Core>
#include <Eigen/SVD>
#include <Eigen/Cholesky>
#include <Eigen/IterativeLinearSolvers>
#include <Eigen/Sparse>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//

using namespace std;



#define IM_Max(a, b) (((a) > (b)) ? (a): (b))
#define IM_Min(a, b) (((a) > (b)) ? (b): (a))

enum INS_SurfaceFX_ENABLED_FLAG
{
	ALLIMAGES_ENABLED = -1,
	NONEIMAGES_ENABLED = 0,
	ALBEDO_ENABLED = 1,
	DERIVATE_ENABLED = 2,
	DERIVATEABS_ENABLED = 4,
	HEIGHTMAP_ENABLED = 8,
	NORMALX_ENABLED = 16,
	NORMALY_ENABLED = 32,
	NORMALZ_ENABLED = 64,
	NORMALMIX_ENABLED = 128
};


struct ParametersSurfaceFx {
	int InputImageNums;
	int InputImageWidth;
	int InputImageHeight;
	int InputImageStride;
	//
	int Flag = ALLIMAGES_ENABLED;
	//
	int DerivateComponent = 1;
	int SmoothKernalSize = 1;
	//
	int MaxIteration = 10;
	//
	int BaseGrayval_albedo = 0;
	double EmphasizeCoeff_albedo = 1.0;
	int BaseGrayval_derivate = 0;
	double EmphasizeCoeff_derivate = 1.0;
	int BaseGrayval_derivateabs = 0;
	double EmphasizeCoeff_derivateabs = 1.0;
	int BaseGrayval_normalx = 0;
	double EmphasizeCoeff_normalx = 1.0;
	int BaseGrayval_normaly = 0;
	double EmphasizeCoeff_normaly = 1.0;
	int BaseGrayval_normalz = 0;
	double EmphasizeCoeff_normalz = 1.0;
	int BaseGrayval_normalmix = 0;
	double EmphasizeCoeff_normalmix = 1.0;
	int BaseGrayval_heightmap = 0;
	double EmphasizeCoeff_heightmap = 1.0;
};




class  SurfaceFX_Base:public InsVision2DBase {
public:
	int IM_Derivate_Vector_Field(float* NormalX, float* NormalY, float*GradientX, float*GradientY);
	bool IM_GetHeightmap(float* NormalX, float* NormalY, float*&HeightMap);
public:
	void initialization();
	void release();
	bool build_images(ccInsImage img);
public:
	int IM_Vector2_To_Image(const cv::Mat& GradientX, const cv::Mat& GradientY, cv::Mat& ImageResult);
public:
	int   IM_Normalize_cpu(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff);
	int   IM_Normalize_abs_linescan_shape_cpu(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff);
	bool  IM_Normalize_16_cpu(float* ImageInput, unsigned short* ImageOutput);
	int   IM_Normalize_base_cpu(float * ImageInput, unsigned char* ImageOutput, double emphsizecoeff, int basegrayval);
	int   IM_Normalize_base_abs_cpu(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff, int basegrayval);
	//
	int IM_Normalize_cpu_simple(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff, int basegrayval);
	int IM_Normalize_base_abs_cpu_simple(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff, int basegrayval);
	bool IM_Normalize_16_cpu_simple(float*ImageInput, unsigned short* ImageOutput, double emphsizecoeff, int basegrayval);
	int IM_Add_simple(unsigned char* ImageInput1, unsigned char* ImageInput2, unsigned char* ImageOutput, int basegrayval);
public:
	void  GetSigmaFromKernalSize_Gauss(int KernalSize, double& Sigma);
	int   IM_GaussBlurF_cpu(float *Src, float *Dest, int Width, int Height, int Stride, float Radius);
	int   IM_GaussBlurUC_cpu(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, float Radius);
public:
	void  IM_GetMinMaxValue(float *Src, int Width, int Height, int Stride, float &Min, float &Max);
	inline unsigned char IM_ClampFHtoByte(float Value);
	inline int IM_ClampI(int Value, int Min, int Max);
	inline __m128  _mm_divz_ps(__m128 a, __m128 b);
	inline unsigned char IM_ClampToByte(int Value);
	inline float _mm_extract_pf(__m128 a, int Index);
	int IM_InvMatrix3X3(float *A, float *InvA);
	bool  IM_InvMatrix3X3(vector<float> A, vector<float>& InvA);
	bool  IM_InvMatrix3X3(vector < vector<float>> A, vector < vector<float>>& InvA);
	void IM_GetMinMaxValue(float *Src, int Length, float &Min, float &Max);
public:
	float Sigma = 1.0;
	//
	int IfOutAlbedo = 1;
	int IfOutDerivate = 1;
	int IfOutDerivateAbs = 1;
	int IfOutHeightMap = 0;
	int IfOutNormalX = 1;
	int IfOutNormalY = 1;
	int IfOutNormalZ = 1;
	int IfOutNormalMix = 1;
	//
	int DerivateComponent;
	int SmoothKernalSize;
	int MaxIteration;
	//
	int BaseGrayval_albedo = 0;
	double EmphasizeCoeff_albedo = 1.0;
	int BaseGrayval_derivate = 0;
	double EmphasizeCoeff_derivate = 1.0;
	int BaseGrayval_derivateabs = 0;
	double EmphasizeCoeff_derivateabs = 1.0;
	int BaseGrayval_normalx = 0;
	double EmphasizeCoeff_normalx = 1.0;
	int BaseGrayval_normaly = 0;
	double EmphasizeCoeff_normaly = 1.0;
	int BaseGrayval_normalz = 0;
	double EmphasizeCoeff_normalz = 1.0;
	int BaseGrayval_normalmix = 0;
	double EmphasizeCoeff_normalmix = 1.0;
	int BaseGrayval_heightmap = 0;
	double EmphasizeCoeff_heightmap = 1.0;
public:
	size_t image_height;
	size_t image_width;
	size_t image_stride;
	size_t image_length;
	size_t image_size;
	size_t currentimageindex = 0;
	//CPU测试代码
	uint8_t* cpuinput_images;
	//
	float*  intermediate_result_float_0;   //albedo/normalx/normaly/normalz/Imagedivergence_/(新增)HeightMap
	float*  intermediate_result_float_1;
	float*  intermediate_result_float_2;
	float*  intermediate_result_float_3;
	float*  intermediate_result_float_4;
	float*  intermediate_result_float_5;
	float*  intermediate_result_float_6;
	float*  intermediate_result_float_7;
	float*  intermediate_result_float_8;
	float*  intermediate_result_float_9;
	//
	uint8_t*  intermediate_result_uchar_0;   //Albedomap/NormalXmap/NormalYmap/NormalZmap/Derivatemap0/Derivatemap/DerivatemapAbs0/DerivatemapAbs
	uint8_t*  intermediate_result_uchar_1;
	uint8_t*  intermediate_result_uchar_2;
	uint8_t*  intermediate_result_uchar_3;
	uint8_t*  intermediate_result_uchar_4;
	uint8_t*  intermediate_result_uchar_5;
	uint8_t*  intermediate_result_uchar_6;
	uint8_t*  intermediate_result_uchar_7;
	uint8_t*  intermediate_result_uchar_8;
	uint8_t*  intermediate_result_uchar_9;
	
	uint16_t*  intermediate_result_ushort;   //(新增)HeightMap

};
