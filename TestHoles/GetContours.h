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
	void GetContoursByRegions(vector<Region> connections, vector <vector<vector<cv::Point>>>& contours, int AreaMin, int offset_x, int offset_y);
	void GetContourByRegion(Region connections, vector<vector<cv::Point>>& contours,  int offset_x, int offset_y);
public:
	bool GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections, int offsetx, int offsety, int MaxResultNums);
	bool TransToRegion_Points(const Region& region, vector<cv::Point>& region_point);
public:
	bool union1(const vector<Region> connectionsInput, Region& connectionOutput);
	bool connection(Region connectionInput, vector<Region>& connections);
	bool connection(const vector<Region> connectionInputs, vector<Region>& connections);
	bool connection_4(Region connectionInput, vector<Region>& connections);
	bool union2(const vector<Region>connectionsInput1, const vector<Region>connectionsInput2, Region& connectionOutput);
	bool union2(const Region connectionsInput1, const vector<Region> connectionsInput2, Region& connectionOutput);
	bool union2(const vector<Region> connectionsInput1, const Region connectionsInput2, Region& connectionOutput);
	bool union2(const Region connectionsInput1, const Region connectionsInput2, Region& connectionOutput);
	cv::Rect countimageboundingbox(Region region);
	bool countmaxmin_rownum_colnum(Region connectionsInput1, int& minrownum, int& maxrownum, int& mincolnum, int& maxcolnum);
	bool getholes(const vector<Region> connectionsInput1, vector<Region>& connectionOutput);
	bool getholes(Region connectionsInput1_union1, vector<Region>& connectionOutput);
	bool fill_up(Region connectionsInput, Region& connectionOutput);
	bool fill_up(const vector<Region> connectionsInput, vector<Region>& connectionOutput);
	bool fill_up_h(const vector<Region> connectionsInput, vector<Region>& connectionOutput);
	bool difference(Region connectionsInput1, Region connectionsInput2, vector<Region>& connectionOutput);
	bool difference(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, vector<Region>& connectionOutput);
	//halcon风格的difference,输入一组连通域，输出为每个连通域填充的结果与输入连通域一一对应
	bool difference_h(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, vector<vector<Region>>& connectionOutput);
	bool intersection(Region connectionsInput1, Region connectionsInput2, vector<Region>& connectionOutput);
	bool intersection(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, vector<Region>& connectionOutput);
	bool intersection_h(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, vector<vector<Region>>& connectionOutput);
	void seletshapeproto(vector<Region>& regions, cv::Mat& imagepattern, vector<Region>& regionsresult);
	void seletshapeproto(vector<Region>& regions, vector<Region>& patterns, vector<Region>& regionsresult);
	void seletshapeproto(vector<Region>& regions, Region& pattern, vector<Region>& regionsresult);
public:
	void DrawConnection(cv::Mat& ImageDisp, vector<Region>& connections);
	void DrawConnection(cv::Mat& ImageDisp, Region& connections);

};




