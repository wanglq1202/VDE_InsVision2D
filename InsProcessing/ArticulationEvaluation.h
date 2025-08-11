#pragma once
#include"pch.h"
#include<opencv2/opencv.hpp>
#include <iostream>
#include <vector>
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
//
using namespace std;







class ArticulationEvaluationTool :public InsVision2DBase {
public:
	ArticulationEvaluationTool();
	int Run(cv::Mat& InputImages, int typeflag, double& Scores);
public:
	double brenner(cv::Mat &image);
	double tenengard(cv::Mat &image);
	double laplacian(cv::Mat &image);
	double smd(cv::Mat &image);
	double smd2(cv::Mat &image);
	double energy_gradient(cv::Mat &image);
	double eav(cv::Mat &image);
	double nrss(cv::Mat &image);
	double blur_noise_IQA(cv::Mat &image);
private:
	double ssim(cv::Mat &i1, cv::Mat & i2);
	void comput_blur_IQA(cv::Mat &src, float &blur_mean, float &blur_ratio);
	void compute_noise_IQA(cv::Mat &gray_img, float &noise_mean, float &noise_ratio);
private:
	cv::Mat kernel_x = cv::Mat::zeros(cv::Size(3, 1), CV_32FC1);
	cv::Mat kernel_y = cv::Mat::zeros(cv::Size(1, 3), CV_32FC1);
	//
	cv::Mat kernel_h = cv::Mat::zeros(cv::Size(3, 3), CV_32FC1);
	cv::Mat kernel_v = cv::Mat::zeros(cv::Size(3, 3), CV_32FC1);
};