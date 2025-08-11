#pragma once
#include <cmath>
#include<opencv2/opencv.hpp>
#include <opencv2\highgui\highgui.hpp>  
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>
#include"blobassisttypes.h"
//
using namespace std;
#define  CV_CMP(a,b)    (((a) > (b)) - ((a) < (b)))
#define  CV_SIGN(a)     CV_CMP((a),0)
vector<int> sort_indexes_as_sortyet(vector<vector<int>>& v);
vector<int> sort_indexes_as(vector<vector<int>> &v);
vector<int> sort_indexes_as(vector<int> &v);
vector<int> sort_indexes_de(vector<double> &v);
template <typename T> vector<size_t> sort_indexes_de(vector<T> &v);
int find_contour(vector<cv::Point>& contour, cv::Point point);
int find_contour(vector<cv::Point>& contour, int x, int y);
int find_int(vector<int>& vt, int t);
void find_int2(vector<int>& vt, int t1, int&index1, int t2, int&index2);

//
void moments3(const vector<cv::Point>& points, double& m00, double& m10, double& m01);
bool  ifhavesameelement(vector<int>& v1, vector<int>& v2);
int  maxelement(vector<int> v1);
int  minelement(vector<int> v1);
bool  maxminelement(vector<int> v1, int& max, int& min);




void find_int_erase(vector<contourFeature>& vt, int t);
void find_int2(vector<contourFeature>& vt, int t1, int& index1, int t2, int& index2);
void find_int2_erase(vector<contourFeature>& vt, int t1, int leftx, int lefty, int t2, int& index2);
void find_int2_erase(vector<contourFeature>& vt, int t1, int leftx, int lefty, int t2);
int find_contour_left_index(vector<contourFeature>& contour, int x, int y, int leftx, int lefty);
int find_contour_right_index(vector<contourFeature>& contour, int x, int y, int rightx, int righty);
int find_contour_left_index(vector<contourFeature>& contour, int x, int y);
int find_contour_right_index(vector<contourFeature>& contour, int x, int y);




bool GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections, int offsetx, int offsety, int MaxResultNums);