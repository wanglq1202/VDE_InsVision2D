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
#include"OBB.h"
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


//37项
enum Features_Blob {
	Area,                                   //面积
	Perimeter,                              //周长
	NumHoles,                                //孔个数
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
	 MinAreaBoundAspect
};



struct ParamNamesBlob{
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
	//新增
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
	int IfCountContours_Blob;
	//输入图像深度
	int InputDepth_Blob;               //0.8grey 1:16grey 
};










//////////////////////////////////////////
class InsBlobConnection :public InsVision2DBase {
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【0】
private:
	double time0, time1, time2, time3, time4, time5, time6;
public:
	InsBlobConnection();
	InsBlobConnection(ParamNamesBlob params);
	int ImageInputWidth;
	int ImageInputHeight;
private:
	double ProcessingTime = 0;
public:
	void SetParameters(ParamNamesBlob params);
	bool run_mask(cv::Mat& ImageInput);
	bool run_nomask(cv::Mat& ImageInput);
	double getProcessingTime();
private:
	Getcontours getcontoursobject;
public:
	int IfCountContours;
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
	//
	int InputDepth;       //0.8grey 1:16grey 
private:
	__m128i one_128_8 = _mm_set_epi8(1, 1, 1, 1, 1, 1, 1, 1,1, 1, 1, 1, 1, 1, 1, 1);
	__m128i fuone_128_8 = _mm_set_epi8(255, 255, 255, 255, 255, 255, 255, 255,255, 255, 255, 255, 255, 255, 255, 255);
	__m128i zeros = _mm_setzero_si128();
	__m128i multiparam_lo_128_8 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	__m128i multiparam_lo_hi_128_8 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	__m128i multiparam_1_8 = _mm_setr_epi8(-1, 0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14);
	__m128i multiparam_2_8 = _mm_setr_epi8(0, -1, 2, -1, 4, -1, 6, -1, 8, -1, 10, -1, 12, -1, 14, -1);
	__m128i multiparam_exchange_8 = _mm_setr_epi8(1, 0, 3, 2, 5, 4, 7, 6, 9, 8, 11, 10, 13, 12, 15, 14);
	__m128i fore_8;
	__m128i foresrli_8;
	__m128i back_8;
	__m128i backsrli_8;
	__m128i threshlow_8;
	__m128i threshhigh_8;
private:
	__m128i one_128_16 = _mm_set_epi16(1, 1, 1, 1, 1, 1, 1, 1);
	__m128i fuone_128_16 = _mm_set_epi16(255, 255, 255, 255, 255, 255, 255, 255);
	__m128i threshlow_16;
	__m128i threshhigh_16;
	__m128i move_16to8 =_mm_setr_epi8(1,3,5,7, 9, 11, 13, 15, -1, -1, -1, -1, -1, -1, -1, -1);


private:
	void ThresholdTraverve_128_8grey(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut, int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int GrayFg, int GrayBg);
	void ThresholdTraverve_Tail_128_8grey(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut, int ThreshLow, int ThreshHigh,
		int offset_mask_x, int offset_mask_y, int ThreshLowTail, int ThreshHighTail,
		int GrayFg, int GrayBg);
	//
	void ThresholdTraverve_128_nomask_8grey(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg);
	void ThresholdTraverve_Tail_128_nomask_8grey(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh,
		int ThreshLowTail, int ThreshHighTail,
		int GrayFg, int GrayBg);
	//
	void ThresholdTraverve_128_16grey(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut,
		int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int GrayFg, int GrayBg);
	void ThresholdTraverve_Tail_128_16grey(const cv::Mat& ImageInput, const cv::Mat& ImageMaskCut, int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int ThreshLowTail, int ThreshHighTail,
		int GrayFg, int GrayBg);
	void ThresholdTraverve_128_nomask_16grey(const cv::Mat& ImageInput,
		int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg);
	void ThresholdTraverve_Tail_128_nomask_16grey(const cv::Mat& ImageInput, int ThreshLow, int ThreshHigh, int ThreshLowTail, int ThreshHighTail,
		int GrayFg, int GrayBg);
private:
	bool IM_BoxBlur_8grey(const cv::Mat& ImageInput, cv::Mat& ImageResult, int Radius);
	bool IM_BoxBlur_16grey(const cv::Mat& ImageInput, cv::Mat& ImageResult, int Radius);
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
	uchar CountOstuThresh_8grey(const cv::Mat& image, float* hist);
	ushort CountOstuThresh_16grey(const cv::Mat& image, float* histogram);
	uchar CountIterationThresh_8grey(const cv::Mat& image);
	ushort CountIterationThresh_16grey(const cv::Mat& image);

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
	int AreaMin;
	int MaxResultsNum;
public:
	std::vector<Region> connections;
	std::vector<Region> connectionsMinAreaConfine;
	//
	std::vector<contoursofregion> contoursMinAreaConfine;
public:
	//[1]从灰度图中获得连通域
	bool GetConnections_FromGreyImage(cv::Mat& ImageInput, vector<Region>& connections, uchar threshLow, uchar threshHigh);
	bool GetConnections_FromGreyImage(cv::Mat& ImageInput, vector<Region>& connections, uchar threshLow, uchar threshHigh, int offsetx, int offsety, int MaxResultNums=-1);
	//[2]从二值图中获取连通域
	bool GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections);
	bool GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections, int offsetx, int offsety, int MaxResultNums=-1);
	//[3]游程形式转点集形式
	bool TransToRegion_Points(const vector<Region>& regions, vector<Region_Points>& region_points);
	bool TransToRegion(const vector<Region_Points>& region_points, vector<Region>& regions);

	bool TransToRegion_Points(const Region& region, Region_Points& region_point);
	bool TransToRegion(const Region_Points& region_point, Region& region);
	//[4]绘制连通域
	void DrawConnection(cv::Mat& ImageDisp, vector<Region>& connections);


	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【5】提取连通域特征值
