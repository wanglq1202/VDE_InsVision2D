#include"pch.h"
#include "InsBlobConnection.h"


/// <summary>
/// 按照Tile方式进行数据的扩展，得到扩展后在原尺寸中的位置，以0为下标。
/// </summary>
int IM_GetMirrorPos(int Length, int Pos)
{
	if (Pos < 0)
		return -Pos;
	else if (Pos >= Length)
		return Length + Length - Pos - 2;
	else
		return Pos;
}

void FillLeftAndRight_Mirror_C(int *Array, int Length, int Radius)
{
	for (int X = 0; X < Radius; X++)
	{
		Array[X] = Array[Radius + Radius - X];
		Array[Radius + Length + X] = Array[Radius + Length - X - 2];
	}
}


void FillLeftAndRight_Mirror_SSE(int *Array, int Length, int Radius)
{
	int BlockSize = 4, Block = Radius / BlockSize;
	//
	for (int X = 0; X < Block * BlockSize; X += BlockSize)
	{
		__m128i SrcV1 = _mm_loadu_si128((__m128i *)(Array + Radius + Radius - X - 3));
		__m128i SrcV2 = _mm_loadu_si128((__m128i *)(Array + Radius + Length - X - 5));
		_mm_storeu_si128((__m128i *)(Array + X), _mm_shuffle_epi32(SrcV1, _MM_SHUFFLE(0, 1, 2, 3)));
		_mm_storeu_si128((__m128i *)(Array + Radius + Length + X), _mm_shuffle_epi32(SrcV2, _MM_SHUFFLE(0, 1, 2, 3)));
	}
	//　　处理剩余不能被SSE优化的数据
}


int SumofArray_C(int *Array, int Length)
{
	int Sum = 0;
	for (int X = 0; X < Length; X++)
	{
		Sum += Array[X];
	}
	return Sum;
}


//int SumofArray_SSE(int *Array, int Length)
//{
//	int BlockSize = 8, Block = Length / BlockSize;
//	__m128i Sum1 = _mm_setzero_si128();
//	__m128i Sum2 = _mm_setzero_si128();
//	for (int X = 0; X < Block * BlockSize; X += BlockSize)
//	{
//		Sum1 = _mm_add_epi32(Sum1, _mm_loadu_si128((__m128i *)(Array + X + 0)));
//		Sum2 = _mm_add_epi32(Sum2, _mm_loadu_si128((__m128i *)(Array + X + 4)));
//	}
//	int Sum = SumI32(_mm_add_epi32(Sum1, Sum2));
//	//　　处理剩余不能被SSE优化的数据
//	return Sum;
//}


/// <summary>
/// 将整数限幅到字节数据类型。
/// </summary>
inline unsigned char IM_ClampToByte(int Value)            //    现代PC还是这样直接写快些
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
/// 将整数限幅到ushort数据类型。
/// </summary>
inline ushort IM_ClampToUshort(int Value)            //    现代PC还是这样直接写快些
{
	if (Value < 0)
		return 0;
	else if (Value > 65535)
		return 65535;
	else
		return (ushort)Value;
	//return ((Value | ((signed int)(255 - Value) >> 31)) & ~((signed int)Value >> 31));
}

//    Convert 4 32-bit integer values to 4 unsigned char values.
void _mm_storesi128_4char(__m128i Src, unsigned char *Dest)
{
	__m128i T = _mm_packs_epi32(Src, Src);
	T = _mm_packus_epi16(T, T);
	*((int*)Dest) = _mm_cvtsi128_si32(T);
}




