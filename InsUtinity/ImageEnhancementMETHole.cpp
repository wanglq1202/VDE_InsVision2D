#include"ImageEnhancementMETHole.h"


///////////////////////////////////////////////////////////////////////////////////////【数学运算】


//将任意整数索引 Pos 映射到合法的范围 [0, Length - 1] 之间
int ImageEnhancementMETHole::IM_GetTilePos(int Length, int Pos)
{
	if (Pos < 0)
	{
		do
		{
			Pos += Length;
		} while (Pos < 0);
	}
	else if (Pos >= Length)
	{
		do
		{
			Pos -= Length;
		} while (Pos >= Length);
	}
	return Pos;
}

/// 按照Mirror方式进行数据的扩展
int ImageEnhancementMETHole::IM_GetMirrorPos(int Length, int Pos)
{
	Pos = IM_GetTilePos(Length + Length, Pos);
	if (Pos >= Length)	Pos = Length + Length - 1 - Pos;
	return Pos;
}


//	浮点数左右镜像填充数据
void ImageEnhancementMETHole::IM_FillLeftAndRight_MirrorF_PureC_v(std::vector<float>& Array, int Length, int Radius)
{
	for (int X = 0; X < Radius; X++)
	{
		Array[X] = Array[Radius + Radius - X];
		Array[Radius + Length + X] = Array[Radius + Length - X - 2];
	}
}



//	三通道的浮点数据左右镜像填充
void ImageEnhancementMETHole::IM_FillLeftAndRight_BGR_MirrorF_PureC_v(std::vector<float>& Array, int Length, int Radius)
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
float ImageEnhancementMETHole::IM_SumofArrayF_PureC_v(std::vector<float> Array, int Length)
{
	float Sum = 0;
	for (int X = 0; X < Length; X++)
	{
		Sum += Array[X];
	}
	return Sum;
}



//	三通道浮点数的累加

BGR_F ImageEnhancementMETHole::IM_SumofArray_BGR_PureC_v(std::vector<BGR_F> Array, int Length)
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
int ImageEnhancementMETHole::IM_SubtractImage_PureC_mat(cv::Mat Src1, cv::Mat Src2, cv::Mat Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))						return IM_STATUS_NOTSUPPORTED;
	if ((Src1.data == NULL) || (Src1.data == NULL) || (Dest.data == NULL))		return IM_STATUS_NULLREFRENCE;
	//
	for (int r = 0; r < Height; r++) {
		for (int c = 0; c < Width; c++) {
			Dest.at<uchar>(r, c) = max(min(Src1.at<uchar>(r, c) - Src2.at<uchar>(r, c), 255), 0);
		}
	}
	return IM_STATUS_OK;
}



//	Dest = Src1 + Src2;
int ImageEnhancementMETHole::IM_AddImage_PureC_mat(cv::Mat Src1, cv::Mat Src2, cv::Mat Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))						return IM_STATUS_NOTSUPPORTED;
	if ((Src1.data == NULL) || (Src1.data == NULL) || (Dest.data == NULL))		return IM_STATUS_NULLREFRENCE;
	//
	for (int r = 0; r < Height; r++) {
		for (int c = 0; c < Width; c++) {
			Dest.at<uchar>(r, c) = max(min(Src1.at<uchar>(r, c) + Src2.at<uchar>(r, c), 255), 0);
		}
	}
	return IM_STATUS_OK;
}

////////////////////////////////////////////////////////////////////////////////////// 【图像反色】

int ImageEnhancementMETHole::IM_Invert_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if (Src.data == NULL)								return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))				return IM_STATUS_INVALIDPARAMETER;
	if (Channel != 1)			return IM_STATUS_NOTSUPPORTED;
	//
	for (int r = 0; r < Height; r++) {
		for (int c = 0; c < Width; c++) {
			Dest.at<uchar>(r, c) =255- Src.at<uchar>(r, c);
		}
	}
	//
	return IM_STATUS_OK;
}


///////////////////////////////////////////////////////////////////////////////////////【导向滤波】

