#pragma once
#include <cmath>
#include <ctime>
#include<opencv2/core.hpp>
#include<opencv2/opencv.hpp>
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"

using namespace std;


class CircleStitch3D {
public:
	void setparameters(vector<cv::Mat>& inputimages, vector<cv::Mat>& inputmasks, vector<double>& angles,double resolution_x, double resolution_z);
	bool CountCenter(vector<cv::Point>& points, double& centerx, double& centery);
	void CountCircularityRMS(vector<cv::Point>& points, double& circularity);

public:
	vector<cv::Mat> InputImages;
	vector<cv::Mat> InputMasks;
	vector<double> Angles;
	double resolution_x;
	double resolution_z;
public:
	bool Run(vector<vector<InsLineSegment>>& profiles);
private:
	InsMath insmathobject;
};