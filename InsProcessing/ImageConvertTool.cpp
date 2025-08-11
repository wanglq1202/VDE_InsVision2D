#include"pch.h"
#include "ImageConvertTool.h"


ImageConvertTool::ImageConvertTool() {
	this->ConvertType = 0;
	this->BayerType = GR;
	this->r_percent = 0.33;
	this->g_percent = 0.33;
	this->b_percent = 0.33;
}


void ImageConvertTool::SetParameters(ParamNamesImageConvert params){
	this->ConvertType = params.ConvertType_ImageConvert;
	this->BayerType = params.BayerType_ImageConvert;
	this->r_percent = params.r_percent_ImageConvert;
	this->g_percent = params.g_percent_ImageConvert;
	this->b_percent = params.b_percent_ImageConvert;
}


bool ImageConvertTool::Run(const vector<cv::Mat>& imageInput, vector<cv::Mat>& imageResult) {
	imageResult.clear();
	if (imageInput.size() < 1) {
		return false;
	}
	//
	cv::Mat imageResult_;
	switch (this->ConvertType) {
	case 0:
		//rgb转灰度
		this->run_Processes(imageInput[0], imageResult_, -1);
		imageResult.push_back(imageResult_);
		break;
	case 1:
		//rgb拆r
		this->run_PlaneR(imageInput[0], imageResult_);
		imageResult.push_back(imageResult_);
		break;
	case 2:
		//rgb拆g
		this->run_PlaneG(imageInput[0], imageResult_);
		imageResult.push_back(imageResult_);
		break;
	case 3:
		//rgb拆b
		this->run_PlaneB(imageInput[0], imageResult_);
		imageResult.push_back(imageResult_);
		break;
	case 4:
		//rgb转hsv
		this->run_Processes(imageInput[0], imageResult_, 1);
		imageResult.push_back(imageResult_);
		break;
	case 5:
		//rgb转h
		this->run_PlaneH(imageInput[0], imageResult_);
		imageResult.push_back(imageResult_);
		break;
	case 6:
		//rgb转s
		this->run_PlaneS(imageInput[0], imageResult_);
		imageResult.push_back(imageResult_);
		break;
	case 7:
		//rgb转v
		this->run_PlaneV(imageInput[0], imageResult_);
		imageResult.push_back(imageResult_);
		break;
	case 8:
		//自定义亮度
		this->run_IntensityFromWeightedRGB(imageInput[0], imageResult_, this->r_percent, this->g_percent, this->b_percent);
		imageResult.push_back(imageResult_);
		break;
	case 9:
		//灰度转伪彩色
		this->run_Processes(imageInput[0], imageResult_, 0);
		imageResult.push_back(imageResult_);
		break;
	
	case 10:
		//bayer转rgb
		this->run_BayerToRGB(imageInput[0], imageResult_, this->BayerType);
		imageResult.push_back(imageResult_);
		break;

	case 11:
		//
		this->run_HSIFromColor(imageInput[0], imageResult_);
		imageResult.push_back(imageResult_);
		break;

	case 12:
		//
		this->run_YUVFromColor(imageInput[0], imageResult_);
		imageResult.push_back(imageResult_);
		break;
	default:
		break;
	}
	//
	return true;
}