///// 浮点数据的均值模糊,半径为整数
//int ImageEnhancementMETHole::IM_BoxBlurI_PureC_F_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
//{
//	int Channel = Stride / Width;
//	if ((Src.data == NULL) || (Dest.data == NULL))					return IM_STATUS_NULLREFRENCE;
//	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))		return IM_STATUS_INVALIDPARAMETER;
//	if (Radius < 1)											return IM_STATUS_INVALIDPARAMETER;
//	if ((Channel != 1))					return IM_STATUS_NOTSUPPORTED;
//	int Status = IM_STATUS_OK;
//
//	//	由于镜像的需求，要求半径不能大于宽度或高度-1的数据
//	Radius = IM_Min(IM_Min(Radius, Width - 1), Height - 1);
//	int SampleAmount = (2 * Radius + 1) * (2 * Radius + 1);
//	float Inv = 1.0 / SampleAmount;
//
//	//	保存列方向上以当前像素为中心，半径为Radius的范围内（2*Radius+1个像素）的总和
//	std::vector<float> ColValue(Width + Radius + Radius);
//	//	以镜像的方式保存的列方向上边缘及中间部分的行坐标方向的偏移
//	std::vector<int> ColOffset(Height + Radius + Radius);
//
//
//
//
//	for (int Y = 0; Y < Height + Radius + Radius; Y++) {
//		ColOffset[Y] = IM_GetMirrorPos(Height, Y - Radius);
//	}
//	//
//	for (int Y = 0; Y < Height; Y++)
//	{
//		float* LinePD = Dest.ptr<float>(Y);
//		//【1】对于第一行像素，做特殊处理
//		if (Y == 0)
//		{
//			//	先把列方向累加和每个元素置零
//			for (int Z = 0; Z <= Width; Z++) {
//				ColValue[Radius] = 0;
//			}
//			for (int Z = -Radius; Z <= Radius; Z++)
//			{
//				float* LinePS = Src.ptr<float>(ColOffset[Z + Radius]);
//				//	沿着宽度方向计算累加和
//				for (int X = 0; X < Width * Channel; X++)
//				{
//					ColValue[X + Radius * Channel] += LinePS[X];											//	更新列数据
//				}
//			}
//		}
//		else
//		{
//			//	即将减去的那一行的首地址	
//			float* RowMoveOut = Src.ptr<float>(ColOffset[Y - 1]);
//			//	即将加上的那一行的首地址
//			float* RowMoveIn = Src.ptr<float>(ColOffset[Y + Radius + Radius]);
//			//	对于不是第一行的元素，只要再上一行的基础上减去移出的那一行的值在加上即将移入的哪一行的值即可，而不需要再次重新计算
//			for (int X = 0; X < Width * Channel; X++)
//			{
//				ColValue[X + Radius * Channel] -= RowMoveOut[X] - RowMoveIn[X];											//	更新列数据
//			}
//		}
//		//【2】上面的计算中没有考虑左侧及右侧那些超出图像边缘部分的累加值，这里以镜像的方式填充他们
//		//	对于每行的第一个像素，做直接处理，即计算以当前像素为中心，水平方向半径为Radius的范围内2*Radius+1个列方向的累加和的总和
//		IM_FillLeftAndRight_MirrorF_PureC_v(ColValue, Width, Radius);
//		float Sum = IM_SumofArrayF_PureC_v(ColValue, Radius * 2 + 1);      //这个总和就是以当前像素为中心，以Radius为半径的矩形范围内所有像素的总和
//		//	总和除以像素的总个数
//		LinePD[0] = Sum * Inv;												//	处理第一个像素
//		//	处理剩下的像素
//		for (int X = 1; X < Width; X++)
//		{
//			Sum = Sum - ColValue[X - 1] + ColValue[X + Radius + Radius];
//			LinePD[X] = Sum * Inv;
//		}
//	}
//	return Status;
//}





int ImageEnhancementMETHole::IM_BoxBlurI_PureC_F_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
{
	int Channel = Stride / Width;
	if ((Src.data == NULL) || (Dest.data == NULL)) return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0)) return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1)) return IM_STATUS_NOTSUPPORTED;

	Radius = IM_Min(IM_Min(Radius, Width - 1), Height - 1);
	int SampleAmount = (2 * Radius + 1) * (2 * Radius + 1);
	float Inv = 1.0f / SampleAmount;

	std::vector<float> ColSum(Width); // 列方向上的总和（每列一个值）
	for (int Y = 0; Y < Height; ++Y)
	{
		float* LinePD = Dest.ptr<float>(Y);

		// 计算每一列的垂直累加值：以 Y 为中心，上下 Radius 行
		for (int X = 0; X < Width; ++X)
		{
			float sumCol = 0.0f;
			for (int dy = -Radius; dy <= Radius; ++dy)
			{
				int yy = IM_GetMirrorPos(Height, Y + dy);
				sumCol += Src.at<float>(yy, X);
			}
			ColSum[X] = sumCol;
		}

		// 再做水平方向滑动窗口
		float sumRow = 0.0f;
		for (int dx = -Radius; dx <= Radius; ++dx)
		{
			int xx = IM_GetMirrorPos(Width, dx);
			sumRow += ColSum[xx];
		}
		LinePD[0] = sumRow * Inv;

		for (int X = 1; X < Width; ++X)
		{
			int x_left = IM_GetMirrorPos(Width, X - Radius - 1);
			int x_right = IM_GetMirrorPos(Width, X + Radius);
			sumRow += ColSum[x_right] - ColSum[x_left];
			LinePD[X] = sumRow * Inv;
		}
	}

	return IM_STATUS_OK;
}


//int ImageEnhancementMETHole::IM_BoxBlurI_PureC_F_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
//{
//	int Channel = Stride / Width;
//	if ((Src.data == NULL) || (Dest.data == NULL)) return IM_STATUS_NULLREFRENCE;
//	if ((Width <= 0) || (Height <= 0) || (Radius <= 0)) return IM_STATUS_INVALIDPARAMETER;
//	if ((Channel != 1)) return IM_STATUS_NOTSUPPORTED;
//
//	Radius = IM_Min(IM_Min(Radius, Width - 1), Height - 1);
//	int KernelSize = 2 * Radius + 1;
//	int SampleAmount = KernelSize * KernelSize;
//	float Inv = 1.0f / SampleAmount;
//#pragma omp parallel for
//	for (int Y = 0; Y < Height; ++Y)
//	{
//		float* LinePD = Dest.ptr<float>(Y);
//
//		for (int X = 0; X < Width; ++X)
//		{
//			float sum = 0.0f;
//			for (int dy = -Radius; dy <= Radius; ++dy)
//			{
//				int yy = IM_GetMirrorPos(Height, Y + dy);
//				for (int dx = -Radius; dx <= Radius; ++dx)
//				{
//					int xx = IM_GetMirrorPos(Width, X + dx);
//					sum += Src.at<float>(yy, xx);
//				}
//			}
//			LinePD[X] = sum * Inv;
//		}
//	}
//
//	return IM_STATUS_OK;
//}




