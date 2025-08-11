#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
#include <numeric>

using namespace std;



//【1】加减常数
struct ParametersAddSubtractConstant {
	int ConstantValue;
	int ConstantPlane0Value;
	int ConstantPlane1Value;
	int ConstantPlane2Value;
	//
	int OverflowMode; //0:截断 1：溢出
	//
	int InputDepth;
	int OutputDepth;
};

class IPOneImageAddSubtractConstant :public InsVision2DBase {
public:
	int ConstantValue_AddSubtractConstant;
	int ConstantPlane0Value_AddSubtractConstant;
	int ConstantPlane1Value_AddSubtractConstant;
	int ConstantPlane2Value_AddSubtractConstant;
	int OverflowMode_AddSubtractConstant; //0:截断 1：溢出
	int OutputDepth_AddSubtractConstant; //0.8grey 1:16grey
	int InputDepth_AddSubtractConstant; //0.8grey 1:16grey
public:
	void SetParametersAddSubtractConstant(ParametersAddSubtractConstant params);
	bool RunIPOneImageAddSubtractConstant(cv::Mat& imageinput, cv::Mat& imageresult);
	__m128i lows = _mm_set1_epi16(0);
	__m128i highs = _mm_set1_epi16(255);
	__m128i move1 = _mm_setr_epi8(0, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1);
	__m128i move2 = _mm_setr_epi8(0, 2, 4, 6, 8, 10, 12, 14, -1, -1, -1, -1, -1, -1, -1, -1);
};



//【2】卷积3*3
struct ParametersConvolve3x3 {
	//vector<double> kernal;
	double* kernaldata;
	int KernelOriginl;   //0:NW 1:N 2:NE 3:W 4:C 5:E 6:SW 7:S 8:SE
	//
	int InputDepth;
};

