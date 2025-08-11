#include<opencv2/opencv.hpp>
#include<vector>
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
//
using namespace cv;
using namespace std;

#define PI 3.14159265358979323846
#define to_degree(x) x*180.0/PI
#define to_radian(x) x*PI/180.0
#define Green   Scalar(0,255,0)
#define Red     Scalar(0,0,255)
#define Blue    Scalar(255,0,0)
#define Cyan    Scalar(255,255,0)
#define Yellow  Scalar(0,255,255)  


#define IN
#define OUT
#define TwoPai  6.2831852
#define Pai  3.1415926
#define HalfPai  1.5707963
#define byte uchar


double GetPPDistance(Point2d p1, Point2d p2);
Point2d GetPPCenter(Point2d p1, Point2d p2);

double GetLineSlope(Point2d p1, Point2d p2);

void GetEquinoxPointsOfLine(Point2d pdStart, Point2d pdEnd, int nEquinoxNums, vector<Point2d>& vpdEquinoxPoints);

void GetEndPointsOfLine(Point2d pdCenter, double dAngle, double dLength, Point2d& pdStart, Point2d& pdEnd);

double GetAngleVecWithX(Point2d p1, Point2d p2);

double GetPointToLineDistance(Point2d p1, double dK, double dB);

Point2d GetIntersectionOfLines(Point2d p1, Point2d p2, Point2d p11, Point2d p22);

void GetEquinoxPointsOfCircle(Point2d pdCenter, double dRadius, double d_angleStart, double d_angleEnd, int nEquinoxNums, vector<Point2d>& vpdEquinoxPoints);



void GetEquinoxPointsOfEllipse(cv::RotatedRect ellipse,double angleStart, double angleEnd, int nEquinoxNums, vector<Point2d>& vpdEquinoxPoints);
void GetEquinoxPointsOfEllipse(InsRectangleAffine ellipse, double angleStart, double angleEnd, int nEquinoxNums, vector<Point2d>& vpdEquinoxPoints);

int FindMaxIndex(vector<int> Tuple);

int FindABSMaxIndex(vector<double> Tuple);
int FindMaxIndex(vector<double> Tuple);

int FindMaxIndex(vector<float> Tuple);


int FindMinIndex(vector<float> Tuple);

int FindMinIndex(vector<int> Tuple);


int FindMinIndex(vector<double> Tuple);
void GetEquinoxPointsOfPoints(vector<cv::Point> points, int nEquinoxNums, vector<Point2d>& vpdEquinoxPoints);

double min_distance(cv::Point point, vector<cv::Point> points);
double min_distance(cv::Point2d point, vector<cv::Point2d> points);