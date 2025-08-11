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







class InsUtinity {

public:
	//[1]½ØÍ¼
	bool RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult, cv::Rect rectangle, int grayvaloutside);
	bool RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult, cv::Rect rectangle, cv::Scalar coloroutside);
	//
	bool RunCutRegion(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat &imageinputresult, cv::Mat &imagemaskresult, cv::Rect rectangle);
public:
	//[2]¶àÂ·²ðÍ¼
	bool ImageSeparate(cv::Mat& ImageInput, int separatenums, vector<cv::Mat*>& ImagesOutput);
public:
	//[3]Æ´Í¼
	bool ImageSplice_8(cv::Mat& ImageInput1, cv::Mat& ImageInput2, double x, double y, int grayval, cv::Mat& ImagesOutput);
	bool ImageSplice_16(cv::Mat& ImageInput1, cv::Mat& ImageInput2, double x, double y, int grayval, cv::Mat& ImagesOutput);
	bool ImageSplice_24(cv::Mat& ImageInput1, cv::Mat& ImageInput2, double x, double y, int grayvalr, int grayvalg, int grayvalb, cv::Mat& ImagesOutput);

};


