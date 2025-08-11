#pragma once
#include <cmath>
#include <ctime>
#include<opencv2/opencv.hpp>
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"

using namespace std;


struct ParamNamesColorExtractor {
	int Softness_ColorExtractor;
	//
	int IfCountPixelsnum_Result_ColorExtractor;
	int IfCountGrayImage_Result_ColorExtractor;
	int IfCountColorImage_Result_ColorExtractor;
	//
	int IfCountPixelsnum_GroupResults_ColorExtractor;
	int IfCountGrayImage_GroupResults_ColorExtractor;
	int IfCountColorImage_GroupResults_ColorExtractor;
	//
	//
	ccInsImage inputImageMask_ColorExtractor;
	int inputImageMaskOffsetX_ColorExtractor;
	int inputImageMaskOffsetY_ColorExtractor;
};




struct ccInsColorRGB {
	int R;
	int G;
	int B;
};


struct InsColorExtractorElement
{
	vector<ccInsColorRGB> colors;

	int MinimumPixelCount;

	int CombineMethod;    //0:add,1:subtract
	int Dilation;
	int Softness;

	int HighlightLineEnabled;
	float HighlightLineLimit;
	int MatteLineEnabled;
	float MatteLineLimitLow;
	float MatteLineLimitHigh;

	int Enabled;
};


struct InsColorExtractorGroup
{
	vector<InsColorExtractorElement> ColorExtractorElements;
	int Enabled;
	int IfInOrder;
};









class ColorExtractorTool :public InsVision2DBase {
public:
	void Setparams(ParamNamesColorExtractor params);
	int Softness;
	int IfCountPixelsnum_Result;
	int IfCountGrayImage_Result;
	int IfCountColorImage_Result;
	int IfCountPixelsnum_GroupResults;
	int IfCountGrayImage_GroupResults;
	int IfCountColorImage_GroupResults;
	//
	cv::Mat inputImageMask;
	int inputImageMaskOffsetX;
	int inputImageMaskOffsetY;
public:
	bool SetInputImage(ccInsImage& Image);
	bool Run();
	cv::Mat CountImageOutputColor(cv::Mat& ImageInputGray);    //计算彩色结果图像
public:
	bool AddColorElement(int indexgroup,InsColorExtractorElement& colorelement);
	bool DeleteColorElement(int indexgroup,int indexelement);
	bool GetColors(InsColorExtractorElement& colorelement, cv::Mat& image, ccInsRectangle region);
	bool SetColorElement(int indexgroup, int indexelement, InsColorExtractorElement& colorelement);

	bool AddColorGroup(int enabled, int sequentially);
	bool DeleteColorGroup(int index);
	bool SetColorGroup(int index, InsColorExtractorGroup ColorGroup);

public:
	vector<InsColorExtractorGroup> ColorGroups;
public:
	cv::Mat ImageInputRGB;
	//
	cv::Mat ImageOutputGrey;
	cv::Mat ImageOutputColor;
	int PixelsOutput;
	vector<cv::Mat> ImageOutputGrey_groups;
	vector<cv::Mat> ImageOutputColor_groups;
	vector<int> PixelsOutput_groups;
};






struct ccInsColorExtractorElement
{
	int colorsnum;
	ccInsColorRGB* colors;

	int MinimumPixelCount;

	int CombineMethod;    //0:add,1:subtract
	int Dilation;
	int Softness;

	int HighlightLineEnabled;
	float HighlightLineLimit;
	int MatteLineEnabled;
	float MatteLineLimitLow;
	float MatteLineLimitHigh;

	int Enabled;
};


struct ccInsColorExtractorGroup
{
	int colorextractorelementsnum;
	ccInsColorExtractorElement* ColorExtractorElements;
	int Enabled;
	int IfInOrder;
};

