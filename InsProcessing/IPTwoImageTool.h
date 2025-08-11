#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include<numeric>
#include <vector>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//
using namespace std;
#include <mutex>


#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



struct IPTwoImageAddParameters {
	int OverflowMode;               //0:Bounded,1:Wrap,2:Shift
	int OpenMatch;                 //0:不启用，1:启用
	//
	double ImageAAlignmentX;
	double ImageAAlignmentY;
	double ImageBAlignmentX;
	double ImageBAlignmentY;
};

struct IPTwoImageSubtractParameters {
	int OverflowMode;               //0:Bounded,1:Wrap,2:Shift,3:Absolute
	int OpenMatch;                 //0:不启用，1:启用
	//
	double ImageAAlignmentX;
	double ImageAAlignmentY;
	double ImageBAlignmentX;
	double ImageBAlignmentY;
};

struct IPTwoImageMinMaxParameters {
	int MinMaxOperation;               //0:Min,1:Max
	int OpenMatch;                 //0:不启用，1:启用
	//
	double ImageAAlignmentX;
	double ImageAAlignmentY;
	double ImageBAlignmentX;
	double ImageBAlignmentY;
};









class IPTwoImageTool:protected InsVision2DBase {
public:
	IPTwoImageTool();
public:
	double ImageAAlignmentX;
	double ImageAAlignmentY;
	double ImageBAlignmentX;
	double ImageBAlignmentY;

public:
	//[1]两图相加
	int OverflowMode_Add;
	int OpenMatch_Add;
	bool SetParameters_Add(IPTwoImageAddParameters params);
	bool IPTwoImageAddTool(const cv::Mat& image1, const cv::Mat& image2, cv::Mat& imageresult);

	//[2]两图相减
	int OverflowMode_Subtract;
	int OpenMatch_Subtract;
	bool SetParameters_Subtract(IPTwoImageSubtractParameters params);
	bool IPTwoImageSubtractTool(const  cv::Mat& image1, const   cv::Mat& image2, cv::Mat& imageresult);

	//[3]两图灰度比大小
	int MinMaxOperation;
	int OpenMatch_MinMax;
	bool SetParameters_MinMax(IPTwoImageMinMaxParameters params);
	bool IPTwoImageMinMaxTool(const  cv::Mat& image1, const cv::Mat& image2, cv::Mat& imageresult);





	////[4]图像拼接
	//bool ImageStitchTool(const vector<cv::Mat>& images, Mat&imageResult, int flag);
	//bool ImageStitchTool(const vector<cv::Mat>& images, Mat&imageResult, vector<cv::Point>Origins);

};



