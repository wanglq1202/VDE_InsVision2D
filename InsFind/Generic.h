#include<opencv2/opencv.hpp>
#include<vector>
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
//
using namespace std;
#define Accurateness1 1e-5

#define PI 3.14159265358979323846
#define to_degree(x) x*180.0/PI
#define to_radian(x) x*PI/180.0
#define Green   Scalar(0,255,0)
#define Red     Scalar(0,0,255)
#define Blue    Scalar(255,0,0)
#define Cyan    Scalar(255,255,0)
#define Yellow  Scalar(0,255,255)  

#define Accurateness 1e-16

#define IN
#define OUT
#define TwoPai  6.2831852
#define Pai  3.1415926
#define HalfPai  1.5707963
#define byte uchar


double GetPPDistance(cv::Point2d p1, cv::Point2d p2);
double GetPLDistance(double x, double y, InsLine line);
double GetPCDistance(double x, double y, InsCircle circle);

cv::Point2d GetPPCenter(cv::Point2d p1, cv::Point2d p2);

double GetLineSlope(cv::Point2d p1, cv::Point2d p2);

void GetEquinoxPointsOfLine(cv::Point2d pdStart, cv::Point2d pdEnd, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints);

void GetEndPointsOfLine(cv::Point2d pdCenter, double dAngle, double dLength, cv::Point2d& pdStart, cv::Point2d& pdEnd);

double GetAngleVecWithX(cv::Point2d p1, cv::Point2d p2);

double GetPointToLineDistance(cv::Point2d p1, double dK, double dB);

cv::Point2d GetIntersectionOfLines(cv::Point2d p1, cv::Point2d p2, cv::Point2d p11, cv::Point2d p22);

void GetEquinoxPointsOfCircle(cv::Point2d pdCenter, double dRadius, double d_angleStart, double d_angleEnd, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints);



void GetEquinoxPointsOfEllipse(cv::RotatedRect ellipse,double angleStart, double angleEnd, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints);
void GetEquinoxPointsOfEllipse(InsRectangleAffine ellipse, double angleStart, double angleEnd, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints);

int FindMaxIndex(vector<int> Tuple);

int FindABSMaxIndex(vector<double> Tuple);
int FindMaxIndex(vector<double> Tuple);

int FindMaxIndex(vector<float> Tuple);


int FindMinIndex(vector<float> Tuple);

int FindMinIndex(vector<int> Tuple);


int FindMinIndex(vector<double> Tuple);
void GetEquinoxPointsOfPoints(vector<cv::Point> points, int nEquinoxNums, vector<cv::Point2d>& vpdEquinoxPoints);

double min_distance(cv::Point point, vector<cv::Point> points);
double min_distance(cv::Point2d point, vector<cv::Point2d> points);


double MapAngle(double inputRad, double  matrixtransform00, double  matrixtransform01, double  matrixtransform10, double matrixtransform11,
	double translationX, double translationY);