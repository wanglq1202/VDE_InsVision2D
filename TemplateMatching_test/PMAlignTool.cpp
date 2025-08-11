#include"pch.h"
#include"PMAlignTool.h"


PMAlignTool::PMAlignTool() {
	this->ModelID = 0;
	//trainparameters
	this->NumLevels_train = 0;
	this->AngleStart_train = 0;
	this->AngleExtent_train = 0;
	this->AngleStep_train = 0;
	this->ScaleMin_train = 0;
	this->ScaleMax_train = 0;
	this->ScaleStep_train = 0.1;
	this->Optimization_train = 0;
	this->Metric_train = 0;
	this->LowThreshold_train = 0;
	this->HighThreshold_train = 0;
	this->MinContrast_train = 0;
	this->MinComponentSize_train = 0;
	this->Pregeneration_train = 0;
	//
	this->ScaleCMin_train = 0;
	this->ScaleCMax_train = 0;
	this->ScaleCStep_train = 0.1;
	//runparameters
	this->AngleStart_run = 0;
	this->AngleExtent_run = 0;
	this->ScaleMin_run = 0;
	this->ScaleMax_run = 0;
	this->MinScore_run = 0;
	this->NumMatches_run = 0;
	this->MaxOverlap_run = 0;
	this->SubPixel_run = 0;
	this->NumLevels_run = 0;
	this->Greediness_run = 0;
	//
	this->ScaleCMin_run = 0;
	this->ScaleCMax_run = 0;
	//
	this->isrunning = 0;
	this->istraining = 0;
}





void PMAlignTool::setparameters_train(PMAlignToolParameters_train params) {
	this->ModelID = 0;
	//trainparameters
	this->NumLevels_train = params.NumLevels_train;
	this->AngleStart_train = params.AngleStart_train;
	this->AngleExtent_train = params.AngleExtent_train;
	this->AngleStep_train = params.AngleStep_train;
	this->ScaleMin_train = params.ScaleMin_train;
	this->ScaleMax_train = params.ScaleMax_train;
	this->ScaleStep_train = params.ScaleStep_train;
	this->Optimization_train = params.Optimization_train;
	this->Metric_train = params.Metric_train;
	this->LowThreshold_train = params.LowThreshold_train;
	this->HighThreshold_train = params.HighThreshold_train;
	this->MinContrast_train = params.MinContrast_train;
	this->MinComponentSize_train = params.MinComponentSize_train;
	this->Pregeneration_train = params.Pregeneration_train;
	//
	this->ScaleCMin_train = params.ScaleCMin_train;
	this->ScaleCMax_train = params.ScaleCMax_train;
	this->ScaleCStep_train = params.ScaleCStep_train;

}



void PMAlignTool::setparameters_run(PMAlignToolParameters_run params) {
	//runparameters
	this->AngleStart_run = params.AngleStart_run;
	this->AngleExtent_run = params.AngleExtent_run;
	this->ScaleMin_run = params.ScaleMin_run;
	this->ScaleMax_run = params.ScaleMax_run;
	this->MinScore_run = params.MinScore_run;
	this->NumMatches_run = params.NumMatches_run;
	this->MaxOverlap_run = params.MaxOverlap_run;
	this->SubPixel_run = params.SubPixel_run;
	this->NumLevels_run = params.NumLevels_run;
	this->Greediness_run = params.Greediness_run;
	//
	this->ScaleCMin_run = params.ScaleCMin_run;
	this->ScaleCMax_run = params.ScaleCMax_run;
}




void PMAlignTool::Clear_Shape_Model()
{
	if (this->isrunning == 1) {
		return;
	}
	if (this->ModelID != 0)
	{
		int Flag = ((int *)this->ModelID)[0];
		//	Shape_Model		Scaled_Shape_Model		Aniso_Shape_Model
		if ((Flag == 20230101) || (Flag == 20230202) || (Flag == 20230303))
		{
			Shape_Model *NM = (Shape_Model *)this->ModelID;
			//	节点数据
			if (NM->Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM->Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM->Node[Y].Angle != NULL)	std::free(NM->Node[Y].Angle);
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM->Node[Y].ScaleR != NULL)	std::free(NM->Node[Y].ScaleR);
					if (NM->Node[Y].ScaleC != NULL)	std::free(NM->Node[Y].ScaleC);
					if (NM->Node[Y].NSRT != NULL)
					{
						if (NM->Pregeneration != 0)						//	预生成部分的数据
						{
							int Amount = 0;
							if (Flag == 20230101)						//	Shape_Model
								Amount = NM->Node[Y].AngleAmount;
							else if (Flag == 20230202)					//	Scaled_Shape_Model
								Amount = NM->Node[Y].AngleAmount * NM->Node[Y].ScaleRAmount;
							else if (Flag == 20230303)					//	Aniso_Shape_Model
								Amount = NM->Node[Y].AngleAmount * NM->Node[Y].ScaleRAmount * NM->Node[Y].ScaleCAmount;
							for (int X = 0; X < Amount; X++)
							{
								if (NM->Node[Y].NSRT[X].PosX != NULL)		std::free(NM->Node[Y].NSRT[X].PosX);
								if (NM->Node[Y].NSRT[X].PosY != NULL)		std::free(NM->Node[Y].NSRT[X].PosY);
								if (NM->Node[Y].NSRT[X].GradientX != NULL)	std::free(NM->Node[Y].NSRT[X].GradientX);
								if (NM->Node[Y].NSRT[X].GradientY != NULL)	std::free(NM->Node[Y].NSRT[X].GradientY);
							}
						}
						std::free(NM->Node[Y].NSRT);
					}
				}
				std::free(NM->Node);
			}
			//	轮廓数据
			if (NM->Contours != NULL)
			{
				for (int Y = 0; Y < NM->NumLevels; Y++)
				{
					if (NM->Contours[Y].PosX != NULL)	std::free(NM->Contours[Y].PosX);
					if (NM->Contours[Y].PosY != NULL)	std::free(NM->Contours[Y].PosY);
					if (NM->Contours[Y].Angle != NULL)	std::free(NM->Contours[Y].Angle);
				}
				std::free(NM->Contours);
			}
			//	注意把这些数据全部清0，免得小人不小心有利用
			memset(NM, 0, sizeof(Shape_Model));
			std::free((void *)this->ModelID);
			this->ModelID = 0;
		}
	}
}




int  PMAlignTool::Get_Shape_Model_Contours(Shape_Contours &Contours, int Level)
{
	if (this->ModelID == 0)				return TM_STATUS_INVALIDPARAMETER;
	int Flag = ((int *)this->ModelID)[0];
	if ((Flag == 20230101) || (Flag == 20230202) || (Flag == 20230303))
	{
		Shape_Model *SM = (Shape_Model *)this->ModelID;
		if (Level >= SM->NumLevels) {
			return TM_STATUS_INVALIDPARAMETER;
		}
		Contours = SM->Contours[Level];
		return TM_STATUS_OK;
	}
	return TM_STATUS_INVALIDPARAMETER;
}






int  PMAlignTool::Get_Shape_Model_Params(int *NumLevels, float *AngleStart, float *AngleExtent, float *AngleStep, float *ScaleMin, float *ScaleMax, float *ScaleStep, int *LowThreshold, int *HighThreshold, int *Metric, int *MinContrast)
{
	if (this->ModelID != 0)
	{
		int Flag = ((int *)this->ModelID)[0];
		if ((Flag == 20230101) || (Flag == 20230202) || (Flag == 20230303))
		{
			Shape_Model *SM = (Shape_Model *)this->ModelID;
			*NumLevels = SM->NumLevels;
			*AngleStart = SM->AngleStart;
			*AngleExtent = SM->AngleExtent;
			*AngleStep = SM->AngleStep;
			*(ScaleMin + 0) = SM->ScaleRMin;
			*(ScaleMin + 1) = SM->ScaleCMin;
			*(ScaleMax + 0) = SM->ScaleRMax;
			*(ScaleMax + 1) = SM->ScaleCMax;
			*(ScaleStep + 0) = SM->ScaleRStep;
			*(ScaleStep + 1) = SM->ScaleCStep;
			*LowThreshold = SM->LowThreshold;
			*HighThreshold = SM->HighThreshold;
			*Metric = SM->Metric;
			*MinContrast = SM->MinContrast;
			return TM_STATUS_OK;
		}
	}
	return TM_STATUS_INVALIDPARAMETER;
}



//////////////////////////////////////////////////////////////////////////////////////train相关的私有函数










//	按照Halcon的规则校正最顶层的角度参数，经过测试：
//	AngleStart = -3.14,	AngleExtent = 6.2,	AngleStep = 0.1,结果完全一致
//	AngleStart = -3,	AngleExtent = 5,	AngleStep = 0.015,结果完全一致
//	AngleStart = 0.2,	AngleExtent =1.23,	AngleStep = 0.0164,结果完全一致
void PMAlignTool::TM_CorrectAngle(float &AngleStart, float &AngleExtent, float &AngleStep)
{
	float OldAngleStep = AngleStep, OldAngleStart = AngleStart;

	//	If AngleExtent is not an integer multiple of AngleStep, AngleStep is modified accordingly. 
	int N = (int)roundf(AngleExtent / AngleStep);	//	四舍五入
	if (TM_AbsF(AngleExtent - AngleStep * N) > TM_EPS)		//	不能被整除，注意要取绝对值	
	{
		AngleStep = AngleExtent / N;					//	角度重新计算
	}
	//	 If there is no positive integer value n such that AngleStart plus n times AngleStep is exactly 0.0, AngleStart is decreased by up to AngleStep and AngleExtent is increased by AngleStep.
	int T = (int)(-AngleStart / AngleStep);
	if (TM_AbsF(AngleStart + AngleStep * T) > TM_EPS)		//	如果找不到一个整数（不一定是正整数）是的AngleStart加上整数*AngleStep达到0，则适当修正AngleStep和AngleExtent
	{
		if (AngleStart < 0)
			AngleStart = -AngleStep * (T + 1);			//	减小
		else
			AngleStart = -AngleStep * T;
		AngleExtent += AngleStep;						//	同时为了保证搜索范围，这个AngleExtent必须同步增加一个步长
	}

	//	如果最终得到的搜索范围大余2PI，就限制为2PI，然后重新计算角度，此时也正好覆盖了所有的角度
	if (AngleExtent > 360)
	{
		AngleExtent = 360;
		AngleStep = OldAngleStep;
		AngleStart = OldAngleStart;							//	复原原始的数据
		int N = (int)roundf(AngleExtent / AngleStep);
		if (TM_AbsF(AngleExtent - AngleStep * N) > TM_EPS)		//	不能被整除，注意要取绝对值	
		{
			AngleStep = AngleExtent / N;					//	角度重新计算
		}
		int T = (int)(-AngleStart / AngleStep);
		if (TM_AbsF(AngleStart + AngleStep * T) > TM_EPS)		//	如果找不到一个整数（不一定是正整数）是的AngleStart加上整数*AngleStep达到0，则适当修正AngleStep和AngleExtent
		{
			if (AngleStart < 0)
				AngleStart = -AngleStep * (T + 1);			//	减小
			else
				AngleStart = -AngleStep * T;				//	注意这里就不用修改AngleExtent了，否则又陷入了死循环
		}
	}
}







