#pragma once
//opencv
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <mmintrin.h> //MMX
#include <xmmintrin.h> //SSE(include mmintrin.h)
#include <emmintrin.h> //SSE2(include xmmintrin.h)
#include <pmmintrin.h> //SSE3(include emmintrin.h)
#include <tmmintrin.h>//SSSE3(include pmmintrin.h)
#include <smmintrin.h>//SSE4.1(include tmmintrin.h)
#include <nmmintrin.h>//SSE4.2(include smmintrin.h)
#include <wmmintrin.h>//AES(include nmmintrin.h)
#include <immintrin.h>//AVX(include wmmintrin.h)
#include <intrin.h>//(include immintrin.h)
//
#include"Getcontours_runs.h"
//
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"

using namespace std;
using namespace cv;



enum ParamNames {
	Area,
	Perimeter,
	NumChildren,
	CenterMassX,
	CenterMassY,
	InertiaX,
	InertiaY,
	InertiaMin,
	InertiaMax,
	Elongation,
	Angle,
	ACircularity,
	ACircularityRMS,
	ImageBoundCenterX,
	ImageBoundCenterY,
	ImageBoundMinX,
	ImageBoundMaxX,
	ImageBoundMinY,
	ImageBoundMaxY,
	ImageBoundWidth,
	ImageBoundHeight,
	ImageBoundAspect,
	BoundCenterX,
	BoundCenterY,
	BoundWidth,
	BoundHeight,
	BoundAspect,
	ConnectivityLabel
};


typedef struct __ParamNamesBlob {
	double TailPercentLeft_Blob;
	double TailPercentRight_Blob;
	double ThrePersent_Blob;
	//
	double*  selectFeaturesLow_Blob;
	double*  selectFeaturesHigh_Blob;
	int* flagFeatures_Blob;
	int* flagCountFeatures_Blob;
	//
	int* morphologylist_Blob;
	int flagFeatureslength_Blob;
	int morphologylistlength_Blob;
	//
	int ThresholdType_Blob;
	int Thresh_Blob;
	int Polarity_Blob;
	int ThreshLow_Blob;
	int ThreshHigh_Blob;
	int ThreDyn_Blob;
	int ksizeDyn_Blob;
	//
	int flagDisplaybydll_Blob;
	int AreaMin_Blob;
	//
	int MaxResultsNum_Blob = -1;   //<=0:不限制，其他：限制个数
}ParamNamesBlob;



class InsBlob :public InsVision2DBase{
public:
	InsBlob();
	InsBlob(ParamNamesBlob params);
private:
	double ProcessingTime=0;
public:
	void SetParameters(ParamNamesBlob params);
	bool run_mask(Mat& ImageInput);
	bool run_nomask(Mat& ImageInput);
	double getProcessingTime();
public:
	int ImageInputWidth; 
	int ImageInputHeight;
private:

	int ThresholdType;            //二值化类型
	//
	int Thresh;
	int Polarity;                 //（Polarity:1, 提亮区，0，提暗区）
	//
	int ThreshLow;
	int ThreshHigh;
	//
	int ThreDyn;
	int ksizeDyn;
	//
	double TailPercentLeft;
	double TailPercentRight;
	double ThrePersent;
	//
	//形态学处理流程表
	vector<int> morphologylist;
	//提轮廓参数
	int flagDisplaybydll; //0:不通过算法走显示用的点序，1：通过算法走显示的点序
	//形状筛选表
	vector<int> flagFeatures;   //按照ParamNames中的顺序，选中为1，未选中为0
	vector<double>  selectFeaturesLow;
	vector<double>  selectFeaturesHigh;
	vector<int> flagCountFeatures;   //按照ParamNames中的顺序，选中为1，未选中为0
	//

	//

