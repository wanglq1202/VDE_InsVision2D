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


struct ccInsColorThresh {
	//
	int RangeR_low;
	int RangeR_high;
	//
	int RangeG_low;
	int RangeG_high;
	//
	int RangeB_low;
	int RangeB_high;
	//
	int isSelected;
};


class ColorBinaryTool :public InsVision2DBase {
public:
	bool Run(const cv::Mat & Image, cv::Mat & ImageResult, const vector<ccInsColorThresh>& ColorRanges);
};


