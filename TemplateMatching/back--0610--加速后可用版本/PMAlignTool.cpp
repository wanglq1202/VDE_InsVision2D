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






void PMAlignTool::Clear_Shape_Model_steprun()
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
				for (int Y = 0; Y < NM->Reserved; Y++)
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
				for (int Y = 0; Y < NM->Reserved; Y++)
				{
					if (NM->Contours[Y].PosX != NULL)	std::free(NM->Contours[Y].PosX);
					if (NM->Contours[Y].PosY != NULL)	std::free(NM->Contours[Y].PosY);
					if (NM->Contours[Y].Angle != NULL)	std::free(NM->Contours[Y].Angle);
				}
				std::free(NM->Contours);
			}
			//亚像素轮廓数据
			if (NM->ContoursSubPixel.PosX != NULL) {
				std::free(NM->ContoursSubPixel.PosX);
			}
			if (NM->ContoursSubPixel.PosY != NULL) {
				std::free(NM->ContoursSubPixel.PosY);
			}
			if (NM->ContoursSubPixel.Angle != NULL) {
				std::free(NM->ContoursSubPixel.Angle);
			}
			//	注意把这些数据全部清0，免得小人不小心有利用
			memset(NM, 0, sizeof(Shape_Model));
			std::free((void *)this->ModelID);
			this->ModelID = 0;
		}
	}
}





void PMAlignTool::Clear_ScaledShape_Model_granularity(Shape_Model *NM)
{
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
					Amount = NM->Node[Y].AngleAmount * NM->Node[Y].ScaleRAmount;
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
		for (int Y = 0; Y < NM->Reserved; Y++)
		{
			if (NM->Contours[Y].PosX != NULL)	std::free(NM->Contours[Y].PosX);
			if (NM->Contours[Y].PosY != NULL)	std::free(NM->Contours[Y].PosY);
			if (NM->Contours[Y].Angle != NULL)	std::free(NM->Contours[Y].Angle);
		}
		std::free(NM->Contours);
	}
	//	注意把这些数据全部清0，免得小人不小心有利用
	memset(NM, 0, sizeof(Shape_Model));
}






int  PMAlignTool::Get_Shape_Model_Contours_steprun(Shape_Contours &Contours, int Level)
{
	if (this->ModelID == 0)				return TM_STATUS_INVALIDPARAMETER;
	int Flag = ((int *)this->ModelID)[0];
	if ((Flag == 20230101) || (Flag == 20230202) || (Flag == 20230303))
	{

		////【原始版本】
		//Shape_Model *SM = (Shape_Model *)this->ModelID;
		//if (Level >= SM->NumLevels) {
		//	return TM_STATUS_INVALIDPARAMETER;
		//}
		//Contours = SM->Contours[Level];
		//return TM_STATUS_OK;



	//	//【新版本：返回粗糙/精细/全部特征】内存还没处理
	//	int matchindex = 0;
	//	Shape_Model *SM = (Shape_Model *)this->ModelID;
	//	//
	//	Contours.Width = SM->Contours[matchindex].Width;
	//	Contours.Height = SM->Contours[matchindex].Height;
	//	Contours.PointAmount = SM->Contours[matchindex].PointAmount;
	//	Contours.Rect = SM->Contours[matchindex].Rect;
	//	Contours.Reserved = SM->Contours[matchindex].Reserved;
	//	// 为指针分配新内存，并复制数据
	//	if (Contours.PointAmount > 0) {
	//		Contours.PosX = new float[Contours.PointAmount];
	//		Contours.PosY = new float[Contours.PointAmount];
	//		Contours.Angle = new float[Contours.PointAmount];
	//		// 复制数组内容
	//		std::memcpy(Contours.PosX, SM->Contours[matchindex].PosX, Contours.PointAmount * sizeof(float));
	//		std::memcpy(Contours.PosY, SM->Contours[matchindex].PosY, Contours.PointAmount * sizeof(float));
	//		std::memcpy(Contours.Angle, SM->Contours[matchindex].Angle, Contours.PointAmount * sizeof(float));
	//	}
	//	//
	//	for (int i = 0; i < Contours.PointAmount; i++) {
	//		Contours.PosX[i] *= this->GranularitySize[matchindex];
	//		Contours.PosY[i] *= this->GranularitySize[matchindex];
	//		Contours.PosX[i]+=0.5;
	//		Contours.PosY[i]+=0.5;
	//	}
	//}
	//return TM_STATUS_INVALIDPARAMETER;



		//【原始版本】
		Shape_Model *SM = (Shape_Model *)this->ModelID;
		if (this->GranularitySize.size() == 3) {
			Contours = SM->Contours[0];
		}
		else {
			if (Level >= SM->NumLevels) {
				return TM_STATUS_INVALIDPARAMETER;
			}
			Contours = SM->Contours[Level];
		}
		return TM_STATUS_OK;
	}
}




int  PMAlignTool::Get_Shape_Model_Contours(Shape_Contours &Contours, int Level)
{
	if (this->ModelID == 0)				return TM_STATUS_INVALIDPARAMETER;
	int Flag = ((int *)this->ModelID)[0];
	if ((Flag == 20230101) || (Flag == 20230202) || (Flag == 20230303))
	{
		Shape_Model *SM = (Shape_Model *)this->ModelID;
		if (this->GranularitySize.size() == 3) {
			Contours = SM->Contours[0];
		}
		else {
			if (Level >= SM->NumLevels) {
				return TM_STATUS_INVALIDPARAMETER;
			}
			Contours = SM->ContoursSubPixel;
			//Contours = SM->Contours[Level];
		}



		////zhangyuantest
		//vector<double> angles;
		//for (int i = 0; i < Contours.PointAmount;i++) {
		//	angles.push_back(Contours.Angle[i]);
		//}

		return TM_STATUS_OK;
	}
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
	if (N == 0) {
		return;
	}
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






int PMAlignTool::TM_CreateGaussGranularity(HBitmap Src, HBitmap *GaussGranularity, int maxgranularitysize)
{
	for (int Y = 1; Y <= maxgranularitysize; Y++)
	{
		int HBitmapW, HBitmapH;
		//
		TM_GetResizeSize(Src.Width, Src.Height, Y, HBitmapW, HBitmapH);				//	分配各级及高斯金字塔的内存空间
		//
		cv::Mat imageresize;
		cv::Mat imageinput(Src.Height, Src.Width, CV_8UC1, Src.Data, Src.Stride);
		//
		cv::resize(imageinput, imageresize, cv::Size(HBitmapW, HBitmapH));
		//
		GaussGranularity[Y - 1].Width = HBitmapW;
		GaussGranularity[Y - 1].Height = HBitmapH;
		GaussGranularity[Y - 1].Stride = WIDTHBYTES(HBitmapW);
		GaussGranularity[Y - 1].Data = (unsigned char *)malloc(GaussGranularity[Y - 1].Height * GaussGranularity[Y - 1].Stride * sizeof(unsigned char));
		for (int X = 0; X < HBitmapH; X++)
		{
			memcpy((unsigned char *)GaussGranularity[Y - 1].Data + X * GaussGranularity[Y - 1].Stride, imageresize.data + X * imageresize.step, GaussGranularity[Y - 1].Width);
		}
		GaussGranularity[Y - 1].Reserved = 0;
	}
	return TM_STATUS_OK;
}



int PMAlignTool::TM_CreateGaussGranularity(HBitmap Src, HBitmap *GaussGranularity, vector<int> granularitysize)
{
	for (int Y1 = 0; Y1 < granularitysize.size(); Y1++)
	{
		int Y = granularitysize[Y1];

		int HBitmapW, HBitmapH;
		//
		TM_GetResizeSize(Src.Width, Src.Height, Y, HBitmapW, HBitmapH);				//	分配各级及高斯金字塔的内存空间
		//
		cv::Mat imageresize;
		cv::Mat imageinput(Src.Height, Src.Width, CV_8UC1, Src.Data, Src.Stride);
		//
		cv::resize(imageinput, imageresize, cv::Size(HBitmapW, HBitmapH));
		//
		GaussGranularity[Y1].Width = HBitmapW;
		GaussGranularity[Y1].Height = HBitmapH;
		GaussGranularity[Y1].Stride = WIDTHBYTES(HBitmapW);
		GaussGranularity[Y1].Data = (unsigned char *)malloc(GaussGranularity[Y1].Height * GaussGranularity[Y1].Stride * sizeof(unsigned char));
		for (int X = 0; X < HBitmapH; X++)
		{
			memcpy((unsigned char *)GaussGranularity[Y1].Data + X * GaussGranularity[Y1].Stride, imageresize.data + X * imageresize.step, GaussGranularity[Y1].Width);
		}
		GaussGranularity[Y1].Reserved = 0;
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

	////	绕该中心点旋转
	//float CenterX = SC.Width * 0.5f, CenterY = SC.Height * 0.5f ;			//	这个中心点一定要减一个0.5,不然那有些结果明显有偏移
	//float NewCenterX = NewWidthF * 0.5f , NewCenterY = NewHeightF * 0.5f;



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
	if (1.0 < ScaleMin || 1.0 > ScaleMax)
	{
		return;
	}

	float OldScaleMin = ScaleMin, OldScaleMax = ScaleMax;

	// 调整 ScaleStep 使得范围覆盖 1.0
	int N = (int)((1.0 - ScaleMin) / ScaleStep);  // 计算 1.0 距离 ScaleMin 的步数
	if (N == 0) {
		return;
	}
	float NewStep = (1.0 - ScaleMin) / N;         // 重新计算步长，使得 1.0 恰好落在某个步数上

	// 如果新的步长不能整除范围，重新调整 ScaleStep
	int TotalSteps = (int)roundf((ScaleMax - ScaleMin) / NewStep);
	if (TM_AbsF(ScaleMax - ScaleMin - NewStep * TotalSteps) > TM_EPS)
	{
		ScaleStep = (ScaleMax - ScaleMin) / TotalSteps; // 调整步长，使得范围被整除
	}
	else
	{
		ScaleStep = NewStep; // 如果整除条件已满足，直接使用新步长
	}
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



/// 计算贪心数据的一些阈值，注意这个函数只是为了SSE相关代码服务的
void PMAlignTool::TM_GetGreedinessThreshold_avx(float Greediness, float MinScore, int PointAmount, float *Threshold)
{
	float NormMinScore = MinScore / PointAmount;
	float NormGreediness = ((1 - Greediness * MinScore) / (1 - Greediness)) / PointAmount;
	for (int Z = 0; Z < PointAmount / 8; Z++)		//	我只在SSE的代码里增加这个判断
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


/// 带贪心度的全图归一化梯度匹配
int PMAlignTool::TM_Shape_MatchTemplate_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, float *Score)
{
	int Status = TM_STATUS_OK;
	int SrcW = Src.Width, SrcH = Src.Height;
	int TemplateW = NSRT.Width, TemplateH = NSRT.Height;
	int ValidW = SrcW - TemplateW + 1, ValidH = SrcH - TemplateH + 1;		//	Score坐标中实际有效的数据量
	if (NSRT.PointAmount == 0)											//	如果模板是一个纯色的图像，那还匹配个屁啊
	{
		memset(Score, 0, ValidW * ValidH * sizeof(float));
	}
	else
	{

		int PointAmount = NSRT.PointAmount;
		float InvSampleAmount = 1.0f / PointAmount;
		unsigned short *PosX = NSRT.PosX, *PosY = NSRT.PosY;
		float *GradientX_T = NSRT.GradientX, *GradientY_T = NSRT.GradientY;		//	这样引用少了结构体偏移量的计算，能一定程度提高计算速度
		int *Offset = (int *)malloc(PointAmount * sizeof(int));					//	模板中的边缘点在原图中的偏移量	
		float *Threshold = (float *)malloc((PointAmount / 4) * sizeof(float));	//	只在SSE代码里添加这个判断，如果要改成C的代码，注意修改
		if ((Offset == NULL) || (Threshold == NULL))
		{
			Status = TM_STATUS_NULLREFRENCE;
			//
			if (Offset != NULL)			std::free(Offset);
			if (Threshold != NULL)		std::free(Threshold);
		}
		TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
		for (int Z = 0; Z < NSRT.PointAmount; Z++)
		{
			Offset[Z] = PosY[Z] * SrcW + PosX[Z];
		}
		int StartIndex = 0;
		for (int Z = 0; Z < PointAmount / 4; Z++)		//	数据大于0，才需要做判断的
		{
			if (Threshold[Z] >= 0)
			{
				StartIndex = Z;
				break;
			}
		}
		int BlockSizeX = 4, BlockX = ValidW / BlockSizeX;
		int BlockSizeZ = 4, BlockZ = PointAmount / BlockSizeZ;

		for (int Y = 0; Y < ValidH; Y++)
		{
			float *LinePN = Score + Y * ValidW;
			for (int X = 0; X < BlockX * BlockSizeX; X += BlockSizeX)
			{
				int SrcPos = Y * SrcW + X;
				float Score0 = 0, Score1 = 0, Score2 = 0, Score3 = 0;
				float Sum0 = 0, Sum1 = 0, Sum2 = 0, Sum3 = 0;
				bool Flag = false;
				__m128 Sum128 = _mm_setzero_ps();
				for (int Z = 0, CurrentIndex = 0; Z < BlockZ * BlockSizeZ; Z += BlockSizeZ, CurrentIndex++)
				{
					//	从模板的特征点中加载连续的4个梯度向量，这四个
					//	TX0	TX1	TX2	TX3
					__m128 GradX_T_128 = _mm_loadu_ps(GradientX_T + Z);
					//	TY0	TY1	TY2	TY3
					__m128 GradY_T_128 = _mm_loadu_ps(GradientY_T + Z);

					//	SX0_0	SX0_1	SX0_2	SX0_3
					__m128 GradX_S0_128 = _mm_loadu_ps(GradX_S + Offset[Z + 0] + SrcPos);
					//	SY0_0	SY0_1	SY0_2	SY0_3
					__m128 GradY_S0_128 = _mm_loadu_ps(GradY_S + Offset[Z + 0] + SrcPos);
					//	SX1_0	SX1_1	SX1_2	SX1_3
					__m128 GradX_S1_128 = _mm_loadu_ps(GradX_S + Offset[Z + 1] + SrcPos);
					//	SY1_0	SY1_1	SY1_2	SY1_3
					__m128 GradY_S1_128 = _mm_loadu_ps(GradY_S + Offset[Z + 1] + SrcPos);
					//	SX2_0	SX2_1	SX2_2	SX2_3
					__m128 GradX_S2_128 = _mm_loadu_ps(GradX_S + Offset[Z + 2] + SrcPos);
					//	SY2_0	SY2_1	SY2_2	SY2_3
					__m128 GradY_S2_128 = _mm_loadu_ps(GradY_S + Offset[Z + 2] + SrcPos);
					//	SX3_0	SX3_1	SX3_2	SX3_3
					__m128 GradX_S3_128 = _mm_loadu_ps(GradX_S + Offset[Z + 3] + SrcPos);
					//	SY3_0	SY3_1	SY3_2	SY3_3
					__m128 GradY_S3_128 = _mm_loadu_ps(GradY_S + Offset[Z + 3] + SrcPos);

					//	TX0 * SX0_0 + TY0 * SY0_0	TX0 * SX0_1 + TY0 * SY0_1		TX0 * SX0_2 + TY0 * SY0_2		TX0 * SX0_3 + TY0 * SY0_3
					__m128 Dot0 = _mm_add_ps(_mm_mul_ps(GradX_S0_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(0, 0, 0, 0))), _mm_mul_ps(GradY_S0_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(0, 0, 0, 0))));
					//	TX1 * SX1_0 + TY1 * SY1_0	TX1 * SX1_1 + TY1 * SY1_1		TX1 * SX1_2 + TY1 * SY1_2		TX1 * SX1_3 + TY1 * SY1_3
					__m128 Dot1 = _mm_add_ps(_mm_mul_ps(GradX_S1_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(1, 1, 1, 1))), _mm_mul_ps(GradY_S1_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(1, 1, 1, 1))));
					//	TX2 * SX2_0 + TY2 * SY2_0	TX2 * SX2_1 + TY2 * SY2_1		TX2 * SX2_2 + TY2 * SY2_2		TX2 * SX2_3 + TY2 * SY2_3
					__m128 Dot2 = _mm_add_ps(_mm_mul_ps(GradX_S2_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(2, 2, 2, 2))), _mm_mul_ps(GradY_S2_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(2, 2, 2, 2))));
					//	TX3 * SX3_0 + TY3 * SY3_0	TX3 * SX3_1 + TY3 * SY3_1		TX3 * SX3_2 + TY3 * SY3_2		TX3 * SX3_3 + TY3 * SY3_3
					__m128 Dot3 = _mm_add_ps(_mm_mul_ps(GradX_S3_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(3, 3, 3, 3))), _mm_mul_ps(GradY_S3_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(3, 3, 3, 3))));

					if (Metric == TM_Metric_Ignore_Local_Polarity)		//	忽略局部的极性		ignore_local_polarity
						Sum128 = _mm_add_ps(Sum128, _mm_add_ps(_mm_add_ps(_mm_abs_ps(Dot0), _mm_abs_ps(Dot1)), _mm_add_ps(_mm_abs_ps(Dot2), _mm_abs_ps(Dot3))));
					else
						//	TX0 * SX0_0 + TY0 * SY0_0 + TX1 * SX1_0 + TY1 * SY1_0 + TX2 * SX2_0 + TY2 * SY2_0 + TX3 * SX3_0 + TY3 * SY3_0
						//	TX0 * SX0_1 + TY0 * SY0_1 + TX1 * SX1_1 + TY1 * SY1_1 + TX2 * SX2_1 + TY2 * SY2_1 + TX3 * SX3_1 + TY3 * SY3_1
						//	TX0 * SX0_2 + TY0 * SY0_2 + TX1 * SX1_2 + TY1 * SY1_2 + TX2 * SX2_2 + TY2 * SY2_2 + TX3 * SX3_2 + TY3 * SY3_2
						//	TX0 * SX0_3 + TY0 * SY0_3 + TX1 * SX1_3 + TY1 * SY1_3 + TX2 * SX2_3 + TY2 * SY2_3 + TX3 * SX3_3 + TY3 * SY3_3
						Sum128 = _mm_add_ps(Sum128, _mm_add_ps(_mm_add_ps(Dot0, Dot1), _mm_add_ps(Dot2, Dot3)));

					if (CurrentIndex >= StartIndex)
					{
						if (Metric == TM_Metric_Ignore_Global_Polarity)				//	忽略全局的极性		ignore_global_polarity
						{
							//	四个点全部都不可能答案都达到预定的值了，则这四个点停止计算
							//	这里其实和真正的算法有所却别，如果是C写的话，只要有一个点达不到预定值，则停止，但是SSE里不能这样
							//	但是相邻的几个点因为信息比较相似，因此，基本差不多在相似的位置达到停止值
							if (_mm_movemask_ps(_mm_cmplt_ps(_mm_abs_ps(Sum128), _mm_set1_ps(Threshold[CurrentIndex]))) == 15)
							{
								Flag = true;		//	说明他们不可能达到完美指定的得分值了
								break;
							}
						}
						else
						{
							if (_mm_movemask_ps(_mm_cmplt_ps(Sum128, _mm_set1_ps(Threshold[CurrentIndex]))) == 15)
							{
								Flag = true;		//	说明他们不可能达到完美指定的得分值了
								break;
							}
						}
					}
				}
				if (Flag == false)
				{
					//	剩下的也没必要用贪心了
					for (int Z = BlockZ * BlockSizeZ; Z < PointAmount; Z++)
					{
						float GradX_T0 = GradientX_T[Z], GradY_T0 = GradientY_T[Z];
						float GradX_S0 = GradX_S[Offset[Z] + SrcPos + 0], GradY_S0 = GradY_S[Offset[Z] + SrcPos + 0];
						float GradX_S1 = GradX_S[Offset[Z] + SrcPos + 1], GradY_S1 = GradY_S[Offset[Z] + SrcPos + 1];
						float GradX_S2 = GradX_S[Offset[Z] + SrcPos + 2], GradY_S2 = GradY_S[Offset[Z] + SrcPos + 2];
						float GradX_S3 = GradX_S[Offset[Z] + SrcPos + 3], GradY_S3 = GradY_S[Offset[Z] + SrcPos + 3];

						float Dot0 = GradX_T0 * GradX_S0 + GradY_T0 * GradY_S0;
						float Dot1 = GradX_T0 * GradX_S1 + GradY_T0 * GradY_S1;
						float Dot2 = GradX_T0 * GradX_S2 + GradY_T0 * GradY_S2;
						float Dot3 = GradX_T0 * GradX_S3 + GradY_T0 * GradY_S3;
						if (Metric == TM_Metric_Ignore_Local_Polarity)			//	忽略局部的极性		ignore_local_polarity
						{
							Sum0 += TM_AbsF(Dot0);
							Sum1 += TM_AbsF(Dot1);
							Sum2 += TM_AbsF(Dot2);
							Sum3 += TM_AbsF(Dot3);
						}
						else
						{
							Sum0 += Dot0;
							Sum1 += Dot1;
							Sum2 += Dot2;
							Sum3 += Dot3;
						}
					}
					Sum0 += _mm_extract_pf(Sum128, 0);
					Sum1 += _mm_extract_pf(Sum128, 1);
					Sum2 += _mm_extract_pf(Sum128, 2);
					Sum3 += _mm_extract_pf(Sum128, 3);
					if (Metric == TM_Metric_Ignore_Global_Polarity)					//	忽略全局的极性		ignore_global_polarity
					{
						Score0 = TM_AbsF(Sum0) * InvSampleAmount;
						Score1 = TM_AbsF(Sum1) * InvSampleAmount;
						Score2 = TM_AbsF(Sum2) * InvSampleAmount;
						Score3 = TM_AbsF(Sum3) * InvSampleAmount;
					}
					else
					{
						Score0 = Sum0 * InvSampleAmount;
						Score1 = Sum1 * InvSampleAmount;
						Score2 = Sum2 * InvSampleAmount;
						Score3 = Sum3 * InvSampleAmount;
					}
				}
				else
				{
					if (Metric == TM_Metric_Use_Polarity)
						Score0 = Score1 = Score2 = Score3 = -1;
					else
						Score0 = Score1 = Score2 = Score3 = 0;
				}
				LinePN[X + 0] = Score0;
				LinePN[X + 1] = Score1;
				LinePN[X + 2] = Score2;
				LinePN[X + 3] = Score3;
			}

			//	后面的几个元素如果带贪婪度不好用SIMD优化的，直接调用了原始的
			for (int X = BlockX * BlockSizeX; X < ValidW; X++)
			{
				int SrcPos = Y * SrcW + X;
				float Sum = 0;
				for (int Z = 0; Z < PointAmount; Z++)
				{
					float GradX_T = GradientX_T[Z], GradY_T = GradientY_T[Z];
					int IndexS = (Offset[Z] + SrcPos);
					float GradX_SS = GradX_S[IndexS], GradY_SS = GradY_S[IndexS];
					float Dot = GradX_T * GradX_SS + GradY_T * GradY_SS;
					if (Metric == TM_Metric_Ignore_Local_Polarity)
						Sum += TM_AbsF(Dot);
					else
						Sum += Dot;
				}
				if (Metric == TM_Metric_Ignore_Global_Polarity)
					LinePN[X] = TM_AbsF(Sum) * InvSampleAmount;
				else
					LinePN[X] = Sum * InvSampleAmount;
				if ((LinePN[X] > 1) || (LinePN[X] < -1))	LinePN[X] = 0;
			}
		}
		//FreeMemory:
		if (Offset != NULL)		std::free(Offset);
		if (Threshold != NULL)		std::free(Threshold);
	}
	return Status;
}




