#include"ImageEnhancementMETHole.h"


///////////////////////////////////////////////////////////////////////////////////////【数学运算】
/// <summary>
inline unsigned char IM_ClampToByte(int Value)
{
	if (Value < 0)
		return 0;
	else if (Value > 255)
		return 255;
	else
		return (unsigned char)Value;
	//return ((Value | ((signed int)(255 - Value) >> 31)) & ~((signed int)Value >> 31));
}

/// <summary>
///	将整形的Value值限定在Min和Max内,可取Min或者Max的值。
/// <summary>
inline int IM_ClampI(int Value, int Min, int Max)
{
	if (Value < Min)
		return Min;
	else if (Value > Max)
		return Max;
	else
		return Value;
}

//	将大于0的浮点数四舍五入然后限幅至字节范围内。
inline unsigned char IM_ClampFHtoByte(float Value)
{
	int V = (int)(Value + 0.5f);
	if (V > 255)
		return 255;
	else if (V <0)
		return 0;
	else
		return (unsigned char)V;
}


//	浮点数左右镜像填充数据
void ImageEnhancementMETHole::IM_FillLeftAndRight_MirrorF_PureC(float* Array, int Length, int Radius)
{
	for (int X = 0; X < Radius; X++)
	{
		Array[X] = Array[Radius + Radius - X];
		Array[Radius + Length + X] = Array[Radius + Length - X - 2];
	}
}

//	三通道的浮点数据左右镜像填充
void ImageEnhancementMETHole::IM_FillLeftAndRight_BGR_MirrorF_PureC(float* Array, int Length, int Radius)
{
	for (int X = 0; X < Radius; X++)
	{
		int Index1 = (Radius + Radius - X) * 3;
		int Index2 = X * 3;
		Array[Index2] = Array[Index1];
		Array[Index2 + 1] = Array[Index1 + 1];
		Array[Index2 + 2] = Array[Index1 + 2];
		Index1 = (Radius + Length - X - 2) * 3;
		Index2 = (Radius + Length + X) * 3;
		Array[Index2] = Array[Index1];
		Array[Index2 + 1] = Array[Index1 + 1];
		Array[Index2 + 2] = Array[Index1 + 2];

	}
}
//	浮点数的数组的累加
float ImageEnhancementMETHole::IM_SumofArrayF_PureC(float* Array, int Length)
{
	float Sum = 0;
	for (int X = 0; X < Length; X++)
	{
		Sum += Array[X];
	}
	return Sum;
}



//	三通道浮点数的累加
BGR_F ImageEnhancementMETHole::IM_SumofArray_BGR_PureC(BGR_F* Array, int Length)
{
	BGR_F Sum;
	Sum.Blue = Sum.Green = Sum.Red = 0;
	for (int X = 0; X < Length; X++)
	{
		Sum.Blue += Array[X].Blue;
		Sum.Green += Array[X].Green;
		Sum.Red += Array[X].Red;
	}
	return Sum;
}

///////////////////////////////////////////////////////////////////////////////////// 【图像加减】

//	Dest = Src1 - Src2;
int ImageEnhancementMETHole::IM_SubtractImage_PureC(unsigned char* Src1, unsigned char* Src2, unsigned char* Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))						return IM_STATUS_NOTSUPPORTED;
	if ((Src1 == NULL) || (Src1 == NULL) || (Dest == NULL))		return IM_STATUS_NULLREFRENCE;

	for (int Y = 0; Y < Height * Stride; Y++)
	{
		Dest[Y] = IM_ClampToByte(Src1[Y] - Src2[Y]);
	}
	return IM_STATUS_OK;
}

//	Dest = Src1 + Src2;
int ImageEnhancementMETHole::IM_AddImage_PureC(unsigned char* Src1, unsigned char* Src2, unsigned char* Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Width <= 0) || (Height <= 0))								return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))							return IM_STATUS_NOTSUPPORTED;
	if ((Src1 == NULL) || (Src1 == NULL) || (Dest == NULL))			return IM_STATUS_NULLREFRENCE;

	for (int Y = 0; Y < Height * Stride; Y++)
	{
		Dest[Y] = IM_ClampToByte(Src1[Y] + Src2[Y]);
	}
	return IM_STATUS_OK;
}

////////////////////////////////////////////////////////////////////////////////////// 【图像反色】

int ImageEnhancementMETHole::IM_Invert_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if (Src == NULL)								return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))				return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))			return IM_STATUS_NOTSUPPORTED;

	for (int X = 0; X < Height * Stride; X++)
	{
		Dest[X] = Src[X] ^ 0xFF;
	}

	return IM_STATUS_OK;
}


///////////////////////////////////////////////////////////////////////////////////////【导向滤波】

