#pragma once
#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
#include"InsMap.h"
//
#include "CalibCheckerBoard.h"
//
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
//
using namespace std;



struct ImageStitchParams {
	int imagesnum;
	//硬拼接
	int FlagDirection;          //0:x,1:y
	int FlagAutoClearOrFill;    //0:clear,1:fill
	//模板拼接
	int imagesnum_x;
	int imagesnum_y;
	int FlagOverlap;            //0:均值1:最大值2:最小值3:接尾

};





class ImageStitchTool :public InsVision2DBase {
public:
	ImageStitchTool();
	void setparameters(ImageStitchParams params);
	bool Run();
public:
	//硬拼接
	bool RunImageStitch0(cv::Mat & ImageResult);
public:
	//标定拼接
	bool RunImageStitch1_Calib();
	bool RunImageStitch1_Stitch(cv::Mat & ImageResult);
public:
	//
	bool Addimage(cv::Mat& InputImage);
	bool Replaceimage(cv::Mat& InputImage,int index);
	bool Clearimages();
public:
	vector<cv::Mat> InputImages;
	vector<std::pair<Eigen::Matrix<double, 2, 2>, Eigen::Matrix<double, 2, 1>>> Calibinfos_posi;
	vector<std::pair<Eigen::Matrix<double, 2, 2>, Eigen::Matrix<double, 2, 1>>> Calibinfos_nega;
private:
	int m_iimagesnum;
	//硬拼接
	int m_iFlagDirection;          //0:x,1:y
	int m_iFlagAutoClearOrFill;    //0:clear,1:fill
	//模板拼接
	int m_iimagesnum_x;
	int m_iimagesnum_y;
	int m_iFlagOverlap;            //0:均值1:最大值2:最小值3:接尾
private:
	int height;
	int width;
};


