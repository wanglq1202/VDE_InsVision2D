#pragma once
#include <cmath>
#include <ctime>
#include<opencv2/opencv.hpp>
#include <opencv2\highgui\highgui.hpp>  
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
#include "blobassisttypes.h"
#include "blobassistfunctions.h"
#include "GetContours.h"
//
#include "MinAreaRotatedRectM.h"
#include "PrincipalRotatedRect.h"
#include "AngleRotatedRect.h"
//
#include "InsDefineBase.h"
#include "FunctionBase.h"
#include "InsVision2DBase.h"

using namespace std;
using namespace Eigen;


//38项
enum Features_BlobVPro {
	Area,                                   //面积
	Perimeter,                              //周长
	NumChildren,                                //子轮廓个数
	CenterMassX,                            //质心X
	CenterMassY,                            //质心Y
	InertiaX,
	InertiaY,
	InertiaMin,
	InertiaMax,
	Elongation,                              //InertiaMax/InertiaMin
	Angle,                                   //RotatedRect角度
	ACircularity,                            //圆度
	ACircularityRMS,                         //rms圆度
	ImageBoundCenterX,                       //rect.x + 0.5*rect.width
	ImageBoundCenterY,                       //rect.y + 0.5*rect.height
	ImageBoundMinX,                          //rect.x
	ImageBoundMaxX,                          //rect.x+ rect.width
	ImageBoundMinY,                          //rect.y
	ImageBoundMaxY,                          //rect.y+ rect.height
	ImageBoundWidth,                         //rect.width
	ImageBoundHeight,                        //rect.height
	ImageBoundAspect,                        //rect.height / rect.width
	BoundCenterX,
	BoundCenterY,
	BoundWidth,
	BoundHeight,
	BoundAspect,
	//以下为新增
	 PrincipalBoundCenterX,
	 PrincipalBoundCenterY,
	 PrincipalBoundWidth,
	 PrincipalBoundHeight,
	 PrincipalBoundAspect,
	 MinAreaBoundCenterX,
	 MinAreaBoundCenterY,
	 MinAreaBoundWidth,
	 MinAreaBoundHeight,
	 MinAreaBoundAspect,
	 //[0403]
	 ConnectivityLabel
};



struct ParamNamesBlobVPro{
	double TailPercentLeft_Blob;
	double TailPercentRight_Blob;
	double ThrePersent_Blob;
	//
	double*  selectFeaturesLow_Blob;
	double*  selectFeaturesHigh_Blob;
	int* flagFeatures_Blob;                               //0:不筛选 1：筛选选中  1：筛选排除
	int* flagCountFeatures_Blob;
	//
	int* morphologylist_Blob;
	int flagFeatureslength_Blob;
	int morphologylistlength_Blob;
	//
	double AngleBoundingbox_Blob;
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
};










