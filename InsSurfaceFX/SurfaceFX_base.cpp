# include"pch.h"
# include"SurfaceFX_base.h"






//	将大于0的浮点数四舍五入然后限幅至字节范围内。
inline unsigned char SurfaceFX_Base::IM_ClampFHtoByte(float Value)
{
	int V = (int)(Value + 0.5f);
	if (V > 255)
		return 255;
	else
		return (unsigned char)V;
}






//	将整形的Value值限定在Min和Max内,可取Min或者Max的值。
inline int  SurfaceFX_Base::IM_ClampI(int Value, int Min, int Max)
{
	if (Value < Min)
		return Min;
	else if (Value > Max)
		return Max;
	else
		return Value;
}






//	将整数限幅到字节数据类型。
inline unsigned char  SurfaceFX_Base::IM_ClampToByte(int Value)			//	现代PC还是这样直接写快些
{
	if (Value < 0)
		return 0;
	else if (Value > 255)
		return 255;
	else
		return (unsigned char)Value;
}






inline float  SurfaceFX_Base::_mm_extract_pf(__m128 a, int Index)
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




//	四个浮点数的除法a/b，如果b中某个分量为0，则对应位置返回0值
inline __m128  SurfaceFX_Base::_mm_divz_ps(__m128 a, __m128 b)
{
	return _mm_and_ps(_mm_div_ps(a, b), _mm_cmpneq_ps(b, _mm_setzero_ps()));
}




//	3X3矩阵求逆
int  SurfaceFX_Base::IM_InvMatrix3X3(float *A, float *InvA)
{
	float A0 = A[0], A1 = A[1], A2 = A[2];
	float A3 = A[3], A4 = A[4], A5 = A[5];
	float A6 = A[6], A7 = A[7], A8 = A[8];
	float T = A0 * A4 * A8 - A0 * A5 * A7 - A1 * A3 * A8 + A1 * A5 * A6 + A2 * A3 * A7 - A2 * A4 * A6;
	if (T < 0.0000001f)	return false;
	float Inv = 1.0f / T;
	InvA[0] = (A4 * A8 - A5 * A7) * Inv;
	InvA[1] = -(A1 * A8 - A2 * A7) * Inv;
	InvA[2] = (A1 * A5 - A2 * A4) * Inv;
	InvA[3] = -(A3 * A8 - A5 * A6) * Inv;
	InvA[4] = (A0 * A8 - A2 * A6) * Inv;
	InvA[5] = -(A0 * A5 - A2 * A3) * Inv;
	InvA[6] = (A3 * A7 - A4 * A6) * Inv;
	InvA[7] = -(A0 * A7 - A1 * A6) * Inv;
	InvA[8] = (A0 * A4 - A1 * A3) * Inv;
	return 1;
}

bool  SurfaceFX_Base::IM_InvMatrix3X3(vector<float> A, vector<float>& InvA)
{
	float A0 = A[0], A1 = A[1], A2 = A[2];
	float A3 = A[3], A4 = A[4], A5 = A[5];
	float A6 = A[6], A7 = A[7], A8 = A[8];
	float T = A0 * A4 * A8 - A0 * A5 * A7 - A1 * A3 * A8 + A1 * A5 * A6 + A2 * A3 * A7 - A2 * A4 * A6;
	if (T < 0.0000001f)	return false;
	float Inv = 1.0f / T;
	InvA[0] = (A4 * A8 - A5 * A7) * Inv;
	InvA[1] = -(A1 * A8 - A2 * A7) * Inv;
	InvA[2] = (A1 * A5 - A2 * A4) * Inv;
	InvA[3] = -(A3 * A8 - A5 * A6) * Inv;
	InvA[4] = (A0 * A8 - A2 * A6) * Inv;
	InvA[5] = -(A0 * A5 - A2 * A3) * Inv;
	InvA[6] = (A3 * A7 - A4 * A6) * Inv;
	InvA[7] = -(A0 * A7 - A1 * A6) * Inv;
	InvA[8] = (A0 * A4 - A1 * A3) * Inv;
	return true;
}

