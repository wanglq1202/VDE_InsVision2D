#include"pch.h"
#include"SobelEdgeTool.h"
#define IM_Max(a, b) (((a) > (b)) ? (a): (b))
#define IM_Min(a, b) (((a) > (b)) ? (b): (a))


double CountMax2(vector<double> vec) {
	if (vec.size() == 0) {
		return -1;
	}
	double max = vec[0];
	for (int i = 0; i < vec.size(); i++) {
		if (vec[i] > max) {
			max = vec[i];
		}
	}
	return max;
}



//判断mat中是否有指定像素
bool IfMatHaveElement(const cv::Mat&image, int element) {
	for (int r = 0; r < image.rows; r++) {
		const uchar* maskData = image.ptr<uchar>(r);
		for (int c = 0; c < image.cols; c++) {
			if (maskData[c] == element) {
				return true;
			}
		}
	}
	return false;
}


bool  If3Neighbor(uchar* ptr, int i) {
	if (ptr[i - 1] != 0) {
		return true;
	}
	if (ptr[i] != 0) {
		return true;
	}
	if (ptr[i + 1] != 0) {
		return true;
	}
	return false;
}


bool IM_SobelTable(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;
	if ((Channel != 1) && (Channel != 3))            return false;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * Channel);
	if (RowCopy == NULL)    return false;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2) * Channel;
	unsigned char *Third = RowCopy + (Width + 2) * 2 * Channel;

	std::memcpy(Second, Src, Channel);
	std::memcpy(Second + Channel, Src, Width * Channel);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1) * Channel, Src + (Width - 1) * Channel, Channel);

	std::memcpy(First, Second, (Width + 2) * Channel);                                                    //    第一行和第二行一样

	std::memcpy(Third, Src + Stride, Channel);                                                    //    拷贝第二行数据
	std::memcpy(Third + Channel, Src + Stride, Width * Channel);
	std::memcpy(Third + (Width + 1) * Channel, Src + Stride + (Width - 1) * Channel, Channel);

	int BlockSize = 16, Block = (Width * Channel) / BlockSize;

	unsigned char Table[65026];
	for (int Y = 0; Y < 65026; Y++)        Table[Y] = (sqrtf(Y + 0.0f) + 0.5f);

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
			std::memcpy(Third, Second, (Width + 2) * Channel);
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, Channel);
			std::memcpy(Third + Channel, Src + (Y + 1) * Stride, Width * Channel);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1) * Channel, Src + (Y + 1) * Stride + (Width - 1) * Channel, Channel);
		}
		if (Channel == 1)
		{
			for (int X = 0; X < Width; X++)
			{
				int GX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
				int GY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
				LinePD[X] = Table[min(GX * GX + GY * GY, 65025)];
			}
		}
		else
		{
			for (int X = 0; X < Width * 3; X++)
			{
				int GX = First[X] - First[X + 6] + (Second[X] - Second[X + 6]) * 2 + Third[X] - Third[X + 6];
				int GY = First[X] + First[X + 6] + (First[X + 3] - Third[X + 3]) * 2 - Third[X] - Third[X + 6];
				LinePD[X] = Table[min(GX * GX + GY * GY, 65025)];
			}
		}
	}
	std::free(RowCopy);
	return true;
}


bool IM_SobelTable_Gray(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride)
{
	if ((Src == NULL) || (Dest == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)    return false;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1), Src + (Width - 1), 1);

	std::memcpy(First, Second, (Width + 2));                                                    //    第一行和第二行一样

	std::memcpy(Third, Src + Stride, 1);                                                    //    拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + (Width + 1), Src + Stride + (Width - 1), 1);

	int BlockSize = 16, Block = Width / BlockSize;

	unsigned char Table[65026];
	for (int Y = 0; Y < 65026; Y++)        Table[Y] = (sqrtf(Y + 0.0f) + 0.5f);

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
			std::memcpy(Third, Second, (Width + 2));
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1), Src + (Y + 1) * Stride + (Width - 1), 1);
		}
		for (int X = 0; X < Width; X++)
		{
			int GX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int GY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePD[X] = Table[min(GX * GX + GY * GY, 65025)];
		}
	}
	std::free(RowCopy);
	return true;
}