/// 浮点数据的均值模糊,半径为整数
int ImageEnhancementMETHole::IM_BoxBlurI_PureC_F(float* Src, float* Dest, int Width, int Height, int Stride, int Radius)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))					return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))		return IM_STATUS_INVALIDPARAMETER;
	if (Radius < 1)											return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))					return IM_STATUS_NOTSUPPORTED;
	int Status = IM_STATUS_OK;

	//	由于镜像的需求，要求半径不能大于宽度或高度-1的数据
	Radius = IM_Min(IM_Min(Radius, Width - 1), Height - 1);

	int SampleAmount = (2 * Radius + 1) * (2 * Radius + 1);
	float Inv = 1.0 / SampleAmount;

	//	保存列方向上以当前像素为中心，半径为Radius的范围内（2*Radius+1个像素）的总和
	float* ColValue = (float*)malloc((Width + Radius + Radius) * Channel * sizeof(float));
	//	以镜像的方式保存的列方向上边缘及中间部分的行坐标方向的偏移
	int* ColOffset = (int*)malloc((Height + Radius + Radius) * sizeof(int));

	if ((ColValue == NULL) || (ColOffset == NULL))
	{
		Status = IM_STATUS_OUTOFMEMORY;
		goto FreeMemory;
	}

	for (int Y = 0; Y < Height + Radius + Radius; Y++)
		ColOffset[Y] = IM_GetMirrorPos(Height, Y - Radius);

	for (int Y = 0; Y < Height; Y++)
	{
		float* LinePD = Dest + Y * Stride;
		//	对于第一行像素，做特殊处理
		if (Y == 0)
		{
			//	先把列方向累加和每个元素置零
			memset(ColValue + Radius * Channel, 0, Width * Channel * sizeof(float));
			for (int Z = -Radius; Z <= Radius; Z++)
			{
				float* LinePS = Src + ColOffset[Z + Radius] * Stride;
				//	沿着宽度方向计算累加和
				for (int X = 0; X < Width * Channel; X++)
				{
					ColValue[X + Radius * Channel] += LinePS[X];											//	更新列数据
				}
			}
		}
		else
		{
			//	即将减去的那一行的首地址	
			float* RowMoveOut = Src + ColOffset[Y - 1] * Stride;
			//	即将加上的那一行的首地址
			float* RowMoveIn = Src + ColOffset[Y + Radius + Radius] * Stride;
			//	对于不是第一行的元素，只要再上一行的基础上减去移出的那一行的值在加上即将移入的哪一行的值即可，而不需要再次重新计算
			for (int X = 0; X < Width * Channel; X++)
			{
				ColValue[X + Radius * Channel] -= RowMoveOut[X] - RowMoveIn[X];											//	更新列数据
			}
		}
		//	单通道和3通道得我用了两种方式来处理，注意其区别
		if (Channel == 1)
		{
			//	上面的计算中没有考虑左侧及右侧那些超出图像边缘部分的累加值，这里业已镜像的方式填充他们
			IM_FillLeftAndRight_MirrorF_PureC(ColValue, Width, Radius);
			//	对于每行的第一个像素，做直接处理，即计算以当前像素为中心，水平方向半径为Radius的范围内2*Radius+1个列方向的累加和的总和
			//	这个总和就是以当前像素为中心，以Radius为半径的矩形范围内所有像素的总和
			float Sum = IM_SumofArrayF_PureC(ColValue, Radius * 2 + 1);
			//	总和除以像素的总个数
			LinePD[0] = Sum * Inv;												//	处理第一个像素
			//	处理剩下的像素
			for (int X = 1; X < Width; X++)
			{
				Sum = Sum - ColValue[X - 1] + ColValue[X + Radius + Radius];
				LinePD[X] = Sum * Inv;
			}
		}
		else if (Channel == 3)
		{
			IM_FillLeftAndRight_BGR_MirrorF_PureC(ColValue, Width, Radius);
			BGR_F Sum = IM_SumofArray_BGR_PureC((BGR_F*)ColValue, Radius * 2);			//	这句这里没有加最后一列的值
			for (int X = 0; X < Width; X++)
			{
				Sum.Blue += ColValue[(X + Radius + Radius) * 3 + 0];					//	要先加上后面一个未添加上得
				Sum.Green += ColValue[(X + Radius + Radius) * 3 + 1];
				Sum.Red += ColValue[(X + Radius + Radius) * 3 + 2];
				LinePD[0] = Sum.Blue * Inv;
				LinePD[1] = Sum.Green * Inv;
				LinePD[2] = Sum.Red * Inv;
				Sum.Blue -= ColValue[X * 3 + 0];										//	然后去掉即将要离开得那一个像素
				Sum.Green -= ColValue[X * 3 + 1];
				Sum.Red -= ColValue[X * 3 + 2];
				LinePD += 3;
			}
		}
	}
FreeMemory:
	if (ColValue != NULL)	free(ColValue);
	if (ColOffset != NULL)	free(ColOffset);
	return Status;
}





/// 浮点数据的均值模糊,半径为浮点数，O(1)算法，耗时和半径参数无关。
int ImageEnhancementMETHole::IM_BoxBlurF_PureC_F(float* Src, float* Dest, int Width, int Height, int Stride, float Radius)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))			return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))						return IM_STATUS_NOTSUPPORTED;

	int IntR = (int)Radius;											//	在Radius>0时，(int)操作向下取整

	if ((fabsf(IntR - Radius) < 0.01f))								//	这里只是为了提速用，在半径很接近某个整数时，直接用该整数半径的模糊
	{
		return IM_BoxBlurI_PureC_F(Src, Dest, Width, Height, Stride, IntR);
	}
	else if ((fabsf(IntR - Radius) > 0.99f))
	{
		return IM_BoxBlurI_PureC_F(Src, Dest, Width, Height, Stride, IntR + 1);
	}
	//	否则用向上取整和向下取整两个整形数值的模糊结果做线性插值
	else
	{
		int Status = IM_STATUS_OK;
		//	注意靠谁约近， 则插值的权重要越大。
		float PartXX = Radius - IntR, InvertXX = 1.0f - PartXX;
		float* Temp = (float*)malloc(Height * Stride * sizeof(float));		//	进行线性插值的临时内存数据
		if (Temp == NULL)
		{
			return IM_STATUS_OUTOFMEMORY;
		}
		Status = IM_BoxBlurI_PureC_F(Src, Temp, Width, Height, Stride, IntR);
		if (Status != IM_STATUS_OK)
		{
			free(Temp);
			return Status;
		}
		Status = IM_BoxBlurI_PureC_F(Src, Dest, Width, Height, Stride, IntR + 1);
		if (Status != IM_STATUS_OK)
		{
			free(Temp);
			return Status;
		}
		for (int Y = 0; Y < Height * Stride; Y++)		//	直接对每个元素写，会给系统更好的SIMD优化的机会
		{
			Dest[Y] = Dest[Y] * PartXX + Temp[Y] * InvertXX;
		}
		free(Temp);
	}
	return IM_STATUS_OK;
}