bool  SurfaceFX_Base::IM_InvMatrix3X3(vector<vector<float>> A, vector<vector<float>>& InvA)
{
	float A0 = A[0][0], A1 = A[0][1], A2 = A[0][2];
	float A3 = A[1][0], A4 = A[1][1], A5 = A[1][2];
	float A6 = A[2][0], A7 = A[2][1], A8 = A[2][2];
	float T = A0 * A4 * A8 - A0 * A5 * A7 - A1 * A3 * A8 + A1 * A5 * A6 + A2 * A3 * A7 - A2 * A4 * A6;
	if (T < 0.0000001f)	return false;
	float Inv = 1.0f / T;
	InvA[0][0] = (A4 * A8 - A5 * A7) * Inv;
	InvA[0][1] = -(A1 * A8 - A2 * A7) * Inv;
	InvA[0][2] = (A1 * A5 - A2 * A4) * Inv;
	InvA[1][0] = -(A3 * A8 - A5 * A6) * Inv;
	InvA[1][1] = (A0 * A8 - A2 * A6) * Inv;
	InvA[1][2] = -(A0 * A5 - A2 * A3) * Inv;
	InvA[2][0] = (A3 * A7 - A4 * A6) * Inv;
	InvA[2][1] = -(A0 * A7 - A1 * A6) * Inv;
	InvA[2][2] = (A0 * A4 - A1 * A3) * Inv;
	return true;
}





//	计算长度为Length的浮点版本数据的最大值和最小值
void SurfaceFX_Base::IM_GetMinMaxValue(float *Src, int Length, float &Min, float &Max)
{
	int BlockSize = 4, Block = Length / BlockSize;
	__m128 MinValue = _mm_set1_ps(+3.402823e38f);
	__m128 MaxValue = _mm_set1_ps(-3.402823e38f);
	for (int Y = 0; Y < Block * BlockSize; Y += BlockSize)
	{
		__m128 SrcV = _mm_loadu_ps(Src + Y);
		MinValue = _mm_min_ps(MinValue, SrcV);
		MaxValue = _mm_max_ps(MaxValue, SrcV);
	}
	Min = IM_Min(IM_Min(_mm_extract_pf(MinValue, 0), _mm_extract_pf(MinValue, 1)), IM_Min(_mm_extract_pf(MinValue, 2), _mm_extract_pf(MinValue, 3)));
	Max = IM_Max(IM_Max(_mm_extract_pf(MaxValue, 0), _mm_extract_pf(MaxValue, 1)), IM_Max(_mm_extract_pf(MaxValue, 2), _mm_extract_pf(MaxValue, 3)));

	for (int Y = Block * BlockSize; Y < Length; Y++)
	{
		if (Min > Src[Y])	Min = Src[Y];
		if (Max < Src[Y])	Max = Src[Y];
	}
}





int  SurfaceFX_Base::IM_Vector2_To_Image(const cv::Mat& GradientX, const cv::Mat& GradientY, cv::Mat& ImageResult)
{

	int Width = GradientX.cols;
	int Height = GradientX.rows;
	__m128 ones = _mm_set_ps1(1);

	ImageResult = cv::Mat(cv::Size(Width, Height), CV_32FC1);
	for (int r = 0; r < Height; r++) {
		const float* GradientX_data = GradientX.ptr<float>(r);
		const float* GradientY_data = GradientY.ptr<float>(r);
		//
		float* ImageResult_data = ImageResult.ptr<float>(r);
		//
		int c = 0;
		for (; c < Width - 5; c += 4) {
			__m128 gx = _mm_load_ps(GradientX_data + c);
			__m128 gy = _mm_load_ps(GradientY_data + c);
			__m128 g = _mm_rsqrt_ps(_mm_add_ps(_mm_add_ps(_mm_mul_ps(gx, gx), _mm_mul_ps(gy, gy)), ones));
			_mm_storeu_ps((float *)(ImageResult_data + c), g);
		}
		for (; c < Width; c++) {
			ImageResult_data[c] = sqrtf(pow(GradientX_data[c], 2) + pow(GradientY_data[c], 2) + 1);
		}

	}
	return true;


}