int PMAlignTool::TM_Shape_UpdateLocalMaxInfo_noGreed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR)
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
		//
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
		//
		//FreeMemory:
		if (Offset != NULL)			std::free(Offset);
		if (Threshold != NULL)	std::free(Threshold);
		return Status;
	}
}


int PMAlignTool::TM_Shape_UpdateLocalMaxInfo_noGreed_SSE(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR)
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
		//
		vector<vector<float>> scores;
		//
		for (int Y = StartY; Y <= EndY; Y++)
		{
			vector<float> scorestemp;
			//
			int X = StartX;
			for (; X + 4 <= EndX; X += 4) {
				float NGV0 = 0, NGV1 = 0, NGV2 = 0, NGV3 = 0, NGV = 0;
				//
				int SrcPos = Y * SrcW + X;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
				TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);
				if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = X + 0.0f;	MR.Row = Y;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
				if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = X + 1.0f;	MR.Row = Y;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
				if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = X + 2.0f;	MR.Row = Y;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
				if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = X + 3.0f;	MR.Row = Y;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
				//
				scorestemp.push_back(NGV0);
				scorestemp.push_back(NGV1);
				scorestemp.push_back(NGV2);
				scorestemp.push_back(NGV3);
			}
			for (; X <= EndX; X++)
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
				//
				scorestemp.push_back(NGV);

			}
			scores.push_back(scorestemp);
		}
		//
		//FreeMemory:
		if (Offset != NULL)			std::free(Offset);
		if (Threshold != NULL)	std::free(Threshold);
		return Status;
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



