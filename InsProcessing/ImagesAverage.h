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




class ImagesAverageTool :public InsVision2DBase {
public:
	ImagesAverageTool();
	void ClearImages();
public:
	//8grey/16grey
	bool Run();
	bool Run_StandartDeviation();
	//
	bool Addimage(cv::Mat& InputImage, InsEllipse ellipse);
	bool Addimage(cv::Mat& InputImage, InsPolygon polygon);
	bool Addimage(cv::Mat& InputImage, InsRectangle rectangle);
	bool Addimage(cv::Mat& InputImage, InsEllipticalAnnulusSection ellipsalarc);
	bool Addimage(cv::Mat& InputImage);
	//
	bool LoadResult(cv::Mat& ImageAverage_,cv::Mat& ImageStandartDeviation_,int InputImagesnum_);
	bool LoadResult(cv::Mat& ImageAverage_,  int InputImagesnum_);
public:
	//16range
	bool Run_16range();
	bool Run_StandartDeviation_16range();
	//
	bool Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage, InsEllipse ellipse);
	bool Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage, InsPolygon polygon);
	bool Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage, InsRectangle rectangle);
	bool Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage, InsEllipticalAnnulusSection ellipsalarc);
	bool Addimage_16range(cv::Mat& InputImage, cv::Mat& InputMaskImage);
	//
	bool LoadResult_16range(cv::Mat& ImageAverage_, cv::Mat& ImageStandartDeviation_, cv::Mat& ImageMask_, cv::Mat& ImageValidCount_, int InputImagesnum_);
	bool LoadResult_16range(cv::Mat& ImageAverage_, cv::Mat& ImageMask_, cv::Mat& ImageValidCount_, int InputImagesnum_);
public:
	cv::Mat ImageStandartDeviation;
	cv::Mat ImageAverage;
	cv::Mat ImageAdd;
	//16rangeœ‡πÿ
	cv::Mat ImageMaskAdd;
	cv::Mat ImageValidCount;
	cv::Mat ImageMaskOut;
public:
	int Inputheight;
	int Inputwidth;
	int InputImagetype;
	int InputImagesnum;

};


