#include"pch.h"
#include"InsWhiteBalance.h"





unsigned char cpu_max(unsigned char x, unsigned char y)
{
	if (x > y)
		return x;
	else
		return y;
}

unsigned char cpu_min(unsigned char x, unsigned char y)
{
	if (x < y)
		return x;
	else
		return y;
}



static  void cpuCalMinMax(IN unsigned char *dataR, IN unsigned char *dataG, IN unsigned char *dataB, IN int width, IN int height, IN int stride,
	OUT unsigned char *dataMin, OUT unsigned char *dataMax, OUT unsigned char *dataMid)
{
	for (int r = 0; r < height; r++) {
		for (int c = 0; c < width; c++) {
			unsigned char valR = *(dataR + r * stride + c);
			unsigned char valG = *(dataG + r * stride + c);
			unsigned char valB = *(dataB + r * stride + c);
			//
			unsigned char val_min = cpu_min(cpu_min(valR, valG), valB);
			unsigned char val_max = cpu_max(cpu_max(valR, valG), valB);
			unsigned char val_mid = (valR + valG + valB) - val_min - val_max;
			//
			*(dataMin + r * stride + c) = val_min;
			*(dataMax + r * stride + c) = val_max;
			*(dataMid + r * stride + c) = val_mid;
		}
	}
	return;
}




static void cpuCalColorImage(IN unsigned char *dataR, IN unsigned char *dataG, IN unsigned char *dataB, IN float ratioR, IN float ratioG, IN float ratioB,
	IN int width, IN int height, IN int stride, OUT unsigned char *dataColor)
{
	for (int r = 0; r < height; r++) {
		for (int c = 0; c < width; c++) {
			unsigned char valR = (uchar)min(max(*(dataR + r * stride + c)*ratioR, 0.0f), 255.0f);
			unsigned char valG = (uchar)min(max(*(dataG + r * stride + c)*ratioG, 0.0f), 255.0f);
			unsigned char valB = (uchar)min(max(*(dataB + r * stride + c)*ratioB, 0.0f), 255.0f);

			//
			unsigned char val_min = cpu_min(cpu_min(valR, valG), valB);
			unsigned char val_max = cpu_max(cpu_max(valR, valG), valB);
			unsigned char val_mid = (valR + valG + valB) - val_min - val_max;
			//
			*(dataColor + r * stride * 3 + c * 3) = valB;
			*(dataColor + r * stride * 3 + c * 3 + 1) = valG;
			*(dataColor + r * stride * 3 + c * 3 + 2) = valR;
		}
	}
	return;

}




bool InsWhiteBalance::CalibBalanceRatio(cv::Mat& R, cv::Mat&G, cv::Mat& B)
{
	float meanR = cv::mean(R).val[0];
	float meanG = cv::mean(G).val[0];
	float meanB = cv::mean(B).val[0];

	float meanV = (meanR + meanG + meanB) / 3.0f;

	_ratioR = meanV / meanR;
	_ratioG = meanV / meanG;
	_ratioB = meanV / meanB;

	currentimageindex_color = 0;

	return true;
}




bool InsWhiteBalance::RunMergedImage(IN cv::Mat & ImageR, IN cv::Mat & ImageG, IN  cv::Mat & ImageB ,
	OUT cv::Mat &imgColor, OUT cv::Mat &imgMin, OUT cv::Mat &imgMax, OUT cv::Mat &imgMid,int flag)
{
	int width = ImageR.cols;
	int height = ImageR.rows;
	int stride = ImageR.step;

	if ((flag & COLOR_ENABLED) != 0)
	{
		std::vector<cv::Mat>  mergeImages = { ImageB * _ratioB, ImageG * _ratioG, ImageR * _ratioR};
		cv::merge(mergeImages, imgColor);
	}

	if ((flag & MIN_ENABLED) != 0 || (flag & MAX_ENABLED) != 0 || (flag & MID_ENABLED) != 0)
	{

		imgMin = cv::Mat(height, width, CV_8UC1);
		imgMax = cv::Mat(height, width, CV_8UC1);
		imgMid = cv::Mat(height, width, CV_8UC1);

		unsigned char* deviceDataMin = this->result_images0_color;
		unsigned char* deviceDataMax = this->result_images1_color;
		unsigned char* deviceDataMid = this->result_images2_color;

		cpuCalMinMax(ImageB.data, ImageG.data, ImageR.data,
			width, height, stride, imgMin.data, imgMax.data, imgMid.data);
	}

	currentimageindex_color = 0;
	return true;
}



void InsWhiteBalance::getBalanceRatio(OUT float&ratioR, OUT float&ratioG, OUT float&ratioB)
{
	ratioR = _ratioR;
	ratioG = _ratioG;
	ratioB = _ratioB;
}
void InsWhiteBalance::setBalanceRatio(IN float ratioR, IN float ratioG, IN float ratioB)
{
	_ratioR = ratioR;
	_ratioG = ratioG;
	_ratioB = ratioB;
}
void InsWhiteBalance::resetBalanceRatio()
{
	_ratioR = 0.f;
	_ratioG = 0.f;
	_ratioB = 0.f;
}