/// <summary>
/// 图像的高斯模糊算法，实际上是基于Deriche滤波器的高斯优化。
int PMAlignTool::TM_GaussBlur(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, float Radius)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))					return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))		return TM_STATUS_INVALIDPARAMETER;
	if (Radius <= 0.0f)										return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1)										return TM_STATUS_NOTSUPPORTED;
	int Status = TM_STATUS_OK;

	const float Sigma = Radius < 0.01f ? 0.01f : Radius;		//	计算相关的系数
	const float Alpha = 1.695f / Sigma;
	const float Exp_MiunsAlpha = expf(-Alpha);
	const float Exp_Miuns2Alpha = expf(-2.0f * Alpha);
	const float K = (1.0f - Exp_MiunsAlpha) * (1.0f - Exp_MiunsAlpha) / (1.0f + 2.0f * Alpha * Exp_MiunsAlpha - Exp_Miuns2Alpha);
	const float A1 = K;
	const float A2 = K * (Alpha - 1.0f) * Exp_MiunsAlpha;
	const float A3 = K * (Alpha + 1.0f) * Exp_MiunsAlpha;
	const float A4 = -K * Exp_Miuns2Alpha;
	const float A5 = K;
	const float A6 = K * (Alpha - 1.0f) * Exp_MiunsAlpha;
	const float A7 = K * (Alpha + 1.0f) * Exp_MiunsAlpha;
	const float A8 = -K * Exp_Miuns2Alpha;
	const float B1 = -2.0f * Exp_MiunsAlpha;
	const float B2 = Exp_Miuns2Alpha;
	const float CoefF = (A1 + A2) / (1.0f + B1 + B2);
	const float CoefB = (A3 + A4) / (1.0f + B1 + B2);
	const float C1 = 1.0f;
	const float C2 = 1.0f;

	float *Hori_Buffer = (float *)malloc(Width * sizeof(float));
	float *Vert_Buffer = (float *)malloc(Height * sizeof(float));
	if ((Hori_Buffer == NULL) || (Vert_Buffer == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		if (Hori_Buffer != NULL)		std::free(Hori_Buffer);
		if (Vert_Buffer != NULL)		std::free(Vert_Buffer);
		return Status;
	}

	//	水平方向模糊
	for (int Y = 0; Y < Height; Y++)										//	处理剩下的行
	{
		unsigned char *LinePS = Src + Y * Stride;
		unsigned char *LinePD = Dest + Y * Stride;
		float X_I_JS1 = LinePS[0], Y_I_JS1 = CoefF * X_I_JS1, Y_I_JS2 = Y_I_JS1;			//	S代表Subtract
		for (int X = 0; X < Width; X++)
		{
			float X_I_J = LinePS[X];
			float Y_I_J = A1 * X_I_J + A2 * X_I_JS1 - B1 * Y_I_JS1 - B2 * Y_I_JS2;			//	X方向前向计算
			X_I_JS1 = X_I_J;			Y_I_JS2 = Y_I_JS1;		Y_I_JS1 = Y_I_J;
			Hori_Buffer[X] = Y_I_J;
		}
		float X_I_JA1 = LinePS[Width - 1], X_I_JA2 = X_I_JA1, Y_I_JA1 = CoefB * X_I_JA1, Y_I_JA2 = Y_I_JA1;
		for (int X = Width - 1; X >= 0; X--)
		{
			float X_I_J = LinePS[X];
			float Y_I_J = A3 * X_I_JA1 + A4 * X_I_JA2 - B1 * Y_I_JA1 - B2 * Y_I_JA2;
			X_I_JA2 = X_I_JA1;	X_I_JA1 = X_I_J;	Y_I_JA2 = Y_I_JA1;	Y_I_JA1 = Y_I_J;
			LinePD[X] = Hori_Buffer[X] + Y_I_J;
		}
	}
	//	接着垂直方向模糊
	for (int X = 0; X < Width; X++)
	{
		unsigned char *LinePD = Dest + X;
		float T_IS1_J = LinePD[0];
		float Y_IS1_J = CoefF * T_IS1_J;
		float Y_IS2_J = Y_IS1_J;

		for (int Y = 0, Index = 0; Y < Height; Y++)
		{
			const float T_IJ = LinePD[0];
			const float Y_IJ = A5 * T_IJ + A6 * T_IS1_J - B1 * Y_IS1_J - B2 * Y_IS2_J;
			T_IS1_J = T_IJ;		Y_IS2_J = Y_IS1_J;		Y_IS1_J = Y_IJ;
			Vert_Buffer[Index++] = Y_IJ;
			LinePD += Stride;
		}
		LinePD = Dest + (Height - 1) * Stride + X;

		float T_IA1_J = LinePD[0];
		float T_IA2_J = T_IA1_J;
		float Y_IA1_J = CoefB * T_IA1_J;
		float Y_IA2_J = Y_IA1_J;

		for (int Y = Height - 1, Index = Height - 1; Y >= 0; Y--)
		{
			const float Y_IJ = A7 * T_IA1_J + A8 * T_IA2_J - B1 * Y_IA1_J - B2 * Y_IA2_J;
			T_IA2_J = T_IA1_J;		T_IA1_J = LinePD[0];
			Y_IA2_J = Y_IA1_J;		Y_IA1_J = Y_IJ;
			LinePD[0] = Vert_Buffer[Index--] + Y_IJ;
			LinePD -= Stride;
		}
	}

	//FreeMemory:
	if (Hori_Buffer != NULL)	std::free(Hori_Buffer);
	if (Vert_Buffer != NULL)	std::free(Vert_Buffer);
	return Status;
}






int PMAlignTool::TM_CreateGaussPyramid(HBitmap Src, HBitmap *GaussPyramid, int Level, bool KeepLowestLevel)
{
	for (int Y = 0; Y < Level; Y++)
	{
		int HBitmapW, HBitmapH;
		TM_GetPyramidSize(Src.Width, Src.Height, Y, HBitmapW, HBitmapH);				//	分配各级及高斯金字塔的内存空间
		GaussPyramid[Y].Width = HBitmapW;
		GaussPyramid[Y].Height = HBitmapH;
		GaussPyramid[Y].Stride = WIDTHBYTES(HBitmapW);
		GaussPyramid[Y].Data = NULL;
		GaussPyramid[Y].Reserved = 0;
		if ((Y != 0) || (KeepLowestLevel == false))
		{
			GaussPyramid[Y].Data = (unsigned char *)malloc(GaussPyramid[Y].Height * GaussPyramid[Y].Stride * sizeof(unsigned char));
			if (GaussPyramid[Y].Data == NULL)
			{
				TM_FreeGaussPyramid(GaussPyramid, Level, KeepLowestLevel);
				return TM_STATUS_OUTOFMEMORY;
			}
		}

	}
	if (KeepLowestLevel == true)
	{
		//	如果直接用底层的数据，则把指针赋值为底层数据，同时注意修改Stride数据，因为有可能底层数是图像裸数据（未进行四字节对齐）
		GaussPyramid[0].Data = Src.Data;
		GaussPyramid[0].Stride = Src.Stride;
	}
	else
	{
		//	如果用户传递的图像数据不符合BMP规范，则必须分行拷贝，否则最底层的金字塔数据就会出现错位和混乱  2022.9.13修改
		for (int Y = 0; Y < Src.Height; Y++)
		{
			memcpy((unsigned char *)GaussPyramid[0].Data + Y * GaussPyramid[0].Stride, Src.Data + Y * Src.Stride, Src.Width);
		}
		//memcpy((unsigned char *)GaussPyramid[0].Data, Src.Data, Src.Height * Src.Stride);
	}

	for (int Y = 1; Y < Level; Y++)		//	各级高斯金字塔
	{
		TM_DownSample(GaussPyramid[Y - 1], GaussPyramid[Y]);
	}
	return TM_STATUS_OK;
}




/// <summary>
/// 释放高斯金字塔的数据
void PMAlignTool::TM_FreeGaussPyramid(HBitmap *GaussPyramid, int Level, bool KeepLowestLevel)
{
	if (GaussPyramid == NULL)	return;
	for (int Y = 0; Y < Level; Y++)
	{
		if ((Y != 0) || (KeepLowestLevel == false))
		{
			if (GaussPyramid[Y].Data != NULL)
			{
				std::free(GaussPyramid[Y].Data);
			}
		}
		GaussPyramid[Y].Width = 0;
		GaussPyramid[Y].Height = 0;
		GaussPyramid[Y].Stride = 0;
		GaussPyramid[Y].Data = NULL;
		GaussPyramid[Y].Reserved = 0;
	}
}




//	向下采样数据，这里采用机器视觉算法与应用一书中推荐的2*2下采样
void PMAlignTool::TM_DownSample(HBitmap Src, HBitmap Dest)
{
	int SrcW = Src.Width, SrcH = Src.Height;
	int DstW = Dest.Width, DstH = Dest.Height;
	int ValidW = SrcW >> 1, ValidH = SrcH >> 1;				//	需要在外部保证DstW > SrcW / 2， DstH > SrcH / 2
	int BlockSize = 16, Block = ValidW / BlockSize;
	__m128i Zero = _mm_setzero_si128();
	for (int Y = 0; Y < ValidH; Y++)
	{
		unsigned char *LinePD = Dest.Data + Y * Dest.Stride;
		unsigned char *LineP1 = Src.Data + Y * 2 * Src.Stride;
		unsigned char *LineP2 = LineP1 + Src.Stride;
		for (int X = 0; X < Block * BlockSize; X += BlockSize, LineP1 += BlockSize * 2, LineP2 += BlockSize * 2)
		{
			__m128i Src1 = _mm_loadu_si128((__m128i *)LineP1);
			__m128i Src2 = _mm_loadu_si128((__m128i *)LineP2);
			__m128i Src3 = _mm_loadu_si128((__m128i *)(LineP1 + 16));
			__m128i Src4 = _mm_loadu_si128((__m128i *)(LineP2 + 16));

			//	A0+B0		A1+B1		A2+B2		A3+B3		A4+B4		A5+B5		A6+B6		A7+B7
			__m128i Sum_L12 = _mm_add_epi16(_mm_cvtepu8_epi16(Src1), _mm_cvtepu8_epi16(Src2));
			//	A8+B8		A9+B9		A10+B10		A11+B11		A12+B12		A13+B13		A14+B14		A15+1B15
			__m128i Sum_H12 = _mm_add_epi16(_mm_unpackhi_epi8(Src1, Zero), _mm_unpackhi_epi8(Src2, Zero));
			//	A0+A1+B0+B1		A2+A3+B2+B3		A4+A5+B4+B5		A6+A7+B6+B7		A8+A9+B8+B9		A10+A11+B10+B11		A12+A13+B12+B13		A14+A15+B14+1B15			
			__m128i Sum12 = _mm_hadd_epi16(Sum_L12, Sum_H12);
			//	(A0+A1+B0+B1+2)/4	(A2+A3+B2+B3)/4		(A4+A5+B4+B5)/4		(A6+A7+B6+B7)/4		(A8+A9+B8+B9)/4		(A10+A11+B10+B11)/4		(A12+A13+B12+B13)/4		(A14+A15+B14+1B15)/4			
			__m128i Result12 = _mm_srli_epi16(_mm_add_epi16(Sum12, _mm_set1_epi16(2)), 2);

			__m128i Sum_L34 = _mm_add_epi16(_mm_cvtepu8_epi16(Src3), _mm_cvtepu8_epi16(Src4));
			__m128i Sum_H34 = _mm_add_epi16(_mm_unpackhi_epi8(Src3, Zero), _mm_unpackhi_epi8(Src4, Zero));
			__m128i Sum34 = _mm_hadd_epi16(Sum_L34, Sum_H34);
			__m128i Result34 = _mm_srli_epi16(_mm_add_epi16(Sum34, _mm_set1_epi16(2)), 2);

			_mm_storeu_si128((__m128i *)(LinePD + X), _mm_packus_epi16(Result12, Result34));
		}
		for (int X = Block * BlockSize; X < ValidW; X++, LineP1 += 2, LineP2 += 2)
		{
			LinePD[X] = (LineP1[0] + LineP1[1] + LineP2[0] + LineP2[1] + 2) >> 2;
		}
	}
	if (ValidW != DstW)
	{
		for (int Y = 0; Y < ValidH; Y++)
		{
			Dest.Data[Y * Dest.Stride + DstW - 1] = (Src.Data[Y * 2 * Src.Stride + SrcW - 1] + Src.Data[Y * 2 * Src.Stride + Src.Stride + SrcW - 1] + 1) >> 1;
		}
	}
	if (ValidH != DstH)
	{
		for (int X = 0; X < ValidW; X++)
		{
			Dest.Data[(DstH - 1) * Dest.Stride + X] = (Src.Data[(SrcH - 1) * Src.Stride + X * 2] + Src.Data[(SrcH - 1) * Src.Stride + X * 2 + 1] + 1) >> 1;
		}
	}
	if ((ValidW != DstW) && (ValidH != DstH))
	{
		Dest.Data[(DstH - 1) * Dest.Stride + DstW - 1] = Src.Data[(SrcH - 1) * Src.Stride + SrcW - 1];
	}
}