//20250605zhangyuantest
// 计算点是否在多边形内部
bool PMAlignTool::TM_IsPointInsidePolygon(PointF pt, PointF* polygon, int count) {
	int crossingNumber = 0;
	for (int i = 0; i < count; ++i) {
		PointF p1 = polygon[i];
		PointF p2 = polygon[(i + 1) % count];

		if (((p1.Y <= pt.Y) && (p2.Y > pt.Y)) || ((p1.Y > pt.Y) && (p2.Y <= pt.Y))) {
			float vt = (float)(pt.Y - p1.Y) / (p2.Y - p1.Y);
			if (pt.X < p1.X + vt * (p2.X - p1.X))
				++crossingNumber;
		}
	}
	return (crossingNumber % 2) == 1;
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
inline float PMAlignTool::TM_VectorCross2d(PointF A, PointF B)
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



int PMAlignTool::TM_SubPixel2D(float CenterX, float CenterY, const float Value[9], float &NewCenterX, float &NewCenterY)
{
	double M[9 * 6], N[6 * 9], MN[6 * 6], InvMN[6 * 6], T[6 * 9], Z[9], Beta[6], XX[9], YY[9];

	XX[0] = CenterX - 1, XX[1] = CenterX, XX[2] = CenterX + 1;
	YY[0] = CenterY - 1, YY[1] = YY[0], YY[2] = YY[0];
	XX[3] = XX[0], XX[4] = XX[1], XX[5] = XX[2];
	YY[3] = CenterY, YY[4] = CenterY, YY[5] = CenterY;
	XX[6] = XX[0], XX[7] = XX[1], XX[8] = XX[2];
	YY[6] = CenterY + 1, YY[7] = YY[6], YY[8] = YY[6];
	M[0] = XX[0] * XX[0], M[1] = YY[0] * YY[0], M[2] = XX[0];	M[3] = YY[0], M[4] = XX[0] * YY[0], M[5] = 1;
	M[6] = XX[1] * XX[1], M[7] = YY[1] * YY[1], M[8] = XX[1];	M[9] = YY[1], M[10] = XX[1] * YY[1], M[11] = 1;
	M[12] = XX[2] * XX[2], M[13] = YY[2] * YY[2], M[14] = XX[2];	M[15] = YY[2], M[16] = XX[2] * YY[2], M[17] = 1;
	M[18] = XX[3] * XX[3], M[19] = YY[3] * YY[3], M[20] = XX[3];	M[21] = YY[3], M[22] = XX[3] * YY[3], M[23] = 1;
	M[24] = XX[4] * XX[4], M[25] = YY[4] * YY[4], M[26] = XX[4];	M[27] = YY[4], M[28] = XX[4] * YY[4], M[29] = 1;
	M[30] = XX[5] * XX[5], M[31] = YY[5] * YY[5], M[32] = XX[5];	M[33] = YY[5], M[34] = XX[5] * YY[5], M[35] = 1;
	M[36] = XX[6] * XX[6], M[37] = YY[6] * YY[6], M[38] = XX[6];	M[39] = YY[6], M[40] = XX[6] * YY[6], M[41] = 1;
	M[42] = XX[7] * XX[7], M[43] = YY[7] * YY[7], M[44] = XX[7];	M[45] = YY[7], M[46] = XX[7] * YY[7], M[47] = 1;
	M[48] = XX[8] * XX[8], M[49] = YY[8] * YY[8], M[50] = XX[8];	M[51] = YY[8], M[52] = XX[8] * YY[8], M[53] = 1;

	Z[0] = Value[0], Z[1] = Value[1], Z[2] = Value[2], Z[3] = Value[3], Z[4] = Value[4];
	Z[5] = Value[5], Z[6] = Value[6], Z[7] = Value[7], Z[8] = Value[8];

	TM_Transpose_Matrix(M, N, 9, 6);
	TM_Mul_Matrix(N, M, MN, 6, 9, 6);
	if (TM_InvMatrix(MN, InvMN, 6) != TM_STATUS_OK) return TM_STATUS_OUTOFMEMORY;
	TM_Mul_Matrix(InvMN, N, T, 6, 6, 9);

	TM_Mul_Matrix(T, Z, Beta, 6, 9, 1);
	double Delta = 4 * Beta[0] * Beta[1] - Beta[4] * Beta[4];
	if (Delta > 0 && Beta[0] < 0)
	{
		NewCenterX = (float)(-(2.0f * Beta[1] * Beta[2] - Beta[3] * Beta[4]) / Delta);
		NewCenterY = (float)(-(2.0f * Beta[0] * Beta[3] - Beta[2] * Beta[4]) / Delta);
	}
	else
	{
		NewCenterX = CenterX;
		NewCenterY = CenterY;
	}
	//
	//NewCenterX += 0.5;
	//NewCenterY += 0.5;
	if (abs(NewCenterX - CenterX) > 1) {
		NewCenterX = CenterX;
	}
	if (abs(NewCenterY - CenterY) > 1) {
		NewCenterY = CenterY;
	}
	//
	return TM_STATUS_OK;
}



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



bool  PMAlignTool::is_first_8bytes_all_ones(__m128i value) {
	return are_m128i_equal(value, tocompare);
}









//////【稳定版本：金字塔版本--不输入训练角度及步长】

//int PMAlignTool::Find_Scaled_Shape_Model(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
//{
//
//	if (this->istraining == 1) {
//		return TM_STATUS_IsTraining;
//	}
//	if (this->ModelID == 0) {
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	//防冲突标志位
//	this->isrunning = 1;
//
//
//	//////zhangyuantest
//	start = static_cast<double>(cv::getTickCount());
//	__m128i outsidesrli = _mm_srli_epi16(zero, 8);
//
//
//	HBitmap* Src = new HBitmap();
//	HBitmap* Mask = new HBitmap();
//	cv::Mat srcmat, srcmat_cut;
//	if (this->flagMask == 0) {
//		Src = Src1;
//	}
//	else {
//
//		int heightcut = this->maskrect.height;
//		int widthcut = this->maskrect.width;
//
//		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
//		//
//		for (int r = 0; r < heightcut; r++) {
//			uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
//			uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
//			//
//			int c = 0;
//			for (; c < widthcut - 15; c += 16)
//			{
//				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->offsetMaskCut_x + c));
//				_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
//			}
//			for (; c < widthcut; c++) {
//				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
//			}
//		}
//
//		//
//		Src->Height = heightcut;
//		Src->Width = widthcut;
//		Src->Stride = srcmat_cut.step;
//		Src->Data = srcmat_cut.data;
//		//
//		Mask->Height = heightcut;
//		Mask->Width = widthcut;
//		Mask->Stride = srcmat_cut.step;
//		Mask->Data = this->ImageMaskCut.data;
//
//	}
//
//
//
//	//cv::Mat srcmat_(Src->Height, Src->Width, CV_8UC1, Src->Data, Src->Stride);
//	//cv::Mat maskmat_(Src->Height, Src->Width, CV_8UC1, Mask->Data, Src->Stride);
//
//	//
//	NumMatchesResult = this->NumMatches_run;
//	NumLevelsOut = this->NumLevels_train;
//
//	//zhangyuantest
//	//NumLevelsOut = 5;
//
//
//	//【1】整理参数
//	if (Src->Stride / Src->Width != 1) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->ModelID == 0) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (NumMatchesResult < 0) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->MinScore_run < 0.00f) || (this->MinScore_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->Greediness_run < 0.00f) || (this->Greediness_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->MaxOverlap_run < 0.00f) || (this->MaxOverlap_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->ScaleMin_run < 0.1f)		this->ScaleMin_run = 0.1f;
//	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
//	//
//	Shape_Model NM = *(Shape_Model *)this->ModelID;
//	//
//	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}		//	比如原图旋转90度之类的
//	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
//	if (NumLevelsOut == 0)			NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据
//	//【1203zhangyuantest】
//
//	//////测试用：启动自动step计算
//	//{
//	//	this->AngleStep_run = 0.0f;
//	//	this->ScaleStep_run = 0.0f;
//	//}
//
//
//	if (this->AngleExtent_run < 0) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->ScaleMax_run < this->ScaleMin_run) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->AngleStep_run < 0)			this->AngleStep_run = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
//	if (this->AngleStep_run > 11.25f)		this->AngleStep_run = 11.25f;
//	if (this->AngleExtent_run >= 360)		this->AngleExtent_run = 360;
//	if (this->ScaleMin_run < 0)			this->ScaleMin_run = 0;
//	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
//	if (this->ScaleMax_run < ScaleMin_run)	this->ScaleMax_run = this->ScaleMin_run;
//	if (this->ScaleStep_run < 0)			this->ScaleStep_run = 0.0f;
//	if (this->AngleStep_run < Accurateness) {
//		this->AngleStep_run = this->AngleStep_auto;	//	转换为角度	
//	}
//	TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
//
//
//	if (this->ScaleStep_run < Accurateness) {
//		if (abs(this->ScaleMax_run - this->ScaleMin_run) > Accurateness) {
//			this->ScaleStep_run = this->ScaleStep_auto;    ///5
//		}
//		else {
//			this->ScaleStep_run = 0;
//		}
//	}
//	if (this->ScaleStep_run > Accurateness) {
//		TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
//	}
//	//
//	int AngleAmount = (int)(this->AngleExtent_run / this->AngleStep_run) + 1;						//	要不要+1呢
//	int ScaleRAmount = (int)((this->ScaleMax_run - this->ScaleMin_run) / this->ScaleStep_run) + 1;
//	if (this->ScaleStep_run < Accurateness) {
//		ScaleRAmount = 1;
//	}
//	//zhangyuantest
// //   //zhangyuantest:打印各个金字塔层所有途径缩放旋转系数
//	//vector <vector<double>> angleslevel_pass(NumLevelsOut);
//	//vector <vector<double>> scaleslevel_pass(NumLevelsOut);
//	//
//	for (int Y = 0; Y < NumLevelsOut; Y++) {
//		NM.Node[Y].AngleAmount = AngleAmount;
//		NM.Node[Y].ScaleRAmount = ScaleRAmount;
//		//
//		NM.Node[Y].Angle = (float *)calloc(NM.Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
//		NM.Node[Y].ScaleR = (float *)calloc(NM.Node[Y].ScaleRAmount, sizeof(float));
//		NM.Node[Y].ScaleC = NULL;														//	不要去分配他
//		if (NM.Node[Y].Angle == NULL || NM.Node[Y].ScaleR == NULL) {
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			this->isrunning = 0;
//			return TM_STATUS_INVALIDPARAMETER;
//		}
//		//
//		if (Y == 0) {
//			for (int X = 0; X < AngleAmount; X++) {
//				NM.Node[Y].Angle[X] = this->AngleStart_run + X * this->AngleStep_run;				//	最顶层的角度，按AngleStep进行量化
//				////zhangyuantest
//				//angleslevel_pass[Y].push_back(NM.Node[Y].Angle[X]);
//			}
//			for (int X = 0; X < ScaleRAmount; X++) {
//				NM.Node[Y].ScaleR[X] = this->ScaleMin_run + X * this->ScaleStep_run;				//	最顶层的缩放值，按照ScaleRStep进行缩放
//				////zhangyuantest
//				//scaleslevel_pass[Y].push_back(NM.Node[Y].ScaleR[X]);
//			}
//		}
//		else {
//			for (int X = 0; X < AngleAmount; X++) {
//				NM.Node[Y].Angle[X] = NM.Node[Y - 1].Angle[X * 2];			//	事实证明还是这样的结果最稳定，曾尝试当上一层角度数量为偶数时，求平均值，为奇数时，取整值，结果不好
//				////zhangyuantest
//				//angleslevel_pass[Y].push_back(NM.Node[Y].Angle[X]);
//			}
//			for (int X = 0; X < ScaleRAmount; X++) {
//				NM.Node[Y].ScaleR[X] = NM.Node[Y - 1].ScaleR[X * 2];
//				////zhangyuantest
//				//scaleslevel_pass[Y].push_back(NM.Node[Y].ScaleR[X]);
//			}
//		}
//		//
//		NM.Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(NM.Node[Y].AngleAmount * NM.Node[Y].ScaleRAmount, sizeof(Shape_RotatedTemplate));
//		if (NM.Node[Y].NSRT == NULL) {
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			this->isrunning = 0;
//			return TM_STATUS_INVALIDPARAMETER;
//		}
//		//
//		AngleAmount = (AngleAmount + 1) >> 1;			//	下一层的角度寻找的角度数量要减一半， +1这样就不会出现角度数量为0的情况了，
//		ScaleRAmount = (ScaleRAmount + 1) >> 1;
//	}
//
//
//
//	int Status = TM_STATUS_OK;
//	//
//	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
//	float *TempScore = NULL, *LocalMax = NULL;
//	float *GradX_S = NULL, *GradY_S = NULL;
//	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
//	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
//	MatchResult *Cadidate = NULL, *CadidateT = NULL;
//	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
//	//zhangyuantest
//	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
//	//
//	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
//	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
//	if ((PyramidS == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
//	{
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, this->NumLevels_run, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//	
//
//
//	//20241204zhangyuantest
//	//	最底层的角度的搜索对应的索引范围（量化）
//	SearchAngleIndex[0].Start = 0;
//	SearchAngleIndex[0].End = NM.Node[0].AngleAmount - 1;
//	//	其他层对应的搜索范围
//	for (int Y = 1; Y < NumLevelsOut; Y++) {
//		SearchAngleIndex[Y].Start = (SearchAngleIndex[Y - 1].Start) >> 1;
//		for (int X = NM.Node[Y].AngleAmount - 1; X >= 0; X--) {
//			if (NM.Node[Y].Angle[X] <= NM.Node[Y - 1].Angle[SearchAngleIndex[Y - 1].End])
//			{
//				SearchAngleIndex[Y].End = TM_Min(X + 1, NM.Node[Y].AngleAmount - 1);
//				break;
//			}
//		}
//	}
//	//
//	SearchScaleRIndex[0].Start = 0;
//	SearchScaleRIndex[0].End = NM.Node[0].ScaleRAmount - 1;
//	for (int Y = 1; Y < NumLevelsOut; Y++) {
//		SearchScaleRIndex[Y].Start = (SearchScaleRIndex[Y - 1].Start) >> 1;
//		for (int X = NM.Node[Y].ScaleRAmount - 1; X >= 0; X--) {
//			if (NM.Node[Y].ScaleR[X] <= NM.Node[Y - 1].ScaleR[SearchScaleRIndex[Y - 1].End]) {
//				SearchScaleRIndex[Y].End = TM_Min(X + 1, NM.Node[Y].ScaleRAmount - 1);
//				break;
//			}
//		}
//	}
//
//
//
//	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【2】在合适的最顶层金字塔做粗匹配
//	//【2.1】创建金字塔
//	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
//		//zhangyuantest
//	if (this->flagMask != 0) {
//		//有搜索区域
//		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
//	}
//	//
//	if (Status != TM_STATUS_OK) {
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)		std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//	//【2.2】找到合适的起始搜索金字塔层数
//	int StartLevel = -1;
//	//
//	for (int Z = NumLevelsOut - 1, Flag = 0; Z >= 0; Z--)
//	{
//		int countnumsAngle = (SearchAngleIndex[Z].End - SearchAngleIndex[Z].Start + 1);
//		int countnumsScaleR = (SearchScaleRIndex[Z].End - SearchScaleRIndex[Z].Start + 1);
//		//
//		if (Flag != 0)	break;
//		for (int Y = SearchAngleIndex[Z].Start, Pos = 0; Y <= SearchAngleIndex[Z].End; Y++)
//		{
//			int Index = Y * NM.Node[Z].ScaleRAmount;
//			for (int X = SearchScaleRIndex[Z].Start; X <= SearchScaleRIndex[Z].End; X++)
//			{
//				int ValidW_T = PyramidS[Z].Width - NM.Node[Z].NSRT[Index + X].Width + 1;
//				int	ValidH_T = PyramidS[Z].Height - NM.Node[Z].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
//				if (countnumsAngle > 5 && countnumsScaleR > 5) {
//					if ((ValidW_T > 0) && (ValidH_T > 0))			// && (NM.Contours[Z].PointAmount > 40)	 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
//					{
//						StartLevel = Z;
//						Flag = 1;
//						break;
//					}
//				}
//				else {
//
//					if ((ValidW_T > 0) && (ValidH_T > 0) && (NM.Contours[Z].PointAmount > 200 || NM.Contours[Z].PointAmount >= NM.Contours[0].PointAmount))				 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
//					{
//						StartLevel = Z;
//						Flag = 1;
//						break;
//					}
//				}
//			}
//		}
//		if (StartLevel != -1)	break;
//	}
//	if (StartLevel == -1) {
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)		std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)		std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//
//
//	//【2.3】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
//	if (NM.Pregeneration == 0)
//	{
//		//	这个旋转和缩放的数量是确定的
//		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1);
//		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//		if (NSRT == NULL) {
//			Status = TM_STATUS_OUTOFMEMORY;
//			//
//			NumMatchesResult = 0;
//			//
//			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)		std::free(TempScore);
//			if (Cadidate != NULL)		std::free(Cadidate);
//			if (CadidateT != NULL)		std::free(CadidateT);
//			if (GradX_S != NULL)		std::free(GradX_S);
//			if (GradY_S != NULL)		std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			this->isrunning = 0;
//			return Status;
//		}
//		//
//		for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
//		{
//			int Index = Y * NM.Node[StartLevel].ScaleRAmount;
//			for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
//			{
//				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
//				if (NM.Node[StartLevel].ScaleR[X] > 1.0f) {
//					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
//				}
//				else {
//					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
//				}
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)		std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)			std::free(CadidateT);
//					if (GradX_S != NULL)			std::free(GradX_S);
//					if (GradY_S != NULL)			std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//					{
//						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//						{
//							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//							NM.Node[Y].Angle = NULL;
//							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//							NM.Node[Y].ScaleR = NULL;
//							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//							NM.Node[Y].ScaleC = NULL;
//							if (NM.Node[Y].NSRT != NULL)
//							{
//								std::free(NM.Node[Y].NSRT);
//							}
//							NM.Node[Y].NSRT = NULL;
//						}
//						//std::free(NM.Node);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//
//				}
//				//	填充对应位置的一些辅助数据，以方便后续使用 + 
//				NM.Node[StartLevel].NSRT[Index + X].Left = NSRT[Pos].Left;
//				NM.Node[StartLevel].NSRT[Index + X].Top = NSRT[Pos].Top;
//				NM.Node[StartLevel].NSRT[Index + X].Width = NSRT[Pos].Width;
//				NM.Node[StartLevel].NSRT[Index + X].Height = NSRT[Pos].Height;
//				Pos++;
//			}
//		}
//	}
//
//
//	//【2.4】数据准备，开辟顶层金字塔匹配需要的内存
//	int MaxValidW_T = 0, MaxValidH_T = 0;
//	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
//	//
//	for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
//	{
//		int Index = Y * NM.Node[StartLevel].ScaleRAmount;
//		for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
//		{
//			Shape_RotatedTemplate RT;
//			if (NM.Pregeneration != 0)
//				RT = NM.Node[StartLevel].NSRT[Index + X];
//			else
//				RT = NSRT[Pos++];
//			//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
//			//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
//			if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
//			if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
//		}
//	}
//	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
//	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
//	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
//	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
//	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
//	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息
//
//	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
//	{
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)			std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)			std::free(GradX_S);
//		if (GradY_S != NULL)			std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//
//
//
//
//
//	//【2.5】 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
//	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
//	//zhangyuantest
//	if (this->flagMask == 0) {
//		//无搜索区域
//		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
//	}
//	else {
//		//有搜索区域
//		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
//		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);
//
//	}
//
//
//
//	//////////////zhangyuantest
//	//cv::Mat GradX_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradX_S, PyramidS[StartLevel].Width *4);
//	//cv::Mat GradY_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradY_S, PyramidS[StartLevel].Width * 4);
//
//
//
//	//【2.6】 计算顶层金字塔所有满足要求的匹配点
//	//	得分需要相应的衰减,这里使用指数衰减方式
//	float NewMinScore = TM_GetMinScore(this->MinScore_run, StartLevel, NumLevelsOut, 0.9f);
//	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
//	int CadidateAmount = 0;
//	//	遍历顶层金字塔的需要处理的每个角度值
//	for (int YY = SearchAngleIndex[StartLevel].Start, Pos = 0; YY <= SearchAngleIndex[StartLevel].End; YY++)
//	{
//		int Index = YY * NM.Node[StartLevel].ScaleRAmount;
//		for (int XX = SearchScaleRIndex[StartLevel].Start; XX <= SearchScaleRIndex[StartLevel].End; XX++)
//		{
//			Shape_RotatedTemplate RT;
//			if (NM.Pregeneration != 0)
//				RT = NM.Node[StartLevel].NSRT[Index + XX];
//			else
//				RT = NSRT[Pos++];
//			int ValidW_T = SrcW_T - RT.Width + 1;
//			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
//			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
//			{
//				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
//				//Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, this->MinScore_run, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
//
//				Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
//
//
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)		std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)		std::free(CadidateT);
//					if (GradX_S != NULL)		std::free(GradX_S);
//					if (GradY_S != NULL)		std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//					{
//						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//						{
//							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//							NM.Node[Y].Angle = NULL;
//							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//							NM.Node[Y].ScaleR = NULL;
//							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//							NM.Node[Y].ScaleC = NULL;
//							if (NM.Node[Y].NSRT != NULL)
//							{
//								std::free(NM.Node[Y].NSRT);
//							}
//							NM.Node[Y].NSRT = NULL;
//						}
//						//std::free(NM.Node);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//				}
//
//				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
//				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)			std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)			std::free(CadidateT);
//					if (GradX_S != NULL)			std::free(GradX_S);
//					if (GradY_S != NULL)			std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//					{
//						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//						{
//							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//							NM.Node[Y].Angle = NULL;
//							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//							NM.Node[Y].ScaleR = NULL;
//							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//							NM.Node[Y].ScaleC = NULL;
//							if (NM.Node[Y].NSRT != NULL)
//							{
//								std::free(NM.Node[Y].NSRT);
//							}
//							NM.Node[Y].NSRT = NULL;
//						}
//						//std::free(NM.Node);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//				}
//
//				int CadidateAmountT = 0;
//				for (int Y = 0; Y < ValidH_T; Y++)
//				{
//					int Index = Y * ValidW_T;
//					for (int X = 0; X < ValidW_T; X++)
//					{
//						if (TempScore[Index + X] > NewMinScore && TempScore[Index + X] == LocalMax[Index + X])
//						{
//							CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
//							CadidateT[CadidateAmountT].AngleIndex = YY;						//	临时的角度值，大家都一样
//							CadidateT[CadidateAmountT].ScaleRIndex = XX;						//	临时的缩放值，大家都一样
//							CadidateT[CadidateAmountT].Col = (float)X;
//							CadidateT[CadidateAmountT].Row = (float)Y;
//							CadidateAmountT++;
//						}
//					}
//				}
//				if (CadidateAmountT > 0)
//				{
//					//	如果候选点的数量已经大于我们前面分配的最大候选点数量时，把内存适当增加
//					if (CadidateAmount + CadidateAmountT > MaxCadidateAmount)
//					{
//						//	每一次新增的候选点数量（CadidateAmountT）不可能大于MaxValidW_T * MaxValidH_T
//						MaxCadidateAmount = MaxCadidateAmount + MaxValidW_T * MaxValidH_T;
//						Cadidate = (MatchResult *)realloc(Cadidate, MaxCadidateAmount * sizeof(MatchResult));
//					}
//					//	把本次新增的候选点加入到队列中
//					memcpy(Cadidate + CadidateAmount, CadidateT, CadidateAmountT * sizeof(MatchResult));
//					CadidateAmount += CadidateAmountT;
//				}
//			}
//		}
//	}
//	//  整理匹配点，保留有效匹配点
//	if (CadidateAmount == 0)
//	{
//		NumMatchesResult = 0;									//	注意赋值
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)			std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)			std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//	else
//	{
//		int ValidAmountT = 1;							//	第一个肯定是可以的
//		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//		for (int Y = 1; Y < CadidateAmount; Y++)
//		{
//			bool Flag = true;
//			for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
//			{
//				//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
//				if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
//				{
//					if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
//					{
//						Flag = false;	//	找到了相同的数据了，可以退出了
//						break;
//					}
//				}
//			}
//			if (Flag == true)
//			{
//				Cadidate[ValidAmountT++] = Cadidate[Y];
//			}
//		}
//		CadidateAmount = ValidAmountT;
//	}
//
//
//
//
//	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【3】
//	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
//	int Z = StartLevel - 1;
//	for (; Z >= 0; Z--)				//	递增到金字塔的上一层
//	{
//
//		////zhangyuantest:打印当前金字塔层所有结果的缩放旋转系数
//		//vector<double> angleslevel__;
//		//vector<double> scaleslevel__;
//		//for (int A = 0; A < CadidateAmount; A++) {
//		//	angleslevel__.push_back(NM.Node[Z + 1].Angle[Cadidate[A].AngleIndex]);
//		//	scaleslevel__.push_back(NM.Node[Z + 1].ScaleR[Cadidate[A].ScaleRIndex]);
//		//}
//
//
//
//		start_ = static_cast<double>(cv::getTickCount());
//
//
//		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
//		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
//		if (NM.Pregeneration == 0)
//		{
//			if (NSRT != NULL)
//			{
//				for (int K = 0; K < NSRT_Amount; K++)
//				{
//					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
//					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
//					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
//					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
//				}
//				std::free(NSRT);		NSRT = NULL;
//			}
//			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
//			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
//			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
//			if (NSRT_List == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)			std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)			std::free(CadidateT);
//				if (GradX_S != NULL)			std::free(GradX_S);
//				if (GradY_S != NULL)			std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//				{
//					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//					{
//						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						NM.Node[Y].Angle = NULL;
//						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						NM.Node[Y].ScaleR = NULL;
//						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						NM.Node[Y].ScaleC = NULL;
//						if (NM.Node[Y].NSRT != NULL)
//						{
//							std::free(NM.Node[Y].NSRT);
//						}
//						NM.Node[Y].NSRT = NULL;
//					}
//					//std::free(NM.Node);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
//			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
//			NSRT_Amount = 0;
//			//
//			for (int K = 0; K < CadidateAmount; K++)
//			{
//				int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
//				int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 +2, SearchAngleIndex[Z].End);
//				int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 -2, SearchScaleRIndex[Z].Start);
//				int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
//				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
//				{
//					int Index = J * NM.Node[Z].ScaleRAmount;
//					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
//					{
//						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
//						{
//							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//							NSRT_Amount++;								//	数量加1 
//						}
//					}
//				}
//			}
//			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//			if (NSRT == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)			std::free(TempScore);
//				if (Cadidate != NULL)			std::free(Cadidate);
//				if (CadidateT != NULL)			std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)			std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//				{
//					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//					{
//						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						NM.Node[Y].Angle = NULL;
//						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						NM.Node[Y].ScaleR = NULL;
//						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						NM.Node[Y].ScaleC = NULL;
//						if (NM.Node[Y].NSRT != NULL)
//						{
//							std::free(NM.Node[Y].NSRT);
//						}
//						NM.Node[Y].NSRT = NULL;
//					}
//					//std::free(NM.Node);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//
//
//
//
//
//			time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
//			start_ = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
//			{
//				int Index = J * NM.Node[Z].ScaleRAmount;
//				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
//				{
//					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
//					{
//						/*if (NM.Node[Z].ScaleR[I] > 1.0f) {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//						}
//						else {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//						}*/
//						if (NM.Node[Z].ScaleR[I] > 1.0f) {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
//						}
//						else {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
//						}
//						//
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)	std::free(LocalMax);
//							if (TempScore != NULL)		std::free(TempScore);
//							if (Cadidate != NULL)		std::free(Cadidate);
//							if (CadidateT != NULL)		std::free(CadidateT);
//							if (GradX_S != NULL)		std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//							{
//								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//								{
//									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//									NM.Node[Y].Angle = NULL;
//									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//									NM.Node[Y].ScaleR = NULL;
//									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//									NM.Node[Y].ScaleC = NULL;
//									if (NM.Node[Y].NSRT != NULL)
//									{
//										std::free(NM.Node[Y].NSRT);
//									}
//									NM.Node[Y].NSRT = NULL;
//								}
//								//std::free(NM.Node);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}				//	记录相关数据
//						//
//						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
//						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
//						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
//						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
//					}
//				}
//			}
//		}
//
//		
//		time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
//		start_ = static_cast<double>(cv::getTickCount());
//
//
//
//		//zhangyuantest
//		if (this->flagMask == 0) {
//			//无搜索区域
//			//Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
//			TM_Edge_Sobel_Src_MT(PyramidS[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
//		}
//		else {
//			//有搜索区域
//			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
//
//		}
//
//
//		////////////zhangyuantest
//		//cv::Mat GradX_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradX_S, PyramidS[Z].Width * 4);
//		//cv::Mat GradY_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradY_S, PyramidS[Z].Width * 4);
//
//
//		time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
//		start_ = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//		if (Status != TM_STATUS_OK) {
//			//
//			NumMatchesResult = 0;
//			//
//			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)			std::free(TempScore);
//			if (Cadidate != NULL)			std::free(Cadidate);
//			if (CadidateT != NULL)			std::free(CadidateT);
//			if (GradX_S != NULL)			std::free(GradX_S);
//			if (GradY_S != NULL)			std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			//if (SrcB.Data != NULL) free(SrcB.Data);
//			this->isrunning = 0;
//			return Status;
//
//		}
//		//
//		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.9f);
//		int ValidAmount = 0;
//		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
//		{
//
//			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
//			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
//			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
//			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
//			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
//			int PosY = TM_ClampI(Cadidate[K].AngleIndex * 2, SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
//			int PosX = TM_ClampI(Cadidate[K].ScaleRIndex * 2, SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
//
//			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
//			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
//			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
//			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
//			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点
//
//			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
//			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
//			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
//			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
//			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
//			float Width = (SinValue * 4 + CosValue * 4) * ScaleNow;
//			float Height = (SinValue * 4 + CosValue * 4) * ScaleNow;
//			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
//			if (Width <= 2) {
//				SubX = 2;
//				AddX = 2;
//			}
//			else if (Width <= 4) {
//				SubX = 3;
//				AddX = 4;
//			}
//			else {
//				SubX = 5;
//				AddX = 6;
//			}
//			if (Height <= 2) {
//				SubY = 2;
//				AddY = 2;
//			}
//			else {
//				SubY = min((int)ceil(Height), 5);
//				AddY = min((int)ceil(Height), 5);
//			}
//
//
//
//
//			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
//			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
//			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
//			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
//			//	这里可以不用使用亚像素的角度和位置坐标
//			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
//			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
//			int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
//			int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
//			int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
//			int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
//			//
//			MatchResult MR;
//			MR.AngleIndex = MR.ScaleRIndex = 0;
//			MR.Col = MR.Row = MR.Score = 0.0f;
//			//	求所有角度范围和尺度范围内的最佳得分信息
//			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
//			{
//				int Index = J * NM.Node[Z].ScaleRAmount;
//				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
//				{
//					Shape_RotatedTemplate RT;
//					if (NM.Pregeneration != 0) {
//						RT = NM.Node[Z].NSRT[Index + I];
//					}
//					else {
//						RT = NSRT[NSRT_List[Index + I]];
//					}
//					//
//					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
//					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
//					{
//						if (Y >= 0) {
//							StartYY = Y;
//							break;
//						}
//					}
//					for (int Y = EndY; Y >= StartY; Y--) {
//						if ((Y + RT.Height) <= PyramidS[Z].Height) {
//							EndYY = Y;
//							break;
//						}
//					}
//					for (int X = StartX; X <= EndX; X++) {
//						if (X >= 0) {
//							StartXX = X;
//							break;
//						}
//					}
//					for (int X = EndX; X >= StartX; X--) {
//						if ((X + RT.Width) <= PyramidS[Z].Width) {
//							EndXX = X;
//							break;
//						}
//					}
//					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
//					{
//						//zhangyuantest:重要函数
//						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
//						//Status = TM_Shape_UpdateLocalMaxInfo(PyramidS[Z], RT, J, I, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)	std::free(LocalMax);
//							if (TempScore != NULL)		std::free(TempScore);
//							if (Cadidate != NULL)		std::free(Cadidate);
//							if (CadidateT != NULL)		std::free(CadidateT);
//							if (GradX_S != NULL)		std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//							{
//								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//								{
//									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//									NM.Node[Y].Angle = NULL;
//									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//									NM.Node[Y].ScaleR = NULL;
//									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//									NM.Node[Y].ScaleC = NULL;
//									if (NM.Node[Y].NSRT != NULL)
//									{
//										std::free(NM.Node[Y].NSRT);
//									}
//									NM.Node[Y].NSRT = NULL;
//								}
//								//std::free(NM.Node);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}
//					}
//				}
//			}
//			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
//			{
//				Cadidate[ValidAmount++] = MR;
//			}
//		}
//		CadidateAmount = ValidAmount;
//
//
//
//
//
//
//
//
//		//整理匹配结果，保留有效匹配结果
//		if (CadidateAmount == 0)
//		{
//			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
//			//
//			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)		std::free(TempScore);
//			if (Cadidate != NULL)		std::free(Cadidate);
//			if (CadidateT != NULL)			std::free(CadidateT);
//			if (GradX_S != NULL)			std::free(GradX_S);
//			if (GradY_S != NULL)			std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			//if (SrcB.Data != NULL) free(SrcB.Data);
//			this->isrunning = 0;
//			return Status;
//		}
//		else
//		{
//			int ValidAmountT = 1;							//	第一个肯定是可以的
//			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//
//
//			////
//			//for (int Y = 1; Y < CadidateAmount; Y++)
//			//{
//			//	bool Flag = true;
//			//	for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
//			//	{
//			//		if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
//			//		{
//			//			if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
//			//			{
//			//				Flag = false;	//	找到了相同的数据了，可以退出了
//			//				break;
//			//			}
//			//		}
//			//	}
//			//	if (Flag == true)
//			//	{
//			//		Cadidate[ValidAmountT++] = Cadidate[Y];
//			//	}
//			//}
//			//CadidateAmount = ValidAmountT;
//
//
//			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
//			if (CadidateAmount > 1)
//			{
//				int ValidAmountT = 1;
//				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//				//	未旋转和缩放模板的有效边缘点的尺寸
//				int ContoursW = NM.Contours[Z].Rect.Right - NM.Contours[Z].Rect.Left + 1;
//				int ContoursH = NM.Contours[Z].Rect.Bottom - NM.Contours[Z].Rect.Top + 1;				//	未做任何旋转的模板尺寸
//				//
//				for (int Y = 1; Y < CadidateAmount; Y++)
//				{
//					if (ValidAmountT >= NumMatchesResult*pow(2,Z)) {
//						break;
//					}
//					//
//					bool Flag = true;
//					PointF Center1;
//					Shape_RotatedTemplate RT0 = NM.Node[Z].NSRT[Cadidate[Y].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[Y].ScaleRIndex];
//					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
//					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
//					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
//					float Angle1 = -NM.Node[Z].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
//					float Scale1 = NM.Node[Z].ScaleR[Cadidate[Y].ScaleRIndex];
//					for (int X = 0; X < ValidAmountT; X++)
//					{
//						PointF Center2;
//						Shape_RotatedTemplate RT1 = NM.Node[Z].NSRT[Cadidate[X].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[X].ScaleRIndex];
//						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
//						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
//						float Angle2 = -NM.Node[Z].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
//						float Scale2 = NM.Node[Z].ScaleR[Cadidate[X].ScaleRIndex];
//						//	计算任意两个多边形的重叠面积
//						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
//						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
//						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
//						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
//						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
//						if (OverlapArea > UnionArea * this->MaxOverlap_run)  //*pow(1.2, Z)
//						{
//							Flag = false;
//							break;
//						}
//					}
//					if (Flag == true)
//					{
//						Cadidate[ValidAmountT++] = Cadidate[Y];
//					}
//				}
//				CadidateAmount = ValidAmountT;
//			}
//
//		}
//
//
//
//
//		////zhangyuantest:打印当前金字塔层所有结果的缩放旋转系数
//		//vector<double> angleslevel;
//		//vector<double> scaleslevel;
//		//for (int A = 0; A < CadidateAmount; A++) {
//		//	angleslevel.push_back(NM.Node[Z].Angle[Cadidate[A].AngleIndex]);
//		//	scaleslevel.push_back(NM.Node[Z].ScaleR[Cadidate[A].ScaleRIndex]);
//		//}
//
//
//
//
//
//
//		time4_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
//		start_ = static_cast<double>(cv::getTickCount());
//
//
//	}
//
//
//
//
//	//time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	//start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//	////【4】处理完成后再按照重叠程度进行一次非极大值抑制
//	//if (CadidateAmount > 1)
//	//{
//	//	int ValidAmountT = 1;
//	//	qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//	//	//	未旋转和缩放模板的有效边缘点的尺寸
//	//	int ContoursW = NM.Contours[0].Rect.Right - NM.Contours[0].Rect.Left + 1;
//	//	int ContoursH = NM.Contours[0].Rect.Bottom - NM.Contours[0].Rect.Top + 1;				//	未做任何旋转的模板尺寸
//	//	//
//	//	for (int Y = 1; Y < CadidateAmount; Y++)
//	//	{
//	//		if (ValidAmountT >= NumMatchesResult) {
//	//			break;
//	//		}
//	//		//
//	//		bool Flag = true;
//	//		PointF Center1;
//	//		Shape_RotatedTemplate RT0 = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex];
//	//		//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
//	//		Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
//	//		Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
//	//		float Angle1 = -NM.Node[0].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
//	//		float Scale1 = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
//	//		for (int X = 0; X < ValidAmountT; X++)
//	//		{
//	//			PointF Center2;
//	//			Shape_RotatedTemplate RT1 = NM.Node[0].NSRT[Cadidate[X].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[X].ScaleRIndex];
//	//			Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
//	//			Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
//	//			float Angle2 = -NM.Node[0].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
//	//			float Scale2 = NM.Node[0].ScaleR[Cadidate[X].ScaleRIndex];
//	//			//	计算任意两个多边形的重叠面积
//	//			//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
//	//			//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
//	//			float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
//	//
//	//			//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
//	//			float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
//	//			if (OverlapArea > UnionArea * this->MaxOverlap_run)
//	//			{
//	//				Flag = false;
//	//				break;
//	//			}
//	//		}
//	//		if (Flag == true)
//	//		{
//	//			Cadidate[ValidAmountT++] = Cadidate[Y];
//	//		}
//	//	}
//	//	CadidateAmount = ValidAmountT;
//	//}
//
//
//
//
//
//	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//	//【5】整理匹配结果（像素级别）
//	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
//	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;
//	for (int Y = 0; Y < NumMatchesResult; Y++)
//	{
//		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
//		Column[Y] = Cadidate[Y].Col;
//		Score[Y] = Cadidate[Y].Score;
//		Angle[Y] = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
//		Scale[Y] = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
//		//
//		if (Scale[Y] < this->ScaleMin_run) {
//			Scale[Y] = this->ScaleMin_run;
//		}
//		if (Scale[Y] > this->ScaleMax_run) {
//			Scale[Y] = this->ScaleMax_run;
//		}
//	}
//
//
//
//
//
//	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//	//【6】亚像素处理
//	if (this->SubPixel_run == true)		//	亚像素  this->SubPixel_run == true
//	{
//
//		if (NM.Pregeneration == 0)
//		{
//			//【预处理】
//			if (NSRT != NULL)
//			{
//				for (int K = 0; K < NSRT_Amount; K++)
//				{
//					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
//					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
//					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
//					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
//				}
//				std::free(NSRT);		NSRT = NULL;
//			}
//			if (NSRT_List != NULL) {
//				std::free(NSRT_List);
//				NSRT_List = NULL;
//			}
//			//【所有可能用到的模版索引】
//			NSRT_List = (int *)malloc(NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * sizeof(int));
//			if (NSRT_List == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)		std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)		std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)		std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			memset(NSRT_List, 255, NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * sizeof(int));
//			//
//			NSRT_Amount = 0;
//			for (int Y = 0; Y < NumMatchesResult; Y++)
//			{
//				int OldCol = int(Cadidate[Y].Col), OldRow = int(Cadidate[Y].Row);
//				int AngleIndex = Cadidate[Y].AngleIndex;
//				int ScaleRIndex = Cadidate[Y].ScaleRIndex;
//				////原始版本
//				//if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
//				//{
//				//	for (int X = -1; X <= 1; X++)
//				//	{
//				//		if (NSRT_List[(AngleIndex + X) * NM.Node[0].ScaleRAmount + ScaleRIndex] == -1)
//				//		{
//				//			NSRT_List[(AngleIndex + X) * NM.Node[0].ScaleRAmount + ScaleRIndex] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//				//			NSRT_Amount++;								//	数量加1 
//				//		}
//				//	}
//				//}
//				//if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
//				//{
//				//	for (int X = -1; X <= 1; X++)
//				//	{
//				//		if (NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex + X] == -1)
//				//		{
//				//			NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex + X] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//				//			NSRT_Amount++;								//	数量加1 
//				//		}
//				//	}
//				//}
//				//if (NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex] == -1)
//				//{
//				//	NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//				//	NSRT_Amount++;								//	数量加1 
//				//}
//
//
//				//zhangyuantest
//				for (int X = -1; X <= 1; X++)
//				{
//					int AngleIndexnow = AngleIndex + X;
//					if ((AngleIndexnow < SearchAngleIndex[0].Start) || (AngleIndexnow > SearchAngleIndex[0].End)) {
//						continue;
//					}
//					for (int Y = -1; Y <= 1; Y++) {
//						int ScaleRIndexnow = ScaleRIndex + Y;
//						if ((ScaleRIndexnow < SearchScaleRIndex[0].Start) || (ScaleRIndexnow > SearchScaleRIndex[0].End)) {
//							continue;
//						}
//						else {
//							NSRT_List[AngleIndexnow * NM.Node[0].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//							NSRT_Amount++;								//	数量加1 
//						}
//					}
//				}
//			}
//			//【所有可能用到的旋转缩放后的模版】
//			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//			if (NSRT == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)		std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)		std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)		std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//				{
//					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//					{
//						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						NM.Node[Y].Angle = NULL;
//						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						NM.Node[Y].ScaleR = NULL;
//						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						NM.Node[Y].ScaleC = NULL;
//						if (NM.Node[Y].NSRT != NULL)
//						{
//							std::free(NM.Node[Y].NSRT);
//						}
//						NM.Node[Y].NSRT = NULL;
//					}
//					//std::free(NM.Node);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			for (int J = 0; J < NM.Node[0].AngleAmount; J++)
//			{
//				int Index = J * NM.Node[0].ScaleRAmount;
//				for (int I = 0; I < NM.Node[0].ScaleRAmount; I++)
//				{
//					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
//					{
//						//zhangyuantest
//						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//
//						/*if (NM.Node[0].ScaleR[I] > 1.0f)
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//						else
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);*/
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)		std::free(LocalMax);
//							if (TempScore != NULL)			std::free(TempScore);
//							if (Cadidate != NULL)			std::free(Cadidate);
//							if (CadidateT != NULL)			std::free(CadidateT);
//							if (GradX_S != NULL)			std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//							{
//								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//								{
//									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//									NM.Node[Y].Angle = NULL;
//									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//									NM.Node[Y].ScaleR = NULL;
//									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//									NM.Node[Y].ScaleC = NULL;
//									if (NM.Node[Y].NSRT != NULL)
//									{
//										std::free(NM.Node[Y].NSRT);
//									}
//									NM.Node[Y].NSRT = NULL;
//								}
//								//std::free(NM.Node);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}
//						NM.Node[0].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
//						NM.Node[0].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
//						NM.Node[0].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
//						NM.Node[0].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
//					}
//				}
//			}
//		}
//
//		for (int Y = 0; Y < NumMatchesResult; Y++)
//		{
//			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
//			
//			int ScaleRIndex = Cadidate[Y].ScaleRIndex;
//			
//
//			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
//			{
//				float NewCenterX = 0, NewCenterY = 0;
//				Shape_RotatedTemplate RT;
//				if (NM.Pregeneration == 0)
//				{
//					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
//				}
//				else
//				{
//					RT = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex];
//				}
//				float Value[9];
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
//				//
//				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
//			}
//		}
//	}
//
//
//
//
//
//
//
//
//
//
//	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【7】返回最终匹配结果
//
//	for (int Y = 0; Y < NumMatchesResult; Y++)
//	{
//		float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
//		float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
//		//	旋转Angle角度并缩放Scale大小后的尺寸
//		float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
//		float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
//		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
//		int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
//		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
//		Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + 1.0*Height / 2;
//		Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + 1.0*Width / 2;
//
//	}
//
//
//	for (int Y = 0; Y < NumMatchesResult; Y++) {
//		Row[Y] += this->offsetMaskCut_y;
//		Column[Y] += this->offsetMaskCut_x;
//
//		//Row[Y] += 0.5;
//		//Column[Y] += 0.5;
//	}
//
//
//
//
//
//
//
//	//释放一些内存
//	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//	{
//		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//		{
//			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//			NM.Node[Y].Angle = NULL;
//			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//			NM.Node[Y].ScaleR = NULL;
//			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//			NM.Node[Y].ScaleC = NULL;
//			if (NM.Node[Y].NSRT != NULL)
//			{
//				std::free(NM.Node[Y].NSRT);
//			}
//			NM.Node[Y].NSRT = NULL;
//		}
//		//std::free(NM.Node);
//	}
//
//
//	time6 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//	//FreeMemory:
//	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//	if (LocalMax != NULL)		std::free(LocalMax);
//	if (TempScore != NULL)		std::free(TempScore);
//	if (Cadidate != NULL)		std::free(Cadidate);
//	if (CadidateT != NULL)		std::free(CadidateT);
//	if (GradX_S != NULL)		std::free(GradX_S);
//	if (GradY_S != NULL)		std::free(GradY_S);
//	if (PyramidS != NULL)
//	{
//		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//		std::free(PyramidS);
//	}
//	if (NSRT != NULL)
//	{
//		for (int Z = 0; Z < NSRT_Amount; Z++)
//		{
//			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//		}
//		std::free(NSRT);
//	}
//	if (NSRT_List != NULL)	std::free(NSRT_List);
//
//	//if (SrcB.Data != NULL) free(SrcB.Data);
//	this->isrunning = 0;
//	return Status;
//}






