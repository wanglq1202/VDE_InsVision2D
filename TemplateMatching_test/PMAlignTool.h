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
	int Get_Shape_Model_Contours(Shape_Contours &Contours, int Level);
	int Get_Shape_Model_Params(int *NumLevels, float *AngleStart, float *AngleExtent, float *AngleStep, float *ScaleMin, float *ScaleMax, float *ScaleStep, int *LowThreshold, int *HighThreshold, int *Metric, int *MinContrast);
	int Create_Scaled_Shape_Model(HBitmap *Template, HBitmap *Mask, int& NumLevelsOut);
	int Find_Scaled_Shape_Model(HBitmap *Src, int& NumMatchesResult, int& NumLevelsResult, float *Row, float *Column, float *Angle, float *Scale, float *Score);

public:
	//zhangyuantestfunctions
	int TM_Edge_Sobel_Src(HBitmap Src, HBitmap Mask, float *GradientX, float *GradientY, int MinContrast);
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
private:
	double start, time0, time1, time2, time3, time4, time5, time6;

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
	vector<cv::Rect> roi__Pyramids;
};




int __cdecl TM_ComparisonFunction(const void *X, const void *Y);
int __cdecl TM_ComparePolygonClockwise(const void *X, const void *Y);
int __cdecl TM_ComparePolygonCounterClockwise(const void *X, const void *Y);
void TM_SortPolygon(PointF *Polygon, int Amount, bool Clockwise);





//	矩阵转置
inline void PMAlignTool::TM_Transpose_Matrix(double *A, double *B, int M, int N)
{
	for (int Y = 0; Y < N; Y++)
	{
		for (int X = 0; X < M; X++)
		{
			B[Y * M + X] = A[X * N + Y];
		}
	}
}

//	矩阵乘法, A的大小为I*J,B的大小为J*K，C的大小为I*K
inline void PMAlignTool::TM_Mul_Matrix(double *A, double *B, double *C, int I, int J, int K)
{
	for (int Y = 0; Y < I; Y++)
	{
		for (int X = 0; X < K; X++)
		{
			double Temp = 0;
			for (int Z = 0; Z < J; Z++)
			{
				Temp += A[Y * J + Z] * B[Z * K + X];
			}
			if (fabs(Temp) < 1E-10)	Temp = 0;
			C[Y * K + X] = Temp;
		}
	}
}


//	 Facet 亚像素计算，此部分代码摘选自github某个亚像素检测的算法，目前没找到具体的链接了
inline void PMAlignTool::TM_Get2ndFacetModelIn3x3(float *Mag, float *T)
{
	T[0] = (-Mag[0] + 2.0f * Mag[1] - Mag[2] + 2.0f * Mag[3] + 5.0f * Mag[4] + 2.0f * Mag[5] - Mag[6] + 2.0f * Mag[7] - Mag[8]) / 9.0f;
	T[1] = (-Mag[0] + Mag[2] - Mag[3] + Mag[5] - Mag[6] + Mag[8]) / 6.0f;
	T[2] = (Mag[6] + Mag[7] + Mag[8] - Mag[0] - Mag[1] - Mag[2]) / 6.0f;
	T[3] = (Mag[0] - 2.0f * Mag[1] + Mag[2] + Mag[3] - 2.0f * Mag[4] + Mag[5] + Mag[6] - 2.0f * Mag[7] + Mag[8]) / 6.0f;
	T[4] = (-Mag[0] + Mag[2] + Mag[6] - Mag[8]) / 4.0f;
	T[5] = (Mag[0] + Mag[1] + Mag[2] - 2.0f * (Mag[3] + Mag[4] + Mag[5]) + Mag[6] + Mag[7] + Mag[8]) / 6.0f;
}




inline void PMAlignTool::TM_Eigenvals(float *a, float Eigval[2], float Eigvec[2][2])
{
	//	derivatives
	//	fx = a[1], fy = a[2]
	//	fxy = a[4]
	//	fxx = 2 * a[3]
	//	fyy = 2 * a[5]
	float dfdrc = a[4];
	float dfdcc = a[3] * 2.0f;
	float dfdrr = a[5] * 2.0f;
	float theta, t, c, s, e1, e2, n1, n2; /* , phi; */

	//	Compute the eigenvalues and eigenvectors of the Hessian matrix. 
	if (dfdrc != 0.0f)
	{
		theta = 0.5f * (dfdcc - dfdrr) / dfdrc;
		t = 1.0f / (TM_AbsF(theta) + sqrtf(theta*theta + 1.0f));
		if (theta < 0.0) t = -t;
		c = 1.0f / sqrtf(t*t + 1.0f);
		s = t * c;
		e1 = dfdrr - t * dfdrc;
		e2 = dfdcc + t * dfdrc;
	}
	else
	{
		c = 1.0f;
		s = 0.0f;
		e1 = dfdrr;
		e2 = dfdcc;
	}
	n1 = c;
	n2 = -s;

	//	If the absolute value of an eigenvalue is larger than the other, put that
	//	eigenvalue into first position.  If both are of equal absolute value, put
	//	the negative one first. 
	if (fabs(e1) > fabs(e2))
	{
		Eigval[0] = e1;
		Eigval[1] = e2;
		Eigvec[0][0] = n1;
		Eigvec[0][1] = n2;
		Eigvec[1][0] = -n2;
		Eigvec[1][1] = n1;
	}
	else if (fabs(e1) < fabs(e2))
	{
		Eigval[0] = e2;
		Eigval[1] = e1;
		Eigvec[0][0] = -n2;
		Eigvec[0][1] = n1;
		Eigvec[1][0] = n1;
		Eigvec[1][1] = n2;
	}
	else
	{
		if (e1 < e2)
		{
			Eigval[0] = e1;
			Eigval[1] = e2;
			Eigvec[0][0] = n1;
			Eigvec[0][1] = n2;
			Eigvec[1][0] = -n2;
			Eigvec[1][1] = n1;
		}
		else
		{
			Eigval[0] = e2;
			Eigval[1] = e1;
			Eigvec[0][0] = -n2;
			Eigvec[0][1] = n1;
			Eigvec[1][0] = n1;
			Eigvec[1][1] = n2;
		}
	}
}