//////////////////////////////////////////
class InsBlobConnectionVPro :public InsVision2DBase {
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【0】
private:
	double start,time0, time1, time2, time3, time4, time5, time6;
	double start_, time0_, time1_, time2_, time3_, time4_, time5_, time6_;
public:
	InsBlobConnectionVPro();
	InsBlobConnectionVPro(ParamNamesBlobVPro params);
	int ImageInputWidth;
	int ImageInputHeight;
private:
	double ProcessingTime = 0;
public:
	void SetParameters(ParamNamesBlobVPro params);
	bool run_mask(cv::Mat& ImageInput);
	bool run_nomask(cv::Mat& ImageInput);
	double getProcessingTime();
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【1】二值化
public:
	cv::Mat ImageThresh;
public:
	int ThresholdType;            //二值化类型
	int Thresh;
	int Polarity;                 //（Polarity:1, 提亮区，0，提暗区）
	int ThreshLow;
	int ThreshHigh;
	int ThreDyn;
	int ksizeDyn;
	double TailPercentLeft;
	double TailPercentRight;
	double ThrePersent;
private:
	__m128i one_128_8 = _mm_set_epi8(1, 1, 1, 1, 1, 1, 1, 1,1, 1, 1, 1, 1, 1, 1, 1);
	__m128i fuone_128_8 = _mm_set_epi8(255, 255, 255, 255, 255, 255, 255, 255,255, 255, 255, 255, 255, 255, 255, 255);
	__m128i zeros = _mm_setzero_si128();
	__m128i multiparam_lo_128_8 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	__m128i multiparam_lo_hi_128_8 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	__m128i multiparam_1 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	__m128i multiparam_2 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	__m128i multiparam_exchange = _mm_setr_epi8(1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 11, 10, 13, 12, 15, 14);
	__m128i fore;
	__m128i foresrli;
	__m128i back;
	__m128i backsrli;
	__m128i threshlow;
	__m128i threshhigh;
	//
	__m256i one_256_8 = _mm256_set_epi8(1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1);
	__m256i fuone_256_8 = _mm256_set_epi8(255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255, 255);
	__m256i zeros_256 = _mm256_setzero_si256();
private:
	void ThresholdTraverve_128(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut, int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int GrayFg, int GrayBg);
	void ThresholdTraverve_Tail_128(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut, int ThreshLow, int ThreshHigh,
		int offset_mask_x, int offset_mask_y, int ThreshLowTail, int ThreshHighTail,
		int GrayFg, int GrayBg);
	//
	void ThresholdTraverve_128_nomask(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg);
	void ThresholdTraverve_Tail_128_nomask(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh,
		int ThreshLowTail, int ThreshHighTail,
		int GrayFg, int GrayBg);
private:
	bool IM_BoxBlur(const cv::Mat& ImageInput, cv::Mat& ImageResult, int Radius);
public:
	bool ThresholdHardAbs_Double(cv::Mat& ImageInput);
	bool ThresholdHardAbs_Single(cv::Mat& ImageInput);
	bool DynThreshold(cv::Mat& ImageInput);
	bool ThresholdHardRela(cv::Mat& ImageInput);
	bool ThresholdHardAuto(cv::Mat& ImageInput);
	//
	bool ThresholdHardAbs_Double_nomask(cv::Mat& ImageInput);
	bool ThresholdHardAbs_Single_nomask(cv::Mat& ImageInput);
	bool DynThreshold_nomask(cv::Mat& ImageInput);
	bool ThresholdHardRela_nomask(cv::Mat& ImageInput);
	bool ThresholdHardAuto_nomask(cv::Mat& ImageInput);
private:
	bool thresholdhardabs(const cv::Mat& Imageput, int ThreshLow, int ThreshHigh, int GrayFg = 255, int GrayBg = 0);
	bool dynthreshold(const cv::Mat& Imageput, int ksize, int Thresh, int flag, int GrayFg = 255, int GrayBg = 0);
	bool thresholdhardrela(const cv::Mat& ImageInput, double TailPercentLow,
		double TailPercentHigh, double ThrePersent, int Polarity, int GrayFg = 255, int GrayBg = 0);
	bool thresholdhardauto(const cv::Mat& ImageInput, double TailPercentLeft, double TailPercentRight, int Polarity,
		int GrayFg = 255, int GrayBg = 0);
	//
	bool thresholdhardabs_nomask(const cv::Mat& Imageput, int ThreshLow, int ThreshHigh, int GrayFg = 255, int GrayBg = 0);
	bool dynthreshold_nomask(const cv::Mat& Imageput, int ksize, int Thresh, int flag, int GrayFg = 255, int GrayBg = 0);
	bool thresholdhardrela_nomask(const cv::Mat& ImageInput, double TailPercentLow,
		double TailPercentHigh, double ThrePersent, int Polarity, int GrayFg = 255, int GrayBg = 0);
	bool thresholdhardauto_nomask(const cv::Mat& ImageInput, double TailPercentLeft, double TailPercentRight, int Polarity,
		int GrayFg = 255, int GrayBg = 0);
	//计算自动阈值
	uchar CountOstuThresh(const cv::Mat& image, float* hist);
	uchar CountIterationThresh(const cv::Mat& image);


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【2】形态学类算法
private:
	//形态学处理流程表
	vector<int> morphologylist;
public:
	//形态学处理
	bool ErodeHori(cv::Mat& Image);
	bool ErodeVert(cv::Mat& Image);
	bool ErodeSquare(cv::Mat& Image);
	bool DilateHori(cv::Mat& Image);
	bool DilateVert(cv::Mat& Image);
	bool DilateSquare(cv::Mat& Image);
	bool OpenHori(cv::Mat& Image);
	bool OpenVert(cv::Mat& Image);
	bool OpenSquare(cv::Mat& Image);
	bool CloseHori(cv::Mat& Image);
	bool CloseVert(cv::Mat& Image);
	bool CloseSquare(cv::Mat& Image);
public:
	cv::Mat elementHori = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(1, 3));            //水平核
	cv::Mat elementVert = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 1));            //竖直核
	cv::Mat elementSquare = cv::getStructuringElement(cv::MORPH_RECT, cv::Size(3, 3));          //正方形核

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【3】提取连通域：vector<Region>
private:
	Getcontours getcontoursobject;