/// 浮点数据的均值模糊,半径为浮点数，O(1)算法，耗时和半径参数无关。
int ImageEnhancementMETHole::IM_BoxBlurF_PureC_F_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, float Radius)
{
	int Channel = Stride / Width;
	if ((Src.data == NULL) || (Dest.data == NULL))						return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))			return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))						return IM_STATUS_NOTSUPPORTED;

	int IntR = (int)Radius;											//	在Radius>0时，(int)操作向下取整

	if ((fabsf(IntR - Radius) < 0.01f))								//	这里只是为了提速用，在半径很接近某个整数时，直接用该整数半径的模糊
	{
		return IM_BoxBlurI_PureC_F_mat(Src, Dest, Width, Height, Stride, IntR);
	}
	else if ((fabsf(IntR - Radius) > 0.99f))
	{
		return IM_BoxBlurI_PureC_F_mat(Src, Dest, Width, Height, Stride, IntR + 1);
	}
	//	否则用向上取整和向下取整两个整形数值的模糊结果做线性插值
	else
	{
		int Status = IM_STATUS_OK;
		//	注意靠谁约近， 则插值的权重要越大。
		float PartXX = Radius - IntR, InvertXX = 1.0f - PartXX;
        //
		cv::Mat Temp(Height,Width,CV_32FC1, Stride);
		Status = IM_BoxBlurI_PureC_F_mat(Src, Temp, Width, Height, Stride, IntR);
		if (Status != IM_STATUS_OK)
		{
			return Status;
		}
		Status = IM_BoxBlurI_PureC_F_mat(Src, Dest, Width, Height, Stride, IntR + 1);
		if (Status != IM_STATUS_OK)
		{
			return Status;
		}
		//
		for (int r = 0; r < Height;r++) {
			for (int c = 0; c < Width; c++) {
				Dest.at<float>(r,c) = Dest.at<float>(r, c) * PartXX + Temp.at<float>(r, c) * InvertXX;
			}
		}
	}
	return IM_STATUS_OK;
}








/// 将图像缩小到（最近邻插值）指定大小后，并将数据直接转换为浮点数，这样做可以避免导向时分配临时的浮点数组，节省内存。

int ImageEnhancementMETHole::IM_NearestNeighborZoomOut8U2F_mat(cv::Mat Src, cv::Mat Dest, int SrcW, int SrcH, int DstW, int DstH, int StrideS)
{
	int Channel = StrideS / SrcW;
	if ((Src.data == NULL) || (Dest.data == NULL))								return IM_STATUS_NULLREFRENCE;
	if ((SrcW <= 0) || (SrcH <= 0) || (DstW <= 0) || (DstH <= 0))		return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))								return IM_STATUS_NOTSUPPORTED;
	//
	//int* LinearRowPt = (int*)malloc(DstW * sizeof(int));
	//if (LinearRowPt == NULL) return IM_STATUS_OUTOFMEMORY;
	std::vector<int> LinearRowPt(DstW);
	//
	for (int X = 0; X < DstW; X++) {
		LinearRowPt[X] = (X * SrcW / DstW) * Channel;
	}
	//
	for (int Y = 0; Y < DstH; Y++)
	{
		int PosY = Y * SrcH / DstH;
		//
		unsigned char* LinePS = Src.ptr<uchar>(PosY);
		float* LinePD = Dest.ptr<float>(Y);
		for (int X = 0; X < DstW; X++)
		{
			LinePD[X] = LinePS[LinearRowPt[X]];
		}
	}
	return IM_STATUS_OK;
}






/// 依据下采样的计算结果MeanA、MeanB以及导向图，同时进行了MeanA和MeanB的放大，共享一些中间的数据，加快速度上采样（放大）输出最后的导向滤波结果。