/// 将图像缩小到（最近邻插值）指定大小后，并将数据直接转换为浮点数，这样做可以避免导向时分配临时的浮点数组，节省内存。
int ImageEnhancementMETHole::IM_NearestNeighborZoomOut8U2F(unsigned char* Src, float* Dest, int SrcW, int SrcH, int DstW, int DstH, int StrideS)
{
	int Channel = StrideS / SrcW;
	if ((Src == NULL) || (Dest == NULL))								return IM_STATUS_NULLREFRENCE;
	if ((SrcW <= 0) || (SrcH <= 0) || (DstW <= 0) || (DstH <= 0))		return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))								return IM_STATUS_NOTSUPPORTED;

	int* LinearRowPt = (int*)malloc(DstW * sizeof(int));
	if (LinearRowPt == NULL) return IM_STATUS_OUTOFMEMORY;

	for (int X = 0; X < DstW; X++) 	LinearRowPt[X] = (X * SrcW / DstW) * Channel;

	for (int Y = 0; Y < DstH; Y++)
	{
		int PosY = Y * SrcH / DstH;
		unsigned char* LinePS = Src + PosY * StrideS;
		float* LinePD = Dest + Y * DstW * Channel;
		if (Channel == 1)
		{
			for (int X = 0; X < DstW; X++)
			{
				LinePD[X] = LinePS[LinearRowPt[X]];
			}
		}
		else if (Channel == 3)
		{
			for (int X = 0; X < DstW; X++)
			{
				int PosX = LinearRowPt[X];
				LinePD[0] = LinePS[PosX + 0];
				LinePD[1] = LinePS[PosX + 1];
				LinePD[2] = LinePS[PosX + 2];
				LinePD += 3;
			}
		}
	}
	free(LinearRowPt);
	return IM_STATUS_OK;
}




/// 依据下采样的计算结果MeanA、MeanB以及导向图，同时进行了MeanA和MeanB的放大，共享一些中间的数据，加快速度上采样（放大）输出最后的导向滤波结果。
int ImageEnhancementMETHole::IM_GF_BilinearZoomInAndCombineF8U_PureC(unsigned char* Guide, float* MeanA, float* MeanB, unsigned char* Dest, int SmallW, int SmallH, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	int Status = IM_STATUS_OK;
	//	为了加快算法的速度，我们是先对数据进行水平方向的放大（水平线性处理）并保存到临时数据里，然后在对这个临时数据进行垂直方向的放大（垂直线性处理），
	//	这个主要是考虑到要放大的数据是浮点数据，是有一定精度的，如果是整形的放大，则不易这样操作，因为会损失很多中间数据。
	float* TempA = (float*)malloc(SmallH * Width * Channel * sizeof(float));
	float* TempB = (float*)malloc(SmallH * Width * Channel * sizeof(float));			//	尝试把他们写到一个内存里，减少Cache Miss但是似乎没有效果
	if ((TempA == NULL) || (TempB == NULL))
	{
		Status = IM_STATUS_OUTOFMEMORY;
		goto FreeMemory;
	}

	//	水平方向的线性放大处理
	for (int Y = 0; Y < SmallH; Y++)
	{
		float PosX = 0;
		float AddX = (SmallW - 1.0f) / Width;
		float* LinePDA = TempA + Y * Width * Channel;
		float* LinePDB = TempB + Y * Width * Channel;
		float* LinePA = MeanA + Y * SmallW * Channel;
		float* LinePB = MeanB + Y * SmallW * Channel;
		if (Channel == 1)
		{
			for (int X = 0; X < Width; X++)
			{
				int XX = (int)PosX;
				float PartXX = PosX - XX;
				float InvertXX = 1 - PartXX;
				float* PtLeftA = LinePA + XX;
				float* PtLeftB = LinePB + XX;
				LinePDA[X] = PtLeftA[0] * InvertXX + PtLeftA[1] * PartXX;
				LinePDB[X] = PtLeftB[0] * InvertXX + PtLeftB[1] * PartXX;
				PosX += AddX;
			}
		}
		else if (Channel == 3)
		{
			for (int X = 0; X < Width; X++, LinePDA += 3, LinePDB += 3)
			{
				int XX = (int)PosX;
				float PartXX = PosX - XX;
				float InvertXX = 1 - PartXX;
				float* PtLeftA = LinePA + XX * 3;
				float* PtLeftB = LinePB + XX * 3;
				LinePDA[0] = PtLeftA[0] * InvertXX + PtLeftA[3 + 0] * PartXX;
				LinePDA[1] = PtLeftA[1] * InvertXX + PtLeftA[3 + 1] * PartXX;
				LinePDA[2] = PtLeftA[2] * InvertXX + PtLeftA[3 + 2] * PartXX;
				LinePDB[0] = PtLeftB[0] * InvertXX + PtLeftB[3 + 0] * PartXX;
				LinePDB[1] = PtLeftB[1] * InvertXX + PtLeftB[3 + 1] * PartXX;
				LinePDB[2] = PtLeftB[2] * InvertXX + PtLeftB[3 + 2] * PartXX;
				PosX += AddX;
			}
		}
	}

	//	垂直方向的线性放大处理，同时把一些要处理的数据直接处理，而不用再用中间内存保存。
	for (int Y = 0; Y < Height; Y++)
	{
		float PosY = Y * (SmallH - 1.0f) / Height;
		int YY = (int)PosY;
		float PartYY = PosY - YY;
		float InvertYY = 1 - PartYY;
		unsigned char* LinePS = Guide + Y * Stride;
		unsigned char* LinePD = Dest + Y * Stride;
		float* PtTopA = TempA + YY * Width * Channel;
		float* PtBottomA = PtTopA + Width * Channel;
		float* PtTopB = TempB + YY * Width * Channel;
		float* PtBottomB = PtTopB + Width * Channel;
		for (int X = 0; X < Width * Channel; X++)
		{
			float ValueA = PtTopA[X] * InvertYY + PtBottomA[X] * PartYY;
			float ValueB = PtTopB[X] * InvertYY + PtBottomB[X] * PartYY;
			LinePD[X] = IM_ClampFHtoByte(ValueA * LinePS[X] + ValueB);
		}
	}
FreeMemory:
	if (TempA != NULL)	free(TempA);
	if (TempB != NULL)	free(TempB);
	return Status;
}






