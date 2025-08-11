#pragma once
#include <cmath>
#include <ctime>
#include<opencv2/opencv.hpp>
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>

using namespace std;

//【1】提取连通域
struct Run {
	int start;
	int end;
	int rownum;
	int label;

	Run(int _start, int _end, int _rownum, int _label) {
		start = _start;
		end = _end;
		rownum = _rownum;
		label = _label;
	}
	Run(int _start, int _end, int _rownum) {
		start = _start;
		end = _end;
		rownum = _rownum;
		label = 0;
	}
	Run() {
		start = 0;
		end = 0;
		rownum = 0;
		label = 0;
	}
};


struct RunSimple {
	int start;
	int end;
	int label;

	RunSimple(int _start, int _end,  int _label) {
		start = _start;
		end = _end;
		label = _label;
	}
	RunSimple() {
		start = 0;
		end = 0;
		label = 0;
	}
};




struct Region {
	int rowstart;
	int rowend;
	vector<vector<int>> col_informations;
	int area;

	Region() {
		rowstart = -1;
		rowend = -1;
		col_informations = {};
		area = 0;
	}
};




struct Region_colMajor {
	int colstart;
	int colend;
	vector<vector<int>> row_informations;
	int area;

	Region_colMajor() {
		colstart = -1;
		colend = -1;
		row_informations = {};
		area = 0;
	}
};



struct Region_Points {
	vector<cv::Point> points;
	int area;

	Region_Points() {
		points = {};
		area = 0;
	}
};






struct RunLength {
	cv::Point runStart;
	cv::Point runEnd;
	int start;
	int end;

	RunLength() {
		runStart.x = 0;
		runStart.y = 0;
		runEnd.x = 0;
		runEnd.y = 0;
		start = 0;
		end = 0;
	}


	RunLength(int start_, int end_, int rownum_) {
		runStart.x = start_;
		runStart.y = rownum_;
		runEnd.x = end_;
		runEnd.y = rownum_;
		//
		start = start_;
		end = end_;
	}
};