/// <summary>
/// 实现图像阈值效果,这个是基础函数，特别是灰度图的阈值算法，使用了SSE指令优化。
int PMAlignTool::TM_Threshold(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Threshold)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1)											return TM_STATUS_INVALIDPARAMETER;
	Threshold = TM_ClampI(Threshold, 0, 254);

	char Index = Threshold - 128;
	int BlockSize = 16, Block = (Height * Stride) / BlockSize;

	__m128i Cmp = _mm_set1_epi8(Index);
	__m128i Sub = _mm_set1_epi8((char)128);

	for (int Y = 0; Y < Block * BlockSize; Y += BlockSize)
	{
		__m128i SrcV = _mm_loadu_si128((__m128i *)(Src + Y));
		__m128i DstV = _mm_cmpgt_epi8(_mm_sub_epi8(SrcV, Sub), Cmp);
		_mm_storeu_si128((__m128i *)(Dest + Y), DstV);
	}

	for (int Y = Block * BlockSize; Y < Height * Stride; Y++)
	{
		if (Src[Y] > Threshold)									//	PS采用的判断是Src->Data[Y >= Value
			Dest[Y] = 255;
		else
			Dest[Y] = 0;
	}
	return TM_STATUS_OK;
}





//	3*3的最大值算法，也可以用于二值图的Dilate,而且支持In-Place操作
int PMAlignTool::TM_Dilate_3x3(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))					return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))						return TM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3) && (Channel != 4))	return TM_STATUS_NOTSUPPORTED;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * Channel);
	if (RowCopy == NULL)	return TM_STATUS_OUTOFMEMORY;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2) * Channel;
	unsigned char *Third = RowCopy + (Width + 2) * 2 * Channel;

	memcpy(Second, Src, Channel);
	memcpy(Second + Channel, Src, Width * Channel);													//	拷贝数据到中间位置
	memcpy(Second + (Width + 1) * Channel, Src + (Width - 1) * Channel, Channel);

	memcpy(First, Second, (Width + 2) * Channel);													//	第一行和第二行一样

	memcpy(Third, Src + Stride, Channel);															//	拷贝第二行数据
	memcpy(Third + Channel, Src + Stride, Width * Channel);
	memcpy(Third + (Width + 1) * Channel, Src + Stride + (Width - 1) * Channel, Channel);

	int BlockSize = 16, Block = (Width * Channel) / BlockSize;

	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src + Y * Stride;
		unsigned char *LinePD = Dest + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			memcpy(Third, Second, (Width + 2) * Channel);
		}
		else
		{
			memcpy(Third, Src + (Y + 1) * Stride, Channel);
			memcpy(Third + Channel, Src + (Y + 1) * Stride, Width * Channel);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			memcpy(Third + (Width + 1) * Channel, Src + (Y + 1) * Stride + (Width - 1) * Channel, Channel);
		}

		for (int X = 0; X < Block * BlockSize; X += BlockSize, LinePD += BlockSize)
		{
			__m128i P0 = _mm_loadu_si128((__m128i *)(First + X));
			__m128i P1 = _mm_loadu_si128((__m128i *)(First + X + Channel));
			__m128i P2 = _mm_loadu_si128((__m128i *)(First + X + Channel + Channel));

			__m128i P3 = _mm_loadu_si128((__m128i *)(Second + X));
			__m128i P4 = _mm_loadu_si128((__m128i *)(Second + X + Channel));
			__m128i P5 = _mm_loadu_si128((__m128i *)(Second + X + Channel + Channel));

			__m128i P6 = _mm_loadu_si128((__m128i *)(Third + X));
			__m128i P7 = _mm_loadu_si128((__m128i *)(Third + X + Channel));
			__m128i P8 = _mm_loadu_si128((__m128i *)(Third + X + Channel + Channel));

			__m128i Min0 = _mm_max_epu8(_mm_max_epu8(P0, P1), _mm_max_epu8(P2, P3));
			__m128i Min1 = _mm_max_epu8(_mm_max_epu8(P5, P6), _mm_max_epu8(P7, P8));

			_mm_storeu_si128((__m128i *)LinePD, _mm_max_epu8(P4, _mm_max_epu8(Min0, Min1)));

		}
		for (int X = Block * BlockSize; X < Width * Channel; X++, LinePD++)
		{
			unsigned char P0 = First[X];
			unsigned char P1 = First[X + Channel];
			unsigned char P2 = First[X + Channel + Channel];
			unsigned char P3 = Second[X];
			unsigned char P4 = Second[X + Channel];
			unsigned char P5 = Second[X + Channel + Channel];
			unsigned char P6 = Third[X];
			unsigned char P7 = Third[X + Channel];
			unsigned char P8 = Third[X + Channel + Channel];

			unsigned char Min0 = TM_Max(TM_Max(P0, P1), TM_Max(P2, P3));
			unsigned char Min1 = TM_Max(TM_Max(P5, P6), TM_Max(P7, P8));

			LinePD[0] = TM_Max(P4, TM_Max(Min0, Min1));
		}
	}
	std::free(RowCopy);
	return TM_STATUS_OK;
}





/// 通过未旋转之前模板的有关边缘信息构建旋转Angle角度后及缩放ScaleR和ScaleC的模型的边缘信息，并记录有效的实际边界
int PMAlignTool::TM_GetRotateImageInfo_WithBaseInfo(Shape_Contours SC, float Angle, float ScaleR, float ScaleC, bool RemoveDuplicates, bool ReallocMemory, Shape_RotatedTemplate &NSRT)
{
	int Status = TM_STATUS_OK;

	Angle = TM_ModF(Angle, 360.0f);
	float SinValue = sinf(Angle / 180.0f * TM_PI);
	float CosValue = cosf(Angle / 180.0f * TM_PI);
	//	旋转后目标图像的理论尺寸（取整后的结果，和PS的一致)
	float NewWidthF = (TM_AbsF(SinValue) * SC.Height + TM_AbsF(CosValue) * SC.Width) * ScaleC;		//	缩放后的尺寸
	float NewHeightF = (TM_AbsF(SinValue) * SC.Width + TM_AbsF(CosValue) * SC.Height) * ScaleR;
	int NewWidth = (int)ceilf(NewWidthF);
	int NewHeight = (int)ceilf(NewHeightF);

	//	一定要有这一句赋值，否则后续的释放内存可能有错误
	memset(&NSRT, 0, sizeof(NSRT));
	unsigned char *Flag = NULL;
	NSRT.PointAmount = SC.PointAmount;
	NSRT.PosX = (unsigned short *)malloc(NSRT.PointAmount * sizeof(unsigned short));		//	位置信息
	NSRT.PosY = (unsigned short *)malloc(NSRT.PointAmount * sizeof(unsigned short));
	NSRT.GradientX = (float *)malloc(NSRT.PointAmount * sizeof(float));						//	梯度信息
	NSRT.GradientY = (float *)malloc(NSRT.PointAmount * sizeof(float));
	if ((NSRT.PosX == NULL) || (NSRT.PosY == NULL) || (NSRT.GradientX == NULL) || (NSRT.GradientY == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Status != TM_STATUS_OK)
		{
			if (NSRT.PosX != NULL) { std::free(NSRT.PosX);					NSRT.PosX = NULL; }
			if (NSRT.PosY != NULL) { std::free(NSRT.PosY);					NSRT.PosY = NULL; }
			if (NSRT.GradientX != NULL) { std::free(NSRT.GradientX);			NSRT.GradientX = NULL; }
			if (NSRT.GradientY != NULL) { std::free(NSRT.GradientY);			NSRT.GradientY = NULL; }
			NSRT.Left = NSRT.Top = NSRT.Width = NSRT.Height = NSRT.PointAmount = 0;
		}
		if (Flag != NULL)		std::free(Flag);
		return Status;
	}
	//	绕该中心点旋转
	float CenterX = SC.Width * 0.5f - 0.5f, CenterY = SC.Height * 0.5f - 0.5f;			//	这个中心点一定要减一个0.5,不然那有些结果明显有偏移
	float NewCenterX = NewWidthF * 0.5f - 0.5f, NewCenterY = NewHeightF * 0.5f - 0.5f;

	int BlockSize = 4, Block = NSRT.PointAmount / BlockSize;
	for (int Y = 0; Y < Block * BlockSize; Y += BlockSize)
	{
		__m128 SinV, CosV;
		__m128 InPosX = _mm_mul_ps(_mm_sub_ps(_mm_loadu_ps(SC.PosX + Y), _mm_set1_ps(CenterX)), _mm_set1_ps(ScaleC));
		__m128 InPosY = _mm_mul_ps(_mm_sub_ps(_mm_loadu_ps(SC.PosY + Y), _mm_set1_ps(CenterY)), _mm_set1_ps(ScaleR));
		__m128 OutX = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(CosValue), InPosX), _mm_mul_ps(_mm_set1_ps(SinValue), InPosY)), _mm_set1_ps(NewCenterX));
		__m128 OutY = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(-SinValue), InPosX), _mm_mul_ps(_mm_set1_ps(CosValue), InPosY)), _mm_set1_ps(NewCenterY));
		__m128i OutXI = _mm_min_epu16(_mm_packus_epi32(_mm_cvtps_epi32(OutX), _mm_setzero_si128()), _mm_set1_epi16(NewWidth - 1));
		__m128i OutYI = _mm_min_epu16(_mm_packus_epi32(_mm_cvtps_epi32(OutY), _mm_setzero_si128()), _mm_set1_epi16(NewHeight - 1));
		_mm_storel_epi64((__m128i *)(NSRT.PosX + Y), OutXI);
		_mm_storel_epi64((__m128i *)(NSRT.PosY + Y), OutYI);
		//__m128 Theta = _mm_mul_ps(_mm_mod_ps(_mm_sub_ps(_mm_loadu_ps(SC.Angle + Y), _mm_set1_ps(Angle)), _mm_set1_ps(360.0f)), _mm_set1_ps(TM_PI / 180.0f));
		__m128 Theta = _mm_sub_ps(_mm_loadu_ps(SC.Angle + Y), _mm_set1_ps(Angle));
		Theta = _mm_mul_ps(_mm_blendv_ps(Theta, _mm_add_ps(Theta, _mm_set1_ps(360.0f)), _mm_cmple_ps(Theta, _mm_setzero_ps())), _mm_set1_ps(TM_PI / 180.0f));

		_mm_sincos_ps(Theta, &SinV, &CosV);			//	一起计算速度要快一些的
		_mm_storeu_ps(NSRT.GradientX + Y, CosV);
		_mm_storeu_ps(NSRT.GradientY + Y, SinV);
	}
	//	注意这里是按照逆时针方向旋转的
	for (int Y = Block * BlockSize; Y < NSRT.PointAmount; Y++)
	{
		float InPosX = (SC.PosX[Y] - CenterX) * ScaleC;
		float InPosY = (SC.PosY[Y] - CenterY) * ScaleR;
		//	旋转后需要偏移目标宽度的一半
		float OutX = CosValue * InPosX + SinValue * InPosY + NewCenterX;
		float OutY = -SinValue * InPosX + CosValue * InPosY + NewCenterY;
		float Theta = SC.Angle[Y] - Angle;
		if (Theta < 0)	Theta += 360;				//	因为Angle和SC.Angle[Y]我们都把他取余到了0到360度了，所以相减的范围是[-360,360],那么小于0只要加上360度就可以了
													//	Theta = TM_ModF(Theta, 360);
													//	while (Theta > 360) Theta -= 360;
													//	while (Theta < 0) Theta += 360;
		Theta = Theta / 180.0f * TM_PI;
		//	对坐标进行范围的限制
		NSRT.PosX[Y] = TM_ClampI(int(OutX + 0.499999f), 0, NewWidth - 1);
		NSRT.PosY[Y] = TM_ClampI(int(OutY + 0.499999f), 0, NewHeight - 1);
		//	因为使用归一化的梯度信息，其实就是正弦和余弦值
		NSRT.GradientX[Y] = cosf(Theta);
		NSRT.GradientY[Y] = sinf(Theta);
	}
	//	上述旋转后有可能产生坐标相同的结果，因此要去除掉那些结果的影响
	//	这个大概要增加30%的耗时，但是确实有一些重复的结果，这个不易用SSE优化
	if (RemoveDuplicates == true)
	{
		//	用于标记是否重复的一个临时数组，注意要加7再除以8，这样可以保证有足够的位来处理信息
		//	当NewWidth * NewHeight正好能被8整除时，则不会产生变化，但是其他情况都要加1，以便放置溢出
		Flag = (unsigned char *)calloc((NewWidth * NewHeight + 7) / 8, sizeof(unsigned char));
		if (Flag == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (Status != TM_STATUS_OK)
			{
				if (NSRT.PosX != NULL) { std::free(NSRT.PosX);					NSRT.PosX = NULL; }
				if (NSRT.PosY != NULL) { std::free(NSRT.PosY);					NSRT.PosY = NULL; }
				if (NSRT.GradientX != NULL) { std::free(NSRT.GradientX);			NSRT.GradientX = NULL; }
				if (NSRT.GradientY != NULL) { std::free(NSRT.GradientY);			NSRT.GradientY = NULL; }
				NSRT.Left = NSRT.Top = NSRT.Width = NSRT.Height = NSRT.PointAmount = 0;
			}
			if (Flag != NULL)	std::free(Flag);
			return Status;
		}
		int PointAmount = 0;
		for (int Y = 0; Y < NSRT.PointAmount; Y++)
		{
			int Index = NSRT.PosY[Y] * NewWidth + NSRT.PosX[Y];
			//	通过每个位的信息来确定那个索引是否存在了
			//	测试发现这样用位的方式比字节用数组还要速度快不少，可能是缓存的原因
			int BitValue = 128 >> (Index & 7);
			if ((Flag[Index >> 3] & BitValue) == 0)		//	其实大部分都是等于0的，即重复的位置还是比较少的
			{
				Flag[Index >> 3] ^= BitValue;
				NSRT.PosX[PointAmount] = NSRT.PosX[Y];
				NSRT.PosY[PointAmount] = NSRT.PosY[Y];
				NSRT.GradientX[PointAmount] = NSRT.GradientX[Y];
				NSRT.GradientY[PointAmount] = NSRT.GradientY[Y];
				PointAmount++;
			}
		}
		//	重新分配内存
		if ((ReallocMemory == true) && (NSRT.PointAmount != PointAmount))
		{
			NSRT.PointAmount = PointAmount;
			NSRT.PosX = (unsigned short *)realloc(NSRT.PosX, NSRT.PointAmount * sizeof(unsigned short));
			NSRT.PosY = (unsigned short *)realloc(NSRT.PosY, NSRT.PointAmount * sizeof(unsigned short));
			NSRT.GradientX = (float *)realloc(NSRT.GradientX, NSRT.PointAmount * sizeof(float));
			NSRT.GradientY = (float *)realloc(NSRT.GradientY, NSRT.PointAmount * sizeof(float));
			if ((NSRT.PosX == NULL) || (NSRT.PosY == NULL) || (NSRT.GradientX == NULL) || (NSRT.GradientY == NULL))
			{
				{
					Status = TM_STATUS_OUTOFMEMORY;
					//
					if (Status != TM_STATUS_OK)
					{
						if (NSRT.PosX != NULL) { std::free(NSRT.PosX);					NSRT.PosX = NULL; }
						if (NSRT.PosY != NULL) { std::free(NSRT.PosY);					NSRT.PosY = NULL; }
						if (NSRT.GradientX != NULL) { std::free(NSRT.GradientX);			NSRT.GradientX = NULL; }
						if (NSRT.GradientY != NULL) { std::free(NSRT.GradientY);			NSRT.GradientY = NULL; }
						NSRT.Left = NSRT.Top = NSRT.Width = NSRT.Height = NSRT.PointAmount = 0;
					}
					if (Flag != NULL)		std::free(Flag);
					return Status;
				}
			}
		}
		else
		{
			NSRT.PointAmount = PointAmount;
		}
	}

	//	寻找有效边缘点的边界
	int Left = NewWidth, Top = NewHeight;
	int Right = 0, Bottom = 0;
	for (int Y = 0; Y < NSRT.PointAmount; Y++)
	{
		if (Left > NSRT.PosX[Y])		Left = NSRT.PosX[Y];
		if (Top > NSRT.PosY[Y])			Top = NSRT.PosY[Y];
		if (Right < NSRT.PosX[Y])		Right = NSRT.PosX[Y];
		if (Bottom < NSRT.PosY[Y])		Bottom = NSRT.PosY[Y];
	}
	//	移位下
	for (int Y = 0; Y < NSRT.PointAmount; Y++)
	{
		NSRT.PosX[Y] -= Left;
		NSRT.PosY[Y] -= Top;
	}
	//	设置范围
	NSRT.Left = Left;
	NSRT.Top = Top;
	NSRT.Width = Right - Left + 1;		//	注意加1
	NSRT.Height = Bottom - Top + 1;
	//FreeMemory:
	if (Status != TM_STATUS_OK)
	{
		if (NSRT.PosX != NULL) { std::free(NSRT.PosX);					NSRT.PosX = NULL; }
		if (NSRT.PosY != NULL) { std::free(NSRT.PosY);					NSRT.PosY = NULL; }
		if (NSRT.GradientX != NULL) { std::free(NSRT.GradientX);			NSRT.GradientX = NULL; }
		if (NSRT.GradientY != NULL) { std::free(NSRT.GradientY);			NSRT.GradientY = NULL; }
		NSRT.Left = NSRT.Top = NSRT.Width = NSRT.Height = NSRT.PointAmount = 0;
	}
	if (Flag != NULL)	std::free(Flag);
	return Status;
}




