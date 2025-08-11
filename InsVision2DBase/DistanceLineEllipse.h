#pragma once
#include"pch.h"
#include<opencv2/opencv.hpp>
#include<opencv2/highgui.hpp>
#include <vector>
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"
using namespace std;



double DistanceLineEllipse_ROI(InsLine line, InsEllipse ellipse, double& ellipseX, double& ellipseY);
void ellipse2Polyzy_rad(cv::Point2d center, cv::Size2d axes, double angle, double arc_start, double arc_end, double delta, std::vector<cv::Point>& pts);