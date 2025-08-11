#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
using namespace Eigen;
//
using namespace std;


#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif


class DrawMaskTool :public InsVision2DBase {
	////////////////////////////////////////////////////////////////////////////
public:
	bool Run(const cv::Mat& ImageInput, cv::Mat& ImageResult, int FillValue);
	bool Run(cv::Mat& ImageMask, int FillValue);
};