/// 字节版本的快速引导滤波去噪算法，支持In-Place操作。
int ImageEnhancementMETHole::IM_GuidedFilter_PureC(unsigned char* Src, unsigned char* Guide, unsigned char* Dest, int Width, int Height, int Stride, int Radius, int Ratio, float eps)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))			return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3) && (Channel != 4))		return IM_STATUS_NOTSUPPORTED;
	if ((Ratio < 10) || (Ratio > 100))							return IM_STATUS_INVALIDPARAMETER;
	if (Radius < 4)	Radius = 4;

	float RatioF = Ratio * 0.01f;							//	下取样的比例,这个系数决定了最终的速度
	int SmallW = (int)(Width * RatioF + 0.5f);
	int SmallH = (int)(Height * RatioF + 0.5f);
	eps = eps * eps;
	if ((SmallW <= 5) || (SmallH < 5))
	{
		SmallW = Width;			SmallH = Height;	RatioF = 1;
	}
	Radius = IM_ClampI(Radius, 1, IM_Min(Width, Height));

	//	r' = r / s
	float RadiusF = Radius * RatioF;
	float* SmallS, *SmallG, *MeanG, *MeanS, *MeanSG, *MeanGG, *MeanA, *MeanB, *SxG, *GxG, *A, *B, *MemBlock;

	//	分配需要的最小内存，减少内存占用量
	MemBlock = (float*)malloc(SmallW * SmallH * 5 * Channel * sizeof(float));
	if (MemBlock == NULL) return IM_STATUS_OUTOFMEMORY;

	//	以下这些内存都是经过进行调节的，保证相互之间不会有数据覆盖和影响
	MeanS = A = MemBlock;
	MeanG = B = MeanB = MemBlock + SmallW * SmallH * Channel;
	SmallS = SxG = MeanA = MemBlock + SmallW * SmallH * 2 * Channel;
	SmallG = GxG = MeanSG = MemBlock + SmallW * SmallH * 3 * Channel;
	MeanGG = MeanB = MemBlock + SmallW * SmallH * 4 * Channel;

	//	p代表原始图像Input image， I代表导向图像guidance image

	//	把原始数据下采样，并转换为浮点数   p' = fsubsample(p, s)
	int Status = IM_NearestNeighborZoomOut8U2F(Src, SmallS, Width, Height, SmallW, SmallH, Stride);
	if (Status != IM_STATUS_OK)	goto FreeMemory;

	//	把导向数据下采样，并转换为浮点数	I' = fsubsample(I, s)
	Status = IM_NearestNeighborZoomOut8U2F(Guide, SmallG, Width, Height, SmallW, SmallH, Stride);
	if (Status != IM_STATUS_OK)	goto FreeMemory;

	//	meanp = fmean(p', r')
	Status = IM_BoxBlurF_PureC_F(SmallS, MeanS, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK)	goto FreeMemory;

	//	meanI = fmean(I', r')
	Status = IM_BoxBlurF_PureC_F(SmallG, MeanG, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK)	goto FreeMemory;

	for (int Y = 0; Y < SmallW * SmallH * Channel; Y++)
	{
		//	I'* p'
		SxG[Y] = SmallS[Y] * SmallG[Y];					//	注意顺序不要反了
		//	I'*I'
		GxG[Y] = SmallG[Y] * SmallG[Y];
	}

	//	corrI = fmean(I'∗ I', r')
	Status = IM_BoxBlurF_PureC_F(GxG, MeanGG, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK)	goto FreeMemory;

	//	corrIp = fmean(I'∗ p', r')
	Status = IM_BoxBlurF_PureC_F(SxG, MeanSG, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK)	goto FreeMemory;

	for (int Y = 0; Y < SmallW * SmallH * Channel; Y++)
	{
		float T = MeanG[Y];
		float TT = MeanS[Y];
		//	covIp = corrIp − meanI.∗ meanp
		float CovIP = MeanSG[Y] - T * TT;
		//	varI = corrI − meanI.∗ meanI
		float VarI = MeanGG[Y] - T * T;
		//	a = covIp ./ (varI + eps )
		A[Y] = CovIP / (VarI + eps);
		//	b = meanp − a. ∗ meanI
		B[Y] = TT - A[Y] * T;
	}
	//	meana = fmean(a, r')
	Status = IM_BoxBlurF_PureC_F(A, MeanA, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK)	goto FreeMemory;
	//	meanb = fmean(b, r')
	Status = IM_BoxBlurF_PureC_F(B, MeanB, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK)	goto FreeMemory;

	//	meana = fupsample(meana, s)
	//	meanb = fupsample(meanb, s)
	//	q = meana. ∗ I + meanb
	Status = IM_GF_BilinearZoomInAndCombineF8U_PureC(Guide, MeanA, MeanB, Dest, SmallW, SmallH, Width, Height, Stride);

