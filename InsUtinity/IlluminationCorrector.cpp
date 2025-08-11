#include"pch.h"
#include"IlluminationCorrector.h"



////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】平场矫正

//[1]计算图像均值
double illuminationCorrectorTool::CountImageMean(cv::Mat& ImageInput) {
	//【1】程序1
	int PixelNums = ImageInput.cols*ImageInput.rows;
	if (PixelNums == 0) {
		return 0;
	}
	else {
		double GrayvalAll = 0;
		cv::Mat ImageInputReduce;
		reduce(ImageInput, ImageInputReduce, 0, cv::REDUCE_AVG, CV_8UC1);
		//
		this->MeanColumn_illu.clear();
		uchar* ImageInputReducedata = ImageInputReduce.data;
		for (int i = 0; i < ImageInputReduce.cols; i++) {
			this->MeanColumn_illu.push_back(ImageInputReducedata[i]);
		}
		//
		reduce(ImageInputReduce, ImageInputReduce, 1, cv::REDUCE_AVG, CV_8UC1);
		this->Mean_illu = ImageInputReduce.data[0];
		return ImageInputReduce.data[0];
	}
	return -1;
}





//[2]计算图像整体均值和图像各个列的均值
bool illuminationCorrectorTool::CountImageMean(cv::Mat& ImageInput, double& Mean, vector<double>& MeanColumn) {
	Mean = 0;
	MeanColumn = vector<double>(ImageInput.cols, 0);



	////【1】实现1
	//int PixelNums = ImageInput.cols*ImageInput.rows;
	//if (PixelNums == 0) {
	//	return false;
	//}
	//else {
	//	double GrayvalAll = 0;
	//	double *GrayvalAllColumn = (double *)calloc(ImageInput.cols, sizeof(double));
	//	//vector<double> GrayvalAllColumn(ImageInput.cols, 0);
	//	int ImageInputstride = ImageInput.step;
	//	__m128i moveimageinput = _mm_setr_epi8(0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, 3, -1, -1, -1);
	//	//
	//	unsigned char *ImageInput_data = ImageInput.data;
	//	for (int r = 0; r < ImageInput.rows; r++) {
	//		unsigned char *ImageInput_data_r = ImageInput_data + r * ImageInputstride;
	//		int c;
	//		////[1]sse
	//		//for (c = 0; c < ImageInput.cols - 15; c += 16) {
	//		//	__m128i data = _mm_loadu_si128((__m128i *)(ImageInput_data_r + c));
	//		//	alignas(16) uchar inputtemp[16];
	//		//	_mm_storeu_si128((__m128i*)inputtemp, data);
	//		//	for (int i = 0; i < 16; i++) {
	//		//		GrayvalAllColumn[c+i]+= inputtemp[i];
	//		//	}
	//		//}
	//		//for (; c < ImageInput.cols; c++) {
	//		//	GrayvalAllColumn[c] += ImageInput_data_r[c];
	//		//}

	//		//[2]common
	//		//for (c = 0; c < ImageInput.cols; c++) {
	//		//	GrayvalAllColumn[c] += ImageInput_data[c];
	//		//}

	//		//[3]avx
	//		//for (c = 0; c < ImageInput.cols - 31; c += 32) {
	//		//	__m256i data = _mm256_loadu_si256((__m256i *)(ImageInput_data_r + c));
	//		//	alignas(32) uchar inputtemp[32];
	//		//	_mm256_storeu_si256((__m256i*)inputtemp, data);
	//		//	for (int i = 0; i < 32; i++) {
	//		//		GrayvalAllColumn[c + i] += inputtemp[i];
	//		//	}
	//		//}
	//		//for (; c < ImageInput.cols; c++) {
	//		//	GrayvalAllColumn[c] += ImageInput_data_r[c];
	//		//}


	//		//[4]sse【还没调通】【已调通】
	//		for (c = 0; c < ImageInput.cols - 3; c += 4) {
	//			__m128i dataImageInput = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(ImageInput_data_r + c)), moveimageinput);
	//			__m128i dataGrayvalAllColumn = _mm_loadu_si128((__m128i *)(GrayvalAllColumn + c));
	//			__m128i add_result = _mm_add_epi32(dataImageInput, dataGrayvalAllColumn);
	//			_mm_storeu_si128((__m128i*)(GrayvalAllColumn + c), add_result);
	//		}
	//		for (; c < ImageInput.cols; c++) {
	//			GrayvalAllColumn[c] += ImageInput_data_r[c];
	//		}

	//	}
	//	//
	//	int rowsnum = ImageInput.rows;
	//	for (int c = 0;c< ImageInput.cols; c++) {
	//		MeanColumn[c] = GrayvalAllColumn[c] / rowsnum;
	//		GrayvalAll += GrayvalAllColumn[c];
	//	}
	//	Mean = GrayvalAll / PixelNums;
	//	return true;
	//}
	//return false;



	//【2】实现2
	if (ImageInput.cols == 0) {
		return false;
	}
	cv::Mat ImageInputReduce;
	double GrayvalAll = 0;
	reduce(ImageInput, ImageInputReduce, 0, cv::REDUCE_AVG, CV_8UC1);
	uchar* ImageInputReducedata = ImageInputReduce.data;
	for (int i = 0; i < ImageInputReduce.cols; i++) {
		MeanColumn[i] = ImageInputReducedata[i];
		GrayvalAll += MeanColumn[i];
	}
	Mean = GrayvalAll / ImageInput.cols;
	return true;
}