class IPOneImageConvolve3x3 :public InsVision2DBase {
public:
	cv::Mat kernal_Convolve3x3;
	int KernelOriginl_Convolve3x3;   //0:NW 1:N 2:NE 3:W 4:C 5:E 6:SW 7:S 8:SE
	int InputDepth_Convolve3x3;
public:
	void SetParametersConvolve3x3(ParametersConvolve3x3 params);
	bool RunIPOneImageConvolve3x3(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【3】卷积n*m
struct ParametersConvolveNxM {
	//vector<double> kernal;
	double* kernaldata;
	int KernelHeight;
	int KernelWidth;
	int BoundaryMode;   //1:Clipped 2:Reflected
	//
	int InputDepth;
};

class IPOneImageConvolveNxM :public InsVision2DBase {
public:
	cv::Mat kernal_ConvolveNxM;
	int KernelHeight_ConvolveNxM;
	int KernelWidth_ConvolveNxM;
	int BoundaryMode_ConvolveNxM;   //1:Clipped 2:Reflected
	int InputDepth_ConvolveNxM;
public:
	void SetParametersConvolveNxM(ParametersConvolveNxM params);
	bool RunIPOneImageConvolveNxM(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【4】灰度均衡化
class IPOneImageEqualize :public InsVision2DBase {
public:
	bool RunIPOneImageEqualize(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【5】Expand
struct ParametersExpand {
	int ExpansionX;
	int ExpansionY;
	//
	int InputDepth;
};

class IPOneImageExpand :public InsVision2DBase {
public:
	int ExpansionX_Expand;
	int ExpansionY_Expand;
	int InputDepth_Expand;
public:
	void SetParametersExpand(ParametersExpand params);
	bool RunIPOneImageExpand(cv::Mat& imageinput, cv::Mat& imageresult);
	bool RunIPOneImageExpand_16range(cv::Mat& imageinput, cv::Mat& imageinputmask, cv::Mat& imageresult, cv::Mat& imageresultmask);
};




//【6】FlipRotate
struct ParametersFlipRotate {
	int OperationInPixelSpace;  //0:不操作 1：旋转90 2：旋转180 3：旋转270 4：水平翻转 5：翻转并旋转90 6：翻转并旋转180 7：翻转并旋转270
		//
	int InputDepth;
};

class IPOneImageFlipRotate :public InsVision2DBase {
public:
	int OperationInPixelSpace_FlipRotate;  //0:不操作 1：旋转90 2：旋转180 3：旋转270 4：水平翻转 5：翻转并旋转90 6：翻转并旋转180 7：翻转并旋转270
	int InputDepth_FlipRotate;
public:
	void SetParametersFlipRotate(ParametersFlipRotate params);
	bool RunIPOneImageFlipRotate(cv::Mat& imageinput, cv::Mat& imageresult);
};




//【7】高斯采样器
struct ParametersGaussSampler {
	int SampleX;
	int SampleY;
	int SmoothnessX;
	int SmoothnessY;
	int MagnitudeShift;           //-7到7
	//
	int InputDepth;
};

class IPOneImageGaussSampler :public InsVision2DBase {
public:
	int SampleX_GaussSampler;
	int SampleY_GaussSampler;
	int SmoothnessX_GaussSampler;
	int SmoothnessY_GaussSampler;
	int MagnitudeShift_GaussSampler;           //-7到7
	int InputDepth_GaussSampler;
public:
	void SetParametersGaussSampler(ParametersGaussSampler params);
	bool RunIPOneImageGaussSampler(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【8】灰度形态调整
struct ParametersGreyMorphology {
	//vector<vector<int>> structelement;
	int* structelementdata;
	int structmentnums;
	//
	int MorphologyOperation; //1:erode 2:dilate 3:open 4:close 5:dilateminuserode 6:closeminusoriginal 7:originalminusopen
	int OriginX;  //结构元素原点
	int OriginY;
	//
	int InputDepth;
};


class IPOneImageGreyMorphology :public InsVision2DBase {
public:
	vector<cv::Mat> structelement_GreyMorphology;
	int MorphologyOperation_GreyMorphology; //1:erode 2:dilate 3:open 4:close 5:dilateminuserode 6:closeminusoriginal 7:originalminusopen
	int OriginX_GreyMorphology;
	int OriginY_GreyMorphology;
	int InputDepth_GreyMorphology;
public:
	void SetParametersGreyMorphology(ParametersGreyMorphology params);
	bool RunIPOneImageGreyMorphology(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【9】灰度形态调整n*m
struct ParametersGreyMorphologyNxM {
	int* structelementdata;
	int* structelementmaskdata;
	//vector<int> structelementmask;
	int MorphologyOperation; //1:erode 2:dilate 3:open 4:close 5:dilateminuserode 6:closeminusoriginal 7:originalminusopen

	int KernelHeight;
	int KernelWidth;
	int KernelEnabled;
	//
	int InputDepth;
};


class IPOneImageGreyMorphologyNxM :public InsVision2DBase {
public:
	vector<int> structelement_GreyMorphologyNxM;
	vector<int> structelementmask_GreyMorphologyNxM;
	int MorphologyOperation_GreyMorphologyNxM; //1:erode 2:dilate 3:open 4:close 5:dilateminuserode 6:closeminusoriginal 7:originalminusopen
	int KernelHeight_GreyMorphologyNxM;
	int KernelWidth_GreyMorphologyNxM;
	int KernelEnabled_GreyMorphologyNxM;
	int InputDepth_GreyMorphologyNxM;
public:
	void SetParametersGreyMorphologyNxM(ParametersGreyMorphologyNxM params);
	bool RunIPOneImageGreyMorphologyNxM(cv::Mat& imageinput, cv::Mat& imageresult);
};




//【10】高通滤波器
struct ParametersHighPassFilter {
	int ProcessingMode;  //0:gauss 1:mean 2:median
	//
	int KernelHeight;
	int KernelWidth;
	//
	double SigmaX;
	double SigmaY;
	//
	int InputDepth;
};


class IPOneImageHighPassFilter :public InsVision2DBase {
public:
	int ProcessingMode_HighPassFilter;  //0:gauss 1:mean 2:median
	int KernelHeight_HighPassFilter;
	int KernelWidth_HighPassFilter;
	int InputDepth_HighPassFilter;
	double SigmaX_HighPassFilter;
	double SigmaY_HighPassFilter;
public:
	void SetParametersHighPassFilter(ParametersHighPassFilter params);
	bool RunIPOneImageHighPassFilter(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【11】中值3*3
struct ParametersMedian3x3 {
	int InputDepth;
};


class IPOneImageMedian3x3 :public InsVision2DBase {
public:
	int InputDepth_Median3x3;
public:
	void SetParametersMedian3x3(ParametersMedian3x3 params);
	bool RunIPOneImageMedian3x3(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【12】中值n*m
struct ParametersMedianNxM {
	//vector<int> kernal;
	int* kernaldata;
	//
	int KernelHeight;
	int KernelWidth;
	//
	int InputDepth;
};



class IPOneImageMedianNxM :public InsVision2DBase {
public:
	cv::Mat kernal_MedianNxM;
	int KernelHeight_MedianNxM;
	int KernelWidth_MedianNxM;
	int InputDepth_MedianNxM;
	//
	int flagallone = 0;
public:
	void SetParametersMedianNxM(ParametersMedianNxM params);
	bool RunIPOneImageMedianNxM(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【13】乘常数
struct ParametersMultiplyConstant {
	double ConstantValue;
	double ConstantPlane0Value;
	double ConstantPlane1Value;
	double ConstantPlane2Value;
	//
	int OverflowMode; //0:截断 1：溢出
	//
	int InputDepth;
	int OutputDepth;
};

class IPOneImageMultiplyConstant :public InsVision2DBase {

public:
	bool IfAVXsurpport = false;
	IPOneImageMultiplyConstant();
public:
	double ConstantValue_MultiplyConstant;
	double ConstantPlane0Value_MultiplyConstant;
	double ConstantPlane1Value_MultiplyConstant;
	double ConstantPlane2Value_MultiplyConstant;
	int OverflowMode_MultiplyConstant;//0:截断 1：溢出
	int OutputDepth_MultiplyConstant;   //0.8grey 1:16grey
	int InputDepth_MultiplyConstant; //0.8grey 1:16grey
private:
	__m128 halfones = _mm_set1_ps(0.4449);
	__m128 ones = _mm_set1_ps(1.0f);
	__m128 fuones = _mm_set1_ps(-1.0f);
	__m128 highBitsMask = _mm_set1_ps(1.0f);
	//
	__m128i lows = _mm_set1_epi32(0);
	__m128i highs = _mm_set1_epi32(255);
	__m128i move1_8 = _mm_setr_epi8(0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, 3, -1, -1, -1);
	__m128i move2_8 = _mm_setr_epi8(0, 4, 8, 12, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
public:
	void SetParametersMultiplyConstant(ParametersMultiplyConstant params);
	bool RunIPOneImageMultiplyConstant(cv::Mat& imageinput, cv::Mat& imageresult);
private:
	bool RunIPOneImageMultiplyConstant_AVX(cv::Mat& imageinput, cv::Mat& imageresult);
	bool RunIPOneImageMultiplyConstant_SSE(cv::Mat& imageinput, cv::Mat& imageresult);

};




//【14】丢失像素
struct ParametersMissingPixel {
	int ValueComputation;  //1.neighborminimum 2:neighbormaximun 3:neighborinterpolation 4:global
	int Direction;   //1:horizontal 2:vertical 3:both
	int GlobalValueMode;   //1:fixed 2:imageminimun 3:imagemaximun 4:imageaverage
	//
	int FixedGlobalValue;
	//
	int InputDepth;
};



class IPOneImageMissingPixel :public InsVision2DBase {
public:
	int ValueComputation_MissingPixel;  //1.neighborminimum 2:neighbormaximun 3:neighborinterpolation 4:global
	int Direction_MissingPixel;   //1:horizontal 2:vertical 3:both
	int GlobalValueMode_MissingPixel;   //1:fixed 2:imageminimun 3:imagemaximun 4:imageaverage
	int FixedGlobalValue_MissingPixel;
	int InputDepth_MissingPixel;
public:
	void SetParametersMissingPixel(ParametersMissingPixel params);
	bool RunIPOneImageMissingPixel(cv::Mat imageinput, cv::Mat& imagemask, cv::Mat& imageresultoutput, cv::Mat& imagemaskoutput);
};



//【15】Pixelmap
struct ParametersPixelMap {
	int* ValueX;
	int* ValueY;
	int ValueLength;

	int* Plane0ValueX;
	int* Plane0ValueY;
	int Plane0ValueLength;

	int* Plane1ValueX;
	int* Plane1ValueY;
	int Plane1ValueLength;

	int* Plane2ValueX;
	int* Plane2ValueY;
	int Plane2ValueLength;

	//vector<cv::Point>  Value;
	//vector<cv::Point>  Plane0Value;
	//vector<cv::Point>  Plane1Value;
	//vector<cv::Point>  Plane2Value;
};


class IPOneImagePixelMap :public InsVision2DBase {
public:
	vector<cv::Point>  Value_PixelMap;
	vector<cv::Point>  Plane0Value_PixelMap;
	vector<cv::Point>  Plane1Value_PixelMap;
	vector<cv::Point>  Plane2Value_PixelMap;
public:
	void SetParametersPixelMap(ParametersPixelMap params);
	bool IPOneImagePixelMap_CountMapGrey(vector<int>& map);
	bool IPOneImagePixelMap_CountMapColor(vector<int>& mapPlane0, vector<int>& mapPlane1, vector<int>& mapPlane2);
	bool RunIPOneImagePixelMap(cv::Mat& imageinput, cv::Mat& imageresult, vector<int>& map, vector<int>& mapPlane0, vector<int>& mapPlane1, vector<int>& mapPlane2);
private:
	bool IPOneImagePixelMap_Grey(cv::Mat& imageinput, cv::Mat& imageresult, vector<int>& map);
	bool IPOneImagePixelMap_Color(cv::Mat& imageinput, cv::Mat& imageresult, vector<int>& mapPlane0, vector<int>& mapPlane1, vector<int>& mapPlane2);
};



//【16】量化
struct ParametersQuantize {
	int levels; //0:2 1:4 2:8 3:16 4:32 5:64 6:128
	////
	int InputDepth;
};


class IPOneImageQuantize :public InsVision2DBase {
public:
	int levels_Quantize; //0:2 1:4 2:8 3:16 4:32 5:64 6:128
	int InputDepth_Quantize;
public:
	void SetParametersQuantize(ParametersQuantize params);
	bool RunIPOneImageQuantize(cv::Mat& imageinput, cv::Mat& imageresult);
};




//【17】采样卷积
struct ParametersSampleConvolve {
	double SampleX;
	double SampleY;
	int kernalX;
	int kernalY;
	double SigmaX;
	double SigmaY;
	//
	int SpatialAverage;
	int InputDepth;
};


class IPOneImageSampleConvolve :public InsVision2DBase {
public:
	double SampleX_SampleConvolve;
	double SampleY_SampleConvolve;
	int kernalX_SampleConvolve;
	int kernalY_SampleConvolve;
	double SigmaX_SampleConvolve;
	double SigmaY_SampleConvolve;
	int InputDepth_SampleConvolve;
public:
	bool GetKernalByKernalSize(int KernalSize, int*& Kernal, int& KernalLength);
	bool GetKernalBySigma(double Sigma, int*& Kernal, int& KernalLength);
	void SetParametersSampleConvolve(ParametersSampleConvolve params);
	bool RunIPOneImageSampleConvolve(cv::Mat& imageinput, cv::Mat& imageresult, int* KernalX, int KernalXLength, int* KernalY, int KernalYLength);
};



//【18】二次采样器
struct ParametersSubSampler {
	int SampleX;
	int SampleY;
	int SpatialAverage;
	//
	int InputDepth;
};


class IPOneImageSubSampler :public InsVision2DBase {
public:
	int SampleX_SubSampler;
	int SampleY_SubSampler;
	int SpatialAverage_SubSampler;
	int InputDepth_SubSampler;
	void SetParametersSubSampler(ParametersSubSampler params);
	bool RunIPOneImageSubSampler(cv::Mat& imageinput, cv::Mat& imageresult);
};








////////////////////////////////////////////////////////////////////////////////////////////////////////【Ins独有算子】

//【1】图像反转
struct ParametersInvert {
	int InputDepth;
};



class IPOneImageInvert :public InsVision2DBase {
public:
	int InputDepth_Invert;
	void SetParametersInvert(ParametersInvert params);
	bool RunIPOneImageInvert(cv::Mat& imageinput, cv::Mat& imageresult);
};



//【2】边缘增强
struct ParametersEdgeEnhance {
	int ProcessingMode;  //1:canny 2:拉普拉斯 3：sobel
	int ksizex;
	int ksizey;
	double LowThreshold;
	double HighhThreshold;
	//
	int InputDepth;
};



class IPOneImageEdgeEnhance :public InsVision2DBase {
public:
	int ProcessingMode_EdgeEnhance;  //1:canny 2:拉普拉斯 3：sobel
	int ksizex_EdgeEnhance;
	int ksizey_EdgeEnhance;
	double LowThreshold_EdgeEnhance;
	double HighhThreshold_EdgeEnhance;
	int InputDepth_EdgeEnhance;
	//
	void SetParametersEdgeEnhance(ParametersEdgeEnhance params);
	bool RunIPOneImageEdgeEnhance(cv::Mat& imageinput, cv::Mat& imageresult);
};




//【3】
struct ParametersResize {
	int widthResult;
	int heightResult;
	//
	int interpolationFlag;   //0:最近邻  1：双线性   2：双三次
	//
	int InputDepth;
};



class IPOneImageResize :public InsVision2DBase {
public:
	int widthResult_Resize;
	int heightResult_Resize;
	int InputDepth_Resize;
	int InterpolationFlag_Resize;
	//
	void SetParametersResize(ParametersResize params);
	bool RunIPOneImageResize(cv::Mat& imageinput, cv::Mat& imageresult);
	bool RunIPOneImageResize_16range(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, cv::Mat& imagemaskresult);
};



//【4】
struct ParametersFlip {
	int flipMode;  //0：左右上下颠倒 1:上下颠倒 2：左右颠倒
	//
	int InputDepth;
};



class IPOneImageFlip :public InsVision2DBase {
public:
	int flipMode_Flip;
	int InputDepth_Flip;
	//
	void SetParametersFlip(ParametersFlip params);
	bool RunIPOneImageFlip(cv::Mat& imageinput, cv::Mat& imageresult);
};


//【5】
struct ParametersRotate {
	int rotateMode;   //rotateCode:0 : 90, 1 : 180，2 : 270
	//
	int InputDepth;
};



class IPOneImageRotate :public InsVision2DBase {
public:
	int rotateMode_Rotate;
	int InputDepth_Rotate;
	//
	void SetParametersRotate(ParametersRotate params);
	bool RunIPOneImageRotate(cv::Mat& imageinput, cv::Mat& imageresult);
};






//【6】
struct ParametersFilter3d {
	int FilterMode;   //0 : 均值, 1 : 中值，2 :高斯
	//
	int KernelHeight;
	int KernelWidth;
	//
	double SigmaX;
	double SigmaY;
	//
	int BorderMode;   //0:mask图填0  1：用图像范围内的区间滤波
};



class IPOneImageFilter3d :public InsVision2DBase {
public:
	int FilterMode_Filter3d;
	int KernelHeight_Filter3d;
	int KernelWidth_Filter3d;
	double SigmaX_Filter3d;
	double SigmaY_Filter3d;
	int BorderMode_Filter3d;
	//
	void SetParametersFilter3d(ParametersFilter3d params);
	bool RunIPOneImageFilter3d(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, cv::Mat& imagemaskresult);
};














//【6】
struct ParametersFill3d {
	int ValueMode;  //0 : Fixed, 1 : Min，2 :Max  3:average 4:median
	int FixedGlobalValue;
	//
	int KernelHeight;
	int KernelWidth;
};



class IPOneImageFill3d :public InsVision2DBase {
public:
	int ValueMode_Fill3d;
	int KernelHeight_Fill3d;
	int KernelWidth_Fill3d;
	int FixedGlobalValue_Fill3d;
	//
	void SetParametersFill3d(ParametersFill3d params);
	bool RunIPOneImageFill3d(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, cv::Mat& imagemaskresult);
};







struct ParametersGuidedFilter {
	int kernalradius;
	float sigma;
	//
	int InputDepth;
};

class IPOneImageGuidedFilter :public InsVision2DBase {
public:
	int kernalradius_guidedfilter;
	float sigma_guidedfilter;
	int InputDepth_guidedfilter;
	//
	void SetParametersGuidedFilter(ParametersGuidedFilter params);
	bool RunIPOneImageGuidedFilter(cv::Mat& imageinput,cv::Mat& imageresult);
};



































class IPOneImageTool:public InsVision2DBase {
	/////////////////////////////////////////////////////////////////////////////////////////////////【原版本】
public:
	//[0]高斯滤波
	bool ImageGaussianFilterTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, double sigmaX, double sigmaY = 0);
	//[1]中值滤波
	bool ImageMedianFilterTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksize);
	//[2]金字塔下采样
	bool ImagePryDownTool(cv::Mat& imageinput, cv::Mat& imageresult, int sample);
	//[3]金字塔上采样
	bool ImagePryUpTool(cv::Mat& imageinput, cv::Mat& imageresult, int sample);
	//[4]翻转
	bool ImageFlipTool(cv::Mat& imageinput, cv::Mat& imageresult, int flipCode); 
	//[5]线性变换（加减乘除）
	bool ImageAddweightTool(cv::Mat& imageinput, cv::Mat& imageresult, double coefficient, int constant);
	//[6]反转
	bool ImageInvertTool(cv::Mat& imageinput, cv::Mat& imageresult);
	//[7]腐蚀
	bool ImageErodeTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, int shape);
	//[8]膨胀
	bool ImageDilateTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, int shape);
	//[9]开运算
	bool ImageOpenTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, int shape);
	//[10]闭运算
	bool ImageCloseTool(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, int shape);
	//[11]图像旋转（90,180,270）
	bool ImageRotateTool(cv::Mat& imageinput, cv::Mat& imageresult, int rotateCode);
	//[12]canny
	bool EdgeTool_Canny(cv::Mat& imageinput, cv::Mat& imageresult, int ksizex, int ksizey, double LowThreshold, double HighhThreshold);
	//[13]拉普拉斯
	bool EdgeTool_Laplacian(cv::Mat& imageinput, cv::Mat& imageresult, int ksize);
	//[14]sobel
	bool EdgeTool_Sobel(cv::Mat& imageinput, cv::Mat& imageresult);
	//[15]图像归一化
	bool ImageNormalize(cv::Mat& imageinput, cv::Mat& imageresult, int Rangelow, int Rangehigh);
	//[16]图像映射
	bool PixelMapTool(cv::Mat& imageinput, cv::Mat& imageresult, vector<int> Map);
	bool PixelMapTool_16(cv::Mat& imageinput, cv::Mat& imageresult, vector<int> Map);
	//[17]m*n卷积
	bool ImageMNConvTool(cv::Mat& imageinput, cv::Mat& imageresult, const cv::Mat &kernel);
	//[18]图像尺寸调整
	bool ImageResize(cv::Mat& imageinput, cv::Mat& imageresult, int width, int height);
	//[19]
	bool ImageAddweightColorTool(cv::Mat& imageinput, cv::Mat& imageresult, double coefficient_R, int constant_R, double coefficient_G, int constant_G, double coefficient_B, int constant_B);
public:
	cv::Mat ImageInput;
	cv::Mat ImageResult;
public:
	//【计算交集】
	bool intersection(cv::Mat &input, cv::Mat &mask, cv::Mat &result);
	bool intersection(cv::Mat &input, cv::Mat &mask);
private:
	vector<int> ProcessingControlFlags;
	vector<vector<double>> ProcessingControlParameters;
	
public:
	bool SetProcessing(vector<int>& Flags, vector<vector<double>>& Params);
	bool Run();
};






//【12】找第nn*m
struct ParametersFindNNxM {
	//vector<int> kernal;
	int* kernaldata;
	//
	int KernelHeight;
	int KernelWidth;
	//
	int InputDepth;
	//
	int IndexN;
};



class IPOneImageFindNNxM :public InsVision2DBase {
public:
	cv::Mat kernal_FindNNxM;
	int KernelHeight_FindNNxM;
	int KernelWidth_FindNNxM;
	int InputDepth_FindNNxM;
	//
	int indexn;
public:
	void SetParametersFindNNxM(ParametersFindNNxM params);
	bool RunIPOneImageFindNNxM(cv::Mat& imageinput, cv::Mat& imageresult);
};


