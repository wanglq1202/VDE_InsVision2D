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


class illuminationCorrectorTool {
	////////////////////////////////////////////////////////////////////////////【1】平场矫正、计算图像均值
public:
	bool ImageProjectionCorrection(cv::Mat& ImageInput, cv::Mat& ImageResult, double GrayvalStandard);
	bool ImageProjectionCorrection_part(cv::Mat& ImageInput, cv::Mat& ImageResult, double GrayvalStandard);
private:
	vector<double> MeanColumn_illu;
	double Mean_illu;
public:
	double CountImageMean(cv::Mat& ImageInput);
	bool CountImageMean(cv::Mat& ImageInput, double& Mean, vector<double>& MeanColumn);
	bool CountImageMean(cv::Mat& ImageInput, vector<double>& MeanColumn);
private:
	__m128i mins = _mm_set_epi16(0, 0, 0, 0, 0, 0, 0, 0);
	__m128i maxs = _mm_set_epi16(255, 255, 255, 255, 255, 255, 255, 255);
	__m128i moveimageinput = _mm_setr_epi8(0, -1, 1, -1, 2, -1, 3, -1, 4, -1, 5, -1, 6, -1, 7, -1);
	__m128i moveimageresult = _mm_setr_epi8(0, 2, 4, 6, 8, 10, 12, 14, -1, -1, -1, -1, -1, -1, -1, -1);

};


