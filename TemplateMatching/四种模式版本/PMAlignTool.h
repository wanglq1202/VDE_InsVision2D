#pragma once
#include"Utility.h"
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"
#include"blobassisttypes.h"


struct PMAlignToolParameters_train {
	//trainparameters
	int  NumLevels_train;   //&
	float AngleStart_train;
	float AngleExtent_train;
	float AngleStep_train;
	float ScaleMin_train;
	float ScaleMax_train;
	float ScaleStep_train;
	int Optimization_train;
	int Metric_train;
	int LowThreshold_train;
	int HighThreshold_train;
	int MinContrast_train;
	int MinComponentSize_train;
	int Pregeneration_train;
	//20240913异步缩放
	float ScaleCMin_train;
	float ScaleCMax_train;
	float ScaleCStep_train;
};

struct PMAlignToolParameters_run {
	//runparameters
	float AngleStart_run;
	float AngleExtent_run;
	float ScaleMin_run;
	float ScaleMax_run;
	float MinScore_run;
	int NumMatches_run;   ///&
	float MaxOverlap_run;
	int SubPixel_run;
	int NumLevels_run;     //&
	float Greediness_run;
	//20240913异步缩放
	float ScaleCMin_run;
	float ScaleCMax_run;
	//
	float AngleStep_run;
	float ScaleStep_run;
	float ScaleCStep_run;

};



class PMAlignTool :public InsVision2DBase {     //:public InsVision2DBase
public:
	PMAlignTool();
	void setparameters_train(PMAlignToolParameters_train params);
	void setparameters_run(PMAlignToolParameters_run params);
public:
	void Clear_Shape_Model();
	int Get_Shape_Model_Contours(Shape_Contours &Contours, int Level);
	int Get_Shape_Model_Params(int *NumLevels, float *AngleStart, float *AngleExtent, float *AngleStep, float *ScaleMin, float *ScaleMax, float *ScaleStep, int *LowThreshold, int *HighThreshold, int *Metric, int *MinContrast);
	int Create_Scaled_Shape_Model(HBitmap *Template, HBitmap *Mask, int& NumLevelsOut);
public:
	int Find_Scaled_Shape_Model_original(HBitmap *Src, int& NumMatchesResult, int& NumLevelsResult, float *Row, float *Column, float *Angle, float *Scale, float *Score);
	int Find_Scaled_Shape_Model_max(HBitmap *Src, int& NumMatchesResult, int& NumLevelsResult, float *Row, float *Column, float *Angle, float *Scale, float *Score);
	int Find_Scaled_Shape_Model_quickmax(HBitmap *Src, int& NumMatchesResult, int& NumLevelsResult, float *Row, float *Column, float *Angle, float *Scale, float *Score);
	int Find_Scaled_Shape_Model_quick(HBitmap *Src, int& NumMatchesResult, int& NumLevelsResult, float *Row, float *Column, float *Angle, float *Scale, float *Score);

public:
	//zhangyuantestfunctions
	int TM_Edge_Sobel_Src(HBitmap Src, HBitmap Mask, float *GradientX, float *GradientY, int MinContrast);
	bool Thiningzhangyuan(cv::Mat& srcImg);
	//
	int TM_Edge_Sobel_Src_train(HBitmap Src, float *Gradient);
public:
	IntPtr ModelID;
	IntPtr ModelIDtoFind;
	int isrunning = 0;
	int istraining = 0;
public:
	//trainparameters
	int  NumLevels_train;   //&
	float AngleStart_train;
	float AngleExtent_train;
	float AngleStep_train;
	float ScaleMin_train;
	float ScaleMax_train;
	float ScaleStep_train;
	int Optimization_train;
	int Metric_train;
	int LowThreshold_train;
	int HighThreshold_train;
	int MinContrast_train;
	int MinComponentSize_train;
	int Pregeneration_train;
	//
	float ScaleCMin_train;
	float ScaleCMax_train;
	float ScaleCStep_train;

	//runparameters
	float AngleStart_run;
	float AngleExtent_run;
	float ScaleMin_run;
	float ScaleMax_run;
	float MinScore_run;
	int NumMatches_run;   //&
	float MaxOverlap_run;
	int SubPixel_run;
	int NumLevels_run;    //&
	float Greediness_run;
	//
	float ScaleCMin_run;
	float ScaleCMax_run;
	//
	volatile double  start, time0, time1, time2, time3, time4, time5, time6;

private:
	//创建模版调用的函数
	int TM_GetAutoContrast(HBitmap Template, int &Contrast);
	int TM_GetAutoPyramidLevelS(HBitmap Template);
	float TM_GetAutoAngleStep(HBitmap Template);
	void TM_CorrectAngle(float &AngleStart, float &AngleExtent, float &AngleStep);
	int TM_GaussBlur(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, float Radius);
	int TM_CreateGaussPyramid(HBitmap Src, HBitmap *GaussPyramid, int Level, bool KeepLowestLevel);
	void TM_FreeGaussPyramid(HBitmap *GaussPyramid, int Level, bool KeepLowestLevel);
	void TM_DownSample(HBitmap Src, HBitmap Dest);
	int TM_Threshold(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Threshold);
	int TM_Dilate_3x3(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride);
	int TM_GetRotateImageInfo_WithBaseInfo(Shape_Contours SC, float Angle, float ScaleR, float ScaleC, bool RemoveDuplicates, bool ReallocMemory, Shape_RotatedTemplate &NSRT);
	int TM_GetAutoScaleStep(HBitmap Template, HBitmap TemplateB, HBitmap Mask, float &ScaleRStep, float &ScaleCStep);
	int TM_Canny(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int LowThreshold, int HighThreshold);
	int TM_Canny_zytest(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int LowThreshold, int HighThreshold, int radius);