//	获取多尺度算法时的自动缩放步长,使用了Halcon专利里的一篇文章
//	这个过程和TM_GetAutoContrast有很多是重叠的。
int PMAlignTool::TM_GetAutoScaleStep(HBitmap Template, HBitmap TemplateB, HBitmap Mask, float &ScaleRStep, float &ScaleCStep)
{
	int Status = TM_STATUS_OK;
	HBitmap Canny;
	float GravityX = 0, GravityY = 0;
	float MaxX = 0, MaxY = 0;
	int SumX = 0, SumY = 0, Amount = 0;
	ScaleRStep = 1.0f / Template.Width, ScaleCStep = 1.0f / Template.Height;

	bool HasMask = (Mask.Data != NULL);
	Canny.Width = TemplateB.Width, Canny.Height = TemplateB.Height, Canny.Stride = TemplateB.Stride;
	Canny.Data = (unsigned char *)malloc(Canny.Height * Canny.Stride * sizeof(unsigned char));
	if (Canny.Data == NULL)
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)		std::free(Canny.Data);
		return Status;
	}
	int Contrast = 0;
	Status = TM_GetAutoContrast(Template, Contrast);
	if (Status != TM_STATUS_OK)
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)		std::free(Canny.Data);
		return Status;
	}
	//	Canny计算用模糊后的图，这样特征点要少些，而且噪音的影响也小点了
	Status = TM_Canny(TemplateB.Data, Canny.Data, TemplateB.Width, TemplateB.Height, TemplateB.Stride, Contrast / 2, Contrast);
	if (Status != TM_STATUS_OK)
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			std::free(Canny.Data);
		return Status;
	}

	for (int Y = 0; Y < Canny.Height; Y++)
	{
		unsigned char *LinePS = Canny.Data + Y * Canny.Stride;
		unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Mask.Stride;
		for (int X = 0; X < Canny.Width; X++)
		{
			if (LinePS[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
			{
				//	如果没有蒙版或者蒙版值大于127
				if ((HasMask == false) || (LinePM[X] > 127))
				{
					SumX += X;
					SumY += Y;
					Amount++;
				}
			}
		}
	}
	GravityX = (float)SumX / Amount;
	GravityY = (float)SumY / Amount;

	for (int Y = 0; Y < Canny.Height; Y++)
	{
		unsigned char *LinePS = Canny.Data + Y * Canny.Stride;
		unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Mask.Stride;
		for (int X = 0; X < Canny.Width; X++)
		{
			if (LinePS[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
			{
				//	如果没有蒙版或者蒙版值大于127
				if ((HasMask == false) || (LinePM[X] > 127))
				{
					MaxX = TM_Max(MaxX, TM_AbsF(X - GravityX));
					MaxY = TM_Max(MaxY, TM_AbsF(Y - GravityY));
				}
			}
		}
	}
	if (MaxX != 0)
	{
		ScaleCStep = 1.0f / MaxX;
	}
	if (MaxY != 0)
	{
		ScaleRStep = 1.0f / MaxY;
	}

	//FreeMemory:
	if (Canny.Data != NULL)			std::free(Canny.Data);
	return Status;
}





int PMAlignTool::TM_Canny(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int LowThreshold, int HighThreshold)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1) 											return TM_STATUS_NOTSUPPORTED;

	int Status = TM_STATUS_OK;
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * sizeof(unsigned short));			//	后续Magnitude扩展需要，所以定义为unsigned short类型
	signed short *Dx = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	x方形的梯度，注意有负值
	signed short *Dy = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	y方向的梯度，注意有负值
	unsigned short *Magnitude = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));		//	幅值

	//	采用RowCopy这种凡方式再处理3*3或者5*5领域相关算法时，是我常用的一种优化技巧
	//	即不用分配很大的内存，又可以有效地处理边缘，而且还能使得算法支持In-Place操作
	if ((RowCopy == NULL) || (Dx == NULL) || (Dy == NULL) || (Magnitude == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (RowCopy != NULL)	std::free(RowCopy);
		if (Dx != NULL)			std::free(Dx);
		if (Dy != NULL)			std::free(Dy);
		if (Magnitude != NULL)	std::free(Magnitude);

		return Status;
	}

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + Width + 2;
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	memcpy(Second, Src, 1);
	memcpy(Second + 1, Src, Width);													//	拷贝数据到中间位置
	memcpy(Second + Width + 1, Src + Width - 1, 1);

	memcpy(First, Second, Width + 2);												//	第一行和第二行一样

	memcpy(Third, Src + Stride, 1);													//	拷贝第二行数据
	memcpy(Third + 1, Src + Stride, Width);
	memcpy(Third + Width + 1, Src + Stride + Width - 1, 1);

	//	计算X和Y方向的梯度和幅值
	for (int Y = 0; Y < Height; Y++)
	{
		signed short *LinePX = Dx + Y * Stride;
		signed short *LinePY = Dy + Y * Stride;
		unsigned short *LinePM = Magnitude + Y * Stride;
		if (Y != 0)
		{
			//	交换一二三行的地址
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		//	最后一行数据了，这样第三行就只能直接从第二行拷贝过来
		if (Y == Height - 1)
		{
			memcpy(Third, Second, Width + 2);
		}
		else
		{
			//	左右各1个像素，加上中间的像素部分
			memcpy(Third, Src + (Y + 1) * Stride, 1);
			memcpy(Third + 1, Src + (Y + 1) * Stride, Width);
			memcpy(Third + Width + 1, Src + (Y + 1) * Stride + Width - 1, 1);
		}

		for (int X = 0; X < Width; X++)
		{
			int Gx = First[X + 2] - First[X] + (Second[X + 2] - Second[X]) * 2 + Third[X + 2] - Third[X];
			int Gy = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePX[X] = Gx;
			LinePY[X] = Gy;
			LinePM[X] = TM_ClampI(Gx * Gx + Gy * Gy, 0, 65535);
		}
	}

	HighThreshold = HighThreshold * HighThreshold;		//	opencv的版本
	LowThreshold = LowThreshold * LowThreshold;

	//	用个括号可以解决变量相同引起的命名烦恼
	//	下面进行了非极大值抑制以及双阈值控制
	{
		const int CANNY_SHIFT = 15;
		const int TG22 = (int)(0.4142135623730950488016887242097 * (1 << CANNY_SHIFT) + 0.5);	//	tan(22.5)

		memset(Dest, 0, Height * Stride);								//	先把整体的标志设置为0
		unsigned short *First = (unsigned short *)RowCopy;
		unsigned short *Second = (unsigned short *)RowCopy + Width + 2;
		unsigned short *Third = (unsigned short *)RowCopy + (Width + 2) * 2;

		memcpy(Second, Magnitude, sizeof(unsigned short));
		memcpy(Second + 1, Magnitude, Width * sizeof(unsigned short));													//	拷贝数据到中间位置
		memcpy(Second + Width + 1, Magnitude + Width - 1, sizeof(unsigned short));

		memcpy(First, Second, (Width + 2) * sizeof(unsigned short));													//	第一行和第二行一样

		memcpy(Third, Magnitude + Stride, sizeof(unsigned short));														//	拷贝第二行数据
		memcpy(Third + 1, Magnitude + Stride, Width * sizeof(unsigned short));
		memcpy(Third + Width + 1, Magnitude + Stride + Width - 1, sizeof(unsigned short));

		for (int Y = 0; Y < Height; Y++)
		{
			signed short *LinePX = Dx + Y * Stride;
			signed short *LinePY = Dy + Y * Stride;
			unsigned char *LinePD = Dest + Y * Stride;
			if (Y != 0)
			{
				unsigned short *Temp = First; First = Second; Second = Third; Third = Temp;
			}
			if (Y == Height - 1)
			{
				memcpy(Third, Second, (Width + 2) * sizeof(unsigned short));
			}
			else
			{
				memcpy(Third, Magnitude + (Y + 1) * Stride, sizeof(unsigned short));
				memcpy(Third + 1, Magnitude + (Y + 1) * Stride, Width * sizeof(unsigned short));							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				memcpy(Third + Width + 1, Magnitude + (Y + 1) * Stride + Width - 1, sizeof(unsigned short));
			}
			//	非极值抑制可以和双阈值控制在同一个代码里处理
			for (int X = 0; X < Width; X++)				//	E:\Opencv 3.0\opencv\sources\modules\imgproc\src\canny.cpp
			{
				int Current = Second[X + 1];						// 当前象素的梯度幅度
				if (Current > LowThreshold)
				{
					int Gx = LinePX[X], Gy = LinePY[X];				// x，y方向导数
					int AbsGx = TM_Abs(Gx), AbsGy = TM_Abs(Gy) << CANNY_SHIFT;;

					int tg22x = AbsGx * TG22;
					if (AbsGy < tg22x)
					{
						if ((Current > Second[X]) && (Current >= Second[X + 2]))		//	注意这里只能有一个等于号，否则容易出现宽度为2的边缘
						{
							if (Current > HighThreshold)			//	绝对是边缘
								LinePD[X] = 255;
							else
								LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点
						}
					}
					else
					{
						int tg67x = tg22x + (AbsGx << (CANNY_SHIFT + 1));
						if (AbsGy > tg67x)
						{
							if ((Current > First[X + 1]) && (Current >= Third[X + 1]))
							{
								if (Current > HighThreshold)			//	绝对是边缘
									LinePD[X] = 255;
								else
									LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点
							}
						}
						else
						{
							int Flag = (Gx ^ Gy) < 0 ? -1 : 1;
							if ((Current > First[X + 1 + Flag]) && (Current >= Third[X + 1 - Flag]))
							{
								if (Current > HighThreshold)			//	绝对是边缘
									LinePD[X] = 255;
								else
									LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点，弱边缘点
							}
						}
					}
				}
			}
		}
	}
	//	两个阈值相等，从上面的代码可以看出，很明显就不存在强弱边缘的区分了
	if (LowThreshold == HighThreshold) {
		//
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Dx != NULL)			std::free(Dx);
		if (Dy != NULL)			std::free(Dy);
		if (Magnitude != NULL)	std::free(Magnitude);
		return Status;
	}

	//	判定依据有多种。有的人是判定弱边缘点的8邻域中是否存在强边缘，如果有则将弱边缘设置成强的。没有就认为是假边缘。
	//	另一种方案是用搜索算法，通过强边缘点，搜索8领域是否存在弱边缘，如果有，以弱边缘点为中心继续搜索，直到搜索不到弱边缘截止.
	{
		unsigned short *GrowQueueX = (unsigned short *)Dx;		//	利用上面的重复内存
		unsigned short *GrowQueueY = (unsigned short *)Dy;
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePD = Dest + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				if (LinePD[X] == 255)							//	8领域的区域生长，当前点是个强边缘
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];    //	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int YY = CurrentY - 1;
						if (YY >= 0)							//	判断象素(xx，yy) 是否在图像内部
						{
							int StartScan = YY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)			//	是个弱边缘点
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}

							int Index = StartScan + CurrentX;
							if (Dest[Index] == 127)
							{
								Dest[Index] = 255;
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = YY;
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}
						}
						{
							int StartScan = CurrentY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = CurrentY;
								}
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = CurrentY;
								}
							}
						}

						YY = CurrentY + 1;
						if (YY < Height)		//	判断象素(xx，yy) 是否在图像内部
						{
							int StartScan = YY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}

							int Index = StartScan + CurrentX;
							if (Dest[Index] == 127)
							{
								Dest[Index] = 255;
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = YY;
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}
						}
						StartPos++;
					}
				}
			}
		}
	}
	//FreeMemory:
	if (RowCopy != NULL)		std::free(RowCopy);
	if (Dx != NULL)				std::free(Dx);
	if (Dy != NULL)				std::free(Dy);
	if (Magnitude != NULL)		std::free(Magnitude);

	return Status;

}