/////////测试版本：金字塔版本伪装的颗粒度版本，颗粒度只可以选2、4、8、16的测试版本





//#include <ctime>
//int PMAlignTool::Find_Scaled_Shape_Model(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
//{
//	clock_t start = std::clock();
//
//
//	if (this->istraining == 1) {
//		return TM_STATUS_IsTraining;
//	}
//	if (this->ModelID == 0) {
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	//防冲突标志位
//	this->isrunning = 1;
//
//
//	//////zhangyuantest
//	__m128i outsidesrli = _mm_srli_epi16(zero, 8);
//
//
//	HBitmap* Src = new HBitmap();
//	HBitmap* Mask = new HBitmap();
//	cv::Mat srcmat, srcmat_cut;
//	if (this->flagMask == 0) {
//		Src = Src1;
//	}
//	else {
//
//		int heightcut = this->maskrect.height;
//		int widthcut = this->maskrect.width;
//
//		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
//		//
//		for (int r = 0; r < heightcut; r++) {
//			uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
//			uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
//			//
//			int c = 0;
//			for (; c < widthcut - 15; c += 16)
//			{
//				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->offsetMaskCut_x + c));
//				_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
//			}
//			for (; c < widthcut; c++) {
//				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
//			}
//		}
//
//		//
//		Src->Height = heightcut;
//		Src->Width = widthcut;
//		Src->Stride = srcmat_cut.step;
//		Src->Data = srcmat_cut.data;
//		//
//		Mask->Height = heightcut;
//		Mask->Width = widthcut;
//		Mask->Stride = srcmat_cut.step;
//		Mask->Data = this->ImageMaskCut.data;
//
//	}
//
//
//	//
//	NumMatchesResult = this->NumMatches_run;
//	NumLevelsOut = this->NumLevels_train;
//
//
//	//【1】整理参数
//	if (Src->Stride / Src->Width != 1) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->ModelID == 0) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (NumMatchesResult < 0) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->MinScore_run < 0.00f) || (this->MinScore_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->Greediness_run < 0.00f) || (this->Greediness_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->MaxOverlap_run < 0.00f) || (this->MaxOverlap_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->ScaleMin_run < 0.1f)		this->ScaleMin_run = 0.1f;
//	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
//	//
//	Shape_Model NM = *(Shape_Model *)this->ModelID;
//	//
//	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}		//	比如原图旋转90度之类的
//	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
//	if (NumLevelsOut == 0)			NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据
//	//【1203zhangyuantest】
//
//
//	if (this->AngleExtent_run < 0) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->ScaleMax_run < this->ScaleMin_run) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->AngleStep_run < 0)			this->AngleStep_run = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
//	if (this->AngleStep_run > 11.25f)		this->AngleStep_run = 11.25f;
//	if (this->AngleExtent_run >= 360)		this->AngleExtent_run = 360;
//	if (this->ScaleMin_run < 0)			this->ScaleMin_run = 0;
//	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
//	if (this->ScaleMax_run < ScaleMin_run)	this->ScaleMax_run = this->ScaleMin_run;
//	if (this->ScaleStep_run < 0)			this->ScaleStep_run = 0.0f;
//
//
//
//
//	//【处理角度步长】
//	vector<float> AngleStarts_levels(NumLevelsOut, this->AngleStart_run);
//	vector<float> AngleExtents_levels(NumLevelsOut, this->AngleExtent_run);
//	vector<float> AngleSteps_levels;
//	if (this->AngleStep_run < Accurateness) {
//		//角度步长需要自动计算
//		this->AngleStep_run = this->AngleStep_auto;	//	转换为角度	
//		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
//		//
//		AngleSteps_levels = this->AngleSteps_auto;
//		for (int Y = 0; Y < NumLevelsOut; Y++) {
//			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levels[Y]);
//		}
//	}
//	else {
//		//角度步长不需要自动计算
//		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
//		//
//		for (int Y = 0; Y < NumLevelsOut; Y++) {
//			float AngleSteps_levelsY = this->AngleStep_run*pow(2, Y);
//			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levelsY);
//			AngleSteps_levels.push_back(AngleSteps_levelsY);
//		}
//	}
//
//
//	//【处理缩放步长】
//	vector<float> ScaleMins_levels(NumLevelsOut, this->ScaleMin_run);
//	vector<float> ScaleMaxs_levels(NumLevelsOut, this->ScaleMax_run);
//	vector<float> ScaleSteps_levels = this->ScaleSteps_auto;
//	if (this->ScaleStep_run < Accurateness) {
//		//缩放步长需要自动计算
//		if (abs(this->ScaleMax_run - this->ScaleMin_run) > Accurateness) {
//			this->ScaleStep_run = this->ScaleStep_auto;    ///5
//		}
//		else {
//			this->ScaleStep_run = 0;
//		}
//		//
//		if (this->ScaleStep_run > Accurateness) {
//			TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
//		}
//		//
//		ScaleSteps_levels = this->ScaleSteps_auto;
//		for (int Y = 0; Y < NumLevelsOut; Y++) {
//			if (abs(this->ScaleMax_run - this->ScaleMin_run) < Accurateness) {
//				ScaleSteps_levels[Y] = 0;
//			}
//			if (ScaleSteps_levels[Y] > Accurateness) {
//				TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levels[Y]);
//			}
//		}
//	}
//	else {
//		//缩放步长不需要自动计算
//		TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
//		//
//		for (int Y = 0; Y < NumLevelsOut; Y++) {
//			float ScaleSteps_levelsY = this->ScaleStep_run*pow(2, Y);
//			TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levelsY);
//			ScaleSteps_levels.push_back(ScaleSteps_levelsY);
//		}
//	}
//
//	//zhangyuandebug
//	vector<vector<float>> angleslevel_pass(NumLevelsOut);
//	vector<vector<float>> scaleslevel_pass(NumLevelsOut);
//	//
//	for (int Y = 0; Y < NumLevelsOut; Y++) {
//		int AngleAmount = (int)(AngleExtents_levels[Y] / AngleSteps_levels[Y]) + 1;						//	要不要+1呢
//		int ScaleRAmount = (int)((ScaleMaxs_levels[Y] - ScaleMins_levels[Y]) / ScaleSteps_levels[Y]) + 1;
//		if (ScaleSteps_levels[Y] < Accurateness) {
//			ScaleRAmount = 1;
//		}
//		//
//		NM.Node[Y].AngleAmount = AngleAmount;
//		NM.Node[Y].ScaleRAmount = ScaleRAmount;
//		//
//		NM.Node[Y].Angle = (float *)calloc(NM.Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
//		NM.Node[Y].ScaleR = (float *)calloc(NM.Node[Y].ScaleRAmount, sizeof(float));
//		NM.Node[Y].ScaleC = NULL;
//		//
//		if (NM.Node[Y].Angle == NULL || NM.Node[Y].ScaleR == NULL) {
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			this->isrunning = 0;
//			return TM_STATUS_INVALIDPARAMETER;
//		}
//		//
//		for (int X = 0; X < AngleAmount; X++) {
//			NM.Node[Y].Angle[X] = AngleStarts_levels[Y] + X * AngleSteps_levels[Y];				//	最顶层的角度，按AngleStep进行量化
//			////zhangyuantest
//			angleslevel_pass[Y].push_back(NM.Node[Y].Angle[X]);
//		}
//		for (int X = 0; X < ScaleRAmount; X++) {
//			NM.Node[Y].ScaleR[X] = ScaleMins_levels[Y] + X * ScaleSteps_levels[Y];				//	最顶层的缩放值，按照ScaleRStep进行缩放
//			////zhangyuantest
//			scaleslevel_pass[Y].push_back(NM.Node[Y].ScaleR[X]);
//		}
//		//
//		NM.Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(NM.Node[Y].AngleAmount * NM.Node[Y].ScaleRAmount, sizeof(Shape_RotatedTemplate));
//		if (NM.Node[Y].NSRT == NULL) {
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			this->isrunning = 0;
//			return TM_STATUS_INVALIDPARAMETER;
//		}
//	}
//
//
//
//	int Status = TM_STATUS_OK;
//	//
//	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
//	float *TempScore = NULL, *LocalMax = NULL;
//	float *GradX_S = NULL, *GradY_S = NULL;
//	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
//	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
//	MatchResult *Cadidate = NULL, *CadidateT = NULL;
//	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
//	//zhangyuantest
//	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
//	//
//
//	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
//	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
//	if ((PyramidS == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
//	{
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, this->NumLevels_run, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//		//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//
//
//
//	//20241204zhangyuantest
//	//	最底层的角度的搜索对应的索引范围（量化）
//	for (int Y = 0; Y < NumLevelsOut; Y++) {
//		SearchAngleIndex[Y].Start = 0;
//		SearchAngleIndex[Y].End = NM.Node[Y].AngleAmount - 1;
//		SearchScaleRIndex[Y].Start = 0;
//		SearchScaleRIndex[Y].End = NM.Node[Y].ScaleRAmount - 1;
//	}
//
//
//
//	clock_t end = std::clock();
//	time1 = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000;
//	start = std::clock();
//
//
//	//【2】在合适的最顶层金字塔做粗匹配
//	//【2.1】创建金字塔
//	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
//		//zhangyuantest
//	if (this->flagMask != 0) {
//		//有搜索区域
//		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
//	}
//	//
//	if (Status != TM_STATUS_OK) {
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)		std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//	//【2.2】找到合适的起始搜索金字塔层数
//	int StartLevel = -1;
//	//
//	for (int Z = NumLevelsOut - 1, Flag = 0; Z >= 0; Z--)
//	{
//		int countnumsAngle = (SearchAngleIndex[Z].End - SearchAngleIndex[Z].Start + 1);
//		int countnumsScaleR = (SearchScaleRIndex[Z].End - SearchScaleRIndex[Z].Start + 1);
//		//
//		if (Flag != 0)	break;
//		for (int Y = SearchAngleIndex[Z].Start, Pos = 0; Y <= SearchAngleIndex[Z].End; Y++)
//		{
//			int Index = Y * NM.Node[Z].ScaleRAmount;
//			for (int X = SearchScaleRIndex[Z].Start; X <= SearchScaleRIndex[Z].End; X++)
//			{
//				int ValidW_T = PyramidS[Z].Width - NM.Node[Z].NSRT[Index + X].Width + 1;
//				int	ValidH_T = PyramidS[Z].Height - NM.Node[Z].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
//				if (countnumsAngle*countnumsScaleR >= 25) {
//					if ((ValidW_T > 0) && (ValidH_T > 0))			// && (NM.Contours[Z].PointAmount > 40)	 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
//					{
//						StartLevel = Z;
//						Flag = 1;
//						break;
//					}
//				}
//				else {
//
//					if ((ValidW_T > 0) && (ValidH_T > 0) && (NM.Contours[Z].PointAmount > 200 || NM.Contours[Z].PointAmount >= NM.Contours[0].PointAmount))				 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
//					{
//						StartLevel = Z;
//						Flag = 1;
//						break;
//					}
//				}
//			}
//		}
//		if (StartLevel != -1)	break;
//	}
//	if (StartLevel == -1) {
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)		std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)		std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//
//	
//
//
//
//
//
//	//【2.3】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
//	if (NM.Pregeneration == 0)
//	{
//		//	这个旋转和缩放的数量是确定的
//		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1);
//		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//		if (NSRT == NULL) {
//			Status = TM_STATUS_OUTOFMEMORY;
//			//
//			NumMatchesResult = 0;
//			//
//			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)		std::free(TempScore);
//			if (Cadidate != NULL)		std::free(Cadidate);
//			if (CadidateT != NULL)		std::free(CadidateT);
//			if (GradX_S != NULL)		std::free(GradX_S);
//			if (GradY_S != NULL)		std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			this->isrunning = 0;
//			return Status;
//		}
//		//
//		for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
//		{
//			int Index = Y * NM.Node[StartLevel].ScaleRAmount;
//			for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
//			{
//				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
//				if (NM.Node[StartLevel].ScaleR[X] > 1.0f) {
//					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
//				}
//				else {
//					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
//				}
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)		std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)			std::free(CadidateT);
//					if (GradX_S != NULL)			std::free(GradX_S);
//					if (GradY_S != NULL)			std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//					{
//						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//						{
//							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//							NM.Node[Y].Angle = NULL;
//							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//							NM.Node[Y].ScaleR = NULL;
//							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//							NM.Node[Y].ScaleC = NULL;
//							if (NM.Node[Y].NSRT != NULL)
//							{
//								std::free(NM.Node[Y].NSRT);
//							}
//							NM.Node[Y].NSRT = NULL;
//						}
//						//std::free(NM.Node);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//
//				}
//				//	填充对应位置的一些辅助数据，以方便后续使用 + 
//				NM.Node[StartLevel].NSRT[Index + X].Left = NSRT[Pos].Left;
//				NM.Node[StartLevel].NSRT[Index + X].Top = NSRT[Pos].Top;
//				NM.Node[StartLevel].NSRT[Index + X].Width = NSRT[Pos].Width;
//				NM.Node[StartLevel].NSRT[Index + X].Height = NSRT[Pos].Height;
//				Pos++;
//			}
//		}
//	}
//
//
//	//【2.4】数据准备，开辟顶层金字塔匹配需要的内存
//	int MaxValidW_T = 0, MaxValidH_T = 0;
//	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
//	//
//	for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
//	{
//		int Index = Y * NM.Node[StartLevel].ScaleRAmount;
//		for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
//		{
//			Shape_RotatedTemplate RT;
//			if (NM.Pregeneration != 0)
//				RT = NM.Node[StartLevel].NSRT[Index + X];
//			else
//				RT = NSRT[Pos++];
//			//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
//			//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
//			if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
//			if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
//		}
//	}
//	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
//	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
//	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
//	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
//	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
//	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息
//
//	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
//	{
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)			std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)			std::free(GradX_S);
//		if (GradY_S != NULL)			std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//
//
//
//
//
//	//【2.5】 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
//	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
//	//zhangyuantest
//	if (this->flagMask == 0) {
//		//无搜索区域
//		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
//		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);
//
//	}
//	else {
//		//有搜索区域
//		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
//		//TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, NM.MinContrast);
//
//
//	}
//	//////////////zhangyuantest
//	//cv::Mat GradX_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradX_S, PyramidS[StartLevel].Width *4);
//	//cv::Mat GradY_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradY_S, PyramidS[StartLevel].Width * 4);
//
//
//
//	//【2.6】 计算顶层金字塔所有满足要求的匹配点
//	//	得分需要相应的衰减,这里使用指数衰减方式
//	float NewMinScore = TM_GetMinScore(this->MinScore_run, StartLevel, NumLevelsOut, 0.95f);
//	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
//	int CadidateAmount = 0;
//	//	遍历顶层金字塔的需要处理的每个角度值
//	for (int YY = SearchAngleIndex[StartLevel].Start, Pos = 0; YY <= SearchAngleIndex[StartLevel].End; YY++)
//	{
//		int Index = YY * NM.Node[StartLevel].ScaleRAmount;
//		for (int XX = SearchScaleRIndex[StartLevel].Start; XX <= SearchScaleRIndex[StartLevel].End; XX++)
//		{
//			Shape_RotatedTemplate RT;
//			if (NM.Pregeneration != 0)
//				RT = NM.Node[StartLevel].NSRT[Index + XX];
//			else
//				RT = NSRT[Pos++];
//			int ValidW_T = SrcW_T - RT.Width + 1;
//			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
//			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
//			{
//				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
//				//Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, this->MinScore_run, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
//
//				Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
//
//
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)		std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)		std::free(CadidateT);
//					if (GradX_S != NULL)		std::free(GradX_S);
//					if (GradY_S != NULL)		std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//					{
//						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//						{
//							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//							NM.Node[Y].Angle = NULL;
//							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//							NM.Node[Y].ScaleR = NULL;
//							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//							NM.Node[Y].ScaleC = NULL;
//							if (NM.Node[Y].NSRT != NULL)
//							{
//								std::free(NM.Node[Y].NSRT);
//							}
//							NM.Node[Y].NSRT = NULL;
//						}
//						//std::free(NM.Node);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//				}
//
//				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
//				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)			std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)			std::free(CadidateT);
//					if (GradX_S != NULL)			std::free(GradX_S);
//					if (GradY_S != NULL)			std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//					{
//						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//						{
//							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//							NM.Node[Y].Angle = NULL;
//							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//							NM.Node[Y].ScaleR = NULL;
//							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//							NM.Node[Y].ScaleC = NULL;
//							if (NM.Node[Y].NSRT != NULL)
//							{
//								std::free(NM.Node[Y].NSRT);
//							}
//							NM.Node[Y].NSRT = NULL;
//						}
//						//std::free(NM.Node);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//				}
//
//				int CadidateAmountT = 0;
//				for (int Y = 0; Y < ValidH_T; Y++)
//				{
//					int Index = Y * ValidW_T;
//					for (int X = 0; X < ValidW_T; X++)
//					{
//						if (TempScore[Index + X] > NewMinScore && TempScore[Index + X] == LocalMax[Index + X])
//						{
//							CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
//							CadidateT[CadidateAmountT].AngleIndex = YY;						//	临时的角度值，大家都一样
//							CadidateT[CadidateAmountT].ScaleRIndex = XX;						//	临时的缩放值，大家都一样
//							CadidateT[CadidateAmountT].Col = (float)X;
//							CadidateT[CadidateAmountT].Row = (float)Y;
//							CadidateAmountT++;
//						}
//					}
//				}
//				if (CadidateAmountT > 0)
//				{
//					//	如果候选点的数量已经大于我们前面分配的最大候选点数量时，把内存适当增加
//					if (CadidateAmount + CadidateAmountT > MaxCadidateAmount)
//					{
//						//	每一次新增的候选点数量（CadidateAmountT）不可能大于MaxValidW_T * MaxValidH_T
//						MaxCadidateAmount = MaxCadidateAmount + MaxValidW_T * MaxValidH_T;
//						Cadidate = (MatchResult *)realloc(Cadidate, MaxCadidateAmount * sizeof(MatchResult));
//					}
//					//	把本次新增的候选点加入到队列中
//					memcpy(Cadidate + CadidateAmount, CadidateT, CadidateAmountT * sizeof(MatchResult));
//					CadidateAmount += CadidateAmountT;
//				}
//			}
//		}
//	}
//	//  整理匹配点，保留有效匹配点
//	if (CadidateAmount == 0)
//	{
//		NumMatchesResult = 0;									//	注意赋值
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)			std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)			std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//		{
//			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//			{
//				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//				NM.Node[Y].Angle = NULL;
//				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//				NM.Node[Y].ScaleR = NULL;
//				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//				NM.Node[Y].ScaleC = NULL;
//				if (NM.Node[Y].NSRT != NULL)
//				{
//					std::free(NM.Node[Y].NSRT);
//				}
//				NM.Node[Y].NSRT = NULL;
//			}
//			//std::free(NM.Node);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//	else
//	{
//		int ValidAmountT = 1;							//	第一个肯定是可以的
//		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//		for (int Y = 1; Y < CadidateAmount; Y++)
//		{
//			bool Flag = true;
//			for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
//			{
//				//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
//				if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
//				{
//					if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
//					{
//						Flag = false;	//	找到了相同的数据了，可以退出了
//						break;
//					}
//				}
//			}
//			if (Flag == true)
//			{
//				Cadidate[ValidAmountT++] = Cadidate[Y];
//			}
//		}
//		CadidateAmount = ValidAmountT;
//	}
//
//
//
//
//
//
//	end = std::clock();
//	time2 = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000;
//	start = std::clock();
//
//
//
//
//
//	//【3】从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
//
//
//	int Z = StartLevel - 1;
//	for (; Z >= this->PyramidLevelHigh; Z--)				//	递增到金字塔的上一层
//	{
//		vector<int> CadidatesAngleIndex_nowlevel;
//		vector<int> CadidatesScaleIndex_nowlevel;
//		for (int K = 0; K < CadidateAmount; K++)
//		{
//			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
//			float CadidatekAngle = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
//			float CadidatekScale = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
//			//
//			int CadidateKAngleIndex_nowlevel = 0;
//			int CadidateKScaleIndex_nowlevel = 0;
//			//
//			double subanglemin = MaxDouble;
//			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
//				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
//					CadidateKAngleIndex_nowlevel = i;
//					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
//				}
//				else {
//					break;
//				}
//			}
//			//
//			double subscalemin = MaxDouble;
//			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
//				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
//					CadidateKScaleIndex_nowlevel = i;
//					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
//				}
//				else {
//					break;
//				}
//			}
//			//
//			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
//			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
//		}
//
//
//
//
//
//
//		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
//		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
//		if (NM.Pregeneration == 0)
//		{
//			if (NSRT != NULL)
//			{
//				for (int K = 0; K < NSRT_Amount; K++)
//				{
//					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
//					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
//					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
//					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
//				}
//				std::free(NSRT);		NSRT = NULL;
//			}
//			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
//			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
//			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
//			if (NSRT_List == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)			std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)			std::free(CadidateT);
//				if (GradX_S != NULL)			std::free(GradX_S);
//				if (GradY_S != NULL)			std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//				{
//					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//					{
//						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						NM.Node[Y].Angle = NULL;
//						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						NM.Node[Y].ScaleR = NULL;
//						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						NM.Node[Y].ScaleC = NULL;
//						if (NM.Node[Y].NSRT != NULL)
//						{
//							std::free(NM.Node[Y].NSRT);
//						}
//						NM.Node[Y].NSRT = NULL;
//					}
//					//std::free(NM.Node);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
//			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
//			NSRT_Amount = 0;
//			//
//			for (int K = 0; K < CadidateAmount; K++)
//			{
//				//
//				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 4, SearchAngleIndex[Z].Start);
//				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 4, SearchAngleIndex[Z].End);
//				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 4, SearchScaleRIndex[Z].Start);
//				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 4, SearchScaleRIndex[Z].End);
//				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
//				{
//					int Index = J * NM.Node[Z].ScaleRAmount;
//					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
//					{
//						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
//						{
//							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//							NSRT_Amount++;								//	数量加1 
//						}
//					}
//				}
//			}
//			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//			if (NSRT == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)			std::free(TempScore);
//				if (Cadidate != NULL)			std::free(Cadidate);
//				if (CadidateT != NULL)			std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)			std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//				{
//					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//					{
//						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						NM.Node[Y].Angle = NULL;
//						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						NM.Node[Y].ScaleR = NULL;
//						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						NM.Node[Y].ScaleC = NULL;
//						if (NM.Node[Y].NSRT != NULL)
//						{
//							std::free(NM.Node[Y].NSRT);
//						}
//						NM.Node[Y].NSRT = NULL;
//					}
//					//std::free(NM.Node);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//
//
//
//
//
//
//
//
//			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
//			{
//				int Index = J * NM.Node[Z].ScaleRAmount;
//				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
//				{
//					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
//					{
//						if (NM.Node[Z].ScaleR[I] > 1.0f) {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
//						}
//						else {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
//						}
//						//
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)	std::free(LocalMax);
//							if (TempScore != NULL)		std::free(TempScore);
//							if (Cadidate != NULL)		std::free(Cadidate);
//							if (CadidateT != NULL)		std::free(CadidateT);
//							if (GradX_S != NULL)		std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//							{
//								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//								{
//									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//									NM.Node[Y].Angle = NULL;
//									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//									NM.Node[Y].ScaleR = NULL;
//									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//									NM.Node[Y].ScaleC = NULL;
//									if (NM.Node[Y].NSRT != NULL)
//									{
//										std::free(NM.Node[Y].NSRT);
//									}
//									NM.Node[Y].NSRT = NULL;
//								}
//								//std::free(NM.Node);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}				//	记录相关数据
//						//
//						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
//						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
//						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
//						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
//					}
//				}
//			}
//		}
//
//
//
//
//
//
//		//zhangyuantest
//		if (this->flagMask == 0) {
//			//无搜索区域
//			//Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
//			//TM_Edge_Sobel_Src_MT(PyramidS[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
//			TM_Edge_Sobel_Src_MT(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
//
//		}
//		else {
//			//有搜索区域
//			//Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
//			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);
//
//
//		}
//
//
//		if (Status != TM_STATUS_OK) {
//			//
//			NumMatchesResult = 0;
//			//
//			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)			std::free(TempScore);
//			if (Cadidate != NULL)			std::free(Cadidate);
//			if (CadidateT != NULL)			std::free(CadidateT);
//			if (GradX_S != NULL)			std::free(GradX_S);
//			if (GradY_S != NULL)			std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			//if (SrcB.Data != NULL) free(SrcB.Data);
//			this->isrunning = 0;
//			return Status;
//
//		}
//		//
//		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.95f);
//		int ValidAmount = 0;
//		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
//		{
//
//			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
//			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
//			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
//			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
//			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
//			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
//			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
//
//			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
//			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
//			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
//			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
//			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点
//
//			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
//			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
//			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
//			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
//			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
//			float Width = (SinValue * 4 + CosValue * 4) * ScaleNow;
//			float Height = (SinValue * 4 + CosValue * 4) * ScaleNow;
//			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
//			if (Width <= 2) {
//				SubX = 2;
//				AddX = 2;
//			}
//			else if (Width <= 4) {
//				SubX = 3;
//				AddX = 4;
//			}
//			else {
//				SubX = 5;
//				AddX = 6;
//			}
//			if (Height <= 2) {
//				SubY = 2;
//				AddY = 2;
//			}
//			else {
//				SubY = min((int)ceil(Height), 5);
//				AddY = min((int)ceil(Height), 5);
//			}
//
//
//
//
//			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
//			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
//			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
//			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
//			//	这里可以不用使用亚像素的角度和位置坐标
//			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
//			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
//			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 4, SearchAngleIndex[Z].Start);
//			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 4, SearchAngleIndex[Z].End);
//			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 4, SearchScaleRIndex[Z].Start);
//			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 4, SearchScaleRIndex[Z].End);
//			//
//			MatchResult MR;
//			MR.AngleIndex = MR.ScaleRIndex = 0;
//			MR.Col = MR.Row = MR.Score = 0.0f;
//			//	求所有角度范围和尺度范围内的最佳得分信息
//			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
//			{
//				int Index = J * NM.Node[Z].ScaleRAmount;
//				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
//				{
//					Shape_RotatedTemplate RT;
//					if (NM.Pregeneration != 0) {
//						RT = NM.Node[Z].NSRT[Index + I];
//					}
//					else {
//						RT = NSRT[NSRT_List[Index + I]];
//					}
//					//
//					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
//					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
//					{
//						if (Y >= 0) {
//							StartYY = Y;
//							break;
//						}
//					}
//					for (int Y = EndY; Y >= StartY; Y--) {
//						if ((Y + RT.Height) <= PyramidS[Z].Height) {
//							EndYY = Y;
//							break;
//						}
//					}
//					for (int X = StartX; X <= EndX; X++) {
//						if (X >= 0) {
//							StartXX = X;
//							break;
//						}
//					}
//					for (int X = EndX; X >= StartX; X--) {
//						if ((X + RT.Width) <= PyramidS[Z].Width) {
//							EndXX = X;
//							break;
//						}
//					}
//					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
//					{
//						//zhangyuantest:重要函数
//						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
//						//Status = TM_Shape_UpdateLocalMaxInfo(PyramidS[Z], RT, J, I, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)	std::free(LocalMax);
//							if (TempScore != NULL)		std::free(TempScore);
//							if (Cadidate != NULL)		std::free(Cadidate);
//							if (CadidateT != NULL)		std::free(CadidateT);
//							if (GradX_S != NULL)		std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//							{
//								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//								{
//									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//									NM.Node[Y].Angle = NULL;
//									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//									NM.Node[Y].ScaleR = NULL;
//									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//									NM.Node[Y].ScaleC = NULL;
//									if (NM.Node[Y].NSRT != NULL)
//									{
//										std::free(NM.Node[Y].NSRT);
//									}
//									NM.Node[Y].NSRT = NULL;
//								}
//								//std::free(NM.Node);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}
//					}
//				}
//			}
//			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
//			{
//				Cadidate[ValidAmount++] = MR;
//			}
//		}
//		CadidateAmount = ValidAmount;
//
//
//		//整理匹配结果，保留有效匹配结果
//		if (CadidateAmount == 0)
//		{
//			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
//			//
//			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)		std::free(TempScore);
//			if (Cadidate != NULL)		std::free(Cadidate);
//			if (CadidateT != NULL)			std::free(CadidateT);
//			if (GradX_S != NULL)			std::free(GradX_S);
//			if (GradY_S != NULL)			std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			//if (SrcB.Data != NULL) free(SrcB.Data);
//			this->isrunning = 0;
//			return Status;
//		}
//		else
//		{
//
//
//			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
//			if (CadidateAmount > 1)
//			{
//				int ValidAmountT = 1;
//				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//				//	未旋转和缩放模板的有效边缘点的尺寸
//				int ContoursW = NM.Contours[Z].Rect.Right - NM.Contours[Z].Rect.Left + 1;
//				int ContoursH = NM.Contours[Z].Rect.Bottom - NM.Contours[Z].Rect.Top + 1;				//	未做任何旋转的模板尺寸
//				//
//				for (int Y = 1; Y < CadidateAmount; Y++)
//				{
//					if (ValidAmountT >= NumMatchesResult * pow(2, Z)) {   //pow(2, Z)
//						break;
//					}
//					//
//					bool Flag = true;
//					PointF Center1;
//					Shape_RotatedTemplate RT0 = NM.Node[Z].NSRT[Cadidate[Y].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[Y].ScaleRIndex];
//					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
//					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
//					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
//					float Angle1 = -NM.Node[Z].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
//					float Scale1 = NM.Node[Z].ScaleR[Cadidate[Y].ScaleRIndex];
//					for (int X = 0; X < ValidAmountT; X++)
//					{
//						PointF Center2;
//						Shape_RotatedTemplate RT1 = NM.Node[Z].NSRT[Cadidate[X].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[X].ScaleRIndex];
//						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
//						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
//						float Angle2 = -NM.Node[Z].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
//						float Scale2 = NM.Node[Z].ScaleR[Cadidate[X].ScaleRIndex];
//						//	计算任意两个多边形的重叠面积
//						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
//						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
//						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
//						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
//						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
//						if (OverlapArea > UnionArea * this->MaxOverlap_run)  //*pow(1.2, Z)
//						{
//							Flag = false;
//							break;
//						}
//					}
//					if (Flag == true)
//					{
//						Cadidate[ValidAmountT++] = Cadidate[Y];
//					}
//				}
//				CadidateAmount = ValidAmountT;
//			}
//
//		}
//
//	}
//
//
//
//
//
//
//	end = std::clock();
//	time3 = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000;
//	start = std::clock();
//
//
//
//
//
//	//【4】最底层匹配,确认每一个结果的具体
//	int PyramidLevelFinal = this->PyramidLevelHigh;
//	if (0)				//	this->PyramidLevelHigh != 0
//	{
//		PyramidLevelFinal = 0;
//		int Z = 0;
//		vector<int> CadidatesAngleIndex_nowlevel;
//		vector<int> CadidatesScaleIndex_nowlevel;
//		for (int K = 0; K < min(CadidateAmount, NumMatchesResult); K++){
//			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
//			float CadidatekAngle = NM.Node[this->PyramidLevelHigh].Angle[Cadidate[K].AngleIndex];
//			float CadidatekScale = NM.Node[this->PyramidLevelHigh].ScaleR[Cadidate[K].ScaleRIndex];
//			//
//			int CadidateKAngleIndex_nowlevel = 0;
//			int CadidateKScaleIndex_nowlevel = 0;
//			//
//			double subanglemin = MaxDouble;
//			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
//				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
//					CadidateKAngleIndex_nowlevel = i;
//					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
//				}
//				else {
//					break;
//				}
//			}
//			//
//			double subscalemin = MaxDouble;
//			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
//				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
//					CadidateKScaleIndex_nowlevel = i;
//					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
//				}
//				else {
//					break;
//				}
//			}
//			//
//			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
//			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
//		}
//		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
//		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
//		if (NM.Pregeneration == 0)
//		{
//			if (NSRT != NULL)
//			{
//				for (int K = 0; K < NSRT_Amount; K++)
//				{
//					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
//					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
//					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
//					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
//				}
//				std::free(NSRT);		NSRT = NULL;
//			}
//			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
//			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
//			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
//			if (NSRT_List == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)			std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)			std::free(CadidateT);
//				if (GradX_S != NULL)			std::free(GradX_S);
//				if (GradY_S != NULL)			std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//				{
//					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//					{
//						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						NM.Node[Y].Angle = NULL;
//						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						NM.Node[Y].ScaleR = NULL;
//						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						NM.Node[Y].ScaleC = NULL;
//						if (NM.Node[Y].NSRT != NULL)
//						{
//							std::free(NM.Node[Y].NSRT);
//						}
//						NM.Node[Y].NSRT = NULL;
//					}
//					//std::free(NM.Node);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
//			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
//			NSRT_Amount = 0;
//			//
//			for (int K = 0; K < CadidateAmount; K++)
//			{
//				//
//				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - (2 * this->PyramidLevelHigh), SearchAngleIndex[Z].Start);
//				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + (2 * this->PyramidLevelHigh), SearchAngleIndex[Z].End);
//				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - (2 * this->PyramidLevelHigh), SearchScaleRIndex[Z].Start);
//				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + (2 * this->PyramidLevelHigh), SearchScaleRIndex[Z].End);
//				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
//				{
//					int Index = J * NM.Node[Z].ScaleRAmount;
//					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
//					{
//						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
//						{
//							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//							NSRT_Amount++;								//	数量加1 
//						}
//					}
//				}
//			}
//			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//			if (NSRT == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)			std::free(TempScore);
//				if (Cadidate != NULL)			std::free(Cadidate);
//				if (CadidateT != NULL)			std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)			std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//				{
//					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//					{
//						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						NM.Node[Y].Angle = NULL;
//						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						NM.Node[Y].ScaleR = NULL;
//						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						NM.Node[Y].ScaleC = NULL;
//						if (NM.Node[Y].NSRT != NULL)
//						{
//							std::free(NM.Node[Y].NSRT);
//						}
//						NM.Node[Y].NSRT = NULL;
//					}
//					//std::free(NM.Node);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
//			{
//				int Index = J * NM.Node[Z].ScaleRAmount;
//				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
//				{
//					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
//					{
//						if (NM.Node[Z].ScaleR[I] > 1.0f) {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
//						}
//						else {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
//						}
//						//
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)	std::free(LocalMax);
//							if (TempScore != NULL)		std::free(TempScore);
//							if (Cadidate != NULL)		std::free(Cadidate);
//							if (CadidateT != NULL)		std::free(CadidateT);
//							if (GradX_S != NULL)		std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//							{
//								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//								{
//									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//									NM.Node[Y].Angle = NULL;
//									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//									NM.Node[Y].ScaleR = NULL;
//									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//									NM.Node[Y].ScaleC = NULL;
//									if (NM.Node[Y].NSRT != NULL)
//									{
//										std::free(NM.Node[Y].NSRT);
//									}
//									NM.Node[Y].NSRT = NULL;
//								}
//								//std::free(NM.Node);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}				//	记录相关数据
//						//
//						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
//						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
//						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
//						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
//					}
//				}
//			}
//		}
//		//zhangyuantest
//		if (this->flagMask == 0) {
//			//无搜索区域
//			TM_Edge_Sobel_Src_MT(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
//		}
//		else {
//			//有搜索区域
//			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);
//		}
//		if (Status != TM_STATUS_OK) {
//			//
//			NumMatchesResult = 0;
//			//
//			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)			std::free(TempScore);
//			if (Cadidate != NULL)			std::free(Cadidate);
//			if (CadidateT != NULL)			std::free(CadidateT);
//			if (GradX_S != NULL)			std::free(GradX_S);
//			if (GradY_S != NULL)			std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//			{
//				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//				{
//					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//					NM.Node[Y].Angle = NULL;
//					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//					NM.Node[Y].ScaleR = NULL;
//					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//					NM.Node[Y].ScaleC = NULL;
//					if (NM.Node[Y].NSRT != NULL)
//					{
//						std::free(NM.Node[Y].NSRT);
//					}
//					NM.Node[Y].NSRT = NULL;
//				}
//				//std::free(NM.Node);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			//if (SrcB.Data != NULL) free(SrcB.Data);
//			this->isrunning = 0;
//			return Status;
//		}
//		//
//		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.95f);
//		int ValidAmount = 0;
//		for (int K = 0; K < min(CadidateAmount, NumMatchesResult); K++)																//	对每一个候选点进行计算
//		{
//			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
//			int Index = Cadidate[K].AngleIndex * NM.Node[this->PyramidLevelHigh].ScaleRAmount + Cadidate[K].ScaleRIndex;
//			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
//			Shape_RotatedTemplate QR0 = NM.Node[this->PyramidLevelHigh].NSRT[Index];
//			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
//			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
//			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
//
//			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
//			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
//			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
//			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
//			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点
//			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
//			float AngleNow = NM.Node[this->PyramidLevelHigh].Angle[Cadidate[K].AngleIndex];
//			float ScaleNow = NM.Node[this->PyramidLevelHigh].ScaleR[Cadidate[K].ScaleRIndex];
//			//
//			int SubX = pow(2, this->PyramidLevelHigh);
//			int AddX = pow(2, this->PyramidLevelHigh);
//			int SubY = pow(2, this->PyramidLevelHigh);
//			int AddY = pow(2, this->PyramidLevelHigh);
//			//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
//			int RowY = Cadidate[K].Row - QR0.Top;
//			int ColumnY = Cadidate[K].Col - QR0.Left;
//			for (int j = 0; j < this->PyramidLevelHigh; j++) {
//				RowY = (RowY * 2) ;  // 映射回上一层
//				ColumnY = (ColumnY * 2);
//			}
//			int StartX = (int)(ColumnY + QR1.Left - SubX);
//			int EndX = (int)(ColumnY + QR1.Left  + AddX);
//			int StartY = (int)(RowY + QR1.Top  - SubY);
//			int	EndY = (int)(RowY + QR1.Top  + AddY);
//			//	这里可以不用使用亚像素的角度和位置坐标
//			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
//			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
//			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - (2*this->PyramidLevelHigh), SearchAngleIndex[Z].Start);
//			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + (2*this->PyramidLevelHigh), SearchAngleIndex[Z].End);
//			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - (2* this->PyramidLevelHigh), SearchScaleRIndex[Z].Start);
//			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + (2* this->PyramidLevelHigh), SearchScaleRIndex[Z].End);
//			//
//			MatchResult MR;
//			MR.AngleIndex = MR.ScaleRIndex = 0;
//			MR.Col = MR.Row = MR.Score = 0.0f;
//			//	求所有角度范围和尺度范围内的最佳得分信息
//			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
//			{
//				int Index = J * NM.Node[Z].ScaleRAmount;
//				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
//				{
//					Shape_RotatedTemplate RT;
//					if (NM.Pregeneration != 0) {
//						RT = NM.Node[Z].NSRT[Index + I];
//					}
//					else {
//						RT = NSRT[NSRT_List[Index + I]];
//					}
//					//
//					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
//					int FlagStartXX = 0, FlagStartYY = 0, FlagEndXX = 0, FlagEndYY = 0;
//					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
//					{
//						if (Y >= 0) {
//							StartYY = Y;
//							FlagStartYY = 1;
//							break;
//						}
//					}
//					for (int Y = EndY; Y >= StartY; Y--) {
//						if ((Y + RT.Height) <= PyramidS[Z].Height) {
//							EndYY = Y;
//							FlagEndYY = 1;
//							break;
//						}
//					}
//					for (int X = StartX; X <= EndX; X++) {
//						if (X >= 0) {
//							StartXX = X;
//							FlagStartXX = 1;
//							break;
//						}
//					}
//					for (int X = EndX; X >= StartX; X--) {
//						if ((X + RT.Width) <= PyramidS[Z].Width) {
//							EndXX = X;
//							FlagEndXX = 1;
//							break;
//						}
//					}
//					if ((FlagStartXX !=0) && (FlagStartYY != 0) && (FlagEndXX != 0) && (FlagEndYY != 0))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
//					{
//						//zhangyuantest:重要函数
//						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
//						//
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)	std::free(LocalMax);
//							if (TempScore != NULL)		std::free(TempScore);
//							if (Cadidate != NULL)		std::free(Cadidate);
//							if (CadidateT != NULL)		std::free(CadidateT);
//							if (GradX_S != NULL)		std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//							{
//								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//								{
//									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//									NM.Node[Y].Angle = NULL;
//									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//									NM.Node[Y].ScaleR = NULL;
//									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//									NM.Node[Y].ScaleC = NULL;
//									if (NM.Node[Y].NSRT != NULL)
//									{
//										std::free(NM.Node[Y].NSRT);
//									}
//									NM.Node[Y].NSRT = NULL;
//								}
//								//std::free(NM.Node);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}
//					}
//					else if ((FlagStartXX != 0) || (FlagStartYY != 0) || (FlagEndXX != 0) || (FlagEndYY != 0)) {
//						////特征点部分出界
//						////[1]判断哪些特征点出界
//						//Shape_RotatedTemplate RT_temp;
//						//RT_temp.Left = RT.Left;					//	旋转后有效坐标点相对于旋转原图的左上角X坐标
//						//RT_temp.Top = RT.Top;
//						//RT_temp.Width = RT.Width;
//						//RT_temp.Height = RT.Height;
//						//vector<unsigned short> posxv;
//						//vector<unsigned short> posyv;
//						//vector<float> g_posxv;
//						//vector<float> g_posyv;
//						//for (int A = 0; A < RT.PointAmount; A++) {
//						//	if (RT.PosX[A] < 0 ||
//						//		RT.PosY[A] < 0 ||
//						//		RT.PosX[A] >= PyramidS[Z].Width ||
//						//		RT.PosY[A] >= PyramidS[Z].Height
//						//		) {
//						//	}
//						//	else 
//						//	{
//						//		posxv.push_back(RT.PosX[A]);
//						//		posyv.push_back(RT.PosY[A]);
//						//		g_posxv.push_back(RT.GradientX[A]);
//						//		g_posyv.push_back(RT.GradientY[A]);
//						//	}
//						//}
//						//RT_temp.PointAmount = posxv.size();
//						//RT_temp.PosX = new unsigned short[RT_temp.PointAmount];
//						//RT_temp.PosY = new unsigned short[RT_temp.PointAmount];
//						//RT_temp.GradientX = new float[RT_temp.PointAmount];
//						//RT_temp.GradientY = new float[RT_temp.PointAmount];
//						//memcpy(RT_temp.PosX, posxv.data(), RT_temp.PointAmount * sizeof(unsigned short));
//						//memcpy(RT_temp.PosY, posyv.data(), RT_temp.PointAmount * sizeof(unsigned short));
//						//memcpy(RT_temp.GradientX, g_posxv.data(), RT_temp.PointAmount * sizeof(float));
//						//memcpy(RT_temp.GradientY, g_posyv.data(), RT_temp.PointAmount * sizeof(float));
//						////
//						//Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT_temp, J, I, 0, StartX, StartY, EndX, EndY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
//						////
//						//if (RT_temp.PosX != NULL) { std::free(RT_temp.PosX);					RT_temp.PosX = NULL; }
//						//if (RT_temp.PosY != NULL) { std::free(RT_temp.PosY);					RT_temp.PosY = NULL; }
//						//if (RT_temp.GradientX != NULL) { std::free(RT_temp.GradientX);		RT_temp.GradientX = NULL; }
//						//if (RT_temp.GradientY != NULL) { std::free(RT_temp.GradientY);		RT_temp.GradientY = NULL; }
//						////
//						//if (Status != TM_STATUS_OK) {
//						//	//
//						//	NumMatchesResult = 0;
//						//	//
//						//	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//						//	if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//						//	if (LocalMax != NULL)	std::free(LocalMax);
//						//	if (TempScore != NULL)		std::free(TempScore);
//						//	if (Cadidate != NULL)		std::free(Cadidate);
//						//	if (CadidateT != NULL)		std::free(CadidateT);
//						//	if (GradX_S != NULL)		std::free(GradX_S);
//						//	if (GradY_S != NULL)		std::free(GradY_S);
//						//	if (PyramidS != NULL)
//						//	{
//						//		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						//		std::free(PyramidS);
//						//	}
//						//	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//						//	{
//						//		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//						//		{
//						//			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						//			NM.Node[Y].Angle = NULL;
//						//			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						//			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						//			NM.Node[Y].ScaleR = NULL;
//						//			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						//			NM.Node[Y].ScaleC = NULL;
//						//			if (NM.Node[Y].NSRT != NULL)
//						//			{
//						//				std::free(NM.Node[Y].NSRT);
//						//			}
//						//			NM.Node[Y].NSRT = NULL;
//						//		}
//						//		//std::free(NM.Node);
//						//	}
//						//	if (NSRT != NULL)
//						//	{
//						//		for (int Z = 0; Z < NSRT_Amount; Z++)
//						//		{
//						//			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						//			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						//			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						//			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						//		}
//						//		std::free(NSRT);
//						//	}
//						//	if (NSRT_List != NULL)	std::free(NSRT_List);
//						//
//						//	//if (SrcB.Data != NULL) free(SrcB.Data);
//						//	this->isrunning = 0;
//						//	return Status;
//						//}
//					}
//				}
//			}
//			//if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
//			{
//				if (MR.Score>= 1e-3) {
//					float score_ = Cadidate[ValidAmount].Score;
//					Cadidate[ValidAmount] = MR;
//					Cadidate[ValidAmount].Score = score_;
//					ValidAmount++;
//				}
//			}
//		}
//		CadidateAmount = ValidAmount;
//	}
//
//
//
//
//
//
//	end = std::clock();
//	time4 = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000;
//	start = std::clock();
//
//
//
//
//
//
//	//【5】整理匹配结果（像素级别）
//	if (NumMatchesResult == 0)        NumMatchesResult = CadidateAmount;                        //        如果输入的目标数为0，则返回实际找到的目标
//	if (CadidateAmount < NumMatchesResult)        NumMatchesResult = CadidateAmount;
//	for (int Y = 0; Y < NumMatchesResult; Y++)
//	{
//		Row[Y] = Cadidate[Y].Row;                                                                                        //        输出为适当的形式
//		Column[Y] = Cadidate[Y].Col;
//		Score[Y] = Cadidate[Y].Score;
//		Angle[Y] = NM.Node[PyramidLevelFinal].Angle[Cadidate[Y].AngleIndex];
//		Scale[Y] = NM.Node[PyramidLevelFinal].ScaleR[Cadidate[Y].ScaleRIndex];
//		//
//		if (Scale[Y] < this->ScaleMin_run) {
//			Scale[Y] = this->ScaleMin_run;
//		}
//		if (Scale[Y] > this->ScaleMax_run) {
//			Scale[Y] = this->ScaleMax_run;
//		}
//	}
//
//
//
//
//
//	end = std::clock();
//	time5 = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000;
//	start = std::clock();
//
//
//
//
//	//【6】亚像素处理
//	if (this->SubPixel_run == true)		//	亚像素  this->SubPixel_run == true
//	{
//
//		if (NM.Pregeneration == 0)
//		{
//			//【预处理】
//			if (NSRT != NULL)
//			{
//				for (int K = 0; K < NSRT_Amount; K++)
//				{
//					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
//					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
//					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
//					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
//				}
//				std::free(NSRT);		NSRT = NULL;
//			}
//			if (NSRT_List != NULL) {
//				std::free(NSRT_List);
//				NSRT_List = NULL;
//			}
//			//【所有可能用到的模版索引】
//			NSRT_List = (int *)malloc(NM.Node[PyramidLevelFinal].AngleAmount * NM.Node[PyramidLevelFinal].ScaleRAmount * sizeof(int));
//			if (NSRT_List == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)		std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)		std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)		std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			memset(NSRT_List, 255, NM.Node[PyramidLevelFinal].AngleAmount * NM.Node[PyramidLevelFinal].ScaleRAmount * sizeof(int));
//			//
//			NSRT_Amount = 0;
//			for (int Y = 0; Y < NumMatchesResult; Y++)
//			{
//				int OldCol = int(Cadidate[Y].Col), OldRow = int(Cadidate[Y].Row);
//				int AngleIndex = Cadidate[Y].AngleIndex;
//				int ScaleRIndex = Cadidate[Y].ScaleRIndex;
//				//zhangyuantest
//				for (int X = -1; X <= 1; X++)
//				{
//					int AngleIndexnow = AngleIndex + X;
//					if ((AngleIndexnow < SearchAngleIndex[PyramidLevelFinal].Start) || (AngleIndexnow > SearchAngleIndex[PyramidLevelFinal].End)) {
//						continue;
//					}
//					for (int Y = -1; Y <= 1; Y++) {
//						int ScaleRIndexnow = ScaleRIndex + Y;
//						if ((ScaleRIndexnow < SearchScaleRIndex[PyramidLevelFinal].Start) || (ScaleRIndexnow > SearchScaleRIndex[PyramidLevelFinal].End)) {
//							continue;
//						}
//						else {
//							NSRT_List[AngleIndexnow * NM.Node[PyramidLevelFinal].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//							NSRT_Amount++;								//	数量加1 
//						}
//					}
//				}
//			}
//			//【所有可能用到的旋转缩放后的模版】
//			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//			if (NSRT == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)		std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)		std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)		std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//				{
//					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//					{
//						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//						NM.Node[Y].Angle = NULL;
//						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//						NM.Node[Y].ScaleR = NULL;
//						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//						NM.Node[Y].ScaleC = NULL;
//						if (NM.Node[Y].NSRT != NULL)
//						{
//							std::free(NM.Node[Y].NSRT);
//						}
//						NM.Node[Y].NSRT = NULL;
//					}
//					//std::free(NM.Node);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			for (int J = 0; J < NM.Node[PyramidLevelFinal].AngleAmount; J++)
//			{
//				int Index = J * NM.Node[PyramidLevelFinal].ScaleRAmount;
//				for (int I = 0; I < NM.Node[PyramidLevelFinal].ScaleRAmount; I++)
//				{
//					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
//					{
//						//zhangyuantest
//						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[PyramidLevelFinal], NM.Node[PyramidLevelFinal].Angle[J], NM.Node[PyramidLevelFinal].ScaleR[I], NM.Node[PyramidLevelFinal].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//
//						/*if (NM.Node[0].ScaleR[I] > 1.0f)
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//						else
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);*/
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)		std::free(LocalMax);
//							if (TempScore != NULL)			std::free(TempScore);
//							if (Cadidate != NULL)			std::free(Cadidate);
//							if (CadidateT != NULL)			std::free(CadidateT);
//							if (GradX_S != NULL)			std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//							{
//								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//								{
//									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//									NM.Node[Y].Angle = NULL;
//									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//									NM.Node[Y].ScaleR = NULL;
//									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//									NM.Node[Y].ScaleC = NULL;
//									if (NM.Node[Y].NSRT != NULL)
//									{
//										std::free(NM.Node[Y].NSRT);
//									}
//									NM.Node[Y].NSRT = NULL;
//								}
//								//std::free(NM.Node);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}
//						NM.Node[0].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
//						NM.Node[0].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
//						NM.Node[0].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
//						NM.Node[0].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
//					}
//				}
//			}
//		}
//
//		for (int Y = 0; Y < NumMatchesResult; Y++)
//		{
//			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
//
//			int ScaleRIndex = Cadidate[Y].ScaleRIndex;
//
//
//			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
//			{
//				float NewCenterX = 0, NewCenterY = 0;
//				Shape_RotatedTemplate RT;
//				if (NM.Pregeneration == 0)
//				{
//					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[PyramidLevelFinal].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
//				}
//				else
//				{
//					RT = NM.Node[PyramidLevelFinal].NSRT[Cadidate[Y].AngleIndex * NM.Node[PyramidLevelFinal].ScaleRAmount + Cadidate[Y].ScaleRIndex];
//				}
//				float Value[9];
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
//				TM_Shape_CalcPointScore(PyramidS[PyramidLevelFinal], RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
//				//
//				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
//			}
//		}
//	}
//
//
//
//
//
//
//	end = std::clock();
//	time6 = static_cast<double>(end - start) / CLOCKS_PER_SEC * 1000;
//	start = std::clock();
//
//
//
//
//	//【7】返回最终匹配结果
//
//	for (int Y = 0; Y < NumMatchesResult; Y++)
//	{
//		float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
//		float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
//		//	旋转Angle角度并缩放Scale大小后的尺寸
//		float Width = (SinValue * NM.Node[PyramidLevelFinal].Height + CosValue * NM.Node[PyramidLevelFinal].Width) * Scale[Y];
//		float Height = (SinValue * NM.Node[PyramidLevelFinal].Width + CosValue * NM.Node[PyramidLevelFinal].Height) * Scale[Y];
//		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
//		int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[PyramidLevelFinal].ScaleRAmount + Cadidate[Y].ScaleRIndex;
//		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
//		Row[Y] = Row[Y] - NM.Node[PyramidLevelFinal].NSRT[NSRT_Index].Top + 1.0*Height / 2;
//		Column[Y] = Column[Y] - NM.Node[PyramidLevelFinal].NSRT[NSRT_Index].Left + 1.0*Width / 2;
//		//
//		for (int j = 0; j < PyramidLevelFinal; j++) {
//			Row[Y] = (Row[Y] * 2) + 0.5;  // 映射回上一层
//			Column[Y] = (Column[Y] * 2) + 0.5;
//		}
//		Row[Y] += this->offsetMaskCut_y;
//		Column[Y] += this->offsetMaskCut_x;
//	}
//
//
//
//
//
//
//	
//	//释放一些内存
//	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
//	{
//		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
//		{
//			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
//			NM.Node[Y].Angle = NULL;
//			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
//			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
//			NM.Node[Y].ScaleR = NULL;
//			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
//			NM.Node[Y].ScaleC = NULL;
//			if (NM.Node[Y].NSRT != NULL)
//			{
//				std::free(NM.Node[Y].NSRT);
//			}
//			NM.Node[Y].NSRT = NULL;
//		}
//		//std::free(NM.Node);
//	}
//
//
//
//
//
//
//
//	//FreeMemory:
//	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//	if (LocalMax != NULL)		std::free(LocalMax);
//	if (TempScore != NULL)		std::free(TempScore);
//	if (Cadidate != NULL)		std::free(Cadidate);
//	if (CadidateT != NULL)		std::free(CadidateT);
//	if (GradX_S != NULL)		std::free(GradX_S);
//	if (GradY_S != NULL)		std::free(GradY_S);
//	if (PyramidS != NULL)
//	{
//		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//		std::free(PyramidS);
//	}
//	if (NSRT != NULL)
//	{
//		for (int Z = 0; Z < NSRT_Amount; Z++)
//		{
//			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//		}
//		std::free(NSRT);
//	}
//	if (NSRT_List != NULL)	std::free(NSRT_List);
//
//	//if (SrcB.Data != NULL) free(SrcB.Data);
//	this->isrunning = 0;
//	return Status;
//}