//[3]计算图像各个列的均值
bool illuminationCorrectorTool::CountImageMean(cv::Mat& ImageInput, vector<double>& MeanColumn) {
	MeanColumn = vector<double>(ImageInput.cols, 0);



	////【1】实现1
	//int PixelNums = ImageInput.cols*ImageInput.rows;
	//if (PixelNums == 0) {
	//	return false;
	//}
	//else {
	//	/*double *GrayvalAllColumn = (double *)calloc(ImageInput.cols, sizeof(double));*/
	//	int *GrayvalAllColumn = (int*)calloc(ImageInput.cols, sizeof(int));
	//	//vector<double> GrayvalAllColumn(ImageInput.cols, 0);
	//	int ImageInputstride = ImageInput.step;
	//	//
	//	__m128i moveimageinput = _mm_setr_epi8(0, -1, -1, -1, 1, -1, -1, -1, 2, -1, -1, -1, 3, -1, -1, -1);
	//	//
	//	unsigned char *ImageInput_data = ImageInput.data;
	//	for (int r = 0; r < ImageInput.rows; r++) {
	//		unsigned char *ImageInput_data_r = ImageInput_data + r * ImageInputstride;
	//		int c;
	//		//[1]sse
	//		//for (c = 0; c < ImageInput.cols - 15; c += 16) {
	//		//	__m128i data = _mm_loadu_si128((__m128i *)(ImageInput_data_r + c));
	//		//	alignas(16) uchar inputtemp[16];
	//		//	_mm_storeu_si128((__m128i*)inputtemp, data);
	//		//	for (int i = 0; i < 16; i++) {
	//		//		GrayvalAllColumn[c + i] += inputtemp[i];
	//		//	}
	//		//}
	//		//for (; c < ImageInput.cols; c++) {
	//		//	GrayvalAllColumn[c] += ImageInput_data_r[c];
	//		//}
	//		//[2]common
	//		//for (c = 0; c < ImageInput.cols; c++) {
	//		//	GrayvalAllColumn[c] += ImageInput_data[c];
	//		//}
	//		//[3]avx
	//		//for (c = 0; c < ImageInput.cols - 31; c += 32) {
	//		//	__m256i data = _mm256_loadu_si256((__m256i *)(ImageInput_data_r + c));
	//		//	alignas(32) uchar inputtemp[32];
	//		//	_mm256_storeu_si256((__m256i*)inputtemp, data);
	//		//	for (int i = 0; i < 32; i++) {
	//		//		GrayvalAllColumn[c + i] += inputtemp[i];
	//		//	}
	//		//}
	//		//for (; c < ImageInput.cols; c++) {
	//		//	GrayvalAllColumn[c] += ImageInput_data_r[c];
	//		//}
	//		//[4]sse【还没调通】【已调通】
	//		for (c = 0; c < ImageInput.cols - 3; c += 4) {
	//			__m128i dataImageInput = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(ImageInput_data_r + c)), moveimageinput);
	//			__m128i dataGrayvalAllColumn = _mm_loadu_si128((__m128i *)(GrayvalAllColumn + c));
	//			__m128i add_result = _mm_add_epi32(dataImageInput, dataGrayvalAllColumn);
	//			_mm_storeu_si128((__m128i*)(GrayvalAllColumn + c), add_result);
	//		}
	//		for (; c < ImageInput.cols; c++) {
	//			GrayvalAllColumn[c] += ImageInput_data_r[c];
	//		}
	//		////测试代码：
	//		//vector<int> test_c;
	//		//for (int t = 0; t < ImageInput.cols; t++) {
	//		//	test_c.push_back(GrayvalAllColumn[t]);
	//		//}
	//	}
	//	////测试代码：
	//	//vector<int> test_c;
	//	//for (int t = 0; t < ImageInput.cols; t++) {
	//	//	test_c.push_back(GrayvalAllColumn[t]);
	//	//}

	//	//
	//	int rowsnum = ImageInput.rows;
	//	for (int c = 0; c < ImageInput.cols; c++) {
	//		MeanColumn[c] = GrayvalAllColumn[c] / rowsnum;
	//	}
	//	return true;
	//}
	//return false;




	//【2】实现2
	if (ImageInput.cols == 0) {
		return false;
	}
	cv::Mat ImageInputReduce;
	reduce(ImageInput, ImageInputReduce, 0, cv::REDUCE_AVG, CV_8UC1);
	uchar* ImageInputReducedata = ImageInputReduce.data;
	for (int i = 0; i < ImageInputReduce.cols; i++) {
		MeanColumn[i] = ImageInputReducedata[i];
	}
	return true;
}