///[1]heightmap加速前back
bool SurfaceFX_Base::IM_GetHeightmap(float* NormalX, float* NormalY, float*&HeightMap) {
	//【1】
	int Height = this->image_height;
	int Width = this->image_width;
	int Stride = this->image_stride;

	//Mat fy = GradientX;
	//Mat fx = -GradientY;

	//【3】
	{
		//"solve2"
		//【实现1】
		int dif = Height * Width;
		int index_row_size = Height * (Width * 3 - 1) + Width * (Height - 1);
		Eigen::VectorXf b(dif * 2);
		std::vector<Eigen::Triplet<float>> triplets(index_row_size);
		int index = 0;
		for (int r = 0; r < Height; r++) {
			float* fx_data = NormalX + r * Stride;
			float* fy_data = NormalY + r * Stride;
			for (int c = 0; c < Width; c++) {
				int pixel = r * Width + c;
				{
					b[pixel] = fx_data[c];
					triplets[index] = Eigen::Triplet<float>(pixel, pixel, 1);
					index++;
					if (c < Width - 1) {
						triplets[index] = Eigen::Triplet<float>(pixel, pixel + 1, -1);
						index++;
					}
				}
				//
				{
					b[pixel + dif] = fy_data[c];
					triplets[index] = Eigen::Triplet<float>(pixel + dif, pixel, 1);
					index++;
					if (r < Height - 1) {
						triplets[index] = Eigen::Triplet<float>(pixel + dif, pixel + Width, -1);
						index++;
					}
				}
			}
		}

		Eigen::SparseMatrix<float, Eigen::ColMajor> A(dif * 2, dif); //, Eigen::RowMajor
		A.setFromTriplets(triplets.begin(), triplets.end());
		A.makeCompressed();


		//【1】 使用共轭梯度法求解正规方程

		double tolerance = 1e-3;
		Eigen::BiCGSTAB<Eigen::SparseMatrix<float>> cg;
		//Eigen::ConjugateGradient<Eigen::SparseMatrix<float>> cg;
		cg.setMaxIterations(this->MaxIteration); // 设置最大迭代次数
		cg.setTolerance(tolerance);         // 设置收敛容差
		Eigen::VectorXf heightVec = cg.compute(A.transpose() * A).solve(A.transpose() * b);




		//////尝试加速共轭梯度法
		//double tolerance = 1e-3;
		//Eigen::ConjugateGradient<Eigen::SparseMatrix<float>, Eigen::Lower | Eigen::Upper> cg;
		//cg.setMaxIterations(this->MaxIteration); // 设置最大迭代次数
		//cg.setTolerance(tolerance);         // 设置收敛容差
		////
		//Eigen::VectorXf heightVec = cg.compute(A.transpose() * A).solve(A.transpose() * b);



		//矩阵转图像
		for (int r = 0; r < Height; ++r) {
			float* heightMap_data = HeightMap + r * Stride;
			for (int c = 0; c < Width; ++c) {
				heightMap_data[c] = heightVec[r * Width + c];
			}
		}


		return true;
	}
	return true;

}




void SurfaceFX_Base::GetSigmaFromKernalSize_Gauss(int KernalSize, double& Sigma) {
	double Smoothing = 1.0*(KernalSize - 1) / 3;
	Sigma = sqrt(Smoothing*(Smoothing + 2)) / 2;
	return;
}



int SurfaceFX_Base::IM_GaussBlurF_cpu(float *Src, float *Dest, int Width, int Height, int Stride, float Radius)
{
	if ((Src == NULL) || (Dest == NULL))					return false;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))		return false;
	if (Radius <= 0.0f)										return false;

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
		return false;
	}

	for (int Y = 0; Y < Height; Y++)										//	处理剩下的行
	{
		float *LinePS = Src + Y * Stride;
		float *LinePD = Dest + Y * Stride;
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


	for (int X = 0; X < Width; X++)
	{
		float *LinePD = Dest + X;
		float T_IS1_J = LinePD[0];
		float Y_IS1_J = CoefF * T_IS1_J;
		float Y_IS2_J = Y_IS1_J;

		for (int Y = 0, Index = 0; Y < Height; Y++)
		{
			const float T_IJ = LinePD[0];
			const float Y_IJ = A5 * T_IJ + A6 * T_IS1_J - B1 * Y_IS1_J - B2 * Y_IS2_J;
			T_IS1_J = T_IJ;		Y_IS2_J = Y_IS1_J;		Y_IS1_J = Y_IJ;
			Vert_Buffer[Index++] = Y_IJ;
			LinePD += Width;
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
			LinePD -= Width;
		}
	}
	return true;
}



int SurfaceFX_Base::IM_GaussBlurUC_cpu(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, float Radius)
{
	if ((Src == NULL) || (Dest == NULL))					return false;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))		return false;
	if (Radius <= 0.0f)										return false;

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
		return false;
	}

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
			LinePD += Width;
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
			LinePD -= Width;
		}
	}
	return true;
}







void SurfaceFX_Base::initialization() {
	//【CPU】
	if (this->image_size >= 3 && this->image_size <= 8) {
		cpuinput_images = static_cast<unsigned char*>(malloc(1.2*this->image_stride*this->image_height * sizeof(unsigned char)*this->image_size));
		//中间变量
		//中间变量
		intermediate_result_float_0 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_1 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_2 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_3 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_4 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_5 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_6 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_7 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_8 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		intermediate_result_float_9 = static_cast<float*>(malloc(1.2*this->image_stride*this->image_height * sizeof(float)));
		////
		intermediate_result_uchar_0 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_1 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_2 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_3 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_4 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_5 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_6 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_7 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_8 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		intermediate_result_uchar_9 = static_cast<uint8_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint8_t)));
		//
		intermediate_result_ushort = static_cast<uint16_t*>(malloc(1.2*this->image_stride*this->image_height * sizeof(uint16_t)));
	}
}