int ImageEnhancementMETHole::IM_GF_BilinearZoomInAndCombineF8U_PureC_mat(cv::Mat  Guide, cv::Mat MeanA, cv::Mat  MeanB, cv::Mat  Dest, int SmallW, int SmallH, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	int Status = IM_STATUS_OK;
	////	为了加快算法的速度，我们是先对数据进行水平方向的放大（水平线性处理）并保存到临时数据里，然后在对这个临时数据进行垂直方向的放大（垂直线性处理），
	////	这个主要是考虑到要放大的数据是浮点数据，是有一定精度的，如果是整形的放大，则不易这样操作，因为会损失很多中间数据。
	cv::Mat TempA, TempB;
	if (Channel == 1) {
		TempA = cv::Mat(SmallH, Width,CV_32FC1);
		TempB = cv::Mat(SmallH, Width, CV_32FC1);

	}

	//	水平方向的线性放大处理
	for (int Y = 0; Y < SmallH; Y++)
	{
		float PosX = 0;
		float AddX = (SmallW - 1.0f) / Width;
		//
		float* LinePDA = TempA.ptr<float>(Y);
		float* LinePDB = TempB.ptr<float>(Y);
		float* LinePA = MeanA.ptr<float>(Y);
		float* LinePB = MeanB.ptr<float>(Y);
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

	//	垂直方向的线性放大处理，同时把一些要处理的数据直接处理，而不用再用中间内存保存。
	for (int Y = 0; Y < Height; Y++)
	{
		float PosY = Y * (SmallH - 1.0f) / Height;
		int YY = (int)PosY;
		float PartYY = PosY - YY;
		float InvertYY = 1 - PartYY;
		//
		unsigned char* LinePS = Guide.ptr<uchar>(Y);
		unsigned char* LinePD = Dest.ptr<uchar>(Y);
		float* PtTopA = TempA.ptr<float>(YY);
		float* PtBottomA = PtTopA + Width;
		float* PtTopB = TempB.ptr<float>(YY);
		float* PtBottomB = PtTopB + Width;
		for (int X = 0; X < Width; X++)
		{
			float ValueA = PtTopA[X] * InvertYY + PtBottomA[X] * PartYY;
			float ValueB = PtTopB[X] * InvertYY + PtBottomB[X] * PartYY;
			LinePD[X] = (unsigned char)max(min((int)(ValueA * LinePS[X] + ValueB), 255),0);
		}
	}
	//
	return Status;
}








/// 字节版本的快速引导滤波去噪算法，支持In-Place操作。

int ImageEnhancementMETHole::IM_GuidedFilter_PureC_mat(cv::Mat  Src, cv::Mat Guide, cv::Mat  Dest, int Width, int Height, int Stride, int Radius, int Ratio, float eps)
{
	int Channel = Stride / Width;
	if ((Src.data == NULL) || (Dest.data == NULL))						return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))			return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))		return IM_STATUS_NOTSUPPORTED;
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
	Radius = min(max(Radius, 1), min(Width, Height));

	//	r' = r / s
	float RadiusF = Radius * RatioF;
	cv::Mat MeanS(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat MeanG(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat SmallS(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat SmallG(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat MeanGG(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat MeanSG(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat A(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat B(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat MeanA(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat MeanB(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat SxG(SmallH, SmallW, CV_32FC(Channel));
	cv::Mat GxG(SmallH, SmallW, CV_32FC(Channel));


	//	p代表原始图像Input image， I代表导向图像guidance image

	//	把原始数据下采样，并转换为浮点数   p' = fsubsample(p, s)
	int Status = IM_NearestNeighborZoomOut8U2F_mat(Src, SmallS, Width, Height, SmallW, SmallH, Stride);
	if (Status != IM_STATUS_OK) {
		return Status;
	}

	//	把导向数据下采样，并转换为浮点数	I' = fsubsample(I, s)
	Status = IM_NearestNeighborZoomOut8U2F_mat(Guide, SmallG, Width, Height, SmallW, SmallH, Stride);
	if (Status != IM_STATUS_OK) {
		return Status;
	}

	//	meanp = fmean(p', r')
	Status = IM_BoxBlurF_PureC_F_mat(SmallS, MeanS, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK) {
		return Status;
	}

	//	meanI = fmean(I', r')
	Status = IM_BoxBlurF_PureC_F_mat(SmallG, MeanG, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK) {
		return Status;
	}


	for (int r = 0; r < SmallH; r++) {
		float* SxG_data = SxG.ptr<float>(r);
		float* GxG_data = GxG.ptr<float>(r);
		float* SmallS_data = SmallS.ptr<float>(r);
		float* SmallG_data = SmallG.ptr<float>(r);
		for (int c = 0; c < SmallW; c++) {
			SxG_data[c] = SmallS_data[c] * SmallG_data[c];
			GxG_data[c] = SmallG_data[c] * SmallG_data[c];
		}
	}

	//	corrI = fmean(I'∗ I', r')
	Status = IM_BoxBlurF_PureC_F_mat(GxG, MeanGG, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK) {
		return Status;
	}

	//	corrIp = fmean(I'∗ p', r')
	Status = IM_BoxBlurF_PureC_F_mat(SxG, MeanSG, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK) {
		return Status;
	}



	for (int r = 0; r < SmallH; r++) {
		float* MeanG_data = MeanG.ptr<float>(r);
		float* MeanS_data = MeanS.ptr<float>(r);
		float* MeanSG_data = MeanSG.ptr<float>(r);
		float* MeanGG_data = MeanGG.ptr<float>(r);
		float* A_data = A.ptr<float>(r);
		float* B_data = B.ptr<float>(r);
		//
		for (int c = 0; c < SmallW; c++) {
			float T = MeanG_data[c];
			float TT = MeanS_data[c];
			float CovIP = MeanSG_data[c] - T * TT;
			float VarI = MeanGG_data[c] - T * T;
			A_data[c] = CovIP / (VarI + eps);
			B_data[c] = TT - A_data[c] * T;
		}
	}
	//	meana = fmean(a, r')
	Status = IM_BoxBlurF_PureC_F_mat(A, MeanA, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK) {
		return Status;
	}
	//	meanb = fmean(b, r')
	Status = IM_BoxBlurF_PureC_F_mat(B, MeanB, SmallW, SmallH, SmallW * Channel, RadiusF);
	if (Status != IM_STATUS_OK) {
		return Status;
	}

	//	meana = fupsample(meana, s)
	//	meanb = fupsample(meanb, s)
	//	q = meana. ∗ I + meanb
	Status = IM_GF_BilinearZoomInAndCombineF8U_PureC_mat(Guide, MeanA, MeanB, Dest, SmallW, SmallH, Width, Height, Stride);
	//
	return Status;
}




//	在图像的垂直方向（列方向）上进行最小值滤波
int ImageEnhancementMETHole::IM_Vert_MinFilter_PureC_mat(cv::Mat  Src, cv::Mat   Dest, int Width, int Height, int Stride, int Radius)
{
	int Channel = Stride / Width;
	if ((Src.data == NULL) || (Dest.data == NULL))								return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))									return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))				return IM_STATUS_INVALIDPARAMETER;
	int Status = IM_STATUS_OK;

	int Size = Radius * 2 + 1;
	int BlockV = ((Height % Size) == 0 ? Height / Size : (Height / Size) + 1);

	std::vector<unsigned char> G(Height);
	std::vector<unsigned char>  H(Height);


	for (int X = 0; X < Width; X++)
	{
		for (int Index = 0; Index < BlockV; Index++)			//	采用另外一种写法
		{
			int StartY = Index * Size, EndY = IM_Min(Index * Size + Size, Height);
			G[StartY] = Src.at<uchar>(StartY,X);							//	每段G数据的第一个就是原始的数据
			for (int Y = StartY + 1; Y < EndY; Y++)
			{
				G[Y] = IM_Min(Src.at<uchar>(Y, X), G[Y - 1]);
			}
			H[StartY] = G[EndY - 1];						//	每段H数据的第一行就是对应G数据的最后一行	
			H[EndY - 1] = Src.at<uchar>(EndY - 1, X);					//	每段H数据的最后一行就是原始的数据

			for (int Y = EndY - 2; Y > StartY; Y--)															//	注意循环次数的改变
			{
				H[Y] = IM_Min(Src.at<uchar>(Y, X), H[Y + 1]);
			}
		}
		for (int Y = 0; Y < IM_Min(Radius, Height); Y++)				//	最顶部的一半数据，此时的H数据无效
		{
			Dest.at<uchar>(Y, X) = G[IM_Min(Y + Radius, Height - 1)];
		}
		for (int Y = Radius; Y < IM_Min(BlockV * Size - Radius, Height); Y++)	//	这些位于中间的数据是符合 G + Radius 和 R - Radius 取大的要求的
		{
			Dest.at<uchar>(Y, X) = IM_Min(G[IM_Min(Y + Radius, Height - 1)], H[Y - Radius]);
		}
		for (int Y = BlockV * Size - Radius; Y < Height; Y++)								//	最底部的一半数据，此时的G数据无用
		{
			Dest.at<uchar>(Y, X) = H[Y - Radius];
		}
	}
	return Status;
}




//	在图像的水平方向（行方向）上进行最小值滤波

int ImageEnhancementMETHole::IM_Hori_MinFilter_PureC_mat(cv::Mat  Src, cv::Mat   Dest, int Width, int Height, int Stride, int Radius)
{
	int Channel = Stride / Width;
	if ((Src.data == NULL) || (Dest.data == NULL))						return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))						return IM_STATUS_INVALIDPARAMETER;
	int Status = IM_STATUS_OK;
	int Size = Radius * 2 + 1;
	int BlockH = ((Width % Size) == 0 ? Width / Size : (Width / Size) + 1);


	std::vector<unsigned char> G(Width);
	std::vector<unsigned char>  H(Width);



	for (int Y = 0; Y < Height; Y++)
	{
		for (int Index = 0; Index < BlockH; Index++)			//	采用另外一种写法
		{
			int StartX = Index * Size, EndX = IM_Min(Index * Size + Size, Width);
			G[StartX] = Src.at<uchar>(Y, StartX);							//	每段G数据的第一个就是原始的数据
			for (int X = StartX + 1; X < EndX; X++)
			{
				G[X] = IM_Min(Src.at<uchar>(Y,X), G[X - 1]);
			}
			H[StartX] = G[EndX - 1];						//	每段H数据的第一行就是对应G数据的最后一行	
			H[EndX - 1] = Src.at<uchar>(Y, EndX - 1);					//	每段H数据的最后一行就是原始的数据

			for (int X = EndX - 2; X > StartX; X--)															//	注意循环次数的改变
			{
				H[X] = IM_Min(Src.at<uchar>(Y, X), H[X + 1]);
			}
		}
		for (int X = 0; X < IM_Min(Radius, Width); X++)				//	最顶部的一半数据，此时的H数据无效
		{
			Dest.at<uchar>(Y,X) = G[IM_Min(X + Radius, Width - 1)];
		}
		for (int X = Radius; X < IM_Min(BlockH * Size - Radius, Width); X++)	//	这些位于中间的数据是符合 G + Radius 和 R - Radius 取大的要求的
		{
			Dest.at<uchar>(Y, X) = IM_Min(G[IM_Min(X + Radius, Width - 1)], H[X - Radius]);
		}
		for (int X = BlockH * Size - Radius; X < Width; X++)								//	最底部的一半数据，此时的G数据无用
		{
			Dest.at<uchar>(Y, X) = H[X - Radius];
		}
	}
	//FreeMemory:
	return Status;
}





/// 图像的最小值滤波（类似于CV的erode函数）
int ImageEnhancementMETHole::IM_MinFilter_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
{
	//	矩形半径的最小值是行列可分离的，因此可以先进行水平方向的最小是，然后在进行垂直方向的最小值
	int Status = IM_Vert_MinFilter_PureC_mat(Src, Dest, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)	return Status;
	return IM_Hori_MinFilter_PureC_mat(Dest, Dest, Width, Height, Stride, Radius);
}



// 图像的最大值滤波（类似于CV的dilate函数）

int ImageEnhancementMETHole::IM_MaxFilter_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
{
	int Status = IM_Invert_PureC_mat(Src, Dest, Width, Height, Stride);
	if (Status != IM_STATUS_OK)	return Status;
	Status = IM_MinFilter_PureC_mat(Dest, Dest, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)	return Status;
	return IM_Invert_PureC_mat(Dest, Dest, Width, Height, Stride);
}




//开操作
int ImageEnhancementMETHole::IM_Open_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
{
	int Status = IM_MinFilter_PureC_mat(Src, Dest, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)	return Status;
	return IM_MaxFilter_PureC_mat(Dest, Dest, Width, Height, Stride, Radius);
}



//闭操作
int ImageEnhancementMETHole::IM_Close_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
{
	int Status = IM_MaxFilter_PureC_mat(Src, Dest, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK)	return Status;
	return IM_MinFilter_PureC_mat(Dest, Dest, Width, Height, Stride, Radius);
}





//积分图
int ImageEnhancementMETHole::IM_GetDiffPowerIntegralImage_PureC_mat(cv::Mat Src1, cv::Mat Src2, cv::Mat Integral, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Src1.data == NULL) || (Src2.data == NULL) || (Integral.data == NULL))	return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))						return IM_STATUS_NOTSUPPORTED;

	//
	for (int c = 0; c < Width + 1; c++) {
		Integral.at<float>(0, c) = 0;
	}
	//
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char* LineP1 = Src1.ptr<unsigned char>(Y);
		unsigned char* LineP2 = Src2.ptr<unsigned char>(Y);
		float* LinePL = Integral.ptr<float>(Y) + 1;
		float* LinePD = Integral.ptr<float>(Y + 1) + 1;
		LinePD[-1] = 0;
		for (int X = 0, V = LinePD[X - 1] - LinePL[X - 1]; X < Width; X++)
		{
			V += (LineP1[X] - LineP2[X]) * (LineP1[X] - LineP2[X]);
			LinePD[X] = V + LinePL[X];
		}
	}
	return IM_STATUS_OK;
}



