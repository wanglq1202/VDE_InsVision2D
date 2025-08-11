#pragma once
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include"InsDefineBase.h"
#include"FunctionBase.h"
#include"InsMath.h"

using namespace std;



#define _CRT_SECURE_NO_WARNINGS
#ifdef INSVISION2DBASE_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define BASETOOLDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define BASETOOLDLL_API __declspec(dllimport)  // 同上
#endif



class BASETOOLDLL_API InsVision2DBase {
public:
	//构造函数
	InsVision2DBase();
	//析构函数
	virtual ~InsVision2DBase();
public:
	int IfFast;
public:
	//【主ROI------------------------单个ROI】
	InsRectangle maskrect;
	cv::Mat ImageMaskCut;
	int offsetMaskCut_x;
	int offsetMaskCut_y;
	int flagMask = 0;
	//
	//InsRectangle maskrect_outrange;
	//
	//[1]生成mask小图
	//绘制ROI
	bool  CreateMaskCut(InsEllipse ellipse,  int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut(InsRectangle rectangle, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	//
	bool  CreateMaskCut_boundingbox(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_boundingbox(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_boundingbox(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);


	//快速绘制ROI
	bool  CreateMaskCut_fast(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_fast(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_fast(InsRectangle rectangle, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_fast(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);


	//不启用ROI专用函数
	bool  CreateMaskCut(double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);

	//[2]SetMask
	bool SetMaskImage(ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool SetMaskImage(ccInsImage MaskImage, int InputImageWidth, int InputImageHeight,int offsetx,int offsety, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	//
	bool SetMaskImage_16range(ccInsImage MaskImage, int InputImageWidth, int InputImageHeight);
public:
	//【副ROI------------------------单个ROI】
	InsRectangle maskrect_Assist;
	cv::Mat ImageMaskCut_Assist;
	int offsetMaskCut_x_Assist;
	int offsetMaskCut_y_Assist;
	int flagMask_Assist = 0;
	//
	//InsRectangle maskrect_outrange_Assist;
	//
	//[1]生成mask小图
	//绘制ROI
	bool  CreateMaskCut_Assist(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_Assist(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_Assist(InsRectangle rectangle, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_Assist(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	//
	bool  CreateMaskCut_Assist_boundingbox(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_Assist_boundingbox(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_Assist_boundingbox(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	
	
	//快速绘制ROI
	bool  CreateMaskCut_Assist_fast(InsEllipse ellipse, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_Assist_fast(InsPolygon polygon, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_Assist_fast(InsRectangle rectangle, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool  CreateMaskCut_Assist_fast(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);

	//不启用ROI专用函数
	bool  CreateMaskCut_Assist(double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);

	//[2]SetMask
	bool SetMaskImage_Assist(ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);
	bool SetMaskImage_Assist(ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, int offsetx, int offsety, double& ROIx, double& ROIy, double& ROIwidth, double& ROIheight);


public:
	////【ROI阵列------------------------多个ROI】
	vector<InsRectangle> maskrects;
	vector < cv::Mat> ImageMaskCuts;
	vector<int> offsetMaskCut_xs;
	vector<int> offsetMaskCut_ys;
	vector<int> flagMasks;
	bool  AddMaskCut(InsEllipse ellipse, int width, int height, int flag, int grayvalfront);
	bool  AddMaskCut(InsPolygon polygon, int width, int height, int flag, int grayvalfront);
	bool  AddMaskCut(InsRectangle rectangle, int width, int height, int flag, int grayvalfront);
	bool  AddMaskCut(InsEllipticalAnnulusSection ellipsalarc, int width, int height, int flag, int grayvalfront);
	bool  AddMaskCut();
	void  clearMasks();








public:
	//计算ROI的左上角点坐标
	void EllipseROIOffset(InsEllipse ellipse, int InputImageWidth, int InputImageHeight, double& x, double& y, double&width, double& height);
	void PolygonROIOffset(InsPolygon polygon, int InputImageWidth, int InputImageHeight, double& x, double& y, double&width, double& height);
	void RectangleROIOffset(InsRectangle rectangle, int InputImageWidth, int InputImageHeight, double& x, double& y, double&width, double& height);

public:
	__m128i zero_128_8 = _mm_set_epi8(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
	__m128i one_128_8 = _mm_set_epi8(1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
	__m128i one_128_16 = _mm_set_epi16(1, 1, 1, 1, 1, 1, 1, 1);
	__m128i multiparam_lo_128_8 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	__m128i multiparam_lo_hi_128_8 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	__m128i maskmove_128 = _mm_setr_epi8(0, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1);
	__m128i fuone_128_8 = _mm_set_epi8(255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255);                                               //fore
	__m128i backsrli_8 = _mm_srli_epi16(zero_128_8, 8);//back
	__m128i foresrli_8 = _mm_srli_epi16(fuone_128_8, 8);
	////
	//__m256i zero_256_8 = _mm256_set_epi8(0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0);
	//__m256i one_256_8 = _mm256_set_epi8(1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
	//__m256i one_256_16 = _mm256_set_epi16(1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
	//__m256i multiparam_lo_256_8 = _mm256_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1, 16, -1, 18, -1, 20, -1, 22, -1, 24, -1, 26, -1, 28, -1, 30, -1);
	//__m256i multiparam_lo_hi_256_8 = _mm256_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1, 16, -1, 18, -1, 20, -1, 22, -1, 24, -1, 26, -1, 28, -1, 30);
	//__m256i maskmove_256 = _mm256_setr_epi8(0, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1, 8, -1, 9, -1, 10, -1, 11, -1, 12, -1, 13, -1, 14, -1, 15, -1);

protected:
	mutex t_mutex1;
	double start, time1, time2, time3, time4, time5, time6, time7;
public:
	InsMath insmathobject;
	
};

