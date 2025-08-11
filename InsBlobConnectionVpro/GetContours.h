#pragma once
#include <cmath>
#include<opencv2/opencv.hpp>
#include <ctime>
#include <opencv2\highgui\highgui.hpp>  
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>
#include"BlobResultType.h"
#include "blobassistfunctions.h"
#include "blobassisttypes.h"
//
using namespace std;




class Getcontours {
public:
	//void GetContoursByRuns(Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& contlengths, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y);
	void GetContoursByRuns(cv::Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<double>& areas, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh);
	void GetContoursByRuns(cv::Mat& ImageThresh, vector<contour>& contours, vector<contour>& contours_bounding, vector<double>& areas, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh);
	void GetContoursByRuns(cv::Mat& ImageThresh, vector<vector<cv::Point>>& contours, vector<vector<cv::Point>>& contours_bounding, vector<double>& areas, vector<int>& ConnectLabel, vector<int>& FatherIndex, vector<vector<int>>& SonIndex, int offset_x, int offset_y, int numthresh);
private:
	double start, time0, time1, time2, time3, time4, time5, time6;


};




