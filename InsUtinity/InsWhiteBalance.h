#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include<numeric>
#include <vector>
#include <Windows.h>
#include <mutex>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//
using namespace std;

enum INS_RGBMERGE_ENABLED_FLAG
{
	ALL_ENABLED = -1,
	NONE_ENABLED = 0,
	COLOR_ENABLED = 1,
	MIN_ENABLED = 2,
	MAX_ENABLED = 4,
	MID_ENABLED = 8
};

class InsWhiteBalance {
private:
	uint8_t* input_images_color;
	uint8_t* result_images0_color;
	uint8_t* result_images1_color;
	uint8_t* result_images2_color;
	uint8_t* result_images3_color;
public:
	size_t currentimageindex_color = 0;
private:
	float _ratioR = 1.0;
	float _ratioG = 1.0f;
	float _ratioB = 1.0f;
public:
	bool CalibBalanceRatio(cv::Mat& R, cv::Mat&G, cv::Mat& B);
	bool RunMergedImage(IN cv::Mat & ImageR, IN cv::Mat & ImageG, IN  cv::Mat & ImageB,
		OUT cv::Mat &imgColor, OUT cv::Mat &imgMin, OUT cv::Mat &imgMax, OUT cv::Mat &imgMid,int flag);
	//
public:
	void getBalanceRatio(OUT float&ratioR, OUT float&ratioG, OUT float&ratioB);
	void setBalanceRatio(IN float ratioR, IN float ratioG, IN float ratioB);
	void resetBalanceRatio();
};