	///////////////////////////////////////////////////////////////////////【1】分割类算法
private:
	//【SSE用到的常量】
	__m128i one_128_8 = _mm_set_epi8(1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1);
	__m128i fuone_128_8 = _mm_set_epi8(255, 255, 255, 255, 255, 255, 255, 255,
		255, 255, 255, 255, 255, 255, 255, 255);
	__m128i zeros = _mm_setzero_si128();
	__m128i multiparam_lo_128_8 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	__m128i multiparam_lo_hi_128_8 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	__m128i multiparam_1 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	__m128i multiparam_2 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	__m128i multiparam_exchange = _mm_setr_epi8(1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 11, 10, 13, 12, 15, 14);
	//
	__m128i fore;
	__m128i foresrli;
	__m128i back;
	__m128i backsrli;
	__m128i threshlow; 
	__m128i threshhigh; 

	//【avx需要的常量】
	__m256i one_256_8 = _mm256_set_epi8(1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1,
		1, 1, 1, 1, 1, 1, 1, 1);
	__m256i fuone_256_8 = _mm256_set_epi8(255, 255, 255, 255, 255, 255, 255, 255,
		255, 255, 255, 255, 255, 255, 255, 255,
		255, 255, 255, 255, 255, 255, 255, 255,
		255, 255, 255, 255, 255, 255, 255, 255);
	__m256i zeros_256 = _mm256_setzero_si256();
	__m256i multiparam_lo_256_8 = _mm256_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1,
		16, -1, 18, -1, 20, -1, 22, -1, 24, -1, 26, -1, 28, -1, 30, -1);
	__m256i multiparam_lo_hi_256_8 = _mm256_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14,
		-1, 16, -1, 18, -1, 20, -1, 22, -1, 24, -1, 26, -1, 28, -1, 30);
	__m256i multiparam_1_256 = _mm256_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14,
		-1, 16, -1, 18, -1, 20, -1, 22, -1, 24, -1, 26, -1, 28, -1, 30);
	__m256i multiparam_2_256 = _mm256_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1,
		16, -1, 18, -1, 20, -1, 22, -1, 24, -1, 26, -1, 28, -1, 30, -1);
	__m256i multiparam_exchange_256 = _mm256_setr_epi8(1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 11, 10, 13, 12, 15, 14,
		17, 16, 19, 18, 21, 20, 23, 22, 25, 24, 27, 26, 29, 28, 31, 30);
	//
	__m256i back_256;
	__m256i backsrli_256;
	__m256i fore_256; 
	__m256i foresrli_256;
	__m256i threshlow_256; 
	__m256i threshhigh_256; 
private:
	void ThresholdTraverve_128(const Mat& ImageInput, const Mat& ImageMaskCut, int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int GrayFg, int GrayBg);
	void ThresholdTraverve_Tail_128(const Mat& ImageInput, const Mat& ImageMaskCut, int ThreshLow, int ThreshHigh,
		int offset_mask_x, int offset_mask_y, int ThreshLowTail, int ThreshHighTail,
		int GrayFg, int GrayBg);
	//
	void ThresholdTraverve_128_nomask(const Mat& ImageInput, int ThreshLow, int ThreshHigh,  int GrayFg, int GrayBg);
	void ThresholdTraverve_Tail_128_nomask(const Mat& ImageInput,  int ThreshLow, int ThreshHigh,
		 int ThreshLowTail, int ThreshHighTail,
		int GrayFg, int GrayBg);
private:
	bool IM_BoxBlur(const Mat& ImageInput, Mat& ImageResult, int Radius);
public:
	//分割为二值图像
	//
	bool ThresholdHardAbs_Double(Mat& ImageInput);
	bool ThresholdHardAbs_Single(Mat& ImageInput);
	bool DynThreshold(Mat& ImageInput);
	bool ThresholdHardRela(Mat& ImageInput);
	bool ThresholdHardAuto(Mat& ImageInput);
	//
	bool ThresholdHardAbs_Double_nomask(Mat& ImageInput);
	bool ThresholdHardAbs_Single_nomask(Mat& ImageInput);
	bool DynThreshold_nomask(Mat& ImageInput);
	bool ThresholdHardRela_nomask(Mat& ImageInput);
	bool ThresholdHardAuto_nomask(Mat& ImageInput);
	Mat ImageThresh;
	//