	void TM_CorrectScale(float &ScaleMin, float &ScaleMax, float &ScaleStep);
	int IM_Create_Shape_Model_Contours(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours);


	int TM_ClearComponentLessThanSpecificSize(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount);
	int TM_GetSubPixelPos(unsigned char *Src, unsigned char *Canny, int Width, int Height, int Stride, float *&PointX, float *&PointY, float *&Angle, int &Amount);


	inline void TM_Get2ndFacetModelIn3x3(float *Mag, float *T);
	inline void TM_Eigenvals(float *a, float Eigval[2], float Eigvec[2][2]);
	int TM_Shape_SelectScatteredFeatures_Linemod(float *PosX, float *PosY, float *Angle, int &Amount, int Num_Features);
private:
	//运行检测调用的函数
	int TM_Edge_Sobel_Src(HBitmap Src, float *GradientX, float *GradientY, int MinContrast);
	float TM_GetMinScore(float MinScore, int NumLevel, int MaxLevel, float Cof = 0.93);
	int TM_Shape_MatchTemplate_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, float *Score);
	void TM_GetGreedinessThreshold(float Greediness, float MinScore, int PointAmount, float *Threshold);
	int TM_MaxFilter5X5_F(float *Src, float *Dest, int Width, int Height);
	void TM_GetSinglePointScore_Fast(float *GradX_S, float *GradY_S, int *Offset, int SrcPos, float *GradX_T, float *GradY_T, int Metric, int PointAmount, float &Score);
	float TM_GetOverlapRectangleArea(PointF C1, int W1, int H1, float A1, PointF C2, int W2, int H2, float A2);
	float TM_GetOverlapRectangleArea(PointF P1[4], PointF P2[4]);
	void  TM_GetRotateRectanglePoint(PointF Center, PointF *Corner, int Width, int Height, float Angle);
	PointF  TM_GetRotatePoint(PointF Center, PointF P, float Angle);
	void  TM_IntersectionPolygon(PointF *P1, PointF *P2, PointF *P, int Amount1, int Amount2, int &Amount);
	bool TM_IsPointInsidePolygon(PointF pt, PointF* polygon, int count);
	//
	bool   TM_LineCross(LineF Line1, LineF Line2, PointF &CrossPoint);
	float TM_VectorCross2d(PointF A, PointF B);
	float TM_GetPolygonArea(PointF *Polygon, int Amount);
	void TM_GetFourPointScore_Fast_Greed(float *GradX_S, float *GradY_S, int *Offset, int SrcPos, float *GradX_T, float *GradY_T, int Metric, int PointAmount, float *Threshold, float &Score0, float &Score1, float &Score2, float &Score3);
	int TM_Shape_UpdateLocalMaxInfo_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR);
	
	int TM_Shape_UpdateLocalMaxInfo_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR,
		vector<cv::Vec6f>& zhangyuanresults);
	
	
	
	int TM_Shape_CalcPointScore(HBitmap Src, Shape_RotatedTemplate NSRT, int PointX, int PointY, float *GradX_S, float *GradY_S, int Metric, float &Score);
	int TM_SubPixel1D(float Pos0, float Pos1, float Pos2, float Value0, float Value1, float Value2, float &Pos);
	inline void TM_Transpose_Matrix3X3(double *A, double *B);
	inline void TM_Mul_Matrix3X3(double *A, double *B, double *C);
	//LUP求解方程
	inline void TM_LUP_Solve(double *L, double *U, int *P, double *B, double *LUP, int N);
	//LUP求逆(将每列b求出的各列x进行组装)
	int TM_InvMatrix(double *A, double *Inv, int N);
	//LUP分解
	int TM_LUP_Descomposition(double *A, double *L, double *U, int *P, int N);
	inline void TM_Mul_Matrix3X1(double *A, double *B, double *C);
	int TM_SubPixel2D(float CenterX, float CenterY, const float Value[9], float &NewCenterX, float &NewCenterY);
	int TM_SubPixel2D_5x5(float CenterX, float CenterY, const float Value[25], float &NewCenterX, float &NewCenterY);
	inline void TM_Transpose_Matrix(double *A, double *B, int M, int N);
	inline void TM_Mul_Matrix(double *A, double *B, double *C, int I, int J, int K);