private:
	int AreaMin;
	int MaxResultsNum;
public:
	map<int, vector<int>>  BlobsRelation;
	map<int, vector<int>>  HolesRelation;
public:
	vector<int> BlobIndex_Relation;
	vector <vector<int>> BlobIndex_Holes_Relation;
	vector<int> HoleIndex_Relation;
	vector <vector<int>> HoleIndex_Blobs_Relation;
public:
	vector<int> FatherIndexes;
public:
	vector<contour> Contours;
	vector<int> Hierarchy_1;
	vector<contour> Contoursbounding;
	//
	vector<vector<Run>> ContourRuns;
private:
	bool GetContours(cv::Mat& ImageThreshcut);
	//
	vector<contour> ContoursOri;
	vector<int> HierarchyOri;
	vector<contour> ContoursboundingOri;
	//
	vector<double> areaforcontours;

	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【5】提取连通域特征值
private:
		MinAreaRotatedRectM minarearotatedrectmobj;
		PrincipalRotatedRect principalrotatedrectobj;
		AngleRotatedRect anglerotatedrectobj;
public:
	//blob特征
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
	vector<double> PrincipalBoundCenterXs;
	vector<double> PrincipalBoundCenterYs;
	vector<double> PrincipalBoundWidths;
	vector<double> PrincipalBoundHeights;
	vector<double> PrincipalBoundAspects;
	vector<double> MinAreaBoundCenterXs;
	vector<double> MinAreaBoundCenterYs;
	vector<double> MinAreaBoundWidths;
	vector<double> MinAreaBoundHeights;
	vector<double> MinAreaBoundAspects;
	vector<int>    ConnectivityLabels;
	//
	vector <cv::Rect> ImageBoundingBoxes;                    //正交外接矩形
	vector <cv::RotatedRect> MinAreaBoundingBoxes;           //最小面积外接矩形
	vector <cv::RotatedRect> PrincipalBoundingBoxes;         //主轴外接矩形
	vector <cv::RotatedRect> BoundingBoxes;                  //指定角度外接矩形
	//
	//vector <cv::Point2d> Centers;                     //质心
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【6】形状筛选算法
private:
	//形状筛选表
	vector<int> flagFeatures;   //按照ParamNames中的顺序，选中为1，未选中为0
	vector<double>  selectFeaturesLow;
	vector<double>  selectFeaturesHigh;
	vector<int> flagCountFeatures;   //按照ParamNames中的顺序，选中为1，未选中为0
public:
	bool SelectShape(Features_BlobVPro Param, double Low, double High,int selectpattern);   //筛选模式：0：选中范围外，1：选中范围内
	bool CountShape(Features_BlobVPro Param);
	bool SortShape(Features_BlobVPro Param, int flag);  //flag==1:从大到小排列   flag==0:从小到大排列
public:
	bool CountArea();
	bool CountPerimeter();                //周长
	bool CountCircularityRMS();
	bool CountCircularity();
	bool CountCenter();
	bool CountImageBoundingbox();
	bool CountMinAreaBoundingbox();
	bool CountInertiaFeatures();
	bool CountNumChildrens();
	//
	bool CountPrincipalBoundingbox();
	double angleBoundingbox;
	bool CountBoundingbox();   //指定角度外接矩形
public:
	vector<int> ContoursSelectindex;
	vector<int> IfSelectedContours;
	//
	vector<int> SortContourIndexs;

};