//图像1和图像2之间的欧几里得距离

//int ImageEnhancementMETHole::IM_BlockEuclidDistFilter_PureC_mat(cv::Mat  Src1, cv::Mat  Src2, cv::Mat  Dest, int Width, int Height, int Stride, int Radius)
//{
//	int Channel = Stride / Width;
//	if ((Src1.data == NULL) || (Src2.data == NULL) || (Dest.data == NULL))	return IM_STATUS_NULLREFRENCE;
//	if ((Width <= 0) || (Height <= 0))						return IM_STATUS_INVALIDPARAMETER;
//	if ((Channel != 1))					return IM_STATUS_NOTSUPPORTED;
//
//	Radius = IM_Min(Radius, IM_Min(Width / 2, Height / 2));
//	cv::Mat Integral(Height + 1, Width + 1, CV_32FC1);
//
//	int Status = IM_GetDiffPowerIntegralImage_PureC_mat(Src1, Src2, Integral, Width, Height, Stride);
//	if (Status != IM_STATUS_OK)
//	{
//		return Status;
//	}
//	//
//	for (int Y = 0; Y < Height; Y++)
//	{
//		int Y1 = IM_Max(Y - Radius, 0);
//		int Y2 = IM_Min(Y + Radius + 1, Height);
//		int DiffY = Y2 - Y1;
//		//
//		float* LineP1 = Integral.ptr<float>(Y1);
//		float* LineP2 = Integral.ptr<float>(Y2);
//		unsigned char* LinePD = Dest.ptr<unsigned char>(Y);
//		//
//		int PixelCount = (Radius + 1) * DiffY;
//		//
//		//	左侧边缘部分，涉及的到面积大小是变化的
//		for (int X = 0; X < Radius; X++)
//		{
//			int X2 = X + Radius + 1;
//			//
//			float Sum = LineP2[X2] - LineP1[X2];
//			LinePD[X] = max(min((sqrtf(Sum / PixelCount) + 0.499999f), 255), 0);
//			PixelCount += DiffY;
//		}
//		//	中间部分，涉及到的区域大小是固定的
//		PixelCount = DiffY * (2 * Radius + 1);
//		float Invert = 1.0f / PixelCount;
//		for (int X = Radius; X < Width - Radius ; X++)
//		{
//			int X1 = X- Radius;
//			int X2 = X + Radius  + 1;
//			//
//			LinePD[X] = max(min((int)(sqrtf((LineP2[X2] - LineP2[X1] + LineP1[X1] - LineP1[X2]) * Invert) + 0.499999f), 255), 0); 
//		}
//		//	右侧部分，涉及的到面积大小也是变化的
//		PixelCount = (Radius + Radius) * DiffY;
//		float RightSum = LineP2[Width] - LineP1[Width];
//		for (int X = Width - Radius; X < Width; X++)
//		{
//			int X1 = X - Radius;
//			//
//			float Sum = RightSum - LineP2[X1] + LineP1[X1];
//			LinePD[X] = max(min((int)(sqrtf(Sum / PixelCount) + 0.499999f), 255), 0);
//			PixelCount -= DiffY;
//		}
//	}
//	return IM_STATUS_OK;
//}



