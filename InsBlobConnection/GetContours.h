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
//
using namespace std;




class Getcontours {
public:
	//从连通域中提取轮廓
	void GetContoursByRegions(vector<Region>& connections, vector <vector<vector<cv::Point>>>& contours, int AreaMin, int offset_x, int offset_y);
	void GetContourByRegion(Region& connections, vector<vector<cv::Point>>& contours,  int offset_x, int offset_y);
public:
	void  GetContourByRegion(Region& connections, contoursofregion&  contours, int offset_x, int offset_y);
	void  GetContoursByRegions(vector<Region>& connections, vector<contoursofregion>& contoursresult, int AreaMin, int offset_x, int offset_y);
	void  GetContoursByRegions(vector<Region>& connections, vector<contoursofregion>& contoursresult, int offset_x, int offset_y);

	void  GetContoursByRegions_Subpixel(vector<Region>& connections, vector<contoursofregion>& contoursresult, int offset_x, int offset_y);
	void  GetContourByRegion_Subpixel(Region& connections, contoursofregion&  contours, int offset_x, int offset_y);


	void  GetContourByRegion_Subpixel_new(Region& connections, contoursofregion&  contours, int offset_x, int offset_y);

};