private:
		MinAreaRotatedRectM minarearotatedrectmobj;
		PrincipalRotatedRect principalrotatedrectobj;
		AngleRotatedRect anglerotatedrectobj;
public:
	//blob特征
	vector<double> Areas;
	vector<double> Perimeters;
	vector<int>	   NumHoles;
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
	//
	vector <cv::Rect> ImageBoundingBoxes;                    //正交外接矩形
	vector <cv::RotatedRect> MinAreaBoundingBoxes;           //最小面积外接矩形
	vector <cv::RotatedRect> PrincipalBoundingBoxes;         //主轴外接矩形
	vector <cv::RotatedRect> BoundingBoxes;                  //指定角度外接矩形
	//
	//vector <cv::Point2d> Centers;                     //质心
public:
	//[1]中心
	bool countcenters( vector<Region_Points>& connections, vector<cv::Point2d>& Centers);
	bool countcenters( vector<Region>& connections, vector<cv::Point2d>& Centers);
	//[2]imageboundingbox
	bool countimageboundingboxes( vector<Region_Points>& connections, vector<cv::Rect>& Rectangle1s);
	bool countimageboundingboxes( vector<Region>& connections, vector<cv::Rect>& Rectangle1s);
	//[4]outercircle
	bool countoutercircles( vector<Region_Points>& connections, vector<InsCircle>& Outercircles);
	bool countoutercircles( vector<Region>& connections, vector<InsCircle>& Outercircles);
	//[5]innercircle
	bool countinnercircles( vector<Region_Points>& connections, vector<InsCircle>& Innercircles);
	bool countinnercircles( vector<Region>& connections, vector<InsCircle>& Innercircles);
	//[6]周长
	bool countperimeters( vector<Region_Points>& connections, vector<double>& ContLengths);
	bool countperimeters( vector<Region>& connections, vector<double>& ContLengths);
	//[7]主轴最小外接矩形
	//bool countprincipalboundingboxes(vector<Region_Points>& connections, vector<cv::Rect>& Rectangle1s);
	//bool countprincipalboundingboxes(vector<Region>& connections, vector<cv::Rect>& Rectangle1s);
	//[8]指定角度最小外接矩形
	//bool countboundingboxes(vector<Region_Points>& connections, vector<cv::Rect>& Rectangle1s);
	//bool countboundingboxes(vector<Region>& connections, vector<cv::Rect>& Rectangle1s);
	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【6】形状筛选算法
private:
		//形状筛选表
		vector<int> flagFeatures;   //按照ParamNames中的顺序，选中为1，未选中为0
		vector<double>  selectFeaturesLow;
		vector<double>  selectFeaturesHigh;
		vector<int> flagCountFeatures;   //按照ParamNames中的顺序，选中为1，未选中为0
public:
	bool SelectShape(Features_Blob Param, double Low, double High,int selectpattern);   //筛选模式：0：选中范围外，1：选中范围内
	bool CountShape(Features_Blob Param);
	bool SortShape(Features_Blob Param, int flag);  //flag==1:从大到小排列   flag==0:从小到大排列
	//
	bool GetSelectedContours();