int ImageEnhancementMETHole::IM_BlockEuclidDistFilter_PureC_mat(cv::Mat Src1, cv::Mat Src2, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
{
	int Channel = Stride / Width;
	if ((Src1.data == NULL) || (Src2.data == NULL) || (Dest.data == NULL)) return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0)) return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1)) return IM_STATUS_NOTSUPPORTED;

	Radius = IM_Min(Radius, IM_Min(Width / 2, Height / 2));

	// 遍历每个像素进行处理
	cv::Mat Src3(Height, Width, CV_32FC1);
	for (int Y = 0; Y < Height; Y++) {
		uchar* LineP1 = Src1.ptr<uchar>(Y);
		uchar* LineP2 = Src2.ptr<uchar>(Y);
		float* LineP3 = Src3.ptr<float>(Y);
		for (int X = 0; X < Width; X++) {
			int diff = LineP1[X] - LineP2[X];
			LineP3[X] = diff * diff;
		}
	}



	// 2. 计算行积分
	cv::Mat SumLine(Height, Width + 1, CV_32FC1, cv::Scalar(0));
	for (int Y = 0; Y < Height; Y++) {
		float* LineP3 = Src3.ptr<float>(Y);
		float* LineSum = SumLine.ptr<float>(Y);
		for (int X = 0; X < Width; X++) {
			LineSum[X + 1] = LineSum[X] + LineP3[X];
		}
	}