FreeMemory:
	free(MemBlock);
	return Status;
}



//	在图像的垂直方向（列方向）上进行最小值滤波
int ImageEnhancementMETHole::IM_Vert_MinFilter_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))								return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))									return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3) && (Channel != 4))				return IM_STATUS_INVALIDPARAMETER;
	int Status = IM_STATUS_OK;

	int Size = Radius * 2 + 1;
	int BlockV = ((Height % Size) == 0 ? Height / Size : (Height / Size) + 1);
	unsigned char* G = (unsigned char *)malloc(Height * sizeof(unsigned char));
	unsigned char* H = (unsigned char *)malloc(Height * sizeof(unsigned char));
	if ((G == NULL) || (H == NULL))
	{
		Status = IM_STATUS_OUTOFMEMORY;
		goto FreeMemory;
	}

	for (int X = 0; X < Width * Channel; X++)
	{
		unsigned char* LinePS = Src + X;
		unsigned char* LinePD = Dest + X;
		for (int Index = 0; Index < BlockV; Index++)			//	采用另外一种写法
		{
			int StartY = Index * Size, EndY = IM_Min(Index * Size + Size, Height);
			G[StartY] = LinePS[StartY * Stride];							//	每段G数据的第一个就是原始的数据
			for (int Y = StartY + 1; Y < EndY; Y++)
			{
				G[Y] = IM_Min(LinePS[Y * Stride], G[Y - 1]);
			}
			H[StartY] = G[EndY - 1];						//	每段H数据的第一行就是对应G数据的最后一行	
			H[EndY - 1] = LinePS[(EndY - 1) * Stride];					//	每段H数据的最后一行就是原始的数据

			for (int Y = EndY - 2; Y > StartY; Y--)															//	注意循环次数的改变
			{
				H[Y] = IM_Min(LinePS[Y * Stride], H[Y + 1]);
			}
		}
		for (int Y = 0; Y < IM_Min(Radius, Height); Y++)				//	最顶部的一半数据，此时的H数据无效
		{
			LinePD[Y * Stride] = G[IM_Min(Y + Radius, Height - 1)];
		}
		for (int Y = Radius; Y < IM_Min(BlockV * Size - Radius, Height); Y++)	//	这些位于中间的数据是符合 G + Radius 和 R - Radius 取大的要求的
		{
			LinePD[Y * Stride] = IM_Min(G[IM_Min(Y + Radius, Height - 1)], H[Y - Radius]);
		}
		for (int Y = BlockV * Size - Radius; Y < Height; Y++)								//	最底部的一半数据，此时的G数据无用
		{
			LinePD[Y * Stride] = H[Y - Radius];
		}
	}
FreeMemory:
	if (G != NULL)		free(G);
	if (H != NULL)		free(H);
	return Status;
}



//	在图像的水平方向（行方向）上进行最小值滤波
int ImageEnhancementMETHole::IM_Hori_MinFilter_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))						return IM_STATUS_INVALIDPARAMETER;
	int Status = IM_STATUS_OK;
	int Size = Radius * 2 + 1;
	int BlockH = ((Width % Size) == 0 ? Width / Size : (Width / Size) + 1);

	unsigned char* G = (unsigned char*)malloc(Width * sizeof(unsigned char));
	unsigned char* H = (unsigned char*)malloc(Width * sizeof(unsigned char));
	if ((G == NULL) || (H == NULL))
	{
		Status = IM_STATUS_OUTOFMEMORY;
		goto FreeMemory;
	}

	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char* LinePS = Src + Y * Stride;
		unsigned char* LinePD = Dest + Y * Stride;
		for (int Z = 0; Z < Channel; Z++)
		{
			for (int Index = 0; Index < BlockH; Index++)			//	采用另外一种写法
			{
				int StartX = Index * Size, EndX = IM_Min(Index * Size + Size, Width);
				G[StartX] = LinePS[StartX * Channel + Z];							//	每段G数据的第一个就是原始的数据
				for (int X = StartX + 1; X < EndX; X++)
				{
					G[X] = IM_Min(LinePS[X * Channel + Z], G[X - 1]);
				}
				H[StartX] = G[EndX - 1];						//	每段H数据的第一行就是对应G数据的最后一行	
				H[EndX - 1] = LinePS[(EndX - 1) * Channel + Z];					//	每段H数据的最后一行就是原始的数据

				for (int X = EndX - 2; X > StartX; X--)															//	注意循环次数的改变
				{
					H[X] = IM_Min(LinePS[X * Channel + Z], H[X + 1]);
				}
			}
			for (int X = 0; X < IM_Min(Radius, Width); X++)				//	最顶部的一半数据，此时的H数据无效
			{
				LinePD[X * Channel + Z] = G[IM_Min(X + Radius, Width - 1)];
			}
			for (int X = Radius; X < IM_Min(BlockH * Size - Radius, Width); X++)	//	这些位于中间的数据是符合 G + Radius 和 R - Radius 取大的要求的
			{
				LinePD[X * Channel + Z] = IM_Min(G[IM_Min(X + Radius, Width - 1)], H[X - Radius]);
			}
			for (int X = BlockH * Size - Radius; X < Width; X++)								//	最底部的一半数据，此时的G数据无用
			{
				LinePD[X * Channel + Z] = H[X - Radius];
			}
		}
	}
