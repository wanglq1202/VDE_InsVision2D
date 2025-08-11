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




#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



class HistogramTool :public InsVision2DBase {
	//////////////////////////////////通用
public:
	bool CalcHistogram_Pixelnums(cv::Mat& ImageInput, int& pixelnums);
	bool CalcHistogram_Pixelnums_nomask(cv::Mat& ImageInput, int& pixelnums);
	//////////////////////////////////8grey
public:
	bool RunHistogram_8grey(cv::Mat& imageinput, int* &map);
	bool RunHistogram_8grey_nomask(cv::Mat& ImageInput, int* &map);
	bool CalcHistogramInformations_8grey(int* map, double& maxGrayval, double& minGrayval, double& sumGrayval, double& meanGrayval, double& medianGrayval,
		double& matrixNorm, double& squareDeviation, double& standardDeviation, vector<int>& grayvalCount, vector<double>& accumulativetotalPercent);
	//单独计算特征值
	bool CalcHistogram_Mean_8grey(cv::Mat& ImageInput,  double& meanGrayval);
	bool CalcHistogram_Mean_8grey_nomask(cv::Mat& ImageInput, double& meanGrayval);
	bool CalcHistogram_Minmax_8grey(cv::Mat& ImageInput,  double& minGrayval, double& maxGrayval);
	bool CalcHistogram_Minmax_8grey_nomask(cv::Mat& ImageInput, double& minGrayval, double& maxGrayval);
	/////////////////////////////////////16grey
public:
	bool RunHistogram_16grey(cv::Mat& imageinput, int* &map);
	bool RunHistogram_16grey_nomask(cv::Mat& ImageInput, int* &map);
	bool CalcHistogramInformations_16grey(int* map, double& maxGrayval, double& minGrayval, double& sumGrayval, double& meanGrayval, double& medianGrayval,
		double& matrixNorm, double& squareDeviation, double& standardDeviation, vector<int>& grayvalCount, vector<double>& accumulativetotalPercent);
	//单独计算特征值
	bool CalcHistogram_Mean_16grey(cv::Mat& ImageInput,  double& meanGrayval);
	bool CalcHistogram_Mean_16grey_nomask(cv::Mat& ImageInput, double& meanGrayval);
	bool CalcHistogram_Minmax_16grey(cv::Mat& ImageInput, double& minGrayval, double& maxGrayval);
	bool CalcHistogram_Minmax_16grey_nomask(cv::Mat& ImageInput, double& minGrayval, double& maxGrayval);

};



