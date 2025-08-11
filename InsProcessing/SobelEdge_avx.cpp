#include"SobelEdgeTool.h"
#include <immintrin.h>



bool IM_SobelTable_Gray_abs_AVX(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride)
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
	__m256i Zero = _mm256_setzero_si256();
	__m128i Zero_128 = _mm_setzero_si128();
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
		for (X = 0; X < Width; X += 16)
		{
			//[1]加载数据
			__m256i FirstP0 = _mm256_unpacklo_epi8(_mm256_load_si256((__m256i *)(First + X)), Zero);
			__m256i FirstP1 = _mm256_unpacklo_epi8(_mm256_load_si256((__m256i *)(First + X + 1)), Zero);
			__m256i FirstP2 = _mm256_unpacklo_epi8(_mm256_load_si256((__m256i *)(First + X + 2)), Zero);

			__m256i SecondP0 = _mm256_unpacklo_epi8(_mm256_load_si256((__m256i *)(Second + X)), Zero);
			__m256i SecondP2 = _mm256_unpacklo_epi8(_mm256_load_si256((__m256i *)(Second + X + 2)), Zero);

			__m256i ThirdP0 = _mm256_unpacklo_epi8(_mm256_load_si256((__m256i *)(Third + X)), Zero);
			__m256i ThirdP1 = _mm256_unpacklo_epi8(_mm256_load_si256((__m256i *)(Third + X + 1)), Zero);
			__m256i ThirdP2 = _mm256_unpacklo_epi8(_mm256_load_si256((__m256i *)(Third + X + 2)), Zero);

			//[2]
			__m256i GX16 = _mm256_abs_epi16(_mm256_add_epi16(_mm256_add_epi16(_mm256_sub_epi16(FirstP0, FirstP2), _mm256_slli_epi16(_mm256_sub_epi16(SecondP0, SecondP2), 1)), _mm256_sub_epi16(ThirdP0, ThirdP2)));
			__m256i GY16 = _mm256_abs_epi16(_mm256_sub_epi16(_mm256_add_epi16(_mm256_add_epi16(FirstP0, FirstP2), _mm256_slli_epi16(_mm256_sub_epi16(FirstP1, ThirdP1), 1)), _mm256_add_epi16(ThirdP0, ThirdP2)));


			//sum_abs
			__m256i GXY = _mm256_add_epi16(GX16, GY16);
			__m128i Resultt1 = _mm256_extractf128_si256(GXY, 0);
			__m128i Resultt2 = _mm256_extractf128_si256(GXY, 1);
			_mm_storel_epi64((__m128i *)(LinePD + X), _mm_packus_epi16(Resultt1, Zero_128));
			_mm_storel_epi64((__m128i *)(LinePD + X + 8), _mm_packus_epi16(Resultt2, Zero_128));
			//_mm256_storel_epi64((__m128i *)(LinePD + X), _mm_packus_epi16(_mm_add_epi16(GX16, GY16), Zero));

		}
		//处理剩余
		for (; X < Width; X++) {
			int GX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int GY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePD[X] = min(abs(GX) + abs(GY), 255);
		}
	}
	std::free(RowCopy);
	return true;
}



