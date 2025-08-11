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




#ifdef INSPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif


//	GR--0;RG--1;BG--2,GB--3
enum ImageConvertBayerTypeConstants {
	GR,
	RG,
	BG,
	GB
};



struct ParamNamesImageConvert {
	int ConvertType_ImageConvert;
	//
	ImageConvertBayerTypeConstants   BayerType_ImageConvert;
	//
	double r_percent_ImageConvert; 
	double g_percent_ImageConvert;
	double b_percent_ImageConvert;
};




class ImageConvertTool:protected InsVision2DBase {
public:
	ImageConvertTool();
	void SetParameters(ParamNamesImageConvert params);
	bool Run(const vector<cv::Mat>& imageInput,vector<cv::Mat>& imageResult);
private:
	int ConvertType;
	ImageConvertBayerTypeConstants   BayerType;
	double r_percent;
	double g_percent;
	double b_percent;
private:
	//图像格式转换:彩色转灰度、灰度转伪彩色、RGB转HSV、拆分RGB、三通道合并
	bool run_Processes(const cv::Mat& imageInput, cv::Mat& imageResult, int flag);
	bool run_Split(const cv::Mat& imageInput, vector<cv::Mat>& imageResult);
	bool run_Merge(const vector<cv::Mat>& imageInput, cv::Mat& imageResult);
	//
	bool run_Intensity(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_IntensityFromWeightedRGB(const cv::Mat& imageInput, cv::Mat& imageResult, double r_percent, double g_percent, double b_percent);
	bool run_IntensityPseudoColorFromGray(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_PlaneR(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_PlaneG(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_PlaneB(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_HSVFromColor(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_PlaneH(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_PlaneS(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_PlaneV(const cv::Mat& imageInput, cv::Mat& imageResult);
	bool run_BayerToRGB(const cv::Mat& imageInput, cv::Mat& imageResult, ImageConvertBayerTypeConstants bayertype);
	//
	bool run_HSIFromColor(const cv::Mat& imageInput__, cv::Mat& imageResult);
	bool run_YUVFromColor(const cv::Mat& imageInput__, cv::Mat& imageResult);

private:
	//不允许访问以下两个基类函数
	void  CreateMaskCut(InsEllipse ellipse, int width, int height, int flag, int grayvalfront);
	void  CreateMaskCut(InsPolygon polygon, int width, int height, int flag, int grayvalfront);
private:
	void BayerGBRGToRGB(const cv::Mat& bayer, cv::Mat& rgb);
	void BayerRGGBToRGB(const cv::Mat& bayer, cv::Mat& rgb);
	void BayerGRBGToRGB(const cv::Mat& bayer, cv::Mat& rgb);
	void BayerBGGRToRGB(const cv::Mat& bayer, cv::Mat& rgb);
private:
	double time0, time1, time2, time3;
};