bool SurfaceFX_Base::build_images(ccInsImage img) {
	if (currentimageindex > this->image_size - 1) {
		return false;
	}
	//
	if (this->flagMask == 0 &&(img.height != this->image_height || img.width != this->image_width || img.stride != this->image_stride)) {
		return false;
	}
	//
	if (this->flagMask==1) {
		cv::Mat inputimage(img.height, img.width,CV_8UC1, img.data, img.stride);
		cv::Mat inputimage1 = inputimage(this->maskrect.Trans()).clone();
		//
		memcpy(cpuinput_images + this->image_length*currentimageindex, inputimage1.data, this->image_width*this->image_height * sizeof(uint8_t));
	}
	else {
		//
		memcpy(cpuinput_images + this->image_length*currentimageindex, img.data, this->image_width*this->image_height * sizeof(uint8_t));
	}
	//
	currentimageindex++;
	return true;
}



void SurfaceFX_Base::release() {

	////【cpu】
	if (cpuinput_images != nullptr) { free(cpuinput_images), cpuinput_images = nullptr; }
	//
	if (intermediate_result_float_0 != nullptr) { free(intermediate_result_float_0), intermediate_result_float_0 = nullptr; }
	if (intermediate_result_float_1 != nullptr) { free(intermediate_result_float_1), intermediate_result_float_1 = nullptr; }
	if (intermediate_result_float_2 != nullptr) { free(intermediate_result_float_2), intermediate_result_float_2 = nullptr; }
	if (intermediate_result_float_3 != nullptr) { free(intermediate_result_float_3), intermediate_result_float_3 = nullptr; }
	if (intermediate_result_float_4 != nullptr) { free(intermediate_result_float_4), intermediate_result_float_4 = nullptr; }
	if (intermediate_result_float_5 != nullptr) { free(intermediate_result_float_5), intermediate_result_float_5 = nullptr; }
	if (intermediate_result_float_6 != nullptr) { free(intermediate_result_float_6), intermediate_result_float_6 = nullptr; }
	if (intermediate_result_float_7 != nullptr) { free(intermediate_result_float_7), intermediate_result_float_7 = nullptr; }
	if (intermediate_result_float_8 != nullptr) { free(intermediate_result_float_8), intermediate_result_float_8 = nullptr; }
	if (intermediate_result_float_9 != nullptr) { free(intermediate_result_float_9), intermediate_result_float_9 = nullptr; }
	////
	if (intermediate_result_uchar_0 != nullptr) { free(intermediate_result_uchar_0), intermediate_result_uchar_0 = nullptr; }
	if (intermediate_result_uchar_1 != nullptr) { free(intermediate_result_uchar_1), intermediate_result_uchar_1 = nullptr; }
	if (intermediate_result_uchar_2 != nullptr) { free(intermediate_result_uchar_2), intermediate_result_uchar_2 = nullptr; }
	if (intermediate_result_uchar_3 != nullptr) { free(intermediate_result_uchar_3), intermediate_result_uchar_3 = nullptr; }
	if (intermediate_result_uchar_4 != nullptr) { free(intermediate_result_uchar_4), intermediate_result_uchar_4 = nullptr; }
	if (intermediate_result_uchar_5 != nullptr) { free(intermediate_result_uchar_5), intermediate_result_uchar_5 = nullptr; }
	if (intermediate_result_uchar_6 != nullptr) { free(intermediate_result_uchar_6), intermediate_result_uchar_6 = nullptr; }
	if (intermediate_result_uchar_7 != nullptr) { free(intermediate_result_uchar_7), intermediate_result_uchar_7 = nullptr; }
	if (intermediate_result_uchar_8 != nullptr) { free(intermediate_result_uchar_8), intermediate_result_uchar_8 = nullptr; }
	if (intermediate_result_uchar_9 != nullptr) { free(intermediate_result_uchar_9), intermediate_result_uchar_9 = nullptr; }
	if (intermediate_result_ushort != nullptr) { free(intermediate_result_ushort), intermediate_result_ushort = nullptr; }
	
	this->currentimageindex = 0;
}