#pragma omp parallel for
	for (int Y = 0; Y < Height; Y++) {
		uchar* LineDest = Dest.ptr<uchar>(Y);
		std::vector<float> TempSum(Width, 0.0f); // 临时存每列的和
		int Y1 = max(0, Y - Radius);
		int Y2 = min(Height, Y + Radius + 1);
		// 累加Y方向
		for (int yy = Y1; yy < Y2; yy++) {
			float* LineSum = SumLine.ptr<float>(yy);
			for (int X = 0; X < Width; X++) {
				int X1 = max(0, X - Radius);
				int X2 = min(Width, X + Radius + 1);
				TempSum[X] += LineSum[X2] - LineSum[X1];
			}
		}
		for (int X = 0; X < Width; X++) {
			int X1 = max(0, X - Radius);
			int X2 = min(Width, X + Radius + 1);
			int Y1 = max(0, Y - Radius);
			int Y2 = min(Height, Y + Radius + 1);
			int PixelCount = (X2 - X1) * (Y2 - Y1);
			LineDest[X] = static_cast<uchar>(min(max((sqrtf(TempSum[X] / PixelCount) + 0.499999f), 0.0f), 255.0f));
		}
	}



	return IM_STATUS_OK;
}





//int ImageEnhancementMETHole::IM_BlockEuclidDistFilter_PureC_mat(cv::Mat Src1, cv::Mat Src2, cv::Mat Dest, int Width, int Height, int Stride, int Radius)
//{
//	int Channel = Stride / Width;
//	if ((Src1.data == NULL) || (Src2.data == NULL) || (Dest.data == NULL)) return IM_STATUS_NULLREFRENCE;
//	if ((Width <= 0) || (Height <= 0)) return IM_STATUS_INVALIDPARAMETER;
//	if ((Channel != 1)) return IM_STATUS_NOTSUPPORTED;
//
//	Radius = IM_Min(Radius, IM_Min(Width / 2, Height / 2));
//
//#pragma omp parallel for
//	for (int Y = 0; Y < Height; Y++) {
//		uchar* LineP1 = Src1.ptr<uchar>(Y);
//		uchar* LineP2 = Src2.ptr<uchar>(Y);
//		uchar* LinePD = Dest.ptr<uchar>(Y);
//		//
//		for (int X = 0; X < Width; X++) {
//			int Y1 = IM_Max(Y - Radius, 0);
//			int Y2 = IM_Min(Y + Radius + 1, Height);
//			// 计算以 (X, Y) 为中心的块内的欧几里得距离平方和
//			float DistSum = 0.0f;
//			int PixelCount = 0;
//			for (int yy = Y1; yy < Y2; yy++) {
//				uchar* LineP1_inner = Src1.ptr<uchar>(yy);
//				uchar* LineP2_inner = Src2.ptr<uchar>(yy);
//				//
//				int X1 = IM_Max(X - Radius, 0);
//				int X2 = IM_Min(X + Radius + 1, Width);
//				//
//				for (int xx = X1; xx < X2; xx++) {
//					// 计算 Src1 和 Src2 在 (xx, yy) 位置的差异的平方
//					int diff = LineP1_inner[xx] - LineP2_inner[xx];
//					DistSum += diff * diff;
//				}
//				//
//				PixelCount+=(X2 - X1);
//			}
//			// 计算并存储结果
//			LinePD[X] = max(min((sqrtf(DistSum / PixelCount) + 0.499999f), 255), 0);
//		}
//	}
//
//
//
//	return IM_STATUS_OK;
//}