float CalculateSigmaFromKernalSize(int KernalSize) {
	int Smooth = (KernalSize - 1) / 3;
	float Sigma = std::sqrt(Smooth * (Smooth + 2)) / 2;
	return Sigma;
}

std::vector<double> createGaussianKernel(int kernelSize) {
	kernelSize = kernelSize / 2 * 2 + 1;
	//
	std::vector<double> kernel(kernelSize);
	int halfSize = kernelSize / 2;
	float sum = 0.0;
	//
	float sigma = CalculateSigmaFromKernalSize(kernelSize);
	// 计算高斯核
	for (int i = 0; i < kernelSize; ++i) {
		float x = i - halfSize;
		kernel[i] = std::exp(-(x * x) / (2 * sigma * sigma)) / (sigma * std::sqrt(2 * PI));
		sum += kernel[i];
	}

	// 归一化高斯核
	for (int i = 0; i < kernelSize; ++i) {
		kernel[i] /= sum;
	}

	return kernel;
}

// 对数据进行高斯滤波
std::vector<double> gaussianFilter(const std::vector<double>& data, int kernelSize) {
	std::vector<double> kernel = createGaussianKernel(kernelSize);
	//
	int dataSize = data.size();
	int halfSize = kernelSize / 2;
	std::vector<double> filteredData(dataSize);

	for (int i = 0; i < dataSize; ++i) {
		float sum = 0.0;
		for (int j = 0; j < kernelSize; ++j) {
			int dataIndex = i + j - halfSize;
			if (dataIndex >= 0 && dataIndex < dataSize) {
				sum += data[dataIndex] * kernel[j];
			}
		}
		filteredData[i] = sum;
	}

	return filteredData;
}


bool fitParabola(const std::vector<double>& x, const std::vector<double>& y, double& a, double& b, double& c) {
	if (x.size() != y.size() || x.size() < 3) {
		return false;
	}

	// 构建矩阵 A 和向量 b
	Eigen::MatrixXd A(x.size(), 3);
	Eigen::VectorXd B(x.size());

	for (size_t i = 0; i < x.size(); ++i) {
		A(i, 0) = x[i] * x[i]; // x^2
		A(i, 1) = x[i];        // x
		A(i, 2) = 1;           // 1
		B(i) = y[i];           // y
	}

	// 计算 (A^T * A)^-1 * A^T * B
	Eigen::VectorXd coeff = (A.transpose() * A).ldlt().solve(A.transpose() * B);

	a = coeff(0);
	b = coeff(1);
	c = coeff(2);
	return true;
}


std::vector<double> calculateFittedValues(const std::vector<double>& x, double a, double b, double c) {
	std::vector<double> fittedValues;
	for (double xi : x) {
		double yi = a * xi * xi + b * xi + c;
		fittedValues.push_back(yi);
	}
	return fittedValues;
}