public:
	//分割为轮廓
	int AreaMin;
	int MaxResultsNum;
	//
	Getcontours_runs getcontourstool;
	bool GetContours(Mat& ImageThresh);
	bool GetContours_CV(Mat& ImageThreshcut);
private:
	void myFindContours(const Mat& src, vector<vector<Point>>& contours, vector<int>& hierarchy, int retr, int method, Point offset);

public:
	vector<vector<cv::Point>> Contours;
	//vector<Vec2i> Hierarchy;
	vector<int> Hierarchy_1;
	//
	vector<vector<cv::Point>> ContoursDisplay;
	vector<int> ContoursAreaAllowedIndex;
private:
	vector<vector<cv::Point>> ContoursOri;
	vector<int> HierarchyOri;
private:
	bool thresholdhardabs(const Mat& Imageput, int ThreshLow, int ThreshHigh, int GrayFg = 255, int GrayBg = 0);
	bool dynthreshold(const Mat& Imageput, int ksize, int Thresh, int flag, int GrayFg = 255, int GrayBg = 0);
	bool thresholdhardrela(const Mat& ImageInput, double TailPercentLow,
		double TailPercentHigh, double ThrePersent, int Polarity, int GrayFg = 255, int GrayBg = 0);
	bool thresholdhardauto(const Mat& ImageInput, double TailPercentLeft, double TailPercentRight, int Polarity,
		int GrayFg = 255, int GrayBg = 0);
	//
	bool thresholdhardabs_nomask(const Mat& Imageput, int ThreshLow, int ThreshHigh, int GrayFg = 255, int GrayBg = 0);
	bool dynthreshold_nomask(const Mat& Imageput, int ksize, int Thresh, int flag, int GrayFg = 255, int GrayBg = 0);
	bool thresholdhardrela_nomask(const Mat& ImageInput, double TailPercentLow,
		double TailPercentHigh, double ThrePersent, int Polarity, int GrayFg = 255, int GrayBg = 0);
	bool thresholdhardauto_nomask(const Mat& ImageInput, double TailPercentLeft, double TailPercentRight, int Polarity,
		int GrayFg = 255, int GrayBg = 0);
private:
	//计算自动阈值
	uchar CountOstuThresh(const Mat& image);
	uchar CountIterationThresh(const Mat& image);
public:
	//cv::Mat ImageInput;
	//cv::Mat ImageThresh;
private:
	//
	//vector<vector<cv::Point>>  ReConstructContours( vector<vector<cv::Point>>& contours);
	//vector<cv::Point> ReConstructBlob( vector<cv::Point>& contour);
	//vector<cv::Point> ReConstructHole( vector<cv::Point>& contour);
	////
	//vector<cv::Point> ReConstructBlobSimple(vector<cv::Point>& contour, vector<cv::Point>& contourAPPROXNone);
	//vector<cv::Point> ReConstructHoleSimple(vector<cv::Point>& contour, vector<cv::Point>& contourAPPROXNone);
	//vector<vector<cv::Point>>  ReConstructContoursSimple(vector<vector<cv::Point>>& contours, vector<vector<cv::Point>>& contoursAPPROXNone);
	//
	cv::Point RT = cv::Point(1, -1);
	cv::Point R = cv::Point(1, 0);
	cv::Point RB = cv::Point(1, 1);
	cv::Point B = cv::Point(0, 1);
	cv::Point LB = cv::Point(-1, 1);
	cv::Point L = cv::Point(-1, 0);
	cv::Point LT = cv::Point(-1, -1);
	cv::Point T = cv::Point(0, -1);
	vector<cv::Point> Neighbers8 = { RT,R,RB,B,LB,L,LT,T };

	//////////////////////////////////////////////////////////////////////【1.5】mask处理算法
//public:
//	cv::Rect maskrect;
//	cv::Mat ImageMaskCut;
//	int offsetMaskCut_x;
//	int offsetMaskCut_y;
//public:
//	//生成小图
//	void  CreateMask(double x, double y,
//		double radiusL, double radiusS, double angle, int width, int height, int flag);
//	void  CreateMask( vector<cv::Point> polygon,
//		int width, int height, int flag);



	///////////////////////////////////////////////////////////////////////【2】连通域处理算法