//加速版本
int SurfaceFX_Base::IM_Derivate_Vector_Field(float* NormalX, float* NormalY, float*GradientX, float*GradientY) {

	//限制输入参数Sigma
	if (Sigma < 0.2f) {
		Sigma = 0.2f;
	}
	if (Sigma > 50) {
		Sigma = 50;
	}


	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;
	//Result = static_cast<float*>(malloc(Width*Height * sizeof(float)));


	//IM_GaussBlurF_cpu(NormalX, NormalX, Width, Height, 3,Sigma);
	//IM_GaussBlurF_cpu(NormalY, NormalY, Width, Height, 3, Sigma);



	float *First_x = NormalX;
	float *Second_x = NormalX;
	float *Third_x = NormalX + 1;

	float *First_y = NormalY;
	float *Second_y = NormalY;
	float *Third_y = NormalY + 1;
	for (int Y = 0; Y < Height; Y++)
	{
		float *LineXPD = GradientX + Y * Stride;
		float *LineYPD = GradientY + Y * Stride;
		if (Y == 0)
		{
			Second_x = NormalX + Y * Stride;
			First_y = NormalY + Y * Stride;
			Second_y = NormalY + Y * Stride;
			Third_y = NormalY + Y * Stride + Stride;
		}
		else if (Y < Height - 1)
		{
			//实现2
			Second_x = NormalX + Y * Stride;
			First_y = NormalY + Y * Stride - Stride;
			Second_y = NormalY + Y * Stride;
			Third_y = NormalY + Y * Stride + Stride;
		}
		else
		{
			//实现2
			Second_x = NormalX + Y * Stride;
			First_y = NormalY + Y * Stride - Stride;
			Second_y = NormalY + Y * Stride;
			Third_y = NormalY + Y * Stride;
		}
		//
		if (this->DerivateComponent == 1)  //this->DerivateComponent == 1
		{
			//	'divergence':
			int X = 0;
			for (; X < Width - 5; X += 4)
			{
				//实现1
				__m128 G3_x;
				if (X == 0) {
					G3_x = _mm_loadu_ps(Second_x + X);
				}
				else {
					G3_x = _mm_loadu_ps(Second_x + X - 1);
				}
				__m128 G4_x = _mm_loadu_ps(Second_x + X);
				__m128 G5_x = _mm_loadu_ps(Second_x + X + 1);

				__m128 G1_y = _mm_loadu_ps(First_y + X);
				__m128 G4_y = _mm_loadu_ps(Second_y + X);
				__m128 G7_y = _mm_loadu_ps(Third_y + X);
				////__m128 Diff = _mm_add_ps(_mm_sub_ps(G5_x, G3_x), _mm_sub_ps(G7_y, G1_y));
				//__m128 Diff = _mm_add_ps(_mm_sub_ps(G5_x, G4_x), _mm_sub_ps(G7_y, G4_y));
				//_mm_storeu_ps(LinePD + X, Diff);

				_mm_storeu_ps(LineXPD + X, _mm_sub_ps(G5_x, G4_x));
				_mm_storeu_ps(LineYPD + X, _mm_sub_ps(G7_y, G4_y));


			}
			for (; X < Width - 2; X++) {
				//【2】实现2
				float G3_x;
				if (X == 0) {
					G3_x = Second_x[X];
				}
				else {
					G3_x = Second_x[X - 1];
				}
				float G4_x = Second_x[X];
				float G5_x = Second_x[X + 1];

				float  G1_y = First_y[X];
				float  G4_y = Second_y[X];
				float  G7_y = Third_y[X];
				////
				//float DiffX_1 = (G5_x - G4_x);
				//float DiffY_1 = (G7_y - G4_y);				//
				////float DiffX_1 = (G5_x - G3_x);
				////float DiffY_1 = (G7_y - G1_y);
				//LinePD[X] = (DiffX_1 + DiffY_1);

				LineXPD[X] = (G5_x - G4_x);
				LineYPD[X] = (G7_y - G4_y);				//
			}
			LineXPD[X] = LineXPD[X - 1];
			LineYPD[X] = LineYPD[X - 1];
			X++;
			LineXPD[X] = LineXPD[X - 1];
			LineYPD[X] = LineYPD[X - 1];

		}
		else if (this->DerivateComponent == 2) {
			//	'divergence':
			int X = 0;
			for (; X < Width - 5; X += 4)
			{
				//实现1
				__m128 G3_x;
				if (X == 0) {
					G3_x = _mm_loadu_ps(Second_x + X);
				}
				else {
					G3_x = _mm_loadu_ps(Second_x + X - 1);
				}
				__m128 G4_x = _mm_loadu_ps(Second_x + X);
				__m128 G5_x = _mm_loadu_ps(Second_x + X + 1);

				__m128 G1_y = _mm_loadu_ps(First_y + X);
				__m128 G4_y = _mm_loadu_ps(Second_y + X);
				__m128 G7_y = _mm_loadu_ps(Third_y + X);
				//__m128 Diff = _mm_add_ps(_mm_sub_ps(G5_x, G3_x), _mm_sub_ps(G7_y, G1_y));
				////__m128 Diff = _mm_add_ps(_mm_sub_ps(G5_x, G4_x), _mm_sub_ps(G7_y, G4_y));
				//_mm_storeu_ps(LinePD + X, Diff);
				_mm_storeu_ps(LineXPD + X, _mm_sub_ps(G5_x, G3_x));
				_mm_storeu_ps(LineYPD + X, _mm_sub_ps(G7_y, G1_y));

			}
			for (; X < Width - 2; X++) {
				//【2】实现2
				float G3_x;
				if (X == 0) {
					G3_x = Second_x[X];
				}
				else {
					G3_x = Second_x[X - 1];
				}
				float G4_x = Second_x[X];
				float G5_x = Second_x[X + 1];

				float  G1_y = First_y[X];
				float  G4_y = Second_y[X];
				float  G7_y = Third_y[X];
				////
				////float DiffX_1 = (G5_x - G4_x);
				////float DiffY_1 = (G7_y - G4_y);				//
				//float DiffX_1 = (G5_x - G3_x);
				//float DiffY_1 = (G7_y - G1_y);
				//LinePD[X] = (DiffX_1 + DiffY_1);

				LineXPD[X] = (G5_x - G3_x);
				LineYPD[X] = (G7_y - G1_y);				//
			}
			LineXPD[X] = LineXPD[X - 1];
			LineYPD[X] = LineYPD[X - 1];
			X++;
			LineXPD[X] = LineXPD[X - 1];
			LineYPD[X] = LineYPD[X - 1];

		}
		else {
			//	'divergence':
			int X = 0;
			for (; X < Width - 2; X++) {
				//【2】实现2
				float G3_x;
				if (X == 0) {
					G3_x = Second_x[X];
				}
				else {
					G3_x = Second_x[X - 1];
				}
				float G4_x = Second_x[X];
				float G5_x = Second_x[X + 1];
				//
				float  G1_y = First_y[X];
				float  G4_y = Second_y[X];
				float  G7_y = Third_y[X];
				//
				LineXPD[X] = abs(G5_x - G4_x) + abs(G4_x - G3_x);
				LineYPD[X] = abs(G7_y - G4_y) + abs(G4_y - G1_y);			//
			}
			LineXPD[X] = LineXPD[X - 1];
			LineYPD[X] = LineYPD[X - 1];
			X++;
			LineXPD[X] = LineXPD[X - 1];
			LineYPD[X] = LineYPD[X - 1];

		}
	}



	return 1;
}