//【颗粒度版本】

int PMAlignTool::Find_Scaled_Shape_Model_granularity(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
{

	double  start, time0, time1, time2, time3, time4, time5, time6;


	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;




	//////zhangyuantest
	start = static_cast<double>(cv::getTickCount());
	__m128i outsidesrli = _mm_srli_epi16(zero, 8);


	HBitmap* Src = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat srcmat, srcmat_cut;
	if (this->flagMask == 0) {
		Src = Src1;
	}
	else {

		int heightcut = this->maskrect.height;
		int widthcut = this->maskrect.width;

		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
		//
		for (int r = 0; r < heightcut; r++) {
			uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
			uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->offsetMaskCut_x + c));
				_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
			}
			for (; c < widthcut; c++) {
				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
			}
		}

		//
		Src->Height = heightcut;
		Src->Width = widthcut;
		Src->Stride = srcmat_cut.step;
		Src->Data = srcmat_cut.data;
		//
		Mask->Height = heightcut;
		Mask->Width = widthcut;
		Mask->Stride = srcmat_cut.step;
		Mask->Data = this->ImageMaskCut.data;

	}


	//
	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_train;


	//【1】整理参数
	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MinScore_run < 0.00f) || (this->MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Greediness_run < 0.00f) || (this->Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MaxOverlap_run < 0.00f) || (this->MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMin_run < 0.1f)		this->ScaleMin_run = 0.1f;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	//
	Shape_Model NM = *(Shape_Model *)this->ModelID;
	//
	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)			NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据
	//【1203zhangyuantest】


	if (this->AngleExtent_run < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMax_run < this->ScaleMin_run) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->AngleStep_run < 0)			this->AngleStep_run = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
	if (this->AngleStep_run > 11.25f)		this->AngleStep_run = 11.25f;
	if (this->AngleExtent_run >= 360)		this->AngleExtent_run = 360;
	if (this->ScaleMin_run < 0)			this->ScaleMin_run = 0;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	if (this->ScaleMax_run < ScaleMin_run)	this->ScaleMax_run = this->ScaleMin_run;
	if (this->ScaleStep_run < 0)			this->ScaleStep_run = 0.0f;






	//【处理角度步长】
	vector<float> AngleStarts_levels(this->GranularitySize.size(), this->AngleStart_run);
	vector<float> AngleExtents_levels(this->GranularitySize.size(), this->AngleExtent_run);
	vector<float> AngleSteps_levels;
	if (this->AngleStep_run < Accurateness) {
		//角度步长需要自动计算
		this->AngleStep_run = this->AngleStep_auto;	//	转换为角度	
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		AngleSteps_levels = this->AngleSteps_auto;
		for (int Y = 0; Y < this->GranularitySize.size(); Y++) {
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levels[Y]);
		}
	}
	else {
		//角度步长不需要自动计算
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		for (int Y = 0; Y < this->GranularitySize.size(); Y++) {
			float AngleSteps_levelsY = this->AngleStep_run*this->GranularitySize[Y];
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levelsY);
			AngleSteps_levels.push_back(AngleSteps_levelsY);
		}
	}


	//【处理缩放步长】
	vector<float> ScaleMins_levels(NumLevelsOut, this->ScaleMin_run);
	vector<float> ScaleMaxs_levels(NumLevelsOut, this->ScaleMax_run);
	vector<float> ScaleSteps_levels = this->ScaleSteps_auto;
	if (this->ScaleStep_run < Accurateness) {
		//缩放步长需要自动计算
		if (abs(this->ScaleMax_run - this->ScaleMin_run) > Accurateness) {
			this->ScaleStep_run = this->ScaleStep_auto;    ///5
		}
		else {
			this->ScaleStep_run = 0;
		}
		//
		if (this->ScaleStep_run > Accurateness) {
			TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		}
		//
		ScaleSteps_levels = this->ScaleSteps_auto;
		for (int Y = 0; Y < this->GranularitySize.size(); Y++) {
			if (abs(this->ScaleMax_run - this->ScaleMin_run) < Accurateness) {
				ScaleSteps_levels[Y] = 0;
			}
			if (ScaleSteps_levels[Y] > Accurateness) {
				TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levels[Y]);
			}
		}
	}
	else {
		//缩放步长不需要自动计算
		TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		//
		for (int Y = 0; Y < this->GranularitySize.size(); Y++) {
			float ScaleSteps_levelsY = this->ScaleStep_run*this->GranularitySize[Y];
			TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levelsY);
			ScaleSteps_levels.push_back(ScaleSteps_levelsY);
		}
	}

	//zhangyuandebug
	vector<vector<float>> angleslevel_pass(NumLevelsOut);
	vector<vector<float>> scaleslevel_pass(NumLevelsOut);
	//
	for (int Y = 0; Y < this->GranularitySize.size(); Y++) {
		int AngleAmount = (int)(AngleExtents_levels[Y] / AngleSteps_levels[Y]) + 1;						//	要不要+1呢
		int ScaleRAmount = (int)((ScaleMaxs_levels[Y] - ScaleMins_levels[Y]) / ScaleSteps_levels[Y]) + 1;
		if (ScaleSteps_levels[Y] < Accurateness) {
			ScaleRAmount = 1;
		}
		//
		NM.Node[Y].AngleAmount = AngleAmount;
		NM.Node[Y].ScaleRAmount = ScaleRAmount;
		//
		NM.Node[Y].Angle = (float *)calloc(NM.Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
		NM.Node[Y].ScaleR = (float *)calloc(NM.Node[Y].ScaleRAmount, sizeof(float));
		NM.Node[Y].ScaleC = NULL;
		//
		if (NM.Node[Y].Angle == NULL || NM.Node[Y].ScaleR == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
		//
		for (int X = 0; X < AngleAmount; X++) {
			NM.Node[Y].Angle[X] = AngleStarts_levels[Y] + X * AngleSteps_levels[Y];				//	最顶层的角度，按AngleStep进行量化
			////zhangyuantest
			angleslevel_pass[Y].push_back(NM.Node[Y].Angle[X]);
		}
		for (int X = 0; X < ScaleRAmount; X++) {
			NM.Node[Y].ScaleR[X] = ScaleMins_levels[Y] + X * ScaleSteps_levels[Y];				//	最顶层的缩放值，按照ScaleRStep进行缩放
			////zhangyuantest
			scaleslevel_pass[Y].push_back(NM.Node[Y].ScaleR[X]);
		}
		//
		NM.Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(NM.Node[Y].AngleAmount * NM.Node[Y].ScaleRAmount, sizeof(Shape_RotatedTemplate));
		if (NM.Node[Y].NSRT == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
	}







	//
	int Status = TM_STATUS_OK;
	//
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//zhangyuantest
	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//
	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
	if ((PyramidS == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, this->NumLevels_run, true);
			std::free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}







	//20241204zhangyuantest
	//	最底层的角度的搜索对应的索引范围（量化）
	for (int Y = 0; Y < this->GranularitySize.size(); Y++) {
		SearchAngleIndex[Y].Start = 0;
		SearchAngleIndex[Y].End = NM.Node[Y].AngleAmount - 1;
		SearchScaleRIndex[Y].Start = 0;
		SearchScaleRIndex[Y].End = NM.Node[Y].ScaleRAmount - 1;
	}






	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【2】创建金字塔
	Status = TM_CreateGaussGranularity(*Src, PyramidS, this->GranularitySize);							//	创建源图像的金字塔数据
		//zhangyuantest
	if (this->flagMask != 0) {
		//有搜索区域
		Status = TM_CreateGaussGranularity(*Mask, PyramidSMask, this->GranularitySize);
	}
	//
	if (Status != TM_STATUS_OK) {
		//
		NumMatchesResult = 0;
		//
		if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}



	int GranularityIndexHough = 2;
	int GranularityIndexFine = 1;
	int GranularityIndexFinal = 0;

	int GranularitySizeHough = this->GranularitySize[2];
	int GranularitySizeFine = this->GranularitySize[1];
	int GranularitySizeFinal = this->GranularitySize[0];



	//【3】粗糙颗粒度匹配
	int GranularityIndexResult = GranularityIndexHough;
	//【3.1】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转和缩放的数量是确定的
		NSRT_Amount = (SearchAngleIndex[GranularityIndexHough].End - SearchAngleIndex[GranularityIndexHough].Start + 1) * (SearchScaleRIndex[GranularityIndexHough].End - SearchScaleRIndex[GranularityIndexHough].Start + 1);
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)		std::free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			this->isrunning = 0;
			return Status;
		}
		//
		for (int Y = SearchAngleIndex[GranularityIndexHough].Start, Pos = 0; Y <= SearchAngleIndex[GranularityIndexHough].End; Y++)
		{
			int Index = Y * NM.Node[GranularityIndexHough].ScaleRAmount;
			for (int X = SearchScaleRIndex[GranularityIndexHough].Start; X <= SearchScaleRIndex[GranularityIndexHough].End; X++)
			{
				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
				if (NM.Node[GranularityIndexHough].ScaleR[X] > 1.0f) {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[GranularityIndexHough], NM.Node[GranularityIndexHough].Angle[Y], NM.Node[GranularityIndexHough].ScaleR[X], NM.Node[GranularityIndexHough].ScaleR[X], true, false, NSRT[Pos]);
				}
				else {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[GranularityIndexHough], NM.Node[GranularityIndexHough].Angle[Y], NM.Node[GranularityIndexHough].ScaleR[X], NM.Node[GranularityIndexHough].ScaleR[X], true, false, NSRT[Pos]);
				}
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;

				}
				//	填充对应位置的一些辅助数据，以方便后续使用 + 
				NM.Node[GranularityIndexHough].NSRT[Index + X].Left = NSRT[Pos].Left;
				NM.Node[GranularityIndexHough].NSRT[Index + X].Top = NSRT[Pos].Top;
				NM.Node[GranularityIndexHough].NSRT[Index + X].Width = NSRT[Pos].Width;
				NM.Node[GranularityIndexHough].NSRT[Index + X].Height = NSRT[Pos].Height;
				Pos++;
			}
		}
	}
	//【3.2】数据准备，开辟顶层金字塔匹配需要的内存
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[GranularityIndexHough].Width, SrcH_T = PyramidS[GranularityIndexHough].Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	//
	for (int Y = SearchAngleIndex[GranularityIndexHough].Start, Pos = 0; Y <= SearchAngleIndex[GranularityIndexHough].End; Y++)
	{
		int Index = Y * NM.Node[GranularityIndexHough].ScaleRAmount;
		for (int X = SearchScaleRIndex[GranularityIndexHough].Start; X <= SearchScaleRIndex[GranularityIndexHough].End; X++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[GranularityIndexHough].NSRT[Index + X];
			else
				RT = NSRT[Pos++];
			//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
			//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
			if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
			if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
		}
	}
	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息
	//
	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)			std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	// 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	//zhangyuantest
	if (this->flagMask == 0) {
		//无搜索区域
		TM_Edge_Sobel_Src(PyramidS[GranularityIndexHough], GradX_S, GradY_S, NM.MinContrast);
	}
	else {
		//有搜索区域
		TM_Edge_Sobel_Src(PyramidS[GranularityIndexHough], PyramidSMask[GranularityIndexHough], GradX_S, GradY_S, NM.MinContrast);

	}
	////////////zhangyuantest
	cv::Mat GradX_Smat(PyramidS[GranularityIndexHough].Height, PyramidS[GranularityIndexHough].Width, CV_32FC1, GradX_S, PyramidS[GranularityIndexHough].Width * 4);
	cv::Mat GradY_Smat(PyramidS[GranularityIndexHough].Height, PyramidS[GranularityIndexHough].Width, CV_32FC1, GradY_S, PyramidS[GranularityIndexHough].Width * 4);
	//
	//【3.3】计算顶层金字塔所有满足要求的匹配点
	//	得分需要相应的衰减,这里使用指数衰减方式
	int LevelsNum = lowerPowerOfTwo(GranularitySizeHough);
	float NewMinScore = TM_GetMinScore(this->MinScore_run, LevelsNum, 1000, 0.95f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值
	for (int YY = SearchAngleIndex[GranularityIndexHough].Start, Pos = 0; YY <= SearchAngleIndex[GranularityIndexHough].End; YY++)
	{
		int Index = YY * NM.Node[GranularityIndexHough].ScaleRAmount;
		for (int XX = SearchScaleRIndex[GranularityIndexHough].Start; XX <= SearchScaleRIndex[GranularityIndexHough].End; XX++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[GranularityIndexHough].NSRT[Index + XX];
			else
				RT = NSRT[Pos++];
			int ValidW_T = SrcW_T - RT.Width + 1;
			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
			{
				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
				Status = TM_Shape_MatchTemplate_Greed(PyramidS[GranularityIndexHough], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
				//
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)		std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)			std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				int CadidateAmountT = 0;
				for (int Y = 0; Y < ValidH_T; Y++)
				{
					int Index = Y * ValidW_T;
					for (int X = 0; X < ValidW_T; X++)
					{
						if (TempScore[Index + X] > NewMinScore && TempScore[Index + X] == LocalMax[Index + X])
						{
							CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
							CadidateT[CadidateAmountT].AngleIndex = YY;						//	临时的角度值，大家都一样
							CadidateT[CadidateAmountT].ScaleRIndex = XX;						//	临时的缩放值，大家都一样
							CadidateT[CadidateAmountT].Col = (float)X;
							CadidateT[CadidateAmountT].Row = (float)Y;
							CadidateAmountT++;
						}
					}
				}
				if (CadidateAmountT > 0)
				{
					//	如果候选点的数量已经大于我们前面分配的最大候选点数量时，把内存适当增加
					if (CadidateAmount + CadidateAmountT > MaxCadidateAmount)
					{
						//	每一次新增的候选点数量（CadidateAmountT）不可能大于MaxValidW_T * MaxValidH_T
						MaxCadidateAmount = MaxCadidateAmount + MaxValidW_T * MaxValidH_T;
						Cadidate = (MatchResult *)realloc(Cadidate, MaxCadidateAmount * sizeof(MatchResult));
					}
					//	把本次新增的候选点加入到队列中
					memcpy(Cadidate + CadidateAmount, CadidateT, CadidateAmountT * sizeof(MatchResult));
					CadidateAmount += CadidateAmountT;
				}
			}
		}
	}
	//【3.4】整理匹配点，保留有效匹配点
	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;									//	注意赋值
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	else
	{
		int ValidAmountT = 1;							//	第一个肯定是可以的
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			bool Flag = true;
			for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
			{
				//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
				if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
				{
					if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
					{
						Flag = false;	//	找到了相同的数据了，可以退出了
						break;
					}
				}
			}
			if (Flag == true)
			{
				Cadidate[ValidAmountT++] = Cadidate[Y];
			}
		}
		CadidateAmount = ValidAmountT;
	}

	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());










	//【4】精细颗粒度匹配
	if (GranularitySizeFine < GranularitySizeHough) {
		GranularityIndexResult = GranularityIndexFine;
		//
		int scaleGranularity = (this->GranularitySize[GranularityIndexHough] / this->GranularitySize[GranularityIndexFine]);
		//
		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[GranularityIndexResult + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[GranularityIndexResult + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[GranularityIndexResult].AngleAmount; i++) {
				if (abs(NM.Node[GranularityIndexResult].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[GranularityIndexResult].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[GranularityIndexResult].ScaleRAmount; i++) {
				if (abs(NM.Node[GranularityIndexResult].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[GranularityIndexResult].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}

		//【4.1】如果没有预训练模型，分配精细颗粒度所需的旋转模版的数据
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[GranularityIndexFine].AngleAmount * NM.Node[GranularityIndexFine].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[GranularityIndexFine].AngleAmount * NM.Node[GranularityIndexFine].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			for (int K = 0; K < CadidateAmount; K++)
			{
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - scaleGranularity / 2, SearchAngleIndex[GranularityIndexFine].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + scaleGranularity / 2, SearchAngleIndex[GranularityIndexFine].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - scaleGranularity / 2, SearchScaleRIndex[GranularityIndexFine].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + scaleGranularity / 2, SearchScaleRIndex[GranularityIndexFine].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[GranularityIndexFine].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			for (int J = 0; J < NM.Node[GranularityIndexFine].AngleAmount; J++)
			{
				int Index = J * NM.Node[GranularityIndexFine].ScaleRAmount;
				for (int I = 0; I < NM.Node[GranularityIndexFine].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[GranularityIndexFine].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[GranularityIndexFine], NM.Node[GranularityIndexFine].Angle[J], NM.Node[GranularityIndexFine].ScaleR[I], NM.Node[GranularityIndexFine].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[GranularityIndexFine], NM.Node[GranularityIndexFine].Angle[J], NM.Node[GranularityIndexFine].ScaleR[I], NM.Node[GranularityIndexFine].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[GranularityIndexFine].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[GranularityIndexFine].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[GranularityIndexFine].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[GranularityIndexFine].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}
		//【4.2】
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[GranularityIndexFine], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[GranularityIndexFine], PyramidSMask[GranularityIndexFine], GradX_S, GradY_S, NM.MinContrast);
		}
		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}
		//////////zhangyuantest
		//cv::Mat GradX_Smat(PyramidS[GranularityIndexFine].Height, PyramidS[GranularityIndexFine].Width, CV_32FC1, GradX_S, PyramidS[GranularityIndexFine].Width * 4);
		//cv::Mat GradY_Smat(PyramidS[GranularityIndexFine].Height, PyramidS[GranularityIndexFine].Width, CV_32FC1, GradY_S, PyramidS[GranularityIndexFine].Width * 4);
		//【4.3】
		int LevelsNum = lowerPowerOfTwo(GranularitySizeFine);
		float NewMinScore = TM_GetMinScore(this->MinScore_run, LevelsNum, 1000, 0.95f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[GranularityIndexFine + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[GranularityIndexFine + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(Cadidate[K].AngleIndex * scaleGranularity, SearchAngleIndex[GranularityIndexFine].Start, SearchAngleIndex[GranularityIndexFine].End);
			int PosX = TM_ClampI(Cadidate[K].ScaleRIndex * scaleGranularity, SearchScaleRIndex[GranularityIndexFine].Start, SearchScaleRIndex[GranularityIndexFine].End);
			//
			Shape_RotatedTemplate QR1 = NM.Node[GranularityIndexFine].NSRT[TM_Min(PosY * NM.Node[GranularityIndexFine].ScaleRAmount + PosX, NM.Node[GranularityIndexFine].AngleAmount * NM.Node[GranularityIndexFine].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点
			//int SubX = 3, AddX = 4, SubY = 3, AddY = 4;
			float Granularityscale = 1.0*GranularitySizeHough / GranularitySizeFine;
			//
			int SubX = Granularityscale * 0.6;
			int AddX = Granularityscale * 0.6;
			int SubY = Granularityscale * 0.6;
			int AddY = Granularityscale * 0.6;
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * Granularityscale + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * Granularityscale + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * Granularityscale + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * Granularityscale + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			//
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - scaleGranularity / 2, SearchAngleIndex[GranularityIndexFine].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + scaleGranularity / 2, SearchAngleIndex[GranularityIndexFine].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - scaleGranularity / 2, SearchScaleRIndex[GranularityIndexFine].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + scaleGranularity / 2, SearchScaleRIndex[GranularityIndexFine].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[GranularityIndexFine].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[GranularityIndexFine].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[GranularityIndexFine].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[GranularityIndexFine].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						//zhangyuantest:重要函数
						Status = TM_Shape_UpdateLocalMaxInfo_noGreed_SSE(PyramidS[GranularityIndexFine], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
				//
				//float scaleFactor = pow(0.5, Z);
				//float x_0 = MR.Col / scaleFactor;
				//float y_0 = MR.Row / scaleFactor;
				//zhangyuantestout.push_back({ x_0,y_0, MR.Score });
			}
		}
		CadidateAmount = ValidAmount;
		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		else
		{
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
						{
							Flag = false;	//	找到了相同的数据了，可以退出了
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmountT++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmountT;
		}

	}
	else {

	}






	//【5】按照重叠程度进行一次非极大值抑制
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	未旋转和缩放模板的有效边缘点的尺寸
		int ContoursW = NM.Contours[GranularityIndexFine].Rect.Right - NM.Contours[GranularityIndexFine].Rect.Left + 1;
		int ContoursH = NM.Contours[GranularityIndexFine].Rect.Bottom - NM.Contours[GranularityIndexFine].Rect.Top + 1;				//	未做任何旋转的模板尺寸
		//
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			//
			if (ValidAmountT >= NumMatchesResult) {
				break;
			}
			//
			bool Flag = true;
			PointF Center1;
			Shape_RotatedTemplate RT0 = NM.Node[GranularityIndexFine].NSRT[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexFine].ScaleRAmount + Cadidate[Y].ScaleRIndex];
			//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			float Angle1 = -NM.Node[GranularityIndexFine].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			float Scale1 = NM.Node[GranularityIndexFine].ScaleR[Cadidate[Y].ScaleRIndex];
			for (int X = 0; X < ValidAmountT; X++)
			{
				PointF Center2;
				Shape_RotatedTemplate RT1 = NM.Node[GranularityIndexFine].NSRT[Cadidate[X].AngleIndex * NM.Node[GranularityIndexFine].ScaleRAmount + Cadidate[X].ScaleRIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				float Angle2 = -NM.Node[GranularityIndexFine].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				float Scale2 = NM.Node[GranularityIndexFine].ScaleR[Cadidate[X].ScaleRIndex];
				//	计算任意两个多边形的重叠面积
				//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
				//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
				//
				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
				if (OverlapArea > UnionArea * this->MaxOverlap_run)
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				Cadidate[ValidAmountT++] = Cadidate[Y];
			}
		}
		CadidateAmount = ValidAmountT;
	}





	//【5】原始图像匹配
	if (GranularitySizeFinal < GranularitySizeFine) {
		GranularityIndexResult = GranularityIndexFinal;
		//
		int scaleGranularity = (this->GranularitySize[GranularityIndexFine] / this->GranularitySize[GranularityIndexFinal]);
		//
		//
		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[GranularityIndexResult + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[GranularityIndexResult + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[GranularityIndexResult].AngleAmount; i++) {
				if (abs(NM.Node[GranularityIndexResult].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[GranularityIndexResult].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[GranularityIndexResult].ScaleRAmount; i++) {
				if (abs(NM.Node[GranularityIndexResult].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[GranularityIndexResult].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}

		//【4.1】如果没有预训练模型，分配颗粒度1所需的旋转模版的数据
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[GranularityIndexFinal].AngleAmount * NM.Node[GranularityIndexFinal].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[GranularityIndexFinal].AngleAmount * NM.Node[GranularityIndexFinal].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			for (int K = 0; K < CadidateAmount; K++)
			{
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - scaleGranularity / 2, SearchAngleIndex[GranularityIndexFinal].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + scaleGranularity / 2, SearchAngleIndex[GranularityIndexFinal].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - scaleGranularity / 2, SearchScaleRIndex[GranularityIndexFinal].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + scaleGranularity / 2, SearchScaleRIndex[GranularityIndexFinal].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[GranularityIndexFinal].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			for (int J = 0; J < NM.Node[GranularityIndexFinal].AngleAmount; J++)
			{
				int Index = J * NM.Node[GranularityIndexFinal].ScaleRAmount;
				for (int I = 0; I < NM.Node[GranularityIndexFinal].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[GranularityIndexFinal].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[GranularityIndexFinal], NM.Node[GranularityIndexFinal].Angle[J], NM.Node[GranularityIndexFinal].ScaleR[I], NM.Node[GranularityIndexFinal].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[GranularityIndexFinal], NM.Node[GranularityIndexFinal].Angle[J], NM.Node[GranularityIndexFinal].ScaleR[I], NM.Node[GranularityIndexFinal].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[GranularityIndexFinal].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[GranularityIndexFinal].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[GranularityIndexFinal].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[GranularityIndexFinal].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}
		//【4.2】
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[GranularityIndexFinal], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[GranularityIndexFinal], PyramidSMask[GranularityIndexFinal], GradX_S, GradY_S, NM.MinContrast);
		}
		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}
		//////////zhangyuantest
		//cv::Mat GradX_Smat(PyramidS[GranularityIndexFinal].Height, PyramidS[GranularityIndexFinal].Width, CV_32FC1, GradX_S, PyramidS[GranularityIndexFinal].Width * 4);
		//cv::Mat GradY_Smat(PyramidS[GranularityIndexFinal].Height, PyramidS[GranularityIndexFinal].Width, CV_32FC1, GradY_S, PyramidS[GranularityIndexFinal].Width * 4);
		//【4.3】
		int LevelsNum = lowerPowerOfTwo(GranularitySizeFinal);
		float NewMinScore = this->MinScore_run;
		int ValidAmount = 0;
		//
		//
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[GranularityIndexFinal + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[GranularityIndexFinal + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(Cadidate[K].AngleIndex * scaleGranularity, SearchAngleIndex[GranularityIndexFinal].Start, SearchAngleIndex[GranularityIndexFinal].End);
			int PosX = TM_ClampI(Cadidate[K].ScaleRIndex * scaleGranularity, SearchScaleRIndex[GranularityIndexFinal].Start, SearchScaleRIndex[GranularityIndexFinal].End);
			//
			Shape_RotatedTemplate QR1 = NM.Node[GranularityIndexFinal].NSRT[TM_Min(PosY * NM.Node[GranularityIndexFinal].ScaleRAmount + PosX, NM.Node[GranularityIndexFinal].AngleAmount * NM.Node[GranularityIndexFinal].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点
			//int SubX = 3, AddX = 4, SubY = 3, AddY = 4;
			float Granularityscale = 1.0*GranularitySizeFine / GranularitySizeFinal;
			//
			int SubX = Granularityscale * 0.6;
			int AddX = Granularityscale * 0.6;
			int SubY = Granularityscale * 0.6;
			int AddY = Granularityscale * 0.6;
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * Granularityscale + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * Granularityscale + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * Granularityscale + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * Granularityscale + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			//
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - scaleGranularity / 2, SearchAngleIndex[GranularityIndexFinal].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + scaleGranularity / 2, SearchAngleIndex[GranularityIndexFinal].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - scaleGranularity / 2, SearchScaleRIndex[GranularityIndexFinal].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + scaleGranularity / 2, SearchScaleRIndex[GranularityIndexFinal].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[GranularityIndexFinal].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[GranularityIndexFinal].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[GranularityIndexFinal].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[GranularityIndexFinal].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						//zhangyuantest:重要函数
						Status = TM_Shape_UpdateLocalMaxInfo_noGreed_SSE(PyramidS[GranularityIndexFinal], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
				//
				//float scaleFactor = pow(0.5, Z);
				//float x_0 = MR.Col / scaleFactor;
				//float y_0 = MR.Row / scaleFactor;
				//zhangyuantestout.push_back({ x_0,y_0, MR.Score });
			}
		}
		CadidateAmount = ValidAmount;
		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		else
		{
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
						{
							Flag = false;	//	找到了相同的数据了，可以退出了
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmountT++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmountT;
		}

	}
	else {

	}








	//【5】整理匹配结果（像素级别）
	//
	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;
	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[GranularityIndexResult].Angle[Cadidate[Y].AngleIndex];
		Scale[Y] = NM.Node[GranularityIndexResult].ScaleR[Cadidate[Y].ScaleRIndex];
		//
		if (Scale[Y] < this->ScaleMin_run) {
			Scale[Y] = this->ScaleMin_run;
		}
		if (Scale[Y] > this->ScaleMax_run) {
			Scale[Y] = this->ScaleMax_run;
		}
	}





	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【6】亚像素处理
	if (this->SubPixel_run == true)		//	亚像素  this->SubPixel_run == true
	{

		if (NM.Pregeneration == 0)
		{
			//【预处理】
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) {
				std::free(NSRT_List);
				NSRT_List = NULL;
			}
			//【所有可能用到的模版索引】
			NSRT_List = (int *)malloc(NM.Node[GranularityIndexResult].AngleAmount * NM.Node[GranularityIndexResult].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			memset(NSRT_List, 255, NM.Node[GranularityIndexResult].AngleAmount * NM.Node[GranularityIndexResult].ScaleRAmount * sizeof(int));
			//
			NSRT_Amount = 0;
			for (int Y = 0; Y < NumMatchesResult; Y++)
			{
				int OldCol = int(Cadidate[Y].Col), OldRow = int(Cadidate[Y].Row);
				int AngleIndex = Cadidate[Y].AngleIndex;
				int ScaleRIndex = Cadidate[Y].ScaleRIndex;
				//zhangyuantest
				for (int X = -1; X <= 1; X++)
				{
					int AngleIndexnow = AngleIndex + X;
					if ((AngleIndexnow < SearchAngleIndex[GranularityIndexResult].Start) || (AngleIndexnow > SearchAngleIndex[GranularityIndexResult].End)) {
						continue;
					}
					for (int Y = -1; Y <= 1; Y++) {
						int ScaleRIndexnow = ScaleRIndex + Y;
						if ((ScaleRIndexnow < SearchScaleRIndex[GranularityIndexResult].Start) || (ScaleRIndexnow > SearchScaleRIndex[GranularityIndexResult].End)) {
							continue;
						}
						else {
							NSRT_List[AngleIndexnow * NM.Node[GranularityIndexResult].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			//【所有可能用到的旋转缩放后的模版】
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			for (int J = 0; J < NM.Node[GranularityIndexResult].AngleAmount; J++)
			{
				int Index = J * NM.Node[GranularityIndexResult].ScaleRAmount;
				for (int I = 0; I < NM.Node[GranularityIndexResult].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						//zhangyuantest
						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[GranularityIndexResult], NM.Node[GranularityIndexResult].Angle[J], NM.Node[GranularityIndexResult].ScaleR[I], NM.Node[GranularityIndexResult].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
							if (LocalMax != NULL)		std::free(LocalMax);
							if (TempScore != NULL)			std::free(TempScore);
							if (Cadidate != NULL)			std::free(Cadidate);
							if (CadidateT != NULL)			std::free(CadidateT);
							if (GradX_S != NULL)			std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
						NM.Node[GranularityIndexResult].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[GranularityIndexResult].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[GranularityIndexResult].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[GranularityIndexResult].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}

		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
			if ((AngleIndex - 1 >= SearchAngleIndex[GranularityIndexResult].Start) && (AngleIndex + 1 <= SearchAngleIndex[GranularityIndexResult].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NSRT[NSRT_List[(AngleIndex - 1) * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NSRT[NSRT_List[(AngleIndex - 0) * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NSRT[NSRT_List[(AngleIndex + 1) * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NM.Node[GranularityIndexResult].NSRT[(AngleIndex - 1) * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NM.Node[GranularityIndexResult].NSRT[(AngleIndex - 0) * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NM.Node[GranularityIndexResult].NSRT[(AngleIndex + 1) * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				///[zhangyuantest]
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) > 1e-3)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							Angle[Y] = NM.Node[GranularityIndexResult].Angle[AngleIndex - 1];
						else
							Angle[Y] = NM.Node[GranularityIndexResult].Angle[AngleIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[GranularityIndexResult].Angle[AngleIndex - 1], NM.Node[GranularityIndexResult].Angle[AngleIndex - 0], NM.Node[GranularityIndexResult].Angle[AngleIndex + 1], Value0, Value1, Value2, Angle[Y]);
					}
				}
			}
			int ScaleRIndex = Cadidate[Y].ScaleRIndex;
			if ((ScaleRIndex - 1 >= SearchScaleRIndex[GranularityIndexResult].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[GranularityIndexResult].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex - 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex + 0]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex + 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NM.Node[GranularityIndexResult].NSRT[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex - 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NM.Node[GranularityIndexResult].NSRT[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex + 0], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], NM.Node[GranularityIndexResult].NSRT[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex + 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				///[zhangyuantest]
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) > 1e-3)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10) {
							Scale[Y] = NM.Node[GranularityIndexResult].ScaleR[ScaleRIndex - 1];
						}
						else {
							Scale[Y] = NM.Node[GranularityIndexResult].ScaleR[ScaleRIndex + 1];
						}
					}
					else
					{
						TM_SubPixel1D(NM.Node[GranularityIndexResult].ScaleR[ScaleRIndex - 1], NM.Node[GranularityIndexResult].ScaleR[ScaleRIndex - 0], NM.Node[GranularityIndexResult].ScaleR[ScaleRIndex + 1], Value0, Value1, Value2, Scale[Y]);
					}
				}
			}

			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
				}
				else
				{
					RT = NM.Node[GranularityIndexResult].NSRT[Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex];
				}
				float Value[9];
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
				TM_Shape_CalcPointScore(PyramidS[GranularityIndexResult], RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
				//
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}










	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【7】返回最终匹配结果

	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
		float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
		//	旋转Angle角度并缩放Scale大小后的尺寸
		float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
		float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
		//float Width = NM.Width* Scale[Y];
		//float Height =  NM.Height * Scale[Y];
		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[GranularityIndexResult].ScaleRAmount + Cadidate[Y].ScaleRIndex;
		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		Row[Y] = Row[Y] - NM.Node[GranularityIndexResult].NSRT[NSRT_Index].Top + (int)(Height) / 2;
		Column[Y] = Column[Y] - NM.Node[GranularityIndexResult].NSRT[NSRT_Index].Left + (int)(Width) / 2;

	}


	for (int Y = 0; Y < NumMatchesResult; Y++) {
		Row[Y] += this->offsetMaskCut_y;
		Column[Y] += this->offsetMaskCut_x;
		//
		Angle[Y] = DEG2RAD(Angle[Y]);
	}




	//释放一些内存
	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
	{
		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
		{
			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
			NM.Node[Y].Angle = NULL;
			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
			NM.Node[Y].ScaleR = NULL;
			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
			NM.Node[Y].ScaleC = NULL;
			if (NM.Node[Y].NSRT != NULL)
			{
				std::free(NM.Node[Y].NSRT);
			}
			NM.Node[Y].NSRT = NULL;
		}
		//std::free(NM.Node);
	}



	time6 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;




	//FreeMemory:
	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
	if (LocalMax != NULL)		std::free(LocalMax);
	if (TempScore != NULL)		std::free(TempScore);
	if (Cadidate != NULL)		std::free(Cadidate);
	if (CadidateT != NULL)		std::free(CadidateT);
	if (GradX_S != NULL)		std::free(GradX_S);
	if (GradY_S != NULL)		std::free(GradY_S);
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		std::free(PyramidS);
	}
	//
	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
	{
		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
		{
			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
			NM.Node[Y].Angle = NULL;
			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
			NM.Node[Y].ScaleR = NULL;
			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
			NM.Node[Y].ScaleC = NULL;
			if (NM.Node[Y].NSRT != NULL)
			{
				std::free(NM.Node[Y].NSRT);
			}
			NM.Node[Y].NSRT = NULL;
		}
		//std::free(NM.Node);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		std::free(NSRT);
	}
	if (NSRT_List != NULL)	std::free(NSRT_List);

	//if (SrcB.Data != NULL) free(SrcB.Data);
	this->isrunning = 0;
	return Status;
}



