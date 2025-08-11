#include"pch.h"
#include "Ins16rangeHistogram.h"
#include <mutex>





bool Ins16rangeHistogramTool::CalcHistogram_Pixelnums(cv::Mat& ImageInput, cv::Mat& ImageMask, int& pixelnums) {
	if (ImageInput.rows!= ImageMask.rows || ImageInput.cols != ImageMask.cols) {
		return false;
	}
	//
	pixelnums = 0;
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	//
	for (int r = 0; r < height; r++) {
		uchar *data_maskroi = this->ImageMaskCut.ptr<uchar>(r);
		uchar *data_mask = ImageMask.ptr<uchar>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
		for (int c = 0; c < width; c++) {
			if (data_maskroi[c] != 0 && data_mask[c] != 0) {
				pixelnums++;
			}
		}
	}
	return true;
}




bool Ins16rangeHistogramTool::CalcHistogram_Pixelnums_nomask(cv::Mat& ImageInput, cv::Mat& ImageMask, int& pixelnums) {
	if (ImageInput.rows != ImageMask.rows || ImageInput.cols != ImageMask.cols) {
		return false;
	}
	//
	pixelnums = 0;
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		uchar *data_mask = ImageMask.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (data_mask[c] != 0) {
				pixelnums++;
			}
		}
	}
	//
	return true;
}




//flag!=0时，统计区域内；flag==0,统计区域外；
bool Ins16rangeHistogramTool::RunHistogram_16range(cv::Mat& ImageInput, cv::Mat& ImageMask, int*&mapresult) {
	if (ImageInput.rows != ImageMask.rows || ImageInput.cols != ImageMask.cols) {
		return false;
	}
	//
	mapresult = (int *)calloc(65536, sizeof(int));
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	//
	for (int r = 0; r < height; r++) {
		ushort *LinePS = ImageInput.ptr<ushort>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
		uchar *LinePS_mask = ImageMask.ptr<uchar>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
		//
		uchar *LinePS_maskroi = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS_mask[c] != 0 && LinePS_maskroi[c]!=0) {
				mapresult[LinePS[c]] ++;
			}
		}
	}
	//
	return true;
}




bool Ins16rangeHistogramTool::RunHistogram_16range_nomask(cv::Mat& ImageInput, cv::Mat& ImageMask, int*&mapresult) {
	if (ImageInput.rows != ImageMask.rows || ImageInput.cols != ImageMask.cols) {
		return false;
	}
	//
	mapresult = (int *)calloc(65536, sizeof(int));
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	////【1】统计方式1
	for (int r = 0; r < height; r++) {
		ushort *LinePS = ImageInput.ptr<ushort>(r);
		ushort *LineMask = ImageMask.ptr<ushort>(r);
		//
		for (int c = 0; c < width; c++) {
			if (LineMask[c] != 0) {
				mapresult[LinePS[c]] ++;
			}
		}
	}

	return true;
}






bool Ins16rangeHistogramTool::CalcHistogramInformations_16grey(int* map, double& maxGrayval, double& minGrayval, double& sumGrayval, double& meanGrayval, double& medianGrayval,
	double& matrixNorm, double& squareDeviation, double& standardDeviation, vector<int>& grayvalCount, vector<double>& accumulativetotalPercent) {
	//if (map.size() != 65536) {
	//	return false;
	//}

	/*double start, time1, time2, time3;
	start = static_cast<double>(getTickCount());*/

	//【1】数据初始化
	minGrayval = 0;
	maxGrayval = 65536;
	//
	meanGrayval = 0;
	medianGrayval = 0;
	//
	matrixNorm = 0;
	squareDeviation = 0;
	standardDeviation = 0;
	//
	grayvalCount.clear();
	accumulativetotalPercent.clear();
	for (int i = 0; i < 65536; i++) {
		grayvalCount.push_back(0);
		accumulativetotalPercent.push_back(0);
	}
	//【2】统计数据
	//【2.1】计算总像素个数CountPixels
	int CountPixels = 0;

	//【2.2】计算模值（众数）matrixNorm
	matrixNorm = 0;

	for (int i = 0; i < 65536; i++) {
		int temp = map[i];
		CountPixels += temp;
		if (matrixNorm > temp) {
			matrixNorm = temp;
		}
	}


	//time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	//start = static_cast<double>(getTickCount());


	//【2.3】计算sumGrayval、grayvalCount、meanGrayval、accumulativetotalPercent
	int CountPixels01 = 0;
	for (int i = 0; i < 65536; i++) {
		sumGrayval += 1.0*map[i] * i;                  //sumGrayval计算结束
		grayvalCount[i] = map[i];                  //grayvalCount计算结束
		//
		CountPixels01 += map[i];
		accumulativetotalPercent[i] = (double(CountPixels01) / double(CountPixels));     //accumulativetotalPercent计算结束
	}
	meanGrayval = sumGrayval / CountPixels;        //meanGrayval计算结束

	//【2.4】计算medianGrayval、minGrayval、maxGrayval
	for (int i = 0; i < 65536; i++) {
		if (map[i] != 0) {
			minGrayval = i;                        //minGrayval计算结束
			break;
		}
	}
	for (int i = 65535; i >= 0; i--) {
		if (map[i] != 0) {
			maxGrayval = i;                        //maxGrayval计算结束
			break;
		}
	}
	int medianindex = CountPixels / 2;
	CountPixels01 = 0;
	for (int i = 0; i < 65536; i++) {
		CountPixels01 += map[i];
		if (CountPixels01 >= medianindex) {
			medianGrayval = i;                    //medianGrayval计算结束
			break;
		}
	}

	//【2.5】squareDeviation,standardDeviation
	double sumDeviation = 0;
	for (int i = 0; i < 65536; i++) {
		sumDeviation += (i - meanGrayval)*(i - meanGrayval)*map[i];
	}
	squareDeviation = sumDeviation / CountPixels;                      //方差
	standardDeviation = sqrt(squareDeviation);                         //标准差

	//
	//time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;

	return true;
}