private:
	//计算连通域信息
	//bool GetConnectionByContours(vector<vector<vector<cv::Point>>>& Blobs, vector<vector<vector<cv::Point>>>& Holes,
	//	map<int, vector<int>>& BlobsRelation, map<int, vector<int>>& HolesRelation, vector<bool>& ConnectivityLabels);
	bool GetConnectionByContours(map<int, vector<int>>& BlobsRelation, map<int, vector<int>>& HolesRelation, vector<bool>& ConnectivityLabels);
public:
	map<int, vector<int>>  BlobsRelation;
	map<int, vector<int>>  HolesRelation;
public:
	//[2023.06.21]加速测试用vector替换map
	vector<int> BlobIndex_Relation;
	vector <vector<int>> BlobIndex_Holes_Relation;
	vector<int> HoleIndex_Relation;
	vector <vector<int>> HoleIndex_Blobs_Relation;
public:
	vector<int> FatherIndexes;

	///////////////////////////////////////////////////////////////////////【3】形态学类算法
public:
	//形态学处理
	bool ErodeHori(Mat& Image);
	bool ErodeVert(Mat& Image);
	bool ErodeSquare(Mat& Image);
	bool DilateHori(Mat& Image);
	bool DilateVert(Mat& Image);
	bool DilateSquare(Mat& Image);
	bool OpenHori(Mat& Image);
	bool OpenVert(Mat& Image);
	bool OpenSquare(Mat& Image);
	bool CloseHori(Mat& Image);
	bool CloseVert(Mat& Image);
	bool CloseSquare(Mat& Image);
public:
	cv::Mat elementHori = getStructuringElement(MORPH_RECT, Size(1, 3));            //水平核
	cv::Mat elementVert = getStructuringElement(MORPH_RECT, Size(3, 1));            //竖直核
	cv::Mat elementSquare = getStructuringElement(MORPH_RECT, Size(3, 3));          //正方形核


///////////////////////////////////////////////////////////////////////【4】计算特征类算法
public:
	bool CountArea();
	bool CountPerimeter();                //周长
	bool CountCircularityRMS();
	bool CountCircularity();
	bool CountCenter();
	bool CountSmallestRectangle1();
	bool CountSmallestRectangle2();
	//
	bool CountInertiaFeatures();
	bool CountNumChildren();
	//【因为visionpro不包含暂时不需要传出的属性】
	bool CountConvexity();
	bool CountMaxCircle();             //最大内接圆
	bool CountMinCircle();             //最小外接圆
	//bool CountBoundingLength();        //像素级周长
private:
	InsCircle MaxCircleContour(vector<cv::Point> contour);
	double distance_pp(cv::Point p1, cv::Point p2);
	double ThisContourArea_Blob(vector<cv::Point> contour);
	double ThisContourArea_Hole(vector<cv::Point> contour);