FreeMemory:
	if (G != NULL)		free(G);
	if (H != NULL)		free(H);
	return Status;
}



/// 图像的最小值滤波（类似于CV的erode函数）
int ImageEnhancementMETHole::IM_MinFilter_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius)
{
	//	矩形半径的最小值是行列可分离的，因此可以先进行水平方向的最小是，然后在进行垂直方向的最小值
	int Status = IM_Vert_MinFilter_PureC(Src, Dest, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)	return Status;
	return IM_Hori_MinFilter_PureC(Dest, Dest, Width, Height, Stride, Radius);
}

// 图像的最大值滤波（类似于CV的dilate函数）
int ImageEnhancementMETHole::IM_MaxFilter_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius)
{
	int Status = IM_Invert_PureC(Src, Dest, Width, Height, Stride);
	if (Status != IM_STATUS_OK)	return Status;
	Status = IM_MinFilter_PureC(Dest, Dest, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)	return Status;
	return IM_Invert_PureC(Dest, Dest, Width, Height, Stride);
}


//开操作
int ImageEnhancementMETHole::IM_Open_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius)
{
	int Status = IM_MinFilter_PureC(Src, Dest, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)	return Status;
	return IM_MaxFilter_PureC(Dest, Dest, Width, Height, Stride, Radius);
}

//闭操作
int ImageEnhancementMETHole::IM_Close_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius)
{
	int Status = IM_MaxFilter_PureC(Src, Dest, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)	return Status;
	return IM_MinFilter_PureC(Dest, Dest, Width, Height, Stride, Radius);
}
//积分图
int ImageEnhancementMETHole::IM_GetDiffPowerIntegralImage_PureC(unsigned char* Src1, unsigned char* Src2, float* Integral, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Src1 == NULL) || (Src2 == NULL) || (Integral == NULL))	return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))						return IM_STATUS_NOTSUPPORTED;

	memset(Integral, 0, (Width + 1) * Channel * sizeof(float));			//	第一行gh都为0

	if (Channel == 1)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char* LineP1 = Src1 + Y * Stride;
			unsigned char* LineP2 = Src2 + Y * Stride;
			float* LinePL = Integral + Y * (Width + 1) * 1 + 1;
			float* LinePD = Integral + (Y + 1) * (Width + 1) * 1 + 1;
			LinePD[-1] = 0;
			for (int X = 0, V = LinePD[X - 1] - LinePL[X - 1]; X < Width; X++)
			{
				V += (LineP1[X] - LineP2[X]) * (LineP1[X] - LineP2[X]);
				LinePD[X] = V + LinePL[X];
			}
		}
	}
	else if (Channel == 3)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char* LineP1 = Src1 + Y * Stride;
			unsigned char* LineP2 = Src2 + Y * Stride;
			float* LinePL = Integral + Y * (Width + 1) * 3 + 3;
			float* LinePD = Integral + (Y + 1) * (Width + 1) * 3 + 3;
			LinePD[-3] = 0; LinePD[-2] = 0; LinePD[-1] = 0;

			//	VB/VG/VR在下面是整数类型，明显整形是可以表达的，虽然是用浮点数保存的
			for (int X = 0, VB = LinePD[X - 3] - LinePL[X - 3], VG = LinePD[X - 2] - LinePL[X - 2], VR = LinePD[X - 1] - LinePL[X - 1]; X < Width * 3; X += 3)
			{
				VB += (LineP1[X + 0] - LineP2[X + 0]) * (LineP1[X + 0] - LineP2[X + 0]);
				VG += (LineP1[X + 1] - LineP2[X + 1]) * (LineP1[X + 1] - LineP2[X + 1]);
				VR += (LineP1[X + 2] - LineP2[X + 2]) * (LineP1[X + 2] - LineP2[X + 2]);
				LinePD[X + 0] = VB + LinePL[X + 0];
				LinePD[X + 1] = VG + LinePL[X + 1];
				LinePD[X + 2] = VR + LinePL[X + 2];
			}
		}
	}
	return IM_STATUS_OK;
}