__m256  _mm256_atan_f32_return(const __m256 &y, const __m256 & x)
{
	__m256 m256SignMask = _mm256_set1_ps(-0.0f);
	__m256 m256Epsilon = _mm256_set1_ps((float)DBL_EPSILON);
	__m256 m256P7 = _mm256_set1_ps(atan2_p7);
	__m256 m256P1 = _mm256_set1_ps(atan2_p1);
	__m256 m256P3 = _mm256_set1_ps(atan2_p3);
	__m256 m256P5 = _mm256_set1_ps(atan2_p5);
	__m256 m256SignMask1 = _mm256_set1_ps(-2);
	__m256 m256PI = _mm256_set1_ps(PI);
	__m256 m256One = _mm256_set1_ps(1.0f);
	__m256 m256PI4 = _mm256_set1_ps((float)(-PI / 4));
	__m256 m256Zero = _mm256_set1_ps(0.0f);
	__m256 m256Step = _mm256_set1_ps(255.f / (PI * 2));
	__m256 m256Futwo = _mm256_set1_ps(-2.f);



	// 求绝对值
	__m256 m256AbsX = _mm256_andnot_ps(m256SignMask, x);
	__m256 m256AbsY = _mm256_andnot_ps(m256SignMask, y);

	// 求最大最小值
	__m256 m256MaxXY = _mm256_max_ps(m256AbsX, m256AbsY);
	__m256 m256MinXY = _mm256_min_ps(m256AbsX, m256AbsY);

	// 计算C C^2 以及 a
	__m256 m256C = _mm256_div_ps(m256MinXY, _mm256_add_ps(m256MaxXY, m256Epsilon));
	__m256 m256C2 = _mm256_mul_ps(m256C, m256C);
	__m256 m256A;
	m256A = _mm256_add_ps(_mm256_mul_ps(m256P7, m256C2), m256P5);
	m256A = _mm256_add_ps(_mm256_mul_ps(m256A, m256C2), m256P3);
	m256A = _mm256_add_ps(_mm256_mul_ps(m256A, m256C2), m256P1);
	m256A = _mm256_mul_ps(m256A, m256C);

	// 代替if(ax >= ay)
	__m256 m256LessThan1 = _mm256_and_ps(_mm256_cmp_ps(m256AbsX, m256AbsY, _CMP_LT_OS), m256SignMask1);
	__m256 m256LessThan2 = _mm256_add_ps(m256LessThan1, m256One);
	m256A = _mm256_add_ps(_mm256_mul_ps(m256LessThan1, m256PI4), _mm256_mul_ps(m256LessThan2, m256A));

	// 代替 if(x < 0) 以及 if(y < 0)
	__m256 m256XLessThan01 = _mm256_and_ps(_mm256_cmp_ps(x, m256Zero, _CMP_LT_OS), m256One);
	__m256 m256XLessThan0 = _mm256_and_ps(_mm256_cmp_ps(x, m256Zero, _CMP_LT_OS), m256Futwo);
	__m256 m256YLessThan0 = _mm256_and_ps(_mm256_cmp_ps(y, m256Zero, _CMP_LT_OS), m256Futwo);
	m256XLessThan0 = _mm256_add_ps(m256XLessThan0, m256One);
	m256YLessThan0 = _mm256_add_ps(m256YLessThan0, m256One);
	m256A = _mm256_add_ps(_mm256_mul_ps(m256XLessThan01, m256PI), _mm256_mul_ps(m256XLessThan0, m256A));
	m256A = _mm256_mul_ps(m256YLessThan0, m256A);
	m256A = _mm256_add_ps(m256A, m256PI);
	m256A = _mm256_mul_ps(m256A, m256Step);

	return m256A;
}






