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




class ColorHistogramTool :public InsVision2DBase {
	//////////////////////////////////Õ®”√
public:
	bool CalcHistogram_Pixelnums(cv::Mat& ImageInput, int& pixelnums);
	bool CalcHistogram_Pixelnums_nomask(cv::Mat& ImageInput, int& pixelnums);
	//////////////////////////////////8grey
public:
	bool RunHistogram(cv::Mat& imageinput, int* &mapresult_r, int* &mapresult_g, int* &mapresult_b);
	bool RunHistogram_nomask(cv::Mat& ImageInput, int* &mapresult_r, int* &mapresult_g, int* &mapresult_b);
	bool CalcHistogramInformations(int* map, double& maxGrayval, double& minGrayval, double& sumGrayval, double& meanGrayval, double& medianGrayval,
		double& matrixNorm, double& squareDeviation, double& standardDeviation, vector<int>& grayvalCount, vector<double>& accumulativetotalPercent);

};