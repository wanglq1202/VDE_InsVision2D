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

struct ccInsPlaneRange
{
	 double nominal;
	 double lowTolerance;
	 double highTolerance;
	 double softness;

	 //
	 double lowthresh;
	 double highthresh;
};


struct ccInsColorRange {
	ccInsPlaneRange planeRangeR_H;
	ccInsPlaneRange planeRangeG_S;
	ccInsPlaneRange planeRangeB_I;

	int colorSpace;                          //0:rgb 1:hsi
	int isSelected;

	//double lowthreshR_H;
	//double highthreshR_H;
	//double lowthreshG_S;
	//double highthreshG_S;
	//double lowthreshB_I;
	//double highthreshB_I;
};


class ColorSegmentTool :public InsVision2DBase {
public:
	ColorSegmentTool();
	bool AddColorRange(ccInsColorRange& colorrange);   //0:RGB   1:HSI

	bool GetMeanColorFromImageRegion(ccInsRectangle region, int Space, double& R_H, double& G_S, double& B_I,
		int* histogram256_plane_R_H, double* histogram256_log_plane_R_H,
		int* histogram256_plane_G_S, double* histogram256_log_plane_G_S,
		int* histogram256_plane_B_I, double* histogram256_log_plane_B_I); //0:RGB   1:HSI

	bool GetMeanColorFromImageRegion(ccInsRectangle region, int Space, double& R_H, double& G_S, double& B_I); //0:RGB   1:HSI
	//
	bool DeleteColorRange(int index);
	void ClearColorRanges();
	bool SetColorRange(int index, ccInsColorRange colorrange);
	bool VisitColorRange(int index, ccInsColorRange& colorrangeobj);
	//
	void TransBGRToHSI(cv::Mat& ImageInputRGB, cv::Mat& ImageInputHSI);
public:
	bool SetInputImage(ccInsImage& Image);
	bool Run();
	bool CountImageOutputColor(cv::Vec3b OverlayColor, cv::Mat& ImageOutputColor);
	void SetParameters(int overlayColorPlaneR_, int overlayColorPlaneG_, int overlayColorPlaneB_);
public:
	//´æ´¢É«²Ê¿Õ¼ä
	vector<ccInsColorRange> ColorRanges;
public:
	cv::Mat ImageInputRGB;
	cv::Mat ImageInputHSI;
	//
	cv::Mat ImageOutputGrey;
	//
	int overlayColorPlaneR;
	int overlayColorPlaneG;
	int overlayColorPlaneB;
private:
	double start, time0, time1, time2, time3, time4;
	vector<float> datagrayvalmap;
	vector<float> Rdatagrayvalmap;
	vector<float> Gdatagrayvalmap;
	vector<float> Bdatagrayvalmap;
private:

};