int PMAlignTool::TM_Canny_zytest(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int LowThreshold, int HighThreshold, int radius)
{


	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1) 											return TM_STATUS_NOTSUPPORTED;
	//
	int Status = TM_STATUS_OK;
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * sizeof(unsigned short));			//	后续Magnitude扩展需要，所以定义为unsigned short类型
	signed short *Dx = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	x方形的梯度，注意有负值
	signed short *Dy = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	y方向的梯度，注意有负值
	unsigned short *Magnitude = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));		//	幅值
	//
	if ((RowCopy == NULL) || (Dx == NULL) || (Dy == NULL) || (Magnitude == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (RowCopy != NULL)	std::free(RowCopy);
		if (Dx != NULL)			std::free(Dx);
		if (Dy != NULL)			std::free(Dy);
		if (Magnitude != NULL)	std::free(Magnitude);

		return Status;
	}

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + Width + 2;
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	memcpy(Second, Src, 1);
	memcpy(Second + 1, Src, Width);													//	拷贝数据到中间位置
	memcpy(Second + Width + 1, Src + Width - 1, 1);

	memcpy(First, Second, Width + 2);												//	第一行和第二行一样

	memcpy(Third, Src + Stride, 1);													//	拷贝第二行数据
	memcpy(Third + 1, Src + Stride, Width);
	memcpy(Third + Width + 1, Src + Stride + Width - 1, 1);

	//	计算X和Y方向的梯度和幅值
	for (int Y = 0; Y < Height; Y++)
	{
		signed short *LinePX = Dx + Y * Stride;
		signed short *LinePY = Dy + Y * Stride;
		unsigned short *LinePM = Magnitude + Y * Stride;
		if (Y != 0)
		{
			//	交换一二三行的地址
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		//	最后一行数据了，这样第三行就只能直接从第二行拷贝过来
		if (Y == Height - 1)
		{
			memcpy(Third, Second, Width + 2);
		}
		else
		{
			//	左右各1个像素，加上中间的像素部分
			memcpy(Third, Src + (Y + 1) * Stride, 1);
			memcpy(Third + 1, Src + (Y + 1) * Stride, Width);
			memcpy(Third + Width + 1, Src + (Y + 1) * Stride + Width - 1, 1);
		}

		for (int X = 0; X < Width; X++)
		{
			int Gx = First[X + 2] - First[X] + (Second[X + 2] - Second[X]) * 2 + Third[X + 2] - Third[X];
			int Gy = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePX[X] = Gx;
			LinePY[X] = Gy;
			LinePM[X] = TM_ClampI(Gx * Gx + Gy * Gy, 0, 65535);
		}
	}

	HighThreshold = HighThreshold * HighThreshold;		//	opencv的版本
	LowThreshold = LowThreshold * LowThreshold;


	//	下面进行了非极大值抑制以及双阈值控制
	{
		const int CANNY_SHIFT = 15;
		const int TG22 = (int)(0.4142135623730950488016887242097 * (1 << CANNY_SHIFT) + 0.5);	//	tan(22.5)

		memset(Dest, 0, Height * Stride);								//	先把整体的标志设置为0
		unsigned short *First = (unsigned short *)RowCopy;
		unsigned short *Second = (unsigned short *)RowCopy + Width + 2;
		unsigned short *Third = (unsigned short *)RowCopy + (Width + 2) * 2;

		memcpy(Second, Magnitude, sizeof(unsigned short));
		memcpy(Second + 1, Magnitude, Width * sizeof(unsigned short));													//	拷贝数据到中间位置
		memcpy(Second + Width + 1, Magnitude + Width - 1, sizeof(unsigned short));

		memcpy(First, Second, (Width + 2) * sizeof(unsigned short));													//	第一行和第二行一样

		memcpy(Third, Magnitude + Stride, sizeof(unsigned short));														//	拷贝第二行数据
		memcpy(Third + 1, Magnitude + Stride, Width * sizeof(unsigned short));
		memcpy(Third + Width + 1, Magnitude + Stride + Width - 1, sizeof(unsigned short));

		for (int Y = 0; Y < Height; Y++)
		{
			signed short *LinePX = Dx + Y * Stride;
			signed short *LinePY = Dy + Y * Stride;
			unsigned char *LinePD = Dest + Y * Stride;
			if (Y != 0)
			{
				unsigned short *Temp = First; First = Second; Second = Third; Third = Temp;
			}
			if (Y == Height - 1)
			{
				memcpy(Third, Second, (Width + 2) * sizeof(unsigned short));
			}
			else
			{
				memcpy(Third, Magnitude + (Y + 1) * Stride, sizeof(unsigned short));
				memcpy(Third + 1, Magnitude + (Y + 1) * Stride, Width * sizeof(unsigned short));							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				memcpy(Third + Width + 1, Magnitude + (Y + 1) * Stride + Width - 1, sizeof(unsigned short));
			}
			////	非极值抑制可以和双阈值控制在同一个代码里处理
			for (int X = 0; X < Width; X++)				//	E:\Opencv 3.0\opencv\sources\modules\imgproc\src\canny.cpp
			{
				int Current = Second[X + 1];						// 当前象素的梯度幅度
				if (Current > LowThreshold)
				{
					int Gx = LinePX[X], Gy = LinePY[X];				// x，y方向导数
					int AbsGx = TM_Abs(Gx), AbsGy = TM_Abs(Gy) << CANNY_SHIFT;;

					int tg22x = AbsGx * TG22;
					if (AbsGy < tg22x)
					{
						if ((Current >= Second[X]) && (Current > Second[X + 2]))		//	注意这里只能有一个等于号，否则容易出现宽度为2的边缘
						{
							if (Current > HighThreshold)			//	绝对是边缘
								LinePD[X] = 255;
							else
								LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点
						}
					}
					else
					{
						int tg67x = tg22x + (AbsGx << (CANNY_SHIFT + 1));
						if (AbsGy > tg67x)
						{
							if ((Current >= First[X + 1]) && (Current > Third[X + 1]))
							{
								if (Current > HighThreshold)			//	绝对是边缘
									LinePD[X] = 255;
								else
									LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点
							}
						}
						else
						{
							int Flag = (Gx ^ Gy) < 0 ? -1 : 1;
							if (((Current >= First[X + 1 + Flag]) && (Current > Third[X + 1 - Flag]))
								//&& (((Current >= Second[X]) && (Current > Second[X + 2]))||
								//((Current >= First[X + 1]) && (Current >Third[X + 1])))
								)
							{
								if (Current > HighThreshold)			//	绝对是边缘
									LinePD[X] = 255;
								else
									LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点，弱边缘点
							}
						}
					}
				}
			}
		}
	}
	//	两个阈值相等，从上面的代码可以看出，很明显就不存在强弱边缘的区分了
	if (LowThreshold == HighThreshold) {
		//
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Dx != NULL)			std::free(Dx);
		if (Dy != NULL)			std::free(Dy);
		if (Magnitude != NULL)	std::free(Magnitude);
		return Status;
	}




	cv::Mat imagecanny(Height, Width, CV_8UC1, Dest, Stride);
	cv::Mat imagesrc(Height, Width, CV_8UC1, Src, Stride);






	//	判定依据有多种。有的人是判定弱边缘点的8邻域中是否存在强边缘，如果有则将弱边缘设置成强的。没有就认为是假边缘。
	//	另一种方案是用搜索算法，通过强边缘点，搜索8领域是否存在弱边缘，如果有，以弱边缘点为中心继续搜索，直到搜索不到弱边缘截止.
	{
		unsigned short *GrowQueueX = (unsigned short *)Dx;		//	利用上面的重复内存
		unsigned short *GrowQueueY = (unsigned short *)Dy;
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePD = Dest + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				if (LinePD[X] == 255)							//	8领域的区域生长，当前点是个强边缘
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];    //	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int YY = CurrentY - 1;
						if (YY >= 0)							//	判断象素(xx，yy) 是否在图像内部
						{
							int StartScan = YY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)			//	是个弱边缘点
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}

							int Index = StartScan + CurrentX;
							if (Dest[Index] == 127)
							{
								Dest[Index] = 255;
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = YY;
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}
						}
						{
							int StartScan = CurrentY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = CurrentY;
								}
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = CurrentY;
								}
							}
						}

						YY = CurrentY + 1;
						if (YY < Height)		//	判断象素(xx，yy) 是否在图像内部
						{
							int StartScan = YY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}

							int Index = StartScan + CurrentX;
							if (Dest[Index] == 127)
							{
								Dest[Index] = 255;
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = YY;
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}
						}
						StartPos++;
					}
				}
			}
		}
	}
	//FreeMemory:
	if (RowCopy != NULL)		std::free(RowCopy);
	if (Dx != NULL)				std::free(Dx);
	if (Dy != NULL)				std::free(Dy);
	if (Magnitude != NULL)		std::free(Magnitude);

	return Status;

}