/// 基于顶帽变换和底帽变换的图像增强算法，适用于对比度非常差的图像，即直方图非常集中的图。
int ImageEnhancementMETHole::IM_EnhanceContrastBasedonTopBotHat_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int Radius, bool Smooth)
{
	int Channel = Stride / Width;
	if ((Channel != 1))						return IM_STATUS_INVALIDPARAMETER;
	if ((Src.data == NULL) || (Dest.data == NULL))						return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return IM_STATUS_INVALIDPARAMETER;
	if (Radius < 1)												return IM_STATUS_INVALIDPARAMETER;

	int Status = IM_STATUS_OK;
	cv::Mat Open(Height,Width,CV_8UC1);
	cv::Mat Close(Height, Width, CV_8UC1);


	Status = IM_Open_PureC_mat(Src, Open, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}

	Status = IM_Close_PureC_mat(Src, Close, Width, Height, Stride, Radius);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}

	Status = IM_SubtractImage_PureC_mat(Src, Open, Open, Width, Height, Stride);				//		imtophat(original, se)
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}

	Status = IM_SubtractImage_PureC_mat(Close, Src, Close, Width, Height, Stride);				//		imbothat(original, se)
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}

	if ((Smooth == true) && (Radius > 1))
	{
		Status = IM_GuidedFilter_PureC_mat(Open, Src, Open, Width, Height, Stride, Radius * 4, 20, 20);
		if (Status != IM_STATUS_OK) {
			return Status;
			//goto FreeMemory; 
		}

		Status = IM_GuidedFilter_PureC_mat(Close, Src, Close, Width, Height, Stride, Radius * 4, 20, 20);
		if (Status != IM_STATUS_OK) {
			return Status;
			//goto FreeMemory; 
		}
	}

	//	imadd(original, imtophat(original, se)), imbothat(original, se)
	Status = IM_AddImage_PureC_mat(Src, Open, Open, Width, Height, Stride);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}

	//	imsubtract(imadd(original, imtophat(original, se)), imbothat(original, se))
	Status = IM_SubtractImage_PureC_mat(Open, Close, Dest, Width, Height, Stride);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}

	//FreeMemory:
	return Status;
}









/// 基于局部极值的图像对比度增强。

int ImageEnhancementMETHole::IM_EnhanceBasedOnErodeAndDilate_PureC_mat(cv::Mat Src, cv::Mat Dest, int Width, int Height, int Stride, int ErodeRadius, int ErodeAmount, int DilateRadius, int DialteAmount)
{
	int Channel = Stride / Width;
	if ((Src.data == NULL) || (Dest.data == NULL))					return IM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))						return IM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1))					return IM_STATUS_NOTSUPPORTED;
	if ((ErodeRadius < 1) || (DilateRadius < 1))			return IM_STATUS_INVALIDPARAMETER;
	if ((ErodeAmount < 0) || (DialteAmount < 0))			return IM_STATUS_INVALIDPARAMETER;
	int Status = IM_STATUS_OK;


	cv::Mat Erode(Height,Width,CV_8UC1);
	cv::Mat Dilate(Height, Width, CV_8UC1);
	cv::Mat ErodeDist(Height, Width, CV_8UC1);
	cv::Mat DilateDist(Height, Width, CV_8UC1);


	//	对应博客里的D(I)
	Status = IM_MaxFilter_PureC_mat(Src, Dilate, Width, Height, Stride, DilateRadius);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}
	//	对D(I)做些平滑
	Status = IM_GuidedFilter_PureC_mat(Dilate, Src, Dilate, Width, Height, Stride, DilateRadius * 4, 25, 20);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}
	//	对应博客里的E(I)
	Status = IM_MinFilter_PureC_mat(Src, Erode, Width, Height, Stride, ErodeRadius);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}
	//	对E(I)做些平滑
	Status = IM_GuidedFilter_PureC_mat(Erode, Src, Erode, Width, Height, Stride, ErodeRadius * 4, 25, 20);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}
	//	对应博客里的Ve
	Status = IM_BlockEuclidDistFilter_PureC_mat(Src, Erode, ErodeDist, Width, Height, Stride, ErodeRadius);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}
	//	对应论文里的Vd
	Status = IM_BlockEuclidDistFilter_PureC_mat(Src, Dilate, DilateDist, Width, Height, Stride, DilateRadius);
	if (Status != IM_STATUS_OK) {
		return Status;
		//goto FreeMemory; 
	}

	


	//	按照论文里的 R 公式计算结果
	for (int Y = 0; Y < Height; Y++)
	{
		uchar* Src_data = Src.ptr<uchar>(Y);
		uchar* Dest_data = Dest.ptr<uchar>(Y);
		uchar* Erode_data = Erode.ptr<uchar>(Y);
		uchar* ErodeDist_data = ErodeDist.ptr<uchar>(Y);
		uchar* Dilate_data = Dilate.ptr<uchar>(Y);
		uchar* DilateDist_data = DilateDist.ptr<uchar>(Y);
		//
		for (int X = 0; X < Width ; X++)
		{
			//	按照博客的公式进行计算，最后一个加1是为了防止除0溢出
			Dest_data[X] = max(min(Src_data[X] + ErodeAmount * (Src_data[X] - Erode_data[X]) / (ErodeDist_data[X] + 1) + DialteAmount * (Src_data[X] - Dilate_data[X]) / (DilateDist_data[X] + 1), 255), 0);
		}
	}

	//FreeMemory:
	return Status;
}