//图像1和图像2之间的欧几里得距离
int ImageEnhancementMETHole::IM_BlockEuclidDistFilter_PureC(unsigned char* Src1, unsigned char* Src2, unsigned char* Dest, int Width, int Height, int Stride, int Radius)
{
	int Channel = Stride / Width;
	if ((Src1 == NULL) || (Src2 == NULL) || (Dest == NULL))	return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))						return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))					return IM_STATUS_NOTSUPPORTED;

	Radius = IM_Min(Radius, IM_Min(Width / 2, Height / 2));
	float* Integral = (float*)malloc((Width + 1) * (Height + 1) * Channel * sizeof(float));
	if (Integral == NULL)	return IM_STATUS_OUTOFMEMORY;

	int Status = IM_GetDiffPowerIntegralImage_PureC(Src1, Src2, Integral, Width, Height, Stride);
	if (Status != IM_STATUS_OK)
	{
		free(Integral);
		return Status;
	}
	if (Channel == 1)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			int X1 = 0, Y1 = IM_Max(Y - Radius, 0);
			int X2 = Radius + 1, Y2 = IM_Min(Y + Radius + 1, Height);
			int DiffY = Y2 - Y1;
			float* LineP1 = Integral + Y1 * (Width + 1);
			float* LineP2 = Integral + Y2 * (Width + 1);
			unsigned char* LinePD = Dest + Y * Stride;
			int PixelCount = (Radius + 1) * DiffY;
			//	左侧边缘部分，涉及的到面积大小是变化的
			for (int X = 0; X < Radius; X++, X2++, LinePD++)
			{
				float Sum = LineP2[X2] - LineP1[X2];
				LinePD[0] = IM_ClampToByte(sqrtf(Sum / PixelCount) + 0.499999f);
				PixelCount += DiffY;
			}
			//	中间部分，涉及到的区域大小是固定的
			PixelCount = DiffY * (2 * Radius + 1);
			float Invert = 1.0f / PixelCount;
			for (int X = 0; X < (Width - Radius - Radius) * Channel; X++, X1++, X2++, LinePD++)
			{
				LinePD[0] = IM_ClampToByte((int)(sqrtf((LineP2[X2] - LineP2[X1] + LineP1[X1] - LineP1[X2]) * Invert) + 0.499999f));
			}
			//	右侧部分，涉及的到面积大小也是变化的
			PixelCount = (Radius + Radius) * DiffY;
			float RightSum = LineP2[Width] - LineP1[Width];
			for (int X = Width - Radius; X < Width; X++, X1++, LinePD++)
			{
				float Sum = RightSum - LineP2[X1] + LineP1[X1];
				LinePD[0] = IM_ClampToByte((int)(sqrtf(Sum / PixelCount) + 0.499999f));
				PixelCount -= DiffY;
			}
		}
	}
	else if (Channel == 3)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			int X1 = 0, Y1 = IM_Max(Y - Radius, 0);
			int X2 = (Radius + 1) * 3, Y2 = IM_Min(Y + Radius + 1, Height);
			int DiffY = Y2 - Y1;
			float* LineP1 = Integral + Y1 * (Width + 1) * 3;
			float* LineP2 = Integral + Y2 * (Width + 1) * 3;
			unsigned char* LinePD = Dest + Y * Stride;
			int PixelCount = (Radius + 1) * DiffY;

			for (int X = 0; X < Radius; X++, X2 += 3, LinePD += 3)
			{
				float SumB = LineP2[X2 + 0] - LineP1[X2 + 0];
				float SumG = LineP2[X2 + 1] - LineP1[X2 + 1];
				float SumR = LineP2[X2 + 2] - LineP1[X2 + 2];
				LinePD[0] = IM_ClampToByte(sqrtf(SumB / PixelCount) + 0.499999f);
				LinePD[1] = IM_ClampToByte(sqrtf(SumG / PixelCount) + 0.499999f);
				LinePD[2] = IM_ClampToByte(sqrtf(SumR / PixelCount) + 0.499999f);
				PixelCount += DiffY;
			}

			PixelCount = DiffY * (2 * Radius + 1);
			float Invert = 1.0f / PixelCount;
			for (int X = 0; X < (Width - Radius - Radius) * Channel; X++, X1++, X2++, LinePD++)
			{
				LinePD[0] = IM_ClampToByte((int)(sqrtf((LineP2[X2] - LineP2[X1] + LineP1[X1] - LineP1[X2]) * Invert) + 0.499999f));
			}

			PixelCount = (Radius + Radius) * DiffY;
			float RightSumB = LineP2[Width * 3 + 0] - LineP1[Width * 3 + 0];
			float RightSumG = LineP2[Width * 3 + 1] - LineP1[Width * 3 + 1];
			float RightSumR = LineP2[Width * 3 + 2] - LineP1[Width * 3 + 2];
			for (int X = Width - Radius; X < Width; X++, X1 += 3, LinePD += 3)
			{
				float SumB = RightSumB - LineP2[X1 + 0] + LineP1[X1 + 0];
				float SumG = RightSumG - LineP2[X1 + 1] + LineP1[X1 + 1];
				float SumR = RightSumR - LineP2[X1 + 2] + LineP1[X1 + 2];
				LinePD[0] = IM_ClampToByte((int)(sqrtf(SumB / PixelCount) + 0.499999f));
				LinePD[1] = IM_ClampToByte((int)(sqrtf(SumG / PixelCount) + 0.499999f));
				LinePD[2] = IM_ClampToByte((int)(sqrtf(SumR / PixelCount) + 0.499999f));
				PixelCount -= DiffY;
			}
		}
	}
	free(Integral);
	return IM_STATUS_OK;
}