//	按照Halcon的规则校正最顶层的缩放参数
void PMAlignTool::TM_CorrectScale(float &ScaleMin, float &ScaleMax, float &ScaleStep)
{
	float OldScaleMin = ScaleMin, OldScaleMax = ScaleMax;

	//	If the range of scales is not an integer multiple of ScaleStep, ScaleStep is modified accordingly.
	int N = (int)roundf((ScaleMax - ScaleMin) / ScaleStep);		//	四舍五入
	if (TM_AbsF(ScaleMax - ScaleMin - ScaleStep * N) > TM_EPS)	//	不能被整除，注意要取绝对值	
	{
		ScaleStep = (ScaleMax - ScaleMin) / N;					//	重新计算
	}

	//	To ensure a sampling of the range of possible scales that is independent of the given ScaleMin, the range of possible scales is modified as follows :
	//	If there is no positive integer value n such that ScaleMin plus n times ScaleStep is exactly 0.0, ScaleMin is decreased by up to ScaleStep and ScaleMax 
	//	is increased such that the range of possible scales is increased by ScaleStep.

	int T = (int)(-ScaleMin / ScaleStep);
	if (TM_AbsF(ScaleMin + ScaleStep * T) > TM_EPS)		//	如果找不到一个整数（不一定是正整数）是的AngleStart加上整数*AngleStep达到0，则适当修正AngleStep和AngleExtent
	{
		ScaleMin = -ScaleStep * T;
		ScaleMax += ScaleStep;							//	同时为了保证搜索范围，这个AngleExtent必须同步增加一个步长
	}
}






/// <summary>
/// 按照形状匹配最小尺度的数据要求，删除一些不必要的点，支持InPlace操作，这个尺度在这里被理解为连续的特征点数，本例采用了8领域的区域生长法
int PMAlignTool::TM_ClearComponentLessThanSpecificSize(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1)											return TM_STATUS_INVALIDPARAMETER;
	int Status = TM_STATUS_OK;

	if (Dest != Src)
		memcpy(Dest, Src, Height * Stride * sizeof(unsigned char));
	if ((Amount == 0) || (Amount == 1))		//	无需处理的
	{
		Status = TM_STATUS_OK;
	}
	else
	{
		int StartPos = 0, EndPos = 0;
		unsigned short *GrowQueueX = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned short *GrowQueueY = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned char *MagicFlag = (unsigned char *)calloc(Height * Stride, sizeof(unsigned char));
		if ((GrowQueueX == NULL) || (GrowQueueY == NULL) || (MagicFlag == NULL))
		{
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (GrowQueueX != NULL)	std::free(GrowQueueX);
			if (GrowQueueY != NULL)std::free(GrowQueueY);
			if (MagicFlag != NULL)	std::free(MagicFlag);
		}
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePS = Src + Y * Stride;
			unsigned char *LinePM = MagicFlag + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				//	是个特征点，而且这个点之前还没有被处理过
				if ((LinePS[X] == 255) && (LinePM[X] == 0))
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					//	标记这个点被处理过了
					LinePM[X] = 1;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];			//	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int Left = CurrentX - 1, Right = CurrentX + 1;	//	8邻域象素的坐标
						int Top = CurrentY - 1, Bottom = CurrentY + 1;
						if (Top >= 0)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Top * Stride + Left;			//	左上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;					//	这一点处理过了，这个算法其实就是区域生长非递归程序的变异
								}
							}
							int Index = Top * Stride + CurrentX;			//	上
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Top;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Top * Stride + Right;			//	右上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;
								}
							}
						}

						if (Left >= 0)										//	左
						{
							int Index = CurrentY * Stride + Left;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Left;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Right < Width)									//	右
						{
							int Index = CurrentY * Stride + Right;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Right;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Bottom < Height)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Bottom * Stride + Left;				//	左下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
							int Index = Bottom * Stride + CurrentX;				//	下
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Bottom;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Bottom * Stride + Right;			//	右下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
						}
						StartPos++;
					}
					//	EndPos表示的就是连续的特征点数量，如果小于设定的值，则把这些特征点赋值为非特征点
					if (EndPos <= Amount)
					{
						for (int K = 0; K <= EndPos; K++)
						{
							Dest[GrowQueueY[K] * Stride + GrowQueueX[K]] = 0;
						}
					}
				}
			}
		}
		//FreeMemroy:
		if (GrowQueueX != NULL)	std::free(GrowQueueX);
		if (GrowQueueY != NULL)	std::free(GrowQueueY);
		if (MagicFlag != NULL)	std::free(MagicFlag);
	}
	return Status;
}









//////////////////////////////////////////////////////////////////////////////////////run相关的私有函数







//	计算每一层的最小的分数，越往高层，对应的得分也需要相应的降低
float PMAlignTool::TM_GetMinScore(float MinScore, int NumLevel, int MaxLevel, float Cof)   // = 0.98
{
	if (NumLevel >= MaxLevel)	return -1;
	float Score = MinScore;
	for (int Y = 0; Y < NumLevel; Y++)
	{
		Score = Score * Cof;			//	似乎加了亚像素后，这里可以取的比较大了，有利于速度的提高
	}
	return Score;
}


////zhangyuantest
//float PMAlignTool::TM_GetMinScore(float MinScore, int NumLevel, int MaxLevel, float Cof) // e.g., Cof = 0.9
//{
//	if (NumLevel >= MaxLevel) return -1;
//	float decayFactor = pow(Cof, NumLevel); // Cof^NumLevel
//	float Score = MinScore * decayFactor;
//	return Score;
//}




/// 计算贪心数据的一些阈值，注意这个函数只是为了SSE相关代码服务的
void PMAlignTool::TM_GetGreedinessThreshold(float Greediness, float MinScore, int PointAmount, float *Threshold)
{
	float NormMinScore = MinScore / PointAmount;
	float NormGreediness = ((1 - Greediness * MinScore) / (1 - Greediness)) / PointAmount;
	for (int Z = 0; Z < PointAmount / 4; Z++)		//	我只在SSE的代码里增加这个判断
	{
		//	后面的乘以((Z + 1) * 4)为考虑的局部得分的放大系数
		Threshold[Z] = TM_Min((MinScore - 1) + NormGreediness * ((Z + 1) * 4), NormMinScore * ((Z + 1) * 4)) * ((Z + 1) * 4);
	}
}





int PMAlignTool::TM_MaxFilter5X5_F(float *Src, float *Dest, int Width, int Height)
{
	if ((Src == NULL) || (Dest == NULL))					return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))						return TM_STATUS_INVALIDPARAMETER;

	float *RowCopy = (float *)malloc((Width + 4) * 5 * sizeof(float));
	if (RowCopy == NULL)	return TM_STATUS_OUTOFMEMORY;

	float *First = RowCopy;
	float *Second = RowCopy + (Width + 4);
	float *Third = RowCopy + (Width + 4) * 2;
	float *Four = RowCopy + (Width + 4) * 3;
	float *Five = RowCopy + (Width + 4) * 4;

	memcpy(Third, Src, sizeof(float));
	memcpy(Third + 1, Src, sizeof(float));
	memcpy(Third + 2, Src, Width * sizeof(float));												//	拷贝数据到中间位置
	memcpy(Third + (Width + 2), Src + (Width - 1), sizeof(float));
	memcpy(Third + (Width + 3), Src + (Width - 1), sizeof(float));

	memcpy(First, Third, (Width + 4) * sizeof(float));													//	第一行和第三行一样
	memcpy(Second, Third, (Width + 4) * sizeof(float));													//	第二行和第三行一样

	memcpy(Four, Src + Width, sizeof(float));
	memcpy(Four + 1, Src + Width, sizeof(float));
	memcpy(Four + 2, Src + Width, Width * sizeof(float));
	memcpy(Four + (Width + 2), Src + Width + (Width - 1), sizeof(float));
	memcpy(Four + (Width + 3), Src + Width + (Width - 1), sizeof(float));

	memcpy(Five, Src + Width * 2, sizeof(float));
	memcpy(Five + 1, Src + Width * 2, sizeof(float));
	memcpy(Five + 2, Src + Width * 2, Width * sizeof(float));
	memcpy(Five + (Width + 2), Src + Width * 2 + (Width - 1), sizeof(float));
	memcpy(Five + (Width + 3), Src + Width * 2 + (Width - 1), sizeof(float));

	int BlockSize = 4, Block = Width / BlockSize;

	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePS = Src + Y * Width;
		float *LinePD = Dest + Y * Width;
		if (Y != 0)
		{
			float *Temp = First; First = Second; Second = Third; Third = Four; Four = Five; Five = Temp;
		}
		if (Y == Height - 2)
		{
			memcpy(Five, Four, (Width + 4) * sizeof(float));
		}
		else if (Y == Height - 1)
		{
			memcpy(Five, Third, (Width + 4) * sizeof(float));
			memcpy(Four, Third, (Width + 4) * sizeof(float));
		}
		else
		{
			memcpy(Five, Src + Width * (Y + 2), sizeof(float));
			memcpy(Five + 1, Src + Width * (Y + 2), sizeof(float));
			memcpy(Five + 2, Src + Width * (Y + 2), Width * sizeof(float));
			memcpy(Five + (Width + 2), Src + Width * (Y + 2) + (Width - 1), sizeof(float));
			memcpy(Five + (Width + 3), Src + Width * (Y + 2) + (Width - 1), sizeof(float));
		}
		for (int X = 0; X < Block * BlockSize; X += BlockSize)
		{
			__m128 P0 = _mm_loadu_ps(First + X + 0);
			__m128 P1 = _mm_loadu_ps(First + X + 1);
			__m128 P2 = _mm_loadu_ps(First + X + 2);
			__m128 P3 = _mm_loadu_ps(First + X + 3);
			__m128 P4 = _mm_loadu_ps(First + X + 4);

			__m128 P5 = _mm_loadu_ps(Second + X + 0);
			__m128 P6 = _mm_loadu_ps(Second + X + 1);
			__m128 P7 = _mm_loadu_ps(Second + X + 2);
			__m128 P8 = _mm_loadu_ps(Second + X + 3);
			__m128 P9 = _mm_loadu_ps(Second + X + 4);

			__m128 P10 = _mm_loadu_ps(Third + X + 0);
			__m128 P11 = _mm_loadu_ps(Third + X + 1);
			__m128 P12 = _mm_loadu_ps(Third + X + 2);
			__m128 P13 = _mm_loadu_ps(Third + X + 3);
			__m128 P14 = _mm_loadu_ps(Third + X + 4);

			__m128 P15 = _mm_loadu_ps(Four + X + 0);
			__m128 P16 = _mm_loadu_ps(Four + X + 1);
			__m128 P17 = _mm_loadu_ps(Four + X + 2);
			__m128 P18 = _mm_loadu_ps(Four + X + 3);
			__m128 P19 = _mm_loadu_ps(Four + X + 4);

			__m128 P20 = _mm_loadu_ps(Five + X + 0);
			__m128 P21 = _mm_loadu_ps(Five + X + 1);
			__m128 P22 = _mm_loadu_ps(Five + X + 2);
			__m128 P23 = _mm_loadu_ps(Five + X + 3);
			__m128 P24 = _mm_loadu_ps(Five + X + 4);

			__m128 Min0 = _mm_max_ps(_mm_max_ps(P0, P1), _mm_max_ps(P2, P3));
			__m128 Min1 = _mm_max_ps(_mm_max_ps(P4, P5), _mm_max_ps(P6, P7));
			__m128 Min2 = _mm_max_ps(_mm_max_ps(P8, P9), _mm_max_ps(P10, P11));
			__m128 Min3 = _mm_max_ps(_mm_max_ps(P13, P14), _mm_max_ps(P15, P16));
			__m128 Min4 = _mm_max_ps(_mm_max_ps(P17, P18), _mm_max_ps(P19, P20));
			__m128 Min5 = _mm_max_ps(_mm_max_ps(P21, P22), _mm_max_ps(P23, P24));

			__m128 Min012 = _mm_max_ps(_mm_max_ps(Min0, Min1), Min2);
			__m128 Min345 = _mm_max_ps(_mm_max_ps(Min3, Min4), Min5);

			_mm_storeu_ps(LinePD + X, _mm_max_ps(_mm_max_ps(Min012, Min345), P12));

		}
		for (int X = Block * BlockSize; X < Width; X++)
		{
			float P0 = First[X + 0];
			float P1 = First[X + 1];
			float P2 = First[X + 2];
			float P3 = First[X + 3];
			float P4 = First[X + 4];

			float P5 = Second[X + 0];
			float P6 = Second[X + 1];
			float P7 = Second[X + 2];
			float P8 = Second[X + 3];
			float P9 = Second[X + 4];

			float P10 = Third[X + 0];
			float P11 = Third[X + 1];
			float P12 = Third[X + 2];
			float P13 = Third[X + 3];
			float P14 = Third[X + 4];

			float P15 = Four[X + 0];
			float P16 = Four[X + 1];
			float P17 = Four[X + 2];
			float P18 = Four[X + 3];
			float P19 = Four[X + 4];

			float P20 = Five[X + 0];
			float P21 = Five[X + 1];
			float P22 = Five[X + 2];
			float P23 = Five[X + 3];
			float P24 = Five[X + 4];

			float Min0 = TM_Max(TM_Max(P0, P1), TM_Max(P2, P3));
			float Min1 = TM_Max(TM_Max(P4, P5), TM_Max(P6, P7));
			float Min2 = TM_Max(TM_Max(P8, P9), TM_Max(P10, P11));
			float Min3 = TM_Max(TM_Max(P13, P14), TM_Max(P15, P16));
			float Min4 = TM_Max(TM_Max(P17, P18), TM_Max(P19, P20));
			float Min5 = TM_Max(TM_Max(P21, P22), TM_Max(P23, P24));
			float Min012 = TM_Max(TM_Max(Min0, Min1), Min2);
			float Min345 = TM_Max(TM_Max(Min3, Min4), Min5);

			LinePD[X] = TM_Max(TM_Max(Min012, Min345), P12);
		}
	}
	std::free(RowCopy);
	return TM_STATUS_OK;

}