public:
	//blob集合
	vector<double> Areas;                           
	vector<double> Perimeters;                      
	vector<int>	   NumChildrens;
	vector<double> CenterMassXs;
	vector<double> CenterMassYs;
	vector<double> 	InertiaXs;
	vector<double> InertiaYs;
	vector<double> 	InertiaMins;
	vector<double> InertiaMaxs;
	vector<double> 	Elongations;
	vector<double> Angles;
	vector<double> ACircularitys;
	vector<double> ACircularityRMSs;
	vector<double> ImageBoundCenterXs;
	vector<double> 	ImageBoundCenterYs;
	vector<double> 	ImageBoundMinXs;
	vector<double> 	ImageBoundMaxXs;
	vector<double> 	ImageBoundMinYs;
	vector<double> 	ImageBoundMaxYs;
	vector<double> 	ImageBoundWidths;
	vector<double> 	ImageBoundHeights;
	vector<double> 	ImageBoundAspects;
	vector<double> 	BoundCenterXs;
	vector<double> 	BoundCenterYs;
	vector<double> 	BoundWidths;
	vector<double> 	BoundHeights;
	vector<double> 	BoundAspects;
	vector<bool> 	ConnectivityLabels;
	//
	vector <cv::Rect> Rectangle1s;                    //rectangle1
	vector <cv::RotatedRect> Rectangle2s;             //rectangle2
	vector <cv::Point2d> Centers;                     //质心


	//【因为visionpro不包含暂时不需要传出的属性】
	vector<double> OuterRowCenters;
	vector<double> OuterColumnCenters;
	vector<double> OuterRadius;
	//
	vector<double> InnerRowCenters;
	vector<double> InnerColumnCenters;
	vector<double> InnerRadius;
	//
	vector <InsCircle> MaxCircles;                    //最大内接圆
	vector <InsCircle> MinCircles;                    //最小外接圆
	//
	vector <double> Convexitys;                       //轮廓凸度2
	///////////////////////////////////////////////////////////////////////【5】形状筛选、排序类算法
public:
	bool SelectShape(ParamNames Param, double Low, double High);
	bool SelectShape(ParamNames Param, bool Flag);
	bool CountShape(ParamNames Param);
	bool GetSelectedContours();
public:
	bool SortShape(ParamNames Param,int flag);  //flag==1:从大到小排列   flag==0:从小到大排列
	vector<int> SortContourIndexs;
public:
	//根据输入一点返回当前点所在轮廓在轮廓集合中的索引号
	int FindContourIndex(cv::Point p);
public:
	vector<int> ContoursSelectindex;
	vector<vector<cv::Point>> ContoursSelect;

	vector<int> IfSelectedContours;


};

struct MyPoint
{
	double x;
	double y;
};


struct MyRect
{
	double x;
	double y;
	double width;
	double height;
};


struct MyRotatedRect
{
	double centerx;
	double centery;
	double width;
	double height;
	double angle;
};

//struct BlobResult
//{
//	MyPoint* Contours;
//	//
//	double Area;
//	double CenterX;
//	double CenterY;
//	//
//	double Length;
//	double Circularity;
//	double Convexity;
//	double Rect1Width;
//	double Rect1Height;
//	double Rect1Row1;
//	double Rect1Column1;
//	double Rect1Row2;
//	double Rect1Column2;
//	//
//	double Rect2CenterX;
//	double Rect2CenterY;
//	double Rect2Phi;
//	double Rect2RadiusX;
//	double Rect2RadiusY;
//	//
//	double OuterCenterX;
//	double OuterCenterY;
//	double OuterRadius;
//	//
//	double InnerCenterX;
//	double InnerCenterY;
//	double InnerRadius;
//	//
//	int NumPoint;
//	int NumHole;
//	int AreaHole;
//	int BoundingLength;
//	//
//	int IfSelect;
//	int ConnectivityLabel;
//	//
//	int fatherindex;
//};





struct BlobResult
{
	int ID;
	int FilteredOut;               //是否为未被选中
	//
	MyPoint* Contours;
	int NumPoints;
	//
	int Label;
	//
	int FatherID;
	int* ChildrenIDFiltered;
	int NumChildrenFiltered;
	int* ChildrenIDUnFiltered;
	int NumChildrenUnFiltered;
	//
	double Area;
	double CenterOfMassX;
	double CenterOfMassY;
	double Perimeter;   //周长
	double ACircularity;
	double ACircularityRMS;
	double Angle;
	//
	MyRect BoundingBox;
	MyRotatedRect  RotatedBoundingBox;
	//
	double InertiaMax;
	double InertiaMin;
	double InertiaX;
	double InertiaY;
	double Elongation;             // InertiaMin/InertiaMax 
};





struct BlobResults {
	BlobResult* blobresult_unfiltered;
	int blobresult_unfiltered_nums;
	//
	BlobResult* blobresult_filtered;
	int blobresult_filtered_nums;
	//
	//Mat SegmentedImage;             //二值图
	//Mat BlobImage;                  //三值图
};