bool IM_SobelTable_Gray_sqrt_SSE(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride)
{
	if ((Src == NULL) || (Dest == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)    return false;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1), Src + (Width - 1), 1);

	std::memcpy(First, Second, (Width + 2));                                                    //    第一行和第二行一样

	std::memcpy(Third, Src + Stride, 1);                                                    //    拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + (Width + 1), Src + Stride + (Width - 1), 1);

	int BlockSize = 16, Block = Width / BlockSize;
	//
	unsigned char Table[65026];
	for (int Y = 0; Y < 65026; Y++) {
		Table[Y] = (sqrtf(Y + 0.0f) + 0.5f);
	}

	//
	__m128i Zero = _mm_setzero_si128();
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
			std::memcpy(Third, Second, (Width + 2));
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1), Src + (Y + 1) * Stride + (Width - 1), 1);
		}
		//
		int X;
		//[1]
		for (X = 0; X < Width; X += 8)
		{
			//[1]加载数据
			__m128i FirstP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X)), Zero);
			__m128i FirstP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 1)), Zero);
			__m128i FirstP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 2)), Zero);

			__m128i SecondP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X)), Zero);
			__m128i SecondP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X + 2)), Zero);

			__m128i ThirdP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X)), Zero);
			__m128i ThirdP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 1)), Zero);
			__m128i ThirdP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 2)), Zero);

			//[2]
			__m128i GX16 = _mm_abs_epi16(_mm_add_epi16(_mm_add_epi16(_mm_sub_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(SecondP0, SecondP2), 1)), _mm_sub_epi16(ThirdP0, ThirdP2)));
			__m128i GY16 = _mm_abs_epi16(_mm_sub_epi16(_mm_add_epi16(_mm_add_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(FirstP1, ThirdP1), 1)), _mm_add_epi16(ThirdP0, ThirdP2)));

			////sum_sqrt
			__m128i GXYL = _mm_unpacklo_epi16(GX16, GY16);
			__m128i GXYH = _mm_unpackhi_epi16(GX16, GY16);
			__m128i ResultL = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYL, GXYL))));
			__m128i ResultH = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYH, GXYH))));
			_mm_storel_epi64((__m128i *)(LinePD + X), _mm_srli_epi16(_mm_packus_epi16(_mm_packus_epi32(ResultL, ResultH), Zero), 2));

			//sum_abs
			//__m128i GXYL = _mm_unpacklo_epi16(GX16, GY16);
			//__m128i GXYH = _mm_unpackhi_epi16(GX16, GY16);
			//__m128i ResultL = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYL,GXYL))));
			//__m128i ResultH = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYH,GXYH))));
			//_mm_storel_epi64((__m128i *)(LinePD + X), _mm_packus_epi16(_mm_add_epi16(GX16, GY16), Zero));

		}
		//处理剩余
		for (; X < Width; X++) {
			int GX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int GY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePD[X] = Table[min(GX * GX + GY * GY, 65025)];
		}
	}
	std::free(RowCopy);
	return true;
}


bool IM_SobelTable_Gray_abs_SSE(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride)
{
	if ((Src == NULL) || (Dest == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)    return false;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1), Src + (Width - 1), 1);

	std::memcpy(First, Second, (Width + 2));                                                    //    第一行和第二行一样

	std::memcpy(Third, Src + Stride, 1);                                                    //    拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + (Width + 1), Src + Stride + (Width - 1), 1);

	int BlockSize = 16, Block = Width / BlockSize;
	//
	//unsigned char Table[65026];
	//for (int Y = 0; Y < 65026; Y++) {
	//	Table[Y] = (sqrtf(Y + 0.0f) + 0.5f);
	//}

	//
	__m128i Zero = _mm_setzero_si128();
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
			std::memcpy(Third, Second, (Width + 2));
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1), Src + (Y + 1) * Stride + (Width - 1), 1);
		}
		//
		int X;
		//[1]
		for (X = 0; X < Width; X += 8)
		{
			//[1]加载数据
			__m128i FirstP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X)), Zero);
			__m128i FirstP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 1)), Zero);
			__m128i FirstP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 2)), Zero);

			__m128i SecondP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X)), Zero);
			__m128i SecondP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X + 2)), Zero);

			__m128i ThirdP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X)), Zero);
			__m128i ThirdP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 1)), Zero);
			__m128i ThirdP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 2)), Zero);

			//[2]
			__m128i GX16 = _mm_srli_epi16(_mm_abs_epi16(_mm_add_epi16(_mm_add_epi16(_mm_sub_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(SecondP0, SecondP2), 1)), _mm_sub_epi16(ThirdP0, ThirdP2))), 2);
			__m128i GY16 = _mm_srli_epi16(_mm_abs_epi16(_mm_sub_epi16(_mm_add_epi16(_mm_add_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(FirstP1, ThirdP1), 1)), _mm_add_epi16(ThirdP0, ThirdP2))), 2);


			//sum_abs
			//__m128i GXYL = _mm_unpacklo_epi16(GX16, GY16);
			//__m128i GXYH = _mm_unpackhi_epi16(GX16, GY16);
			//__m128i ResultL = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYL,GXYL))));
			//__m128i ResultH = _mm_cvtps_epi32(_mm_sqrt_ps(_mm_cvtepi32_ps(_mm_madd_epi16(GXYH,GXYH))));
			_mm_storel_epi64((__m128i *)(LinePD + X), _mm_packus_epi16(_mm_add_epi16(GX16, GY16), Zero));

		}
		//处理剩余
		for (; X < Width; X++) {
			int GX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int GY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePD[X] = min((abs(GX) + abs(GY)) / 4, 255);
		}
	}
	std::free(RowCopy);
	return true;
}