int PMAlignTool::TM_Shape_UpdateLocalMaxInfo_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR)
{
	int Status = TM_STATUS_OK;
	if (NSRT.PointAmount == 0)
	{
		return TM_STATUS_OK;
	}
	else
	{

		int SrcW = Src.Width;
		unsigned short *PosX = NSRT.PosX, *PosY = NSRT.PosY;
		float *GradientX_T = NSRT.GradientX, *GradientY_T = NSRT.GradientY;
		int *Offset = (int *)malloc(NSRT.PointAmount * sizeof(int));
		float *Threshold = (float *)malloc((NSRT.PointAmount / 4) * sizeof(float));
		if ((Offset == NULL) || (Threshold == NULL))
		{
			Status = TM_STATUS_NULLREFRENCE;
			//
			if (Offset != NULL)			std::free(Offset);
			if (Threshold != NULL)		std::free(Threshold);
			return Status;
		}
		for (int Z = 0; Z < NSRT.PointAmount; Z++)
		{
			Offset[Z] = PosY[Z] * SrcW + PosX[Z];
		}
		int PointAmount = (EndY - StartY + 1) * (EndX - StartX + 1);

		if (PointAmount == 25)		//	可以看成是5个4 + 5个1
		{
			float NGV0 = 0, NGV1 = 0, NGV2 = 0, NGV3 = 0, NGV = 0;
			int SrcPos = StartY * SrcW + StartX;
			TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);

			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }

			SrcPos = (StartY + 1) * SrcW + StartX;
			if (MR.Score > MinScore)
			{
				MinScore = MR.Score;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			}
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);
			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 1.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 1.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 1.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 1.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }

			SrcPos = (StartY + 2) * SrcW + StartX;
			if (MR.Score > MinScore)
			{
				MinScore = MR.Score;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			}
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);

			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 2.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 2.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 2.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 2.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }

			SrcPos = (StartY + 3) * SrcW + StartX;
			if (MR.Score > MinScore)
			{
				MinScore = MR.Score;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			}
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);

			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 3.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 3.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 3.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 3.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }

			SrcPos = (StartY + 4) * SrcW + StartX;
			if (MR.Score > MinScore)
			{
				MinScore = MR.Score;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			}
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);

			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 4.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 4.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 4.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 4.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }

			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, StartY * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 0.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, (StartY + 1) * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 1.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, (StartY + 2) * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 2.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, (StartY + 3) * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 3.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, (StartY + 4) * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 4.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		}
		else
		{
			for (int Y = StartY; Y <= EndY; Y++)
			{
				for (int X = StartX; X <= EndX; X++)
				{
					int SrcPos = Y * SrcW + X;
					float NGV = 0;
					TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
					if (NGV > MR.Score)
					{
						MR.Score = NGV;
						MR.Col = (float)X;
						MR.Row = (float)Y;
						MR.AngleIndex = AngleIndex;
						MR.ScaleRIndex = ScaleRIndex;
						MR.ScaleCIndex = ScaleCIndex;
					}
				}
			}
		}
		//FreeMemory:
		if (Offset != NULL)			std::free(Offset);
		if (Threshold != NULL)	std::free(Threshold);
		return Status;
	}
}







float PMAlignTool::TM_GetOverlapRectangleArea(PointF C1, int W1, int H1, float A1, PointF C2, int W2, int H2, float A2)
{
	int Amount = 0;
	PointF P1[4], P2[4], P[20];				//	如果 P1和P2完全相同，执行TM_IntersectionPolygon后，返回的Amount为最大可能到16，可以通过修改TM_LineCross的判断条件改为>=解决
	TM_GetRotateRectanglePoint(C1, P1, W1, H1, A1);
	TM_GetRotateRectanglePoint(C2, P2, W2, H2, A2);
	TM_IntersectionPolygon(P1, P2, P, 4, 4, Amount);
	if (Amount != 0)
	{
		//	对结果顺时针排序
		TM_SortPolygon(P, Amount, true);
		return TM_GetPolygonArea(P, Amount);
	}
	else
	{
		return 0;
	}
}









//	以Center点为中心坐标，顺时针旋转矩形
void PMAlignTool::TM_GetRotateRectanglePoint(PointF Center, PointF *Corner, int Width, int Height, float Angle)
{
	PointF P;
	float HalfW = Width * 0.5f, HalfH = Height * 0.5f;
	P.X = Center.X - HalfW, P.Y = Center.Y - HalfH;
	Corner[0] = TM_GetRotatePoint(Center, P, Angle);		//	左上角
	P.X = Center.X + HalfW, P.Y = Center.Y - HalfH;
	Corner[1] = TM_GetRotatePoint(Center, P, Angle);		//	右上角	
	P.X = Center.X + HalfW, P.Y = Center.Y + HalfH;
	Corner[2] = TM_GetRotatePoint(Center, P, Angle);		//	右下角
	P.X = Center.X - HalfW, P.Y = Center.Y + HalfH;
	Corner[3] = TM_GetRotatePoint(Center, P, Angle);		//	左下角
}



PointF  PMAlignTool::TM_GetRotatePoint(PointF Center, PointF P, float Angle)
{
	PointF Out;
	float SinValue = sinf(Angle);
	float CosValue = cosf(Angle);
	float OffsetX = P.X - Center.X;
	float OffsetY = P.Y - Center.Y;
	Out.X = CosValue * OffsetX - SinValue * OffsetY + Center.X;
	Out.Y = SinValue * OffsetX + CosValue * OffsetY + Center.Y;;
	return Out;
}




//	判断两个凸多边形是否相交，如果相交，返回重叠区域的顶点的坐标以及数量
//	P1， P2里的坐标点也要求按照顺时针排序的
void  PMAlignTool::TM_IntersectionPolygon(PointF *P1, PointF *P2, PointF *P, int Amount1, int Amount2, int &Amount)
{
	Amount = 0;
	//	1、通过枚举box1和box2的各条边界，求box1和box2的交点
	for (int Y = 0; Y < Amount1; Y++)
	{
		LineF C1;
		C1.Start.X = P1[Y].X;
		C1.Start.Y = P1[Y].Y;
		if (Y != Amount1 - 1)
		{
			C1.End.X = P1[Y + 1].X;
			C1.End.Y = P1[Y + 1].Y;
		}
		else
		{
			C1.End.X = P1[0].X;
			C1.End.Y = P1[0].Y;
		}
		for (int X = 0; X < Amount2; X++)
		{
			LineF C2;
			C2.Start.X = P2[X].X;
			C2.Start.Y = P2[X].Y;
			if (X != Amount2 - 1)
			{
				C2.End.X = P2[X + 1].X;
				C2.End.Y = P2[X + 1].Y;
			}
			else
			{
				C2.End.X = P2[0].X;
				C2.End.Y = P2[0].Y;
			}
			PointF Cross;
			bool Flag = TM_LineCross(C1, C2, Cross);
			if (Flag == true)
			{
				P[Amount].X = Cross.X;
				P[Amount].Y = Cross.Y;
				Amount++;
			}
		}
	}
	//	2、求box1在box2内部的点
	for (int Y = 0; Y < Amount1; Y++)
	{
		if (TM_IsPointInsidePolygon(P1[Y], P2, Amount2) == true)
		{
			P[Amount].X = P1[Y].X;
			P[Amount].Y = P1[Y].Y;
			Amount++;
		}
	}
	//	3、求box2在box1内部的点
	for (int Y = 0; Y < Amount2; Y++)
	{
		if (TM_IsPointInsidePolygon(P2[Y], P1, Amount1) == true)
		{
			P[Amount].X = P2[Y].X;
			P[Amount].Y = P2[Y].Y;
			Amount++;
		}
	}
}