bool ImageConvertTool::run_Intensity(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width>0 && this->maskrect.height>0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		imageResult = cv::Mat(imageInput.size(), CV_8UC1);
		//
		int height = imageInput.rows;
		int width = imageInput.cols;
		for (int r = 0; r < height; r++) {
			cv::Vec3b* imageInputData_r = imageInput.ptr<cv::Vec3b>(r);
			uchar* imageResultData_r = imageResult.ptr<uchar>(r);
			for (int c = 0; c < width; c++) {
				imageResultData_r[c] = imageInputData_r[c][0] * 0.114 + imageInputData_r[c][1] * 0.587 + imageInputData_r[c][2] * 0.299;
			}
		}
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_IntensityFromWeightedRGB(const cv::Mat& imageInput__, cv::Mat& imageResult, double r_percent, double g_percent, double b_percent) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//彩色转灰度
	if (imageInput.channels() == 3) {
		imageResult = cv::Mat(imageInput.size(), CV_8UC1);
		//
		int height = imageInput.rows;
		int width = imageInput.cols;
		for (int r = 0; r < height; r++) {
			uchar* imageResultdata = imageResult.ptr<uchar>(r);
			cv::Vec3b* imageInputdata = imageInput.ptr<cv::Vec3b>(r);
			for (int c = 0; c < width; c++) {
				imageResultdata[c] = min(255,max(0,(int)(b_percent *(int) imageInputdata[c][0] + g_percent * (int)imageInputdata[c][1] + r_percent * (int)imageInputdata[c][2])));
			}
		}
		//
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_IntensityPseudoColorFromGray(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 1) {
		imageResult = cv::Mat(imageInput.size(),CV_8UC3);
		cvtColor(imageInput, imageResult, cv::COLOR_GRAY2BGR);
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_PlaneR(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	double start1 = static_cast<double>(cv::getTickCount());



	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		if (imageResult.size() != imageInput.size()) {
			imageResult = cv::Mat(imageInput.size(), CV_8UC1);
		}


		int height = imageResult.rows;
		int width = imageResult.cols;
		int stridergb = imageInput.step;
		int strideresult = imageResult.step;
		//
		__m128i move1_24 = _mm_setr_epi8(0, 3, 6, 9, 12, 15, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
		//
		uchar* databgr = imageInput.ptr<uchar>(0);
		uchar* dataresult = imageResult.ptr<uchar>(0);
		//
		for (int r = 0; r < height; r++) {
			uchar* imageInputData_r = databgr + r * stridergb;
			uchar* imageResultData_r = dataresult + r * strideresult;
			//
			int c = 0;
			for (; c < width-6; c+=6) {
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageInputData_r + c * 3+2));
				__m128i result = _mm_shuffle_epi8(p1aL_input, move1_24);
				_mm_storeu_si128((__m128i *)(imageResultData_r + c), result);
			}
			for (; c < width; c++) {
				imageResultData_r[c] = imageInputData_r[c * 3 + 2];
			}
		}


		time1 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_PlaneG(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		if (imageResult.size()!= imageInput.size()) {
			imageResult = cv::Mat(imageInput.size(), CV_8UC1);
		}

		int height = imageResult.rows;
		int width = imageResult.cols;
		int stridergb = imageInput.step;
		int strideresult = imageResult.step;
		//
		__m128i move1_24 = _mm_setr_epi8(0, 3, 6, 9, 12, 15, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
		//
		uchar* databgr = imageInput.ptr<uchar>(0);
		uchar* dataresult = imageResult.ptr<uchar>(0);
		//
		for (int r = 0; r < height; r++) {
			uchar* imageInputData_r = databgr + r * stridergb;
			uchar* imageResultData_r = dataresult + r * strideresult;
			//
			int c = 0;
			for (; c < width - 6; c += 6) {
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageInputData_r + c * 3 + 1));
				__m128i result = _mm_shuffle_epi8(p1aL_input, move1_24);
				_mm_storeu_si128((__m128i *)(imageResultData_r + c), result);
			}
			for (; c < width; c++) {
				imageResultData_r[c] = imageInputData_r[c * 3 + 1];
			}
		}


		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_PlaneB(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		if (imageResult.size() != imageInput.size()) {
			imageResult = cv::Mat(imageInput.size(), CV_8UC1);
		}
		int height = imageResult.rows;
		int width = imageResult.cols;
		int stridergb = imageInput.step;
		int strideresult = imageResult.step;
		//
		__m128i move1_24 = _mm_setr_epi8(0, 3, 6, 9, 12, 15, -1, -1, -1, -1, -1, -1, -1, -1, -1, -1);
		//
		uchar* databgr = imageInput.ptr<uchar>(0);
		uchar* dataresult = imageResult.ptr<uchar>(0);
		//
		for (int r = 0; r < height; r++) {
			uchar* imageInputData_r = databgr + r * stridergb;
			uchar* imageResultData_r = dataresult + r * strideresult;
			//
			int c = 0;
			for (; c < width - 6; c += 6) {
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageInputData_r + c * 3 ));
				__m128i result = _mm_shuffle_epi8(p1aL_input, move1_24);
				_mm_storeu_si128((__m128i *)(imageResultData_r + c), result);
			}
			for (; c < width; c++) {
				imageResultData_r[c] = imageInputData_r[c * 3 ];
			}
		}


		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_HSVFromColor(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		cvtColor(imageInput, imageResult, cv::COLOR_BGR2HSV);
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_PlaneH(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		cv::Mat imageResulthsv;
		run_HSVFromColor(imageInput, imageResulthsv);
		vector<cv::Mat> imageResults;
		cv::split(imageResulthsv, imageResults);
		imageResult = imageResults[0].clone();
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_PlaneS(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		cv::Mat imageResulthsv;
		run_HSVFromColor(imageInput, imageResulthsv);
		vector<cv::Mat> imageResults;
		cv::split(imageResulthsv, imageResults);
		imageResult = imageResults[1].clone();
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}


bool ImageConvertTool::run_PlaneV(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		cv::Mat imageResulthsv;
		run_HSVFromColor(imageInput, imageResulthsv);
		vector<cv::Mat> imageResults;
		cv::split(imageResulthsv, imageResults);
		imageResult = imageResults[2].clone();
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}





bool ImageConvertTool::run_Processes(const cv::Mat& imageInput__, cv::Mat& imageResult, int flag) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//彩色转灰度
	if (flag < 0) {
		if (imageInput.channels() == 3) {
			cv::cvtColor(imageInput, imageResult, cv::COLOR_BGR2GRAY);
			return true;
		}
		else {
			imageResult = imageInput.clone();
			return true;
		}
		return true;
	}
	//灰度转伪彩色
	else if (flag == 0) {
		if (imageInput.channels() == 1) {
			cv::cvtColor(imageInput, imageResult, cv::COLOR_GRAY2BGR);
			return true;
		}
		else {
			return false;
		}
		return true;
	}
	//RGB转HSV
	else {
		if (imageInput.channels() == 3) {
			cv::cvtColor(imageInput, imageResult, cv::COLOR_BGR2HSV);
			return true;
		}
		else {
			return false;
		}
	}
	return false;
}


bool ImageConvertTool::run_Split(const cv::Mat& imageInput__, vector<cv::Mat>& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	//图像转三通道
	if (imageInput.channels() == 3) {
		cv::split(imageInput, imageResult);
		return true;
	}
	else {
		return false;
	}
	return false;
}


bool ImageConvertTool::run_Merge(const  vector<cv::Mat>& imageInput__, cv::Mat& imageResult) {
	//三通道合并
	if (imageInput__.size() == 3 && imageInput__[0].size() == imageInput__[1].size() && imageInput__[0].size() == imageInput__[2].size()
		&& imageInput__[0].type() == imageInput__[1].type() && imageInput__[0].type() == imageInput__[2].type() && imageInput__[0].channels() == 1) {
		//
		cv::merge(imageInput__, imageResult);
		if (this->maskrect.width > 0 && this->maskrect.height > 0) {
			imageResult = imageResult(this->maskrect.Trans()).clone();
		}
		return true;
	}
	else {
		return false;
	}
	return false;
}







//	GR--0;RG--1;BG--2,GB--3
bool ImageConvertTool::run_BayerToRGB(const cv::Mat& imageInput, cv::Mat& imageResult, ImageConvertBayerTypeConstants bayertype) {
	if (imageInput.rows < 1 || imageInput.cols < 1 || imageInput.channels() != 1) {
		return false;
	}
	//
	if (bayertype == 0) {
		this->BayerGRBGToRGB(imageInput, imageResult);
	}
	else if (bayertype == 1) {
		this->BayerRGGBToRGB(imageInput, imageResult);
	}
	else if (bayertype == 2) {
		this->BayerBGGRToRGB(imageInput, imageResult);
	}
	else {
		this->BayerGBRGToRGB(imageInput, imageResult);
	}
	//
	return true;
}


void ImageConvertTool::BayerGBRGToRGB(const cv::Mat& bayer, cv::Mat& rgb) {
	//【0】
	int width = bayer.cols;
	int height = bayer.rows;
	int src_width = bayer.cols + 2;
	int src_height = bayer.rows + 2;
	//
	unsigned char *data = bayer.data;
	rgb = cv::Mat(height, width, CV_8UC3);
	unsigned char*image_rgb_data = rgb.data;
	//【1】
	unsigned char *src_data = new unsigned char[src_width * src_height];
	for (int r = 0; r < height; r++) {
		const unsigned char *data = bayer.ptr<uchar>(r);
		int c = 0;
		for (; c < width - 15; c += 16) {
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(data + c));
			_mm_storeu_si128((__m128i *)(src_data + src_width * (r + 1) + 1 + c), p1aL_input);
		}
		for (; c < width; c++) {
			src_data[src_width*(r + 1) + 1 + c] = data[c];
		}
	}
	//填充2行
	for (int c = 0; c < width; c++) {
		src_data[1 + c] = src_data[src_width * 2 + 1 + c];
		src_data[src_width*(src_height - 1) + 1 + c] = src_data[src_width*(src_height - 3) + 1 + c];
	}
	// 填充2列
	for (int r = 0; r < src_height; r++) {
		src_data[r * src_width + 0] = src_data[r * src_width + 2];
		src_data[r * src_width + src_width - 1] = src_data[r * src_width + src_width - 3];
	}
	//【2】
	int dataIndex = 0;  // 记录数据索引
	for (int r = 0; r < height; r++) {
		//
		uchar* data1 = src_data + r * src_width;
		uchar* data2 = src_data + (r + 1) * src_width;
		uchar* data3 = src_data + (r + 2) * src_width;
		for (int c = 0; c < width; c++) {
			int index_1 = data1[c];
			int index_2 = data1[c + 1];
			int index_3 = data1[c + 2];
			int index_4 = data2[c];
			int index_5 = data2[c + 1];
			int index_6 = data2[c + 2];
			int index_7 = data3[c];
			int index_8 = data3[c + 1];
			int index_9 = data3[c + 2];
			//
			unsigned char index_r = 0;
			unsigned char index_g = 0;
			unsigned char index_b = 0;
			/*gbrg*/
			if ((r % 2 != 0) && (c % 2 != 0)) {
				index_r = (index_4 + index_6) / 2;
				index_g = (index_1 + index_3 + index_5 * 4 + index_7 + index_9) / 8;
				index_b = (index_2 + index_8) / 2;
			}
			else if ((r % 2 == 0) && (c % 2 != 0)) {
				index_r = (index_1 + index_3 + index_7 + index_9) / 4;
				index_g = (index_2 + index_4 + index_6 + index_8) / 4;
				index_b = index_5;
			}
			else if ((r % 2 != 0) && (c % 2 == 0)) {
				index_r = index_5;
				index_g = (index_2 + index_4 + index_6 + index_8) / 4;
				index_b = (index_1 + index_3 + index_7 + index_9) / 4;
			}
			else if ((r % 2 == 0) && (c % 2 == 0)) {
				index_r = (index_2 + index_8) / 2;
				index_g = (index_1 + index_3 + index_5 * 4 + index_7 + index_9) / 8;
				index_b = (index_4 + index_6) / 2;
			}
			image_rgb_data[dataIndex] = index_r;
			image_rgb_data[dataIndex + 1] = index_g;
			image_rgb_data[dataIndex + 2] = index_b;
			//
			dataIndex += 3;  // 数据索引递增3，因为 RGB888 数据每个像素占用3个字节
		}
	}
	//【3】
	delete[] src_data;
}


void ImageConvertTool::BayerRGGBToRGB(const cv::Mat& bayer, cv::Mat& rgb) {
	//【0】
	int width = bayer.cols;
	int height = bayer.rows;
	int src_width = bayer.cols + 2;
	int src_height = bayer.rows + 2;
	//
	unsigned char *data = bayer.data;
	rgb = cv::Mat(height, width, CV_8UC3);
	unsigned char*image_rgb_data = rgb.data;
	//【1】
	unsigned char *src_data = new unsigned char[src_width * src_height];
	for (int r = 0; r < height; r++) {
		const unsigned char *data = bayer.ptr<uchar>(r);
		int c = 0;
		for (; c < width - 15; c += 16) {
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(data + c));
			_mm_storeu_si128((__m128i *)(src_data + src_width * (r + 1) + 1 + c), p1aL_input);
		}
		for (; c < width; c++) {
			src_data[src_width*(r + 1) + 1 + c] = data[c];
		}
	}
	//填充2行
	for (int c = 0; c < width; c++) {
		src_data[1 + c] = src_data[src_width * 2 + 1 + c];
		src_data[src_width*(src_height - 1) + 1 + c] = src_data[src_width*(src_height - 3) + 1 + c];
	}
	// 填充2列
	for (int r = 0; r < src_height; r++) {
		src_data[r * src_width + 0] = src_data[r * src_width + 2];
		src_data[r * src_width + src_width - 1] = src_data[r * src_width + src_width - 3];
	}
	//【2】
	int dataIndex = 0;  // 记录数据索引
	for (int r = 0; r < height; r++) {
		//
		uchar* data1 = src_data + r * src_width;
		uchar* data2 = src_data + (r + 1) * src_width;
		uchar* data3 = src_data + (r + 2) * src_width;
		for (int c = 0; c < width; c++) {
			int index_1 = data1[c];
			int index_2 = data1[c + 1];
			int index_3 = data1[c + 2];
			int index_4 = data2[c];
			int index_5 = data2[c + 1];
			int index_6 = data2[c + 2];
			int index_7 = data3[c];
			int index_8 = data3[c + 1];
			int index_9 = data3[c + 2];
			//
			unsigned char index_r = 0;
			unsigned char index_g = 0;
			unsigned char index_b = 0;
			/*gbrg*/
			if ((r % 2 != 0) && (c % 2 != 0)) {
				index_r = (index_1 + index_3 + index_7 + index_9) / 4;
				index_g = (index_2 + index_4 + index_6 + index_8) / 4;
				index_b = index_5;
			}
			else if ((r % 2 == 0) && (c % 2 != 0)) {
				index_r = (index_4 + index_6) / 2;
				index_g = (index_1 + index_3 + index_5 * 4 + index_7 + index_9) / 8;
				index_b = (index_2 + index_8) / 2;
			}
			else if ((r % 2 != 0) && (c % 2 == 0)) {
				index_r = (index_2 + index_8) / 2;
				index_g = (index_1 + index_3 + index_5 * 4 + index_7 + index_9) / 8;
				index_b = (index_4 + index_6) / 2;
			}
			else if ((r % 2 == 0) && (c % 2 == 0)) {
				index_r = index_5;
				index_g = (index_2 + index_4 + index_6 + index_8) / 4;
				index_b = (index_1 + index_3 + index_7 + index_9) / 4;
			}
			image_rgb_data[dataIndex] = index_r;
			image_rgb_data[dataIndex + 1] = index_g;
			image_rgb_data[dataIndex + 2] = index_b;
			//
			dataIndex += 3;  // 数据索引递增3，因为 RGB888 数据每个像素占用3个字节
		}
	}
	//【3】
	delete[] src_data;
}


void ImageConvertTool::BayerGRBGToRGB(const cv::Mat& bayer, cv::Mat& rgb) {
	//【0】
	int width = bayer.cols;
	int height = bayer.rows;
	int src_width = bayer.cols + 2;
	int src_height = bayer.rows + 2;
	//
	unsigned char *data = bayer.data;
	rgb = cv::Mat(height, width, CV_8UC3);
	unsigned char*image_rgb_data = rgb.data;
	//【1】
	unsigned char *src_data = new unsigned char[src_width * src_height];
	for (int r = 0; r < height; r++) {
		const unsigned char *data = bayer.ptr<uchar>(r);
		int c = 0;
		for (; c < width - 15; c += 16) {
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(data + c));
			_mm_storeu_si128((__m128i *)(src_data + src_width * (r + 1) + 1 + c), p1aL_input);
		}
		for (; c < width; c++) {
			src_data[src_width*(r + 1) + 1 + c] = data[c];
		}
	}
	//填充2行
	for (int c = 0; c < width; c++) {
		src_data[1 + c] = src_data[src_width * 2 + 1 + c];
		src_data[src_width*(src_height - 1) + 1 + c] = src_data[src_width*(src_height - 3) + 1 + c];
	}
	// 填充2列
	for (int r = 0; r < src_height; r++) {
		src_data[r * src_width + 0] = src_data[r * src_width + 2];
		src_data[r * src_width + src_width - 1] = src_data[r * src_width + src_width - 3];
	}
	//【2】
	int dataIndex = 0;  // 记录数据索引
	for (int r = 0; r < height; r++) {
		//
		uchar* data1 = src_data + r * src_width;
		uchar* data2 = src_data + (r + 1) * src_width;
		uchar* data3 = src_data + (r + 2) * src_width;
		for (int c = 0; c < width; c++) {
			int index_1 = data1[c];
			int index_2 = data1[c + 1];
			int index_3 = data1[c + 2];
			int index_4 = data2[c];
			int index_5 = data2[c + 1];
			int index_6 = data2[c + 2];
			int index_7 = data3[c];
			int index_8 = data3[c + 1];
			int index_9 = data3[c + 2];
			//
			unsigned char index_r = 0;
			unsigned char index_g = 0;
			unsigned char index_b = 0;
			/*gbrg*/
			if ((r % 2 != 0) && (c % 2 != 0)) {
				index_r = (index_2 + index_8) / 2;
				index_g = (index_1 + index_3 + index_5 * 4 + index_7 + index_9) / 8;
				index_b = (index_4 + index_6) / 2;
			}
			else if ((r % 2 == 0) && (c % 2 != 0)) {
				index_r = index_5;
				index_g = (index_2 + index_4 + index_6 + index_8) / 4;
				index_b = (index_1 + index_3 + index_7 + index_9) / 4;
			}
			else if ((r % 2 != 0) && (c % 2 == 0)) {
				index_r = (index_1 + index_3 + index_7 + index_9) / 4;
				index_g = (index_2 + index_4 + index_6 + index_8) / 4;
				index_b = index_5;
			}
			else if ((r % 2 == 0) && (c % 2 == 0)) {
				index_r = (index_4 + index_6) / 2;
				index_g = (index_1 + index_3 + index_5 * 4 + index_7 + index_9) / 8;
				index_b = (index_2 + index_8) / 2;
			}
			image_rgb_data[dataIndex] = index_r;
			image_rgb_data[dataIndex + 1] = index_g;
			image_rgb_data[dataIndex + 2] = index_b;
			//
			dataIndex += 3;  // 数据索引递增3，因为 RGB888 数据每个像素占用3个字节
		}
	}
	//【3】
	delete[] src_data;
}