bool illuminationCorrectorTool::ImageProjectionCorrection(cv::Mat& ImageInput, cv::Mat& ImageResult, double GrayvalStandard) {
	//[0]
	if (ImageInput.cols == 0 || ImageInput.rows == 0 || ImageInput.channels() != 1) {
		return false;
	}
	if (ImageResult.size() != ImageInput.size() || ImageResult.type() != ImageInput.type()) {
		//ImageResult = ImageInput.clone();
		ImageResult = cv::Mat(ImageInput.size(), CV_8UC1);
	}
	//[1]获取校正标准值
	if (GrayvalStandard < 0 || GrayvalStandard>255 || this->MeanColumn_illu.size() != ImageInput.cols) {

		this->CountImageMean(ImageInput, GrayvalStandard, MeanColumn_illu);
	}
	//else {
	//	this->CountImageMean(ImageInput, MeanColumn);
	//}


	////2024.08.29
	vector<double> inputs(MeanColumn_illu.size());
	for (int i = 0; i < MeanColumn_illu.size();i++) {
		inputs[i] =i;
	}
	double a, b, c;
	fitParabola(inputs, MeanColumn_illu, a, b, c);
	MeanColumn_illu = calculateFittedValues(inputs, a, b, c);




	//
	short int *MeanColumn0 = (short int*)calloc(MeanColumn_illu.size(), sizeof(short int));
	for (int i = 0; i < MeanColumn_illu.size(); i++) {
		MeanColumn0[i] = GrayvalStandard - MeanColumn_illu[i];
	}
	//[3]开始校正
	unsigned char *ImageInput_data = ImageInput.data;
	unsigned char *ImageResult_data = ImageResult.data;
	//
	int ImageInputstride = ImageInput.step;
	int ImageResultstride = ImageResult.step;
	for (int r = 0; r < ImageInput.rows; r++) {
		unsigned char *ImageInput_data_r = ImageInput_data + r * ImageInputstride;
		unsigned char *ImageResult_data_r = ImageResult_data + r * ImageResultstride;
		int c;
		for (c = 0; c < ImageInput.cols - 7; c += 8) {
			__m128i data_input = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(ImageInput_data_r + c)), moveimageinput);
			__m128i dataMeanColumn0 = _mm_loadu_si128((__m128i *)(MeanColumn0 + c));
			__m128i add = _mm_max_epi16(_mm_min_epi16(_mm_add_epi16(data_input, dataMeanColumn0), maxs), mins);
			_mm_storeu_si128((__m128i*)(ImageResult_data_r + c), _mm_shuffle_epi8(add, moveimageresult));
		}
		for (; c < ImageInput.cols; c++) {
			int grayval = ImageInput_data_r[c] + (MeanColumn0[c]);
			ImageResult_data_r[c] = min(max(grayval, 0), 255);
		}

	}
	return true;
}




bool illuminationCorrectorTool::ImageProjectionCorrection_part(cv::Mat& ImageInput, cv::Mat& ImageResult, double GrayvalStandard) {
	//[0]
	if (ImageInput.cols == 0 || ImageInput.rows == 0 || ImageInput.channels() != 1) {
		return false;
	}
	if (ImageResult.size() != ImageInput.size() || ImageResult.type() != ImageInput.type()) {
		//ImageResult = ImageInput.clone();
		ImageResult = cv::Mat(ImageInput.size(), CV_8UC1);
	}
	//[1]获取校正标准值
	double GrayvalStandard1;
	if (GrayvalStandard < 0 || GrayvalStandard>255 || this->MeanColumn_illu.size() != ImageInput.cols) {
		this->CountImageMean(ImageInput, GrayvalStandard1, MeanColumn_illu);
	}
	else {
		GrayvalStandard1 = GrayvalStandard;
		this->CountImageMean(ImageInput, MeanColumn_illu);
	}






	////2024.08.29
	vector<double> inputs(MeanColumn_illu.size());
	for (int i = 0; i < MeanColumn_illu.size(); i++) {
		inputs[i] = i;
	}
	double a, b, c;
	fitParabola(inputs, MeanColumn_illu, a, b, c);
	MeanColumn_illu = calculateFittedValues(inputs, a, b, c);






	//
	short int *MeanColumn0 = (short int*)calloc(MeanColumn_illu.size(), sizeof(short int));
	for (int i = 0; i < MeanColumn_illu.size(); i++) {
		MeanColumn0[i] = GrayvalStandard1 - MeanColumn_illu[i];
	}
	//[3]开始校正
	unsigned char *ImageInput_data = ImageInput.data;
	unsigned char *ImageResult_data = ImageResult.data;
	//
	int ImageInputstride = ImageInput.step;
	int ImageResultstride = ImageResult.step;
	for (int r = 0; r < ImageInput.rows; r++) {
		unsigned char *ImageInput_data_r = ImageInput_data + r * ImageInputstride;
		unsigned char *ImageResult_data_r = ImageResult_data + r * ImageResultstride;
		int c;
		for (c = 0; c < ImageInput.cols - 7; c += 8) {
			__m128i data_input = _mm_shuffle_epi8(_mm_loadu_si128((__m128i *)(ImageInput_data_r + c)), moveimageinput);
			__m128i dataMeanColumn0 = _mm_loadu_si128((__m128i *)(MeanColumn0 + c));
			__m128i add = _mm_max_epi16(_mm_min_epi16(_mm_add_epi16(data_input, dataMeanColumn0), maxs), mins);
			_mm_storeu_si128((__m128i*)(ImageResult_data_r + c), _mm_shuffle_epi8(add, moveimageresult));
		}
		for (; c < ImageInput.cols; c++) {
			int grayval = ImageInput_data_r[c] + (MeanColumn0[c]);
			ImageResult_data_r[c] = min(max(grayval, 0), 255);
		}

	}

	return true;
}



