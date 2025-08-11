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
#define COS(va, vb)  ((va.x*vb.x + va.y*vb.y) / (sqrt(va.x*va.x+va.y*va.y)*sqrt(vb.x*vb.x+vb.y*vb.y)))
#define DIST(pa, pb) sqrt((pa.x-pb.x)*(pa.x-pb.x)+(pa.y-pb.y)*(pa.y-pb.y))
//
using namespace std;


class MinAreaRotatedRectM {
public:
	void run(ccInsPoint*points, int contourlength, cv::RotatedRect& minarearect);
private:
    double ccw(cv::Point2d p1, cv::Point2d p2, cv::Point2d p3);
	double distance_pp(cv::Point2d p1, cv::Point2d p2);
	double line_angle(cv::Point2d Point1, cv::Point2d Point2);
	void  MInBoundRect(vector<cv::Point2d>& Q, int N, vector<cv::Point2d>& mb_rect);
	void  initCaliper(vector<cv::Point2d>& Q, int& N, //should be ccw,otherwise N0--> -N0;
		int& i0, double& cosAng0, int& i1, double& cosAng1);
	int  rotatingCaliper(vector<cv::Point2d>& Q, int N, int& i0, double&cosAng0, int&i1, double&cosAng1);
	double  rcBoundBox(vector<cv::Point2d>& Q, int N, int a, int b, int c, vector<cv::Point2d>& rect);
	void convex_hull(vector<cv::Point2d>& points, vector<cv::Point2d>& out_hull, int& out_hullsize);
};