//	计算长度为Length的浮点版本数据的最大值和最小值
void SurfaceFX_Base::IM_GetMinMaxValue(float *Src, int Width, int Height, int Stride, float &Min, float &Max)
{
	Min = +3.402823e38f;
	Max = -3.402823e38f;
	//
	for (int Y = 0; Y < Height; Y++)
	{
		float* data = Src + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (Min > data[X])	Min = data[X];
			if (Max < data[X])	Max = data[X];
		}
	}
}



//	将浮点数按照最大值和最小值线性的插值到0和255之间的像素值，用于显示浮点数
int SurfaceFX_Base::IM_Normalize_cpu_simple(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff, int basegrayval)
{
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;
	if ((ImageInput == NULL))					           return false;
	if ((Width <= 0) || (Height <= 0))						return false;

	//
	__m128 emphasizes = _mm_set1_ps(emphsizecoeff);
	__m128 basegrayvals = _mm_set1_ps(basegrayval);
	__m128i lows = _mm_set1_epi32(0);
	__m128i highs = _mm_set1_epi32(255);
	__m128i move2_8 = _mm_setr_epi8(0, 4, 8, 12, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
	//
	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePS = ImageInput + Y * Stride;
		unsigned char *LinePD = ImageOutput + Y * Stride;
		//
		int X = 0;
		for (; X < Width - 3; X += 4)
		{
			__m128 input = _mm_load_ps(LinePS + X);
			__m128 resulttemp = _mm_add_ps(_mm_mul_ps(emphasizes, input), basegrayvals);

			__m128i multiresult_4i = _mm_cvtps_epi32(resulttemp);

			__m128i result = _mm_shuffle_epi8(_mm_min_epi32(highs, _mm_max_epi32(lows, multiresult_4i)), move2_8);
			_mm_storeu_si128((__m128i *)(LinePD + X), result);
		}
		for (; X < Width; X++)
		{
			LinePD[X] = max(0, min(255, (int)((LinePS[X])* emphsizecoeff + basegrayval)));
		}
	}
	return true;
}




