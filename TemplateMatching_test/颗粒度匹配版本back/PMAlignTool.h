#pragma once
#include"Utility.h"
#include"FunctionBase.h"
#include"InsDefineBase.h"
#include"InsVision2DBase.h"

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
};



class PMAlignTool :public InsVision2DBase {     //:public InsVision2DBase
public:
	PMAlignTool();
	void setparameters_train(PMAlignToolParameters_train params);
	void setparameters_run(PMAlignToolParameters_run params);
public:
	void Clear_Shape_Model();
	void Clear_Shape_Model(Shape_Model*& NM__, int modeltype, int NMSize);
	int Get_Shape_Model_Contours(Shape_Contours &Contours, int Level);
	int Get_Shape_Model_Params(int *NumLevels, float *AngleStart, float *AngleExtent, float *AngleStep, float *ScaleMin, float *ScaleMax, float *ScaleStep, int *LowThreshold, int *HighThreshold, int *Metric, int *MinContrast);
	int Create_Scaled_Shape_Model(HBitmap *Template, HBitmap *Mask, int& NumLevelsOut);
	int Find_Scaled_Shape_Model(HBitmap *Src, int& NumMatchesResult, int& NumLevelsResult, float *Row, float *Column, float *Angle, float *Scale, float *Score);
public:
	int Find_Scaled_Shape_Model_bak(HBitmap *Src, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score);
	int Create_Aniso_Shape_Model(HBitmap *Template, HBitmap *Mask, int &NumLevelsOut);
public:
	//zhangyuantestfunctions
	int TM_Edge_Sobel_Src(HBitmap Src, HBitmap Mask, float *GradientX, float *GradientY, int MinContrast);
	int Create_Shape_Model(HBitmap *Template, HBitmap *Mask, int &NumLevelsOut);
	int Find_Shape_Model(HBitmap *Src, int &NumMatchesResult, int &NumLevelsOut, float *Row, float *Column, float *Angle, float *Score);
	int Find_Aniso_Shape_Model(HBitmap *Src, int &NumMatchesResult, int &NumLevelsOut, float *Row, float *Column, float *Angle, float *ScaleR, float *ScaleC, float *Score);
	int Find_Shape_Model_bak(HBitmap *Src, int &NumMatchesOut, int &NumLevelsOut, float *Row, float *Column, float *Angle, float *Score);
	int Find_Aniso_Shape_Model_bak(HBitmap *Src, int &NumMatchesResult, int &NumLevelsOut, float *Row, float *Column, float *Angle, float *ScaleR, float *ScaleC, float *Score);
public:
	IntPtr ModelID;
	IntPtr ModelIDtoFind;
	int isrunning = 0;
	int istraining = 0;
private:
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
private:
	//创建模版调用的函数
	int TM_GetAutoContrast(HBitmap Template, int &Contrast);
	int TM_GetAutoPyramidLevelS(HBitmap Template);
	float TM_GetAutoAngleStep(HBitmap Template);
	void TM_CorrectAngle(float &AngleStart, float &AngleExtent, float &AngleStep);
	int TM_GaussBlur(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, float Radius);
	int TM_CreateGaussPyramid(HBitmap Src, HBitmap *GaussPyramid, int Level, bool KeepLowestLevel);
	int TM_GetPyramidRect(cv::Rect roi_comparetodilate, int Level, cv::Rect & recttemp);

	void TM_FreeGaussPyramid(HBitmap *GaussPyramid, int Level, bool KeepLowestLevel);
	void TM_DownSample(HBitmap Src, HBitmap Dest);
	int TM_Threshold(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Threshold);
	int TM_Dilate_3x3(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride);
	int TM_GetRotateImageInfo_WithBaseInfo(Shape_Contours SC, float Angle, float ScaleR, float ScaleC, bool RemoveDuplicates, bool ReallocMemory, Shape_RotatedTemplate &NSRT);
	int TM_GetAutoScaleStep(HBitmap Template, HBitmap TemplateB, HBitmap Mask, float &ScaleRStep, float &ScaleCStep);
	int TM_Canny(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int LowThreshold, int HighThreshold);
	int TM_Canny_zytest(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int LowThreshold, int HighThreshold, int radius);

	void TM_CorrectScale(float &ScaleMin, float &ScaleMax, float &ScaleStep);
	int IM_Create_Shape_Model_Contours(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours, cv::Rect roi);


	int TM_ClearComponentLessThanSpecificSize(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount);
	int TM_GetSubPixelPos(unsigned char *Src, unsigned char *Canny, int Width, int Height, int Stride, float *&PointX, float *&PointY, float *&Angle, int &Amount);
	int TM_GetSubPixelPos_zytest(unsigned char *Src, unsigned char *Canny, int Width, int Height, int Stride, float *&PointX, float *&PointY, float *&Angle, int &Amount, int HighThreshold);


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
	void  TM_GetRotateRectanglePoint(PointF Center, PointF *Corner, int Width, int Height, float Angle);
	PointF  TM_GetRotatePoint(PointF Center, PointF P, float Angle);
	void  TM_IntersectionPolygon(PointF *P1, PointF *P2, PointF *P, int Amount1, int Amount2, int &Amount);
	bool   TM_LineCross(LineF Line1, LineF Line2, PointF &CrossPoint);
	float TM_VectorCross2d(PointF A, PointF B);
	float TM_GetPolygonArea(PointF *Polygon, int Amount);
	bool TM_IsPointInsidePolygon(PointF P, PointF *Polygon, int Amount);
	void TM_GetFourPointScore_Fast_Greed(float *GradX_S, float *GradY_S, int *Offset, int SrcPos, float *GradX_T, float *GradY_T, int Metric, int PointAmount, float *Threshold, float &Score0, float &Score1, float &Score2, float &Score3);
	int TM_Shape_UpdateLocalMaxInfo_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR);
	int TM_Shape_UpdateLocalMaxInfo_25(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, MatchResult &MR);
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
	inline void TM_Transpose_Matrix(double *A, double *B, int M, int N);
	inline void TM_Mul_Matrix(double *A, double *B, double *C, int I, int J, int K);
	bool Thiningzhangyuan(cv::Mat& srcImg);
private:
	double start, time0, time1, time2, time3, time4, time5, time6;
	double start__, time0__, time1__, time2__, time3__, time4__, time5__, time6__;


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
private:
	cv::Rect roi_comparetodilate;
private:
	//颗粒度测试
	int TM_CreateGaussResizeImage(HBitmap Src, HBitmap *ResizePyramid, int granularitySizeMax);
	int TM_CreateGaussResizeImage(HBitmap Src, HBitmap& ResizePyramid, int granularitySize);
	int TM_GetResizeRect(cv::Rect roi_comparetodilate, int granularitySize, cv::Rect & recttemp);
	int TM_Shape_UpdateLocalMaxInfo(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, MatchResult &MR);
	int IM_Create_Shape_Model_Contours_none(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours, cv::Rect roi, int GranularitySize);
	int TM_Shape_UpdateLocalMaxInfo_SSE(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, MatchResult &MR);
	//
	vector<cv::Rect> roi__Pyramids;
	vector<int> GranularityTrain;
	vector<cv::Point2f> GranularityOffset;
};




int __cdecl TM_ComparisonFunction(const void *X, const void *Y);
int __cdecl TM_ComparePolygonClockwise(const void *X, const void *Y);
int __cdecl TM_ComparePolygonCounterClockwise(const void *X, const void *Y);
void TM_SortPolygon(PointF *Polygon, int Amount, bool Clockwise);