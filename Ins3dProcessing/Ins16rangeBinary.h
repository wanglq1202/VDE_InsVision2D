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




#ifdef INS3DPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



class Ins16rangeBinaryTool :public InsVision2DBase {
	//////////////////////////////////通用
public:
	bool run(cv::Mat& ImageInput, cv::Mat& ImageMask,int lowThresh,int highThresh, int& pixelnums,double& pixelpercent);
	bool run(cv::Mat& ImageInput, cv::Mat& ImageMask, int lowThresh, int highThresh, int& pixelnums, double& pixelpercent,cv::Mat& imagebinary);

};