bool InsBlobConnection::IM_BoxBlur_8grey(const cv::Mat& ImageInput, cv::Mat& ImageResult, int Radius)
{
	ImageResult = cv::Mat(ImageInput.size(), ImageInput.type());
	//
	unsigned char *Src = ImageInput.data;
	unsigned char *Dest = ImageResult.data;
	int Width = ImageInput.cols;
	int Height = ImageInput.rows;
	int Stride = ImageInput.step;
	//
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))                    return 0;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))        return 0;
	if (Radius < 1)                                            return 0;
	if ((Channel != 1) && (Channel != 3) && (Channel != 4))    return 0;

	Radius = min(min(Radius, Width - 1), Height - 1);        //    由于镜像的需求，要求半径不能大于宽度或高度-1的数据

	int SampleAmount = (2 * Radius + 1) * (2 * Radius + 1);
	float Inv = 1.0 / SampleAmount;

	int *ColValue = (int *)malloc((Width + Radius + Radius) * (Channel == 1 ? Channel : 4) * sizeof(int));
	int *ColOffset = (int *)malloc((Height + Radius + Radius) * sizeof(int));
	if ((ColValue == NULL) || (ColOffset == NULL))
	{
		if (ColValue != NULL)    free(ColValue);
		if (ColOffset != NULL)    free(ColOffset);
		return 0;
	}
	for (int Y = 0; Y < Height + Radius + Radius; Y++)
		ColOffset[Y] = IM_GetMirrorPos(Height, Y - Radius);

	if (Channel == 1)
	{
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePD = Dest + Y * Stride;
			if (Y == 0)
			{
				memset(ColValue + Radius, 0, Width * sizeof(int));
				//for (int Z = -Radius; Z <= Radius; Z++)
				//{
				//	unsigned char *LinePS = Src + ColOffset[Z + Radius] * Stride;
				//	for (int X = 0; X < Width; X++)
				//	{
				//		ColValue[X + Radius] += LinePS[X];                                            //    更新列数据
				//	}
				//}
				for (int Z = -Radius; Z <= Radius; Z++)
				{
					unsigned char *LinePS = Src + ColOffset[Z + Radius] * Stride;
					int BlockSize = 8, Block = Width / BlockSize;
					int X;
					for (X = 0; X < Block * BlockSize; X += BlockSize)
					{
						int *DestP = ColValue + X + Radius;
						__m128i Sample = _mm_cvtepu8_epi16(_mm_loadl_epi64((__m128i *)(LinePS + X)));
						_mm_storeu_si128((__m128i *)DestP, _mm_add_epi32(_mm_loadu_si128((__m128i *)DestP), _mm_cvtepi16_epi32(Sample)));
						_mm_storeu_si128((__m128i *)(DestP + 4), _mm_add_epi32(_mm_loadu_si128((__m128i *)(DestP + 4)), _mm_unpackhi_epi16(Sample, _mm_setzero_si128())));
					}
					//处理剩余不能被SSE优化的数据
					for (; X < Width; X++)
					{
						ColValue[X + Radius] += LinePS[X];                                            //    更新列数据
					}

				}
			}
			else
			{
				unsigned char *RowMoveOut = Src + ColOffset[Y - 1] * Stride;                //    即将减去的那一行的首地址
				unsigned char *RowMoveIn = Src + ColOffset[Y + Radius + Radius] * Stride;    //    即将加上的那一行的首地址
				//for (int X = 0; X < Width; X++)
				//{
				//	ColValue[X + Radius] -= RowMoveOut[X] - RowMoveIn[X];                                            //    更新列数据
				//}
				int BlockSize = 8, Block = Width / BlockSize;
				__m128i Zero = _mm_setzero_si128();
				int X;
				for (X = 0; X < Block * BlockSize; X += BlockSize)
				{
					int *DestP = ColValue + X + Radius;
					__m128i MoveOut = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(RowMoveOut + X)), Zero);
					__m128i MoveIn = _mm_unpacklo_epi8(_mm_loadl_epi64((__m128i *)(RowMoveIn + X)), Zero);
					__m128i Diff = _mm_sub_epi16(MoveIn, MoveOut);                        //    注意这个有负数也有正数的，有负数时转换为32位是不能用_mm_unpackxx_epi16体系的函数
					_mm_storeu_si128((__m128i *)DestP, _mm_add_epi32(_mm_loadu_si128((__m128i *)DestP), _mm_cvtepi16_epi32(Diff)));
					_mm_storeu_si128((__m128i *)(DestP + 4), _mm_add_epi32(_mm_loadu_si128((__m128i *)(DestP + 4)), _mm_cvtepi16_epi32(_mm_srli_si128(Diff, 8))));
				}
				//处理剩余不能被SSE优化的数据
				for (; X < Width; X++)
				{
					ColValue[X + Radius] -= RowMoveOut[X] - RowMoveIn[X];                                            //    更新列数据
				}
			}
			FillLeftAndRight_Mirror_SSE(ColValue, Width, Radius);                //    镜像填充左右数据
			int LastSum = SumofArray_C(ColValue, Radius * 2 + 1);                //    处理每行第一个数据
			LinePD[0] = IM_ClampToByte(LastSum * Inv);
			//for (int X = 1; X < Width; X++)
			//{
			//	int NewSum = LastSum - ColValue[X - 1] + ColValue[X + Radius + Radius];
			//	LinePD[X] = IM_ClampToByte(NewSum * Inv);
			//	LastSum = NewSum;
			//}
			////
			int BlockSize = 4, Block = (Width - 1) / BlockSize;
			__m128i OldSum = _mm_set1_epi32(LastSum);
			__m128 Inv128 = _mm_set1_ps(Inv);
			int X;
			for (X = 1; X < Block * BlockSize + 1; X += BlockSize)
			{
				__m128i ColValueOut = _mm_loadu_si128((__m128i *)(ColValue + X - 1));
				__m128i ColValueIn = _mm_loadu_si128((__m128i *)(ColValue + X + Radius + Radius));
				__m128i ColValueDiff = _mm_sub_epi32(ColValueIn, ColValueOut);                            //    P3 P2 P1 P0                                                
				__m128i Value_Temp = _mm_add_epi32(ColValueDiff, _mm_slli_si128(ColValueDiff, 4));        //    P3+P2 P2+P1 P1+P0 P0
				__m128i Value = _mm_add_epi32(Value_Temp, _mm_slli_si128(Value_Temp, 8));                 //    P3+P2+P1+P0 P2+P1+P0 P1+P0 P0
				__m128i NewSum = _mm_add_epi32(OldSum, Value);
				OldSum = _mm_shuffle_epi32(NewSum, _MM_SHUFFLE(3, 3, 3, 3));                              //    重新赋值为最新值
				__m128 Mean = _mm_mul_ps(_mm_cvtepi32_ps(NewSum), Inv128);
				_mm_storesi128_4char(_mm_cvtps_epi32(Mean), LinePD + X);
			}
			for (; X < Width; X++)
			{
				int NewSum = LastSum - ColValue[X - 1] + ColValue[X + Radius + Radius];
				LinePD[X] = IM_ClampToByte(NewSum * Inv);
				LastSum = NewSum;
			}
		}
	}
	free(ColValue);
	free(ColOffset);
	return 1;
}









bool InsBlobConnection::IM_BoxBlur_16grey(const cv::Mat& ImageInput, cv::Mat& ImageResult, int Radius)
{
	cv::blur(ImageInput, ImageResult, cv::Size(Radius, Radius));
	return 1;
}