//	将浮点数按照最大值和最小值线性的插值到0和255之间的像素值，用于显示浮点数
int SurfaceFX_Base::IM_Normalize_cpu(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff)
{
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;
	if ((ImageInput == NULL))					           return false;
	if ((Width <= 0) || (Height <= 0))						return false;

	float Min = 0, Max = 0;

	IM_GetMinMaxValue(ImageInput, Width, Height, Stride, Min, Max);

	if (Max == Min)
	{
		if (ImageOutput != nullptr) {
			// 使用 memset 初始化内存
			memset(ImageOutput, 128, Stride*Height * sizeof(unsigned char));
		}
	}
	else
	{
		float Inv = 255.0f / (Max - Min)*emphsizecoeff;								//	不建议用整数的乘以255，因为可能会溢出，反正最后的除法要调用浮点版本的，这里就用浮点乘不是更好吗
		int BlockSize = 8, Block = Width / BlockSize;
		for (int Y = 0; Y < Height; Y++)
		{
			float *LinePS = ImageInput + Y * Stride;
			unsigned char *LinePD = ImageOutput + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				LinePD[X] = max(0, min(255, (int)((LinePS[X] - Min) * Inv + 0.4999999f)));
			}
		}
	}
	return true;
}





//线扫系统shape图专用归一化
//思路：先做abs，再*255，再乘以增益
int SurfaceFX_Base::IM_Normalize_abs_linescan_shape_cpu(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff)
{
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;

	if ((ImageInput == NULL))					return false;
	if ((Width <= 0) || (Height <= 0))						return false;
	//
	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePS = ImageInput + Y * Stride;
		unsigned char *LinePD = ImageOutput + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			float ps = abs(LinePS[X]);
			if (ps >= 1) {
				LinePD[X] = 255;
				continue;
			}
			else if (ps <= 0.8) {
				LinePD[X] = (int)(ps * 5.0f);
			}
			else {
				LinePD[X] = (int)(ps * 255.0f);
			}
		}
	}
	return true;
}




bool SurfaceFX_Base::IM_Normalize_16_cpu(float*ImageInput, unsigned short* ImageOutput)
{
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;

	if ((ImageInput == NULL))					return false;
	if ((Width <= 0) || (Height <= 0))						return false;

	float Min = 0, Max = 0;

	IM_GetMinMaxValue(ImageInput, Width, Height, Stride, Min, Max);

	if (Max == Min)
	{
		// 使用 memset 初始化内存
		memset(ImageOutput, 65536 / 2, Stride*Height * sizeof(unsigned short));
	}
	else
	{
		float Inv = 65535 / (Max - Min);
		for (int Y = 0; Y < Height; Y++)
		{
			float *LinePS = ImageInput + Y * Stride;
			unsigned short *LinePD = ImageOutput + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				LinePD[X] = max(0, min(65535, (int)((LinePS[X] - Min) * Inv + 0.4999999f)));
			}
		}
	}
	return true;
}




bool SurfaceFX_Base::IM_Normalize_16_cpu_simple(float*ImageInput, unsigned short* ImageOutput, double emphsizecoeff, int basegrayval)
{
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;

	if ((ImageInput == NULL))					return false;
	if ((Width <= 0) || (Height <= 0))						return false;


	{
		for (int Y = 0; Y < Height; Y++)
		{
			float *LinePS = ImageInput + Y * Stride;
			unsigned short *LinePD = ImageOutput + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				LinePD[X] = max(0, min(65535, (int)(LinePS[X] * emphsizecoeff + basegrayval)));
			}
		}
	}
	return true;
}




