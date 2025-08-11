#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include<numeric>
#include <vector>
#include <Windows.h>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsMath.h"



class CoreDLL_API InsMeasureGaps {
public:
	bool LocateGapregions(cv::Mat& inputimage, int thresh, int unionsize, int areathre, int Ifcountleft, int Ifcountright, vector<cv::Mat>& outputimages, vector<cv::Rect>& outputrois);
private:
	int TM_ClearComponentLessThanSpecificSize_(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount);
};