//  判断两条线段是否相交,如果相交，则CrossPoint中保存了相交
//	的交点坐标，并返回true,否则返回false
bool  PMAlignTool::TM_LineCross(LineF Line1, LineF Line2, PointF &CrossPoint)
{
	PointF CA, BA, DA, BC, DC, AC;

	PointF A = Line1.Start, B = Line1.End;
	PointF C = Line2.Start, D = Line2.End;

	BA.X = B.X - A.X, BA.Y = B.Y - A.Y;
	CA.X = C.X - A.X, CA.Y = C.Y - A.Y;
	DA.X = D.X - A.X, DA.Y = D.Y - A.Y;

	//  两个三角形的面积同号则不相交，如果加上等号，即>=0，则表示其中一个为0
	//	此时其中一条线段端点落在另一条线段上，这个看情况决定是否要加上
	if (TM_VectorCross2d(CA, BA) * TM_VectorCross2d(DA, BA) > 0)
	{
		return false;
	}

	//	分开写，减少一些判断
	BC.X = B.X - C.X, BC.Y = B.Y - C.Y;
	DC.X = D.X - C.X, DC.Y = D.Y - C.Y;
	AC.X = A.X - C.X, AC.Y = A.Y - C.Y;

	if (TM_VectorCross2d(BC, DC) * TM_VectorCross2d(AC, DC) > 0)
	{
		return false;
	}

	float X1 = A.X, Y1 = A.Y;
	float X2 = B.X, Y2 = B.Y;
	float X3 = C.X, Y3 = C.Y;
	float X4 = D.X, Y4 = D.Y;
	float K = (X1 - X2) * (Y3 - Y4) - (Y1 - Y2) * (X3 - X4);

	if (K != 0)			//  不共线
	{
		float InvK = 1.0f / K;
		CrossPoint.X = ((X1 * Y2 - Y1 * X2) * (X3 - X4) - (X1 - X2) * (X3 * Y4 - Y3 * X4)) * InvK;
		CrossPoint.Y = ((X1 * Y2 - Y1 * X2) * (Y3 - Y4) - (Y1 - Y2) * (X3 * Y4 - Y3 * X4)) * InvK;
		return true;
	}
	return false;
}


//  二维平面向量的叉乘
float PMAlignTool::TM_VectorCross2d(PointF A, PointF B)
{
	return A.X * B.Y - A.Y * B.X;
}





//	使用向量叉乘计算多边形面积，前提是多边形所有点按顺时针顺序排列
float PMAlignTool::TM_GetPolygonArea(PointF *Polygon, int Amount)
{
	float Area = 0;
	for (int Y = 0; Y < Amount; Y++)
	{
		PointF Start, End;
		Start.X = Polygon[Y].X;
		Start.Y = Polygon[Y].Y;
		if (Y != Amount - 1)
		{
			End.X = Polygon[Y + 1].X;
			End.Y = Polygon[Y + 1].Y;
		}
		else
		{
			End.X = Polygon[0].X;
			End.Y = Polygon[0].Y;
		}

		Area += TM_VectorCross2d(Start, End);
	}
	return TM_AbsF(Area * 0.5f);
}





//  判断点是否在多边形内部,其原理为射线法，即从Point作一条水平线，
//  如果与Polygon的焦点数量为奇数，则在Polygon内，否则在Polygon外
//	注意这里的Polygon里的点必须都是经过了顺时针排序的（因为现在向左侧构造射线）。
bool PMAlignTool::TM_IsPointInsidePolygon(PointF P, PointF *Polygon, int Amount)
{
	bool InSide = false;
	float MinX = 100000000000.0f;
	//	求得当前多边形的最小X坐标
	for (int Y = 0; Y < Amount; Y++)
	{
		if (MinX > Polygon[Y].X) MinX = Polygon[Y].X;
	}
	// 做一条从Point到多边形最左端位置的水平(y保持不变)射线,注意终点的X坐标要在MinX的基础上减1
	LineF AssistL;
	AssistL.Start.X = P.X, AssistL.Start.Y = P.Y;
	AssistL.End.X = MinX - 1, AssistL.End.Y = P.Y;

	for (int Y = 0; Y < Amount; Y++)
	{
		LineF CurrentL;
		//	构建当前的线条数据
		CurrentL.Start.X = Polygon[Y].X;
		CurrentL.Start.Y = Polygon[Y].Y;
		if (Y != Amount - 1)
		{
			CurrentL.End.X = Polygon[Y + 1].X;
			CurrentL.End.Y = Polygon[Y + 1].Y;
		}
		else   //	构成一个闭环
		{
			CurrentL.End.X = Polygon[0].X;
			CurrentL.End.Y = Polygon[0].Y;
		}
		//  为了排除特殊情况,只有在线段的一个端点在射线下方，另一个端点在射线上方或者射线上的时候，才认为线段与射线相交
		if ((TM_Min(CurrentL.Start.Y, CurrentL.End.Y) < P.Y) && (TM_Max(CurrentL.Start.Y, CurrentL.End.Y) >= P.Y))
		{
			PointF Cross;
			bool Flag = TM_LineCross(AssistL, CurrentL, Cross);
			//	相交且交点坐标在起点的左边
			if ((Flag == true) && (Cross.X <= P.X))
			{
				InSide = !InSide;		//	奇	偶  奇	偶
			}
		}
	}
	return InSide;
}




//zhangyuantest：这个函数添加了极值点的左右截断
int PMAlignTool::TM_SubPixel1D(float Pos0, float Pos1, float Pos2, float Value0, float Value1, float Value2, float &Pos)
{
	double M[3 * 3], N[3 * 3], MN[3 * 3], InvMN[3 * 3], T[3 * 3], ZZ[3], Beta[3];

	M[0] = Pos0 * Pos0, M[1] = Pos0; M[2] = 1;
	M[3] = Pos1 * Pos1, M[4] = Pos1; M[5] = 1;
	M[6] = Pos2 * Pos2, M[7] = Pos2; M[8] = 1;
	ZZ[0] = Value0, ZZ[1] = Value1, ZZ[2] = Value2;

	TM_Transpose_Matrix3X3(M, N);
	TM_Mul_Matrix3X3(N, M, MN);
	if (TM_InvMatrix(MN, InvMN, 3) != TM_STATUS_OK) return TM_STATUS_OUTOFMEMORY;
	TM_Mul_Matrix3X3(InvMN, N, T);
	TM_Mul_Matrix3X1(T, ZZ, Beta);

	if (Beta[0] < 0)
	{
		Pos = (float)(-Beta[1] / (2 * Beta[0]));
		//
		if (Pos < Pos0) {
			Pos = Pos0;
		}
		else if (Pos > Pos2) {
			Pos = Pos2;
		}
	}
	else
	{
		Pos = Pos1;								//	否则在这个区间没有最大值，返回中间那个值
	}
	return TM_STATUS_OK;
}







inline void PMAlignTool::TM_Transpose_Matrix3X3(double *A, double *B)
{
	B[0] = A[0]; B[1] = A[3]; B[2] = A[6];
	B[3] = A[1]; B[4] = A[4]; B[5] = A[7];
	B[6] = A[2]; B[7] = A[5]; B[8] = A[8];
}




inline void PMAlignTool::TM_Mul_Matrix3X3(double *A, double *B, double *C)
{
	C[0] = A[0] * B[0] + A[1] * B[3] + A[2] * B[6];
	C[1] = A[0] * B[1] + A[1] * B[4] + A[2] * B[7];
	C[2] = A[0] * B[2] + A[1] * B[5] + A[2] * B[8];
	C[3] = A[3] * B[0] + A[4] * B[3] + A[5] * B[6];
	C[4] = A[3] * B[1] + A[4] * B[4] + A[5] * B[7];
	C[5] = A[3] * B[2] + A[4] * B[5] + A[5] * B[8];
	C[6] = A[6] * B[0] + A[7] * B[3] + A[8] * B[6];
	C[7] = A[6] * B[1] + A[7] * B[4] + A[8] * B[7];
	C[8] = A[6] * B[2] + A[7] * B[5] + A[8] * B[8];

	if (fabs(C[0]) < 1E-10)	C[0] = 0;
	if (fabs(C[1]) < 1E-10)	C[1] = 0;
	if (fabs(C[2]) < 1E-10)	C[2] = 0;
	if (fabs(C[3]) < 1E-10)	C[3] = 0;
	if (fabs(C[4]) < 1E-10)	C[4] = 0;
	if (fabs(C[5]) < 1E-10)	C[5] = 0;
	if (fabs(C[6]) < 1E-10)	C[6] = 0;
	if (fabs(C[7]) < 1E-10)	C[7] = 0;
	if (fabs(C[8]) < 1E-10)	C[8] = 0;
}

//LUP求解方程
inline void PMAlignTool::TM_LUP_Solve(double *L, double *U, int *P, double *B, double *LUP, int N)
{
	double *Temp = (double *)calloc(N, sizeof(double));
	for (int Y = 0; Y < N; Y++)
	{
		Temp[Y] = B[P[Y]];
		for (int X = 0; X < Y; X++)
		{
			Temp[Y] = Temp[Y] - L[Y * N + X] * Temp[X];
		}
	}
	//反向替换
	for (int Y = N - 1; Y >= 0; Y--)
	{
		LUP[Y] = Temp[Y];
		for (int X = N - 1; X > Y; X--)
		{
			LUP[Y] = LUP[Y] - U[Y * N + X] * LUP[X];
		}
		LUP[Y] /= U[Y * N + Y];
	}
	std::free(Temp);
}


//LUP求逆(将每列b求出的各列x进行组装)
int PMAlignTool::TM_InvMatrix(double *A, double *Inv, int N)
{
	void *Memory = (void *)calloc((N * N * 3 + 2 * N) * sizeof(double) + N * sizeof(int), 1);
	if (Memory == NULL)	return TM_STATUS_OUTOFMEMORY;

	double *Clone = (double *)Memory;					//	创建矩阵A的副本，注意不能直接用A计算，因为LUP分解算法已将其改变
	double *Inv_Each = Clone + N * N;	//	//矩阵逆的各列
	double *L = Inv_Each + N;
	double *U = L + N * N;
	double *B = U + N * N;
	int *P = (int *)(B + N);

	for (int Y = 0; Y < N; Y++)
	{
		//构造单位阵的每一列
		memset(B, 0, N * sizeof(double));
		B[Y] = 1;

		//每次都需要重新将A复制一份
		memcpy(Clone, A, N * N * sizeof(double));

		if (TM_LUP_Descomposition(Clone, L, U, P, N) != TM_STATUS_OK)	return TM_STATUS_UNKNOWNERROR;

		TM_LUP_Solve(L, U, P, B, Inv_Each, N);

		memcpy(Inv + Y * N, Inv_Each, N * sizeof(double));//将各列拼接起来
	}

	TM_InPlaceTransposeD(Inv, N);//由于现在根据每列B算出的x按行存储，因此需转置

	std::free(Memory);

	return TM_STATUS_OK;
}


//LUP分解
int PMAlignTool::TM_LUP_Descomposition(double *A, double *L, double *U, int *P, int N)
{
	int Row = 0;
	for (int Y = 0; Y < N; Y++)
	{
		P[Y] = Y;
	}
	for (int Y = 0; Y < N - 1; Y++)
	{
		double T = 0.0;
		for (int X = Y; X < N; X++)
		{
			if (fabs(A[X * N + Y]) > T)
			{
				T = fabs(A[X * N + Y]);
				Row = X;
			}
		}
		if (0 == T)
		{
			//	cout << "矩阵奇异，无法计算逆" << endl;
			return TM_STATUS_UNKNOWNERROR;
		}
		//交换P[Y]和P[Row]
		TM_SwapI(P[Y], P[Row]);

		for (int X = 0; X < N; X++)
		{
			//交换A[Y][X]和 A[Row][X]
			TM_SwapD(A[Y * N + X], A[Row * N + X]);
		}

		//以下同LU分解
		double u = A[Y * N + Y], l = 0.0;
		for (int X = Y + 1; X < N; X++)
		{
			l = A[X * N + Y] / u;
			A[X * N + Y] = l;
			for (int k = Y + 1; k < N; k++)
			{
				A[X * N + k] = A[X * N + k] - A[Y * N + k] * l;
			}
		}
	}

	//构造L和U
	for (int Y = 0; Y < N; Y++)
	{
		for (int X = 0; X <= Y; X++)
		{
			if (Y != X)
			{
				L[Y * N + X] = A[Y * N + X];
			}
			else
			{
				L[Y * N + X] = 1;
			}
		}
		for (int k = Y; k < N; k++)
		{
			U[Y * N + k] = A[Y * N + k];
		}
	}
	return TM_STATUS_OK;
}


inline void PMAlignTool::TM_Mul_Matrix3X1(double *A, double *B, double *C)
{
	C[0] = A[0] * B[0] + A[1] * B[1] + A[2] * B[2];
	C[1] = A[3] * B[0] + A[4] * B[1] + A[5] * B[2];
	C[2] = A[6] * B[0] + A[7] * B[1] + A[8] * B[2];
	if (fabs(C[0]) < 1E-10)	C[0] = 0;
	if (fabs(C[1]) < 1E-10)	C[1] = 0;
	if (fabs(C[2]) < 1E-10)	C[2] = 0;
}