void ImageConvertTool::BayerBGGRToRGB(const cv::Mat& bayer, cv::Mat& rgb) {
	//【0】
	int width = bayer.cols;
	int height = bayer.rows;
	int src_width = bayer.cols + 2;
	int src_height = bayer.rows + 2;
	//
	unsigned char *data = bayer.data;
	rgb = cv::Mat(height, width, CV_8UC3);
	unsigned char*image_rgb_data = rgb.data;
	//【1】
	unsigned char *src_data = new unsigned char[src_width * src_height];
	for (int r = 0; r < height; r++) {
		const unsigned char *data = bayer.ptr<uchar>(r);
		int c = 0;
		for (; c < width - 15; c += 16) {
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(data + c));
			_mm_storeu_si128((__m128i *)(src_data + src_width * (r + 1) + 1 + c), p1aL_input);
		}
		for (; c < width; c++) {
			src_data[src_width*(r + 1) + 1 + c] = data[c];
		}
	}
	//填充2行
	for (int c = 0; c < width; c++) {
		src_data[1 + c] = src_data[src_width * 2 + 1 + c];
		src_data[src_width*(src_height - 1) + 1 + c] = src_data[src_width*(src_height - 3) + 1 + c];
	}
	// 填充2列
	for (int r = 0; r < src_height; r++) {
		src_data[r * src_width + 0] = src_data[r * src_width + 2];
		src_data[r * src_width + src_width - 1] = src_data[r * src_width + src_width - 3];
	}
	//【2】
	int dataIndex = 0;  // 记录数据索引
	for (int r = 0; r < height; r++) {
		//
		uchar* data1 = src_data + r * src_width;
		uchar* data2 = src_data + (r + 1) * src_width;
		uchar* data3 = src_data + (r + 2) * src_width;
		for (int c = 0; c < width; c++) {
			int index_1 = data1[c];
			int index_2 = data1[c + 1];
			int index_3 = data1[c + 2];
			int index_4 = data2[c];
			int index_5 = data2[c + 1];
			int index_6 = data2[c + 2];
			int index_7 = data3[c];
			int index_8 = data3[c + 1];
			int index_9 = data3[c + 2];
			//
			unsigned char index_r = 0;
			unsigned char index_g = 0;
			unsigned char index_b = 0;
			/*gbrg*/
			if ((r % 2 != 0) && (c % 2 != 0)) {
				index_r = index_5;
				index_g = (index_2 + index_4 + index_6 + index_8) / 4;
				index_b = (index_1 + index_3 + index_7 + index_9) / 4;
			}
			else if ((r % 2 == 0) && (c % 2 != 0)) {
				index_r = (index_2 + index_8) / 2;
				index_g = (index_1 + index_3 + index_5 * 4 + index_7 + index_9) / 8;
				index_b = (index_4 + index_6) / 2;
			}
			else if ((r % 2 != 0) && (c % 2 == 0)) {
				index_r = (index_4 + index_6) / 2;
				index_g = (index_1 + index_3 + index_5 * 4 + index_7 + index_9) / 8;
				index_b = (index_2 + index_8) / 2;
			}
			else if ((r % 2 == 0) && (c % 2 == 0)) {
				index_r = (index_1 + index_3 + index_7 + index_9) / 4;
				index_g = (index_2 + index_4 + index_6 + index_8) / 4;
				index_b = index_5;
			}
			image_rgb_data[dataIndex] = index_r;
			image_rgb_data[dataIndex + 1] = index_g;
			image_rgb_data[dataIndex + 2] = index_b;
			//
			dataIndex += 3;  // 数据索引递增3，因为 RGB888 数据每个像素占用3个字节
		}
	}
	//【3】
	delete[] src_data;
}