int SurfaceFX_Base::IM_Normalize_base_cpu(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff, int basegrayval) {
	//
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;

	if ((ImageInput == NULL))					return false;
	if ((Width <= 0) || (Height <= 0))	  return false;
	//
	float Min = 0, Max = 0;
	IM_GetMinMaxValue(ImageInput, Width, Height, Stride, Min, Max);
	//
	//
	float Inv;
	if (1.0*(255 - basegrayval) / abs(Max) < 1.0*basegrayval / abs(Min)) {
		Inv = 1.0*(255 - basegrayval) / abs(Max)*emphsizecoeff;
	}
	else {
		Inv = 1.0*basegrayval / abs(Min)*emphsizecoeff;
	}
	//
	int BlockSize = 8, Block = Width / BlockSize;
	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePS = ImageInput + Y * Stride;
		unsigned char *LinePD = ImageOutput + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			LinePD[X] = max(0, min(255, basegrayval + (int)(LinePS[X] * Inv)));
		}
	}
	//
	//double sigma__;
	//int KernalSize = SmoothKernalSize * 2 + 1;
	//GetSigmaFromKernalSize_Gauss(KernalSize, sigma__);
	//IM_GaussBlurUC(ImageOutput, ImageOutput, Width, Height, Stride, KernalSize);
	return true;
}




int SurfaceFX_Base::IM_Normalize_base_abs_cpu(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff, int basegrayval) {
	//
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;

	if ((ImageInput == NULL))					return false;
	if ((Width <= 0) || (Height <= 0))	  return false;
	//
	float Min = 0, Max = 0;
	IM_GetMinMaxValue(ImageInput, Width, Height, Stride, Min, Max);
	//
	float Inv = 1.0 * 255 / Max * emphsizecoeff;
	//
	int BlockSize = 8, Block = Width / BlockSize;
	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePS = ImageInput + Y * Stride;
		unsigned char *LinePD = ImageOutput + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			LinePD[X] = max(0, min(255, basegrayval + (int)(abs(LinePS[X]) * Inv)));
		}
	}
	////
	//double sigma__;
	//int KernalSize = SmoothKernalSize * 2 + 1;
	//GetSigmaFromKernalSize_Gauss(KernalSize, sigma__);
	//IM_GaussBlurUC(ImageOutput, ImageOutput, Width, Height, Stride, KernalSize);
	return true;
}



inline __m128 _mm_abs_ps(__m128 v)
{
	static const int i = 0x7fffffff;
	float mask = *(float*)&i;
	return _mm_and_ps(v, _mm_set_ps1(mask));
}

int SurfaceFX_Base::IM_Normalize_base_abs_cpu_simple(float* ImageInput, unsigned char* ImageOutput, double emphsizecoeff, int basegrayval) {

	//
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;
	//
	if ((ImageInput == NULL))					return false;
	if ((Width <= 0) || (Height <= 0))	  return false;
	//
	__m128 emphasizes = _mm_set1_ps(emphsizecoeff);
	__m128 basegrayvals = _mm_set1_ps(basegrayval);
	__m128i lows_epi32 = _mm_set1_epi32(0);
	__m128i highs_epi32 = _mm_set1_epi32(255);
	__m128i moveNormalize1 = _mm_setr_epi8(0, 4, 8, 12, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
	//
	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePS = ImageInput + Y * Stride;
		unsigned char *LinePD = ImageOutput + Y * Stride;
		//
		int X = 0;
		for (; X < Width - 3; X += 4) {
			__m128 inputabs = _mm_abs_ps(_mm_load_ps(LinePS + X));
			//
			__m128 resulttemp = _mm_add_ps(_mm_mul_ps(emphasizes, inputabs), basegrayvals);
			__m128i multiresult_4i = _mm_cvtps_epi32(resulttemp);
			__m128i result = _mm_shuffle_epi8(_mm_min_epi32(highs_epi32, _mm_max_epi32(lows_epi32, multiresult_4i)), moveNormalize1);
			_mm_storeu_si128((__m128i *)(LinePD + X), result);
		}
		for (; X < Width; X++)
		{
			LinePD[X] = max(0, min(255, (int)(abs(LinePS[X]) * emphsizecoeff + basegrayval)));
		}
	}

	return true;
}








//	将浮点数按照最大值和最小值线性的插值到0和255之间的像素值，用于显示浮点数
int SurfaceFX_Base::IM_Add_simple(unsigned char* ImageInput1, unsigned char* ImageInput2, unsigned char* ImageOutput, int basegrayval)
{
	int Width = this->image_width;
	int Height = this->image_height;
	int Stride = this->image_stride;
	if ((ImageInput1 == NULL) || (ImageInput1 == NULL))					           return false;
	if ((Width <= 0) || (Height <= 0))						return false;

	//
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS1 = ImageInput1 + Y * Stride;
		unsigned char *LinePS2 = ImageInput2 + Y * Stride;
		unsigned char *LinePD = ImageOutput + Y * Stride;
		//
		int X = 0;
		for (; X < Width; X++)
		{
			LinePD[X] = max(0, min(255, (int)(LinePS1[X] + LinePS2[X] + basegrayval)));
		}
	}
}