bool IM_SobelTable_Gray_abs_SSE(unsigned char *Src, unsigned char *Dest_x, unsigned char *Dest_y, int Width, int Height, int Stride)
{
	if ((Src == NULL) || (Dest_x == NULL) || (Dest_y == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)    return false;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1), Src + (Width - 1), 1);

	std::memcpy(First, Second, (Width + 2));                                                    //    第一行和第二行一样

	std::memcpy(Third, Src + Stride, 1);                                                    //    拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + (Width + 1), Src + Stride + (Width - 1), 1);

	int BlockSize = 16, Block = Width / BlockSize;
	//
	//unsigned char Table[65026];
	//for (int Y = 0; Y < 65026; Y++) {
	//	Table[Y] = (sqrtf(Y + 0.0f) + 0.5f);
	//}

	//
	__m128i Zero = _mm_setzero_si128();
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src + Y * Stride;
		unsigned char *LinePD_x = Dest_x + Y * Stride;
		unsigned char *LinePD_y = Dest_y + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			std::memcpy(Third, Second, (Width + 2));
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1), Src + (Y + 1) * Stride + (Width - 1), 1);
		}
		//
		int X = 0;
		//[1]
		for (; X < Width; X += 8)
		{
			//[1]加载数据
			__m128i FirstP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X)), Zero);
			__m128i FirstP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 1)), Zero);
			__m128i FirstP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 2)), Zero);

			__m128i SecondP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X)), Zero);
			__m128i SecondP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X + 2)), Zero);

			__m128i ThirdP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X)), Zero);
			__m128i ThirdP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 1)), Zero);
			__m128i ThirdP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 2)), Zero);

			//[2]
			__m128i GX16 = _mm_abs_epi16(_mm_add_epi16(_mm_add_epi16(_mm_sub_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(SecondP0, SecondP2), 1)), _mm_sub_epi16(ThirdP0, ThirdP2)));
			__m128i GY16 = _mm_abs_epi16(_mm_sub_epi16(_mm_add_epi16(_mm_add_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(FirstP1, ThirdP1), 1)), _mm_add_epi16(ThirdP0, ThirdP2)));


			//sum_abs
			_mm_storel_epi64((__m128i *)(LinePD_x + X), _mm_packus_epi16(_mm_srli_epi16(GX16, 1), Zero));
			_mm_storel_epi64((__m128i *)(LinePD_y + X), _mm_packus_epi16(_mm_srli_epi16(GY16, 1), Zero));

		}
		//处理剩余
		for (; X < Width; X++) {
			int GX = (First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2]) / 2;
			int GY = (First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2]) / 2;
			LinePD_x[X] = max(min(abs(GX), 255),0);
			LinePD_y[X] = max(min(abs(GY), 255),0);
		}
	}
	std::free(RowCopy);
	return true;
}