private:

	__m128i zero = _mm_setzero_si128();
	__m128 twof = _mm_set1_ps(2.0f);
	__m128 onehalf = _mm_set1_ps(1.5f);
	__m128 zerof = _mm_setzero_ps();
	__m128i fuone = _mm_set1_epi8(-1);
	__m128i one = _mm_set1_epi8(1);
	__m128i tocompare = _mm_set_epi8(
		0, 0, 0, 0,
		0, 0, 0, 0, 1, 1, 1, 1,
		1, 1, 1, 1);
	bool  is_first_8bytes_all_ones(__m128i value);
	__m128i outside = _mm_set_epi8(0, 0, 0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0,
		0, 0, 0, 0);
	//sobel相关
	__m128i ones_ = _mm_set1_epi8(1);
	__m128i Invones_ = _mm_set1_epi8(-1);
	__m128i Inv254_ = _mm_set1_epi16(2 | (-2 << 8));
	__m128 zeros_ = _mm_setzero_ps();
private:
	vector<cv::Rect> roi__Pyramids;
	//
	cv::Point2f pointlefttop_train;


	//【颗粒度测试代码】
public:
	vector<int> GranularitySize;
	int Create_Scaled_Shape_Model_granularity(HBitmap *Template_, HBitmap *Mask_, int& NumLevelsOut);
	void Clear_ScaledShape_Model_granularity(Shape_Model *NM);
	int Find_Scaled_Shape_Model_granularity(HBitmap *Src, int& NumMatchesResult, int& NumLevelsResult, float *Row, float *Column, float *Angle, float *Scale, float *Score);
	int TM_CreateGaussGranularity(HBitmap Src, HBitmap *GaussGranularity, int granularitysize);
	int IM_Create_Shape_Model_Contours_none(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours);
	int TM_CreateGaussGranularity(HBitmap Src, HBitmap *GaussGranularity, vector<int> granularitysize);
	int TM_Shape_UpdateLocalMaxInfo_noGreed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR);
	int TM_Shape_UpdateLocalMaxInfo_noGreed_SSE(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR);
public:
	float AngleStep_run;
	float ScaleStep_run;
	float ScaleCStep_run;
	//train时算出来备用
	float AngleStep_auto;
	float ScaleStep_auto;
	float ScaleCStep_auto;
	//记录各个金字塔层的自动步长
	vector<float> AngleSteps_auto;
	vector<float> ScaleSteps_auto;
	vector<float> ScaleCSteps_auto;
	vector<float> Contrasts_auto;
	//
	void Clear_Shape_Model_steprun();
	int  Get_Shape_Model_Contours_steprun(Shape_Contours &Contours, int Level);
	//void ProcessBlock(int startY, int endY, HBitmap& Src, float* GradientX, float* GradientY, int MinContrast);
	//void TM_Edge_Sobel_Src_MT(HBitmap Src, float* GradientX, float* GradientY, int MinContrast);
	bool GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections, int offsetx, int offsety, int MaxResultNums);
	void  DrawConnection(cv::Mat& ImageDisp, Region& connection, int grayval);
	int IM_Create_Shape_Model_Contours_reference(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours);
	//测试
	int FeatureLength = 1;
	int PyramidLevelLow = 0;
	int PyramidLevelHigh = 0;
	int IM_Create_Shape_Model_Contours_Level0(HBitmap Template, HBitmap TemplateB, HBitmap Mask, HBitmap Canny, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours);
	//
	std::vector<cv::Point2f> getRotatedRectVertices(cv::Point2f center, float width, float height, float angle);
	float computeIntersectionArea(const cv::RotatedRect& rect1, const cv::RotatedRect& rect2);


public:
   double start_, time0_, time1_, time2_, time3_, time4_, time5_, time6_;




public:
//测试函数
	void  TM_GetEightPointScore_Fast_Greed(float *GradX_S, float *GradY_S, int *Offset, int SrcPos,
		float *GradX_T, float *GradY_T, int Metric, int PointAmount, float *Threshold,
		float &Score0, float &Score1, float &Score2, float &Score3,
		float &Score4, float &Score5, float &Score6, float &Score7);
	void TM_GetGreedinessThreshold_avx(float Greediness, float MinScore, int PointAmount, float *Threshold);
	int  NumLevels_Lowest;

};



int __cdecl TM_ComparisonFunction(const void *X, const void *Y);
int __cdecl TM_ComparePolygonClockwise(const void *X, const void *Y);
int __cdecl TM_ComparePolygonCounterClockwise(const void *X, const void *Y);
void TM_SortPolygon(PointF *Polygon, int Amount, bool Clockwise);
int lowerPowerOfTwo(int num);