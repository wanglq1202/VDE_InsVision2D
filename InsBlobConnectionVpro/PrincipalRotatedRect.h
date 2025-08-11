#pragma once
#include "pch.h"
#include <stdlib.h>
#include <math.h>
#include<opencv2/opencv.hpp>
#include <ctime>
#include <vector>
#include <opencv2\highgui\highgui.hpp>  
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
//
#define RAD2DEG(x) ((x)*180./3.1415926)  //弧度转角度 
#define DEG2RAD(x) ((x)*3.1415926/180.)  //角度转弧度
#define PI 3.14159265758


class PrincipalRotatedRect {
public:
	bool run(ccInsPoint*points, int contourlength, cv::RotatedRect& minarearect);
private:
	double distance_pp(double p1x, double p1y, double p2x, double p2y);
	double  distance_pp(cv::Point2d p1, cv::Point2d p2);
	cv::Point2d rotatePoint(const cv::Point2d& p, const cv::Point2d& center, double angle);
	void rotatePoint(double px, double py, const cv::Point2d& center, double angle, double& newX, double& newY);
	cv::RotatedRect orientedBoundingBox(ccInsPoint*points, int n, double centerX, double centerY, double angle);
	bool calculate_majorangle(ccInsPoint* points, int n, double& centerx, double& centery, double& angle);



};