bool IM_SobelTable_Gray_abs_SSE(unsigned char *Src, float *Dest_x, float *Dest_y, int Width, int Height, int Stride)
{
	if ((Src == NULL) || (Dest_x == NULL) || (Dest_y == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)    return false;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1), Src + (Width - 1), 1);

	std::memcpy(First, Second, (Width + 2));                                                    //    第一行和第二行一样

	std::memcpy(Third, Src + Stride, 1);                                                    //    拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + (Width + 1), Src + Stride + (Width - 1), 1);

	int BlockSize = 16, Block = Width / BlockSize;
	//
	//unsigned char Table[65026];
	//for (int Y = 0; Y < 65026; Y++) {
	//	Table[Y] = (sqrtf(Y + 0.0f) + 0.5f);
	//}

	//
	__m128i Zero = _mm_setzero_si128();
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src + Y * Stride;
		float *LinePD_x = Dest_x + Y * Stride;
		float *LinePD_y = Dest_y + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			std::memcpy(Third, Second, (Width + 2));
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1), Src + (Y + 1) * Stride + (Width - 1), 1);
		}
		//
		int X = 0;
		//处理剩余
		for (; X < Width; X++) {
			float GX = 0.25*((int)First[X] - (int)First[X + 2] + ((int)Second[X] - (int)Second[X + 2]) * 2 + (int)Third[X] - (int)Third[X + 2]);
			float GY = 0.25*((int)First[X] - (int)Third[X] + ((int)First[X + 1] - (int)Third[X + 1]) * 2 + (int)First[X + 2] - (int)Third[X + 2]);
			LinePD_x[X] = GX;
			LinePD_y[X] = GY;
		}
	}
	std::free(RowCopy);
	return true;
}




bool IM_SobelTable_Gray_abs_SSE(unsigned char *Src, short int *Dest_x, short int *Dest_y, int Width, int Height, int Stride)
{
	if ((Src == NULL) || (Dest_x == NULL) || (Dest_y == NULL))            return false;
	if ((Width <= 0) || (Height <= 0))                return false;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)    return false;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);                                                    //    拷贝数据到中间位置
	std::memcpy(Second + (Width + 1), Src + (Width - 1), 1);

	std::memcpy(First, Second, (Width + 2));                                                    //    第一行和第二行一样

	std::memcpy(Third, Src + Stride, 1);                                                    //    拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + (Width + 1), Src + Stride + (Width - 1), 1);

	int BlockSize = 16, Block = Width / BlockSize;
	//
	__m128i Zero = _mm_setzero_si128();

	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src + Y * Stride;
		short int *LinePD_x = Dest_x + Y * Stride;
		short int *LinePD_y = Dest_y + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			std::memcpy(Third, Second, (Width + 2));
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);                            //    由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			std::memcpy(Third + (Width + 1), Src + (Y + 1) * Stride + (Width - 1), 1);
		}
		//
		int X = 0;
		for (; X < Width-7; X += 8){
			//[1]加载数据
			__m128i FirstP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X)), Zero);
			__m128i FirstP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 1)), Zero);
			__m128i FirstP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(First + X + 2)), Zero);
			//
			__m128i SecondP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X)), Zero);
			__m128i SecondP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Second + X + 2)), Zero);
			//
			__m128i ThirdP0 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X)), Zero);
			__m128i ThirdP1 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 1)), Zero);
			__m128i ThirdP2 = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(Third + X + 2)), Zero);
			//
			//[2]
			__m128i GX16 = _mm_add_epi16(_mm_add_epi16(_mm_sub_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(SecondP0, SecondP2), 1)), _mm_sub_epi16(ThirdP0, ThirdP2));
			__m128i GY16 = _mm_sub_epi16(_mm_add_epi16(_mm_add_epi16(FirstP0, FirstP2), _mm_slli_epi16(_mm_sub_epi16(FirstP1, ThirdP1), 1)), _mm_add_epi16(ThirdP0, ThirdP2));
			//
			//sum_abs
			_mm_storeu_si128((__m128i *)(LinePD_x + X), GX16);
			_mm_storeu_si128((__m128i *)(LinePD_y + X), GY16);
		}
		//
		//处理剩余
		for (; X < Width; X++) {
			short int GX = ((int)First[X] - (int)First[X + 2] + ((int)Second[X] - (int)Second[X + 2]) * 2 + (int)Third[X] - (int)Third[X + 2]);
			short int GY = ((int)First[X] - (int)Third[X] + ((int)First[X + 1] - (int)Third[X + 1]) * 2 + (int)First[X + 2] - (int)Third[X + 2]);
			LinePD_x[X] = GX;
			LinePD_y[X] = GY;
		}
	}
	std::free(RowCopy);
	return true;
}







inline float _mm_extract_pf(__m128 a, int Index)
{
	int V = 0;
	if (Index == 0)
		V = _mm_extract_ps(a, 0);
	else if (Index == 1)
		V = _mm_extract_ps(a, 1);
	else if (Index == 2)
		V = _mm_extract_ps(a, 2);
	else
		V = _mm_extract_ps(a, 3);
	return *((float *)&(V));
}