public:
	bool CountArea();
	bool CountPerimeter();                //周长
	bool CountCircularityRMS();
	bool CountCircularity();
	bool CountCenter();
	bool CountImageBoundingbox();
	bool CountMinAreaBoundingbox();
	bool CountInertiaFeatures();
	bool CountNumHoles();
	//
	bool CountPrincipalBoundingbox();
	double angleBoundingbox;
	bool CountBoundingbox();   //指定角度外接矩形
public:
	vector<int> ContoursSelectindex;
	vector<contoursofregion> ContoursSelect;
	vector<int> IfSelectedContours;
	//
	vector<int> SortContourIndexs;



	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【7】连通域配套算法
public:
	//[1]connection
	bool connection(const Region_Points connectionInput, vector<Region_Points>& connections_Map);
	bool connection(const Region connectionInput, vector<Region>& connections_Map);
	bool connection_4(const Region connectionInput, vector<Region>& connections);
	bool connection(const vector<Region>& connectionInputs, vector<Region>& connections);
	//[2]union1
	bool union1(const vector<Region_Points>& connectionsInput, Region_Points& connectionOutput);
	bool union1(const vector<Region>& connectionsInput, Region& connectionOutput);

	//[3]union2
	bool union2(const vector<Region_Points>& connectionsInput1, const  vector<Region_Points>& connectionsInput2, Region_Points& connectionOutput);
	bool union2(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, Region& connectionOutput);
	bool union2(const Region& connectionsInput1, const vector<Region>& connectionsInput2, Region& connectionOutput);
	bool union2(const vector<Region>& connectionsInput1, const Region& connectionsInput2, Region& connectionOutput);
	bool union2(const Region& connectionsInput1, const Region& connectionsInput2, Region& connectionOutput);
	//[4]get_holes
	bool getholes(const vector<Region>& connectionsInput1, vector<Region>& connectionOutput);
	bool getholes(const Region connectionsInput1, vector<Region>& connectionOutput);

	//[4]intersection
	bool intersection(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<Region>& connectionOutput);
	bool intersection(const Region connectionsInput1, Region connectionsInput2, vector<Region>& connectionOutput);
	//halcon风格的intersection,输入一组连通域，输出为每个连通域填充的结果与输入连通域一一对应
	bool intersection_h(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<vector<Region>>& connectionOutput);



	//[5]difference
	bool difference(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<Region>& connectionOutput);
	bool difference(const Region connectionsInput1, const  Region connectionsInput2, vector<Region>& connectionOutput);
	//halcon风格的difference,输入一组连通域，输出为每个连通域填充的结果与输入连通域一一对应
	bool difference_h(const vector<Region>& connectionsInput1, const vector<Region>& connectionsInput2, vector<vector<Region>>& connectionOutput);


	//[6]fill_up
	bool fill_up(const vector<Region>& connectionsInput, vector<Region>& connectionOutput);
	bool fill_up(const  Region connectionsInput, Region& connectionOutput);
	//halcon风格的fill_up,输入一组连通域，输出为每个连通域填充的结果与输入连通域一一对应
	bool fill_up_h(const vector<Region>& connectionsInput, vector<Region>& connectionOutput);

	//[7]select_shape_proto
	//[8]select_shape
	//[9]boundary（inner/inner_holes）
private:
	OBB obb;
	InsCircle countmaxcircle( vector<cv::Point>& contour);
	//cv::RotatedRect countminareaboundingbox(vector<cv::Point>& contour);
	cv::Rect countimageboundingbox( vector<cv::Point>& contour);
	cv::Rect countimageboundingbox( Region region);
	bool countmaxmin_rownum_colnum( Region connectionsInput1, int& minrownum, int& maxrownum, int& mincolnum, int& maxcolnum);




	//-----------------------------------------------------------------------------------------------------------------------------------------------------------【备份】提取连通域：vector<Region_Points>
public:
	//[1]从灰度图中获得连通域
	bool GetConnections_FromGreyImage(const cv::Mat& ImageInput, vector<Region_Points>& connections, uchar threshLow, uchar threshHigh);
	//[2]从二值图中获取连通域
	bool GetConnections_From01Image(const cv::Mat& ImageInput, vector<Region_Points>& connections);
	//[3]绘制连通域
	void DrawConnection(cv::Mat& ImageDisp, vector<Region_Points>& connections);
	void DrawConnection(cv::Mat& ImageDisp, Region& connection);

};






