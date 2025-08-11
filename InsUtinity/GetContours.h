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
#include "blobassisttypes.h"
//
//
using namespace std;




class Getcontours {
public:
	//从连通域中提取轮廓
	void GetContoursByRegions(vector<Region>& connections, vector <vector<vector<cv::Point>>>& contours, int AreaMin, int offset_x, int offset_y);
	void GetContourByRegion(Region& connections, vector<vector<cv::Point>>& contours,  int offset_x, int offset_y);
public:
	bool GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections, int offsetx, int offsety, int MaxResultNums);
	bool TransToRegion_Points(const Region& region, vector<cv::Point>& region_point);
	bool DrawConnection(const Region& region, cv::Mat& image, int grayval);
public:
	bool  countmaxmin_rownum_colnum(Region connectionsInput1, int& minrownum, int& maxrownum, int& mincolnum, int& maxcolnum);
	cv::Rect   countimageboundingbox(Region region);
	bool  connection_4(Region connectionInput, vector<Region>& connections);
	bool fill_up(Region connectionsInput, Region& connectionOutput);
	bool fill_up(const vector<Region>& connectionsInput, vector<Region>& connectionOutput);
	bool union1(const vector<Region>& connectionsInput, Region& connectionOutput);
	bool difference(Region connectionsInput1, Region connectionsInput2, vector<Region>& connectionOutput);
	bool connection(const vector<Region> connectionInputs, vector<Region>& connections);
	bool getholes(Region connectionsInput1_union1, vector<Region>& connectionOutput);
	bool connection(Region connectionInput, vector<Region>& connections);
};