/// 基于顶帽变换和底帽变换的图像增强算法，适用于对比度非常差的图像，即直方图非常集中的图。
int ImageEnhancementMETHole::IM_EnhanceContrastBasedonTopBotHat_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int Radius, bool Smooth)
{
	int Channel = Stride / Width;
	if ((Channel != 1) && (Channel != 3))						return IM_STATUS_INVALIDPARAMETER;
	if ((Src == NULL) || (Dest == NULL))						return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if (Radius < 1)												return IM_STATUS_INVALIDPARAMETER;

	int Status = IM_STATUS_OK;
	unsigned char* Open = (unsigned char*)malloc(Height * Stride * sizeof(unsigned char));
	unsigned char* Close = (unsigned char*)malloc(Height * Stride * sizeof(unsigned char));
	if ((Open == NULL) || (Close == NULL))
	{
		Status = IM_STATUS_OUTOFMEMORY;
		goto FreeMemory;
	}

	Status = IM_Open_PureC(Src, Open, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)		goto FreeMemory;

	Status = IM_Close_PureC(Src, Close, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)		goto FreeMemory;

	Status = IM_SubtractImage_PureC(Src, Open, Open, Width, Height, Stride);				//		imtophat(original, se)
	if (Status != IM_STATUS_OK)		goto FreeMemory;

	Status = IM_SubtractImage_PureC(Close, Src, Close, Width, Height, Stride);				//		imbothat(original, se)
	if (Status != IM_STATUS_OK)		goto FreeMemory;

	if ((Smooth == true) && (Radius > 1))
	{
		Status = IM_GuidedFilter_PureC(Open, Src, Open, Width, Height, Stride, Radius * 4, 20, 20);
		if (Status != IM_STATUS_OK)		goto FreeMemory;

		Status = IM_GuidedFilter_PureC(Close, Src, Close, Width, Height, Stride, Radius * 4, 20, 20);
		if (Status != IM_STATUS_OK)		goto FreeMemory;
	}

	//	imadd(original, imtophat(original, se)), imbothat(original, se)
	Status = IM_AddImage_PureC(Src, Open, Open, Width, Height, Stride);
	if (Status != IM_STATUS_OK)		goto FreeMemory;

	//	imsubtract(imadd(original, imtophat(original, se)), imbothat(original, se))
	Status = IM_SubtractImage_PureC(Open, Close, Dest, Width, Height, Stride);
	if (Status != IM_STATUS_OK)		goto FreeMemory;

FreeMemory:
	if (Open != NULL)		free(Open);
	if (Close != NULL)		free(Close);
	return Status;
}



/// 基于局部极值的图像对比度增强。
int ImageEnhancementMETHole::IM_EnhanceBasedOnErodeAndDilate_PureC(unsigned char* Src, unsigned char* Dest, int Width, int Height, int Stride, int ErodeRadius, int ErodeAmount, int DilateRadius, int DialteAmount)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))					return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))						return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3))					return IM_STATUS_NOTSUPPORTED;
	if ((ErodeRadius < 1) || (DilateRadius < 1))			return IM_STATUS_INVALIDPARAMETER;
	if ((ErodeAmount < 0) || (DialteAmount < 0))			return IM_STATUS_INVALIDPARAMETER;
	int Status = IM_STATUS_OK;

	unsigned char* Erode = (unsigned char*)malloc(Height * Stride * sizeof(unsigned char));
	unsigned char* Dilate = (unsigned char*)malloc(Height * Stride * sizeof(unsigned char));
	unsigned char* ErodeDist = (unsigned char*)malloc(Height * Stride * sizeof(unsigned char));
	unsigned char* DilateDist = (unsigned char*)malloc(Height * Stride * sizeof(unsigned char));

	if ((Erode == NULL) || (Dilate == NULL) || (ErodeDist == NULL) || (DilateDist == NULL))
	{
		Status = IM_STATUS_OUTOFMEMORY;
		goto FreeMemory;
	}
	//	对应博客里的D(I)
	Status = IM_MaxFilter_PureC(Src, Dilate, Width, Height, Stride, DilateRadius);
	if (Status != IM_STATUS_OK)		goto FreeMemory;
	//	对D(I)做些平滑
	Status = IM_GuidedFilter_PureC(Dilate, Src, Dilate, Width, Height, Stride, DilateRadius * 4, 25, 20);
	if (Status != IM_STATUS_OK)		goto FreeMemory;
	//	对应博客里的E(I)
	Status = IM_MinFilter_PureC(Src, Erode, Width, Height, Stride, ErodeRadius);
	if (Status != IM_STATUS_OK)		goto FreeMemory;
	//	对E(I)做些平滑
	Status = IM_GuidedFilter_PureC(Erode, Src, Erode, Width, Height, Stride, ErodeRadius * 4, 25, 20);
	if (Status != IM_STATUS_OK)		goto FreeMemory;
	//	对应博客里的Ve
	Status = IM_BlockEuclidDistFilter_PureC(Src, Erode, ErodeDist, Width, Height, Stride, ErodeRadius);
	if (Status != IM_STATUS_OK)		goto FreeMemory;
	//	对应论文里的Vd
	Status = IM_BlockEuclidDistFilter_PureC(Src, Dilate, DilateDist, Width, Height, Stride, DilateRadius);
	if (Status != IM_STATUS_OK)		goto FreeMemory;

	//	按照论文里的 R 公式计算结果
	for (int Y = 0; Y < Height; Y++)
	{
		int Index = Y * Stride;
		for (int X = 0; X < Width * Channel; X++, Index++)
		{
			//	按照博客的公式进行计算，最后一个加1是为了防止除0溢出
			Dest[Index] = IM_ClampToByte(Src[Index] + ErodeAmount * (Src[Index] - Erode[Index]) / (ErodeDist[Index] + 1) + DialteAmount * (Src[Index] - Dilate[Index]) / (DilateDist[Index] + 1));
		}
	}
FreeMemory:
	if (Erode != NULL)			free(Erode);
	if (Dilate != NULL)			free(Dilate);
	if (ErodeDist != NULL)		free(ErodeDist);
	if (DilateDist != NULL)		free(DilateDist);
	return Status;
}