void SobelEdgeTool::Sobelfilter_angle_AVX(cv::Mat &imageinput, cv::Mat& result, cv::Mat& resultangle) {
	if (imageinput.channels() != 1) {
		return;
	}
	//
	double start1 = static_cast<double>(cv::getTickCount());



	double dx = 0, dy = 0;
	double v = 0, vx, vy;
	//
	//开始sobel处理
	cv::Mat input;
	if (this->flagMask == 0) {
		input = imageinput;
	}
	else {
		cv::Rect rect_range = this->maskrect.Trans();
		if (rect_range.x >= 1) {
			rect_range.x -= 1;
			rect_range.width += 1;
		}
		if (rect_range.x + rect_range.width <= imageinput.cols - 2) {
			rect_range.width += 1;
		}
		if (rect_range.y >= 1) {
			rect_range.y -= 1;
			rect_range.height += 1;
		}
		if (rect_range.y + rect_range.height <= imageinput.rows - 2) {
			rect_range.height += 1;
		}
		//
		input = imageinput(rect_range).clone();
	}
	cv::Mat result_x = cv::Mat(input.size(), CV_16SC1);
	cv::Mat result_y = cv::Mat(input.size(), CV_16SC1);


	time1 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//
	IM_SobelTable_Gray_abs_SSE(input.data, result_x.ptr<short int>(0), result_y.ptr<short int>(0), input.cols, input.rows, input.step);



	time2 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//【计算结果图像】
	__m128 four = _mm_set1_ps(4.0f);
	__m128i m128iZero = _mm_setzero_si128();
	const __m128 threshold = _mm_set1_ps(1e-5f);      // 全部设置为 1e-5
	const __m128 default_value = _mm_set1_ps(128.0f); // 全部设置为 128
	const __m128 zero = _mm_setzero_ps();             // 全部设置为 0
	const __m128 max_value = _mm_set1_ps(255.0f);     // 全部设置为 255
	//
	__m256 four256 = _mm256_set1_ps(4.0f);
	__m256i m256iZero = _mm256_setzero_si256();
	const __m256 threshold256 = _mm256_set1_ps(1e-5f);      // 全部设置为 1e-5
	const __m256 default_value256 = _mm256_set1_ps(128.0f); // 全部设置为 128
	const __m256 zero256 = _mm256_setzero_ps();             // 全部设置为 0
	const __m256 max_value256 = _mm256_set1_ps(255.0f);     // 全部设置为 255
	//
	result = cv::Mat(input.rows - 2, input.cols - 2, input.type());
	resultangle = cv::Mat(input.rows - 2, input.cols - 2, input.type());
	//
	int height = result.rows;
	int width = result.cols;
	//
	float stepangle = (256.0 / (PI * 2));
	alignas(16) int temp[8]; // 用于存储转换后的整数
//#pragma omp parallel for private(temp)
	for (int r = 0; r < height; r++) {
		short int * gxdata = result_x.ptr<short int>(r + 1);
		short int * gydata = result_y.ptr<short int>(r + 1);
		//
		uchar* resultdata = result.ptr<uchar>(r);
		uchar* resultangledata = resultangle.ptr<uchar>(r);
		//
		int c = 0;
		//
		for (; c < width - 9; c += 8) {
			__m128i gx_s = _mm_loadu_si128((__m128i*)(gxdata + c + 1));
			__m128i gy_s = _mm_loadu_si128((__m128i*)(gydata + c + 1));
			//
			__m256 gx_float = _mm256_cvtepi32_ps(_mm256_cvtepi16_epi32(gx_s));
			__m256 gy_float = _mm256_cvtepi32_ps(_mm256_cvtepi16_epi32(gy_s));
			//【1】梯度图
			__m256 r_float = _mm256_div_ps(_mm256_sqrt_ps(_mm256_add_ps(_mm256_mul_ps(gx_float, gx_float), _mm256_mul_ps(gy_float, gy_float))), four256);
			__m256i r_int = _mm256_cvttps_epi32(r_float);
			//
			_mm_storeu_si128((__m128i*)(resultdata + c), _mm_shuffle_epi8(_mm256_castsi256_si128(r_int), movesobel));
			_mm_storeu_si128((__m128i*)(resultdata + c + 4), _mm_shuffle_epi8(_mm256_extracti128_si256(r_int, 1), movesobel));
			//【2】角度图
			__m256 arctan_float = _mm256_atan_f32_return(gy_float, gx_float);
			//
			__m256 abs_gy = _mm256_andnot_ps(_mm256_set1_ps(-0.0f), gy_float);
			__m256 mask = _mm256_cmp_ps(abs_gy, threshold256, _CMP_LT_OS);
			__m256 result_float = _mm256_blendv_ps(arctan_float, default_value256, mask);
			result_float = _mm256_max_ps(zero256, _mm256_min_ps(max_value256, result_float));
			__m256i result_int = _mm256_cvtps_epi32(result_float);
			//
			_mm256_storeu_si256((__m256i*)temp, result_int);
			for (int i = 0; i < 8; ++i) {
				resultangledata[c + i] = static_cast<uint8_t>(temp[i]);
			}
		}
		for (; c < width; c++) {
			short int  gx = gxdata[c + 1];
			short int  gy = gydata[c + 1];
			resultdata[c] = sqrt(gx*gx + gy * gy) / 4;
			//
			float angletemp;
			if (abs(gy) < 1e-5) {
				resultangledata[c] = 128;
			}
			else {
				float angletemp = (atan2(gy, gx) + PI) * stepangle;
				resultangledata[c] = max(0, min(255, (int)angletemp));
			}
		}
	}



	time3 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());
}


//__m256 m256SignMask = _mm256_set1_ps(-0.0f);
//__m256 m256SignMask1 = _mm256_set1_ps(-2);
//__m256 m256SignMinus1 = _mm256_set1_ps(-1);
//__m256 m256Epsilon = _mm256_set1_ps((float)DBL_EPSILON);
//__m256 m256P1 = _mm256_set1_ps(atan2_p1);
//__m256 m256P3 = _mm256_set1_ps(atan2_p3);
//__m256 m256P5 = _mm256_set1_ps(atan2_p5);
//__m256 m256P7 = _mm256_set1_ps(atan2_p7);
//__m256 m256PI4 = _mm256_set1_ps((float)(-PI / 4));
//__m256 m256Zero = _mm256_set1_ps(0.0f);
//__m256 m256One = _mm256_set1_ps(1.0f);
//__m256 m256Futwo = _mm256_set1_ps(-2.f);
//__m256 m256PI = _mm256_set1_ps(PI);
//__m256 m256Step = _mm256_set1_ps(255.f / (PI * 2));

