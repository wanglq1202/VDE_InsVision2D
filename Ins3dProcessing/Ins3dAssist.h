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







class Ins3dAssist:public InsVision2DBase {

public:
	//[1]½ØÍ¼
	bool RunCutRegion_Rectangle(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat &imageinputresult, cv::Mat &imagemaskresult, cv::Rect rectangle, double& offsetx, double& offsety);
	bool RunCutRegion_RotatedRect_Standard(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat &imageinputresult, cv::Mat &imagemaskresult, cv::RotatedRect rectangle,int GrayvalFilled, double& offsetx, double& offsety);
	bool RunCutRegion_RotatedRect_Fast(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat &imageinputresult, cv::Mat &imagemaskresult, cv::RotatedRect rectangle, int GrayvalFilled, double& offsetx, double& offsety);
private:
	bool RunCutRegion(cv::Mat& imageinput, cv::Mat &imageresult, int typeOutsideMask, int grayvaloutside);
	void grayimage_CopyRegion_16gray_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);
	void grayimage_CopyRegion_128(cv::Mat& imageinput, cv::Mat& imagemask, cv::Mat& imageresult, int offset_x, int offset_y, int maskoffset_x, int maskoffset_y,
		int typeOutsideMask, int grayvaloutside, int r_start, int r_end, int c_start, int c_end);

	//[2]ÂÖÀªÆ¥Åä
public:
	
private:
	void HuMoments_ins(const cv::Moments& m, double hu[7]);
	double matchShapes_ins(vector<cv::Point2f>& contour1, vector<cv::Point2f>& contour2, int method, double);

};