//新增
bool ImageConvertTool::run_HSIFromColor(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		int height = imageInput__.rows;
		int width = imageInput__.cols;
		//
		imageResult = cv::Mat(height, width, CV_8UC3);
		float R, G, B, H, S, I, den, theta, sum, min_RGB;
		//
		for (int r = 0; r < height; r++) {
			cv::Vec3b* ImageInputRGBdata = imageInput.ptr<cv::Vec3b>(r);
			cv::Vec3b* ImageHSIdata = imageResult.ptr<cv::Vec3b>(r);
			for (int c = 0; c < width; c++) {
				B = 1.0* ImageInputRGBdata[c][0] / 255.0;
				G = 1.0* ImageInputRGBdata[c][1] / 255.0;
				R = 1.0* ImageInputRGBdata[c][2] / 255.0;


				/////////////////////H2
				den = halfPI - std::atan((R * 2 - G - B) / (sqrt(3)*(G - B)));
				if (G >= B) {
					H = den;
				}
				else {
					H = den + PI;
				}


				/////////////////////S
				sum = B + G + R;
				if (sum == 0) {
					S = 0;
				}
				else {
					min_RGB = min(min(B, G), 1.0f*R); // min(R,G,B)
					S = 1 - 3.0 * min_RGB / sum;
				}


				/////////////////////I
				I = sum / 3.0;

				// 将S分量和H分量都扩充到[0,255]区间以便于显示;一般H分量在[0,2pi]之间，S在[0,1]之间
				ImageHSIdata[c][2] = (H * 255.0);     //ceil
				ImageHSIdata[c][1] = (S * 255.0);
				ImageHSIdata[c][0] = (I * 255.0);
			}
		}
		//
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}





bool ImageConvertTool::run_YUVFromColor(const cv::Mat& imageInput__, cv::Mat& imageResult) {
	cv::Mat imageInput;
	if (this->maskrect.width > 0 && this->maskrect.height > 0) {
		imageInput = imageInput__(this->maskrect.Trans()).clone();
	}
	else {
		imageInput = imageInput__;
	}
	//
	if (imageInput.channels() == 3) {
		cv::cvtColor(imageInput, imageResult, cv::COLOR_BGR2YUV);
		return true;
	}
	else {
		imageResult = imageInput.clone();
		return false;
	}
	return false;
}

