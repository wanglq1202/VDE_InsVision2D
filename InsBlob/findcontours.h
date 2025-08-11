#pragma once
#include "contours.h"


void  myFindContours_zy(const Mat& src, vector<vector<Point>>& contours, vector<int>& hierarchy,
	int retr, int method, Point offset = Point(0, 0));


void  myFindContours_zy(const Mat& src, vector<vector<double>>& contours_x, vector<vector<double>>& contours_y,
	vector<double>& contlengths, vector<int>& hierarchy,
	int retr, int method, Point offset);


void  myFindContours_zy(const Mat& src, vector<vector<Point>>& contours,
	vector<double>& contlengths, vector<int>& hierarchy,
	int retr, int method, Point offset);