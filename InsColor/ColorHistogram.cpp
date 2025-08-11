#include"pch.h"
#include "ColorHistogram.h"
#include <mutex>



bool ColorHistogramTool::CalcHistogram_Pixelnums(cv::Mat& ImageInput, int& pixelnums) {
	//
	pixelnums = 0;
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	//
	for (int r = 0; r < height; r++) {
		uchar *LinePS_mask = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS_mask[c] != 0) {
				pixelnums++;
			}
		}
	}
	return true;
}




bool ColorHistogramTool::CalcHistogram_Pixelnums_nomask(cv::Mat& ImageInput, int& pixelnums) {
	pixelnums = ImageInput.cols*ImageInput.rows;
	return true;
}





//flag!=0时，统计区域内；flag==0,统计区域外；
bool ColorHistogramTool::RunHistogram(cv::Mat& ImageInput, int* &mapresult_r, int* &mapresult_g, int* &mapresult_b) {
	//
	mapresult_r = (int *)calloc(256, sizeof(int));
	mapresult_g = (int *)calloc(256, sizeof(int));
	mapresult_b = (int *)calloc(256, sizeof(int));
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	for (int r = 0; r < height; r++) {
		cv::Vec3b *inputadata = ImageInput.ptr<cv::Vec3b>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
		uchar *maskdata = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (maskdata[c] != 0) {
				mapresult_r[inputadata[c][2]]++;
				mapresult_g[inputadata[c][1]]++;
				mapresult_b[inputadata[c][0]]++;
			}
		}
	}
	//
	return true;
}






bool ColorHistogramTool::RunHistogram_nomask(cv::Mat& ImageInput, int* &mapresult_r, int* &mapresult_g, int* &mapresult_b) {
	//
	mapresult_r = (int *)calloc(256, sizeof(int));
	mapresult_g = (int *)calloc(256, sizeof(int));
	mapresult_b = (int *)calloc(256, sizeof(int));
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		cv::Vec3b *inputadata = ImageInput.ptr<cv::Vec3b>(r);
		for (int c = 0; c < width; c++) {
			mapresult_r[inputadata[c][2]]++;
			mapresult_g[inputadata[c][1]]++;
			mapresult_b[inputadata[c][0]]++;
		}
	}
	//
	return true;
}






bool ColorHistogramTool::CalcHistogramInformations(int* map, double& maxGrayval, double& minGrayval, double& sumGrayval, double& meanGrayval, double& medianGrayval,
	double& matrixNorm, double& squareDeviation, double& standardDeviation, vector<int>& grayvalCount, vector<double>& accumulativetotalPercent) {

	//【1】数据初始化
	minGrayval = 0;
	maxGrayval = 255;
	sumGrayval = 0;
	//
	meanGrayval = 0;
	medianGrayval = 0;
	//
	matrixNorm = 0;
	squareDeviation = 0;
	standardDeviation = 0;
	//
	grayvalCount.resize(256);
	accumulativetotalPercent.resize(256);
	//【2】统计数据
	//【2.1】计算总像素个数CountPixels
	int CountPixels = 0;

	//【2.2】计算模值（众数）matrixNorm
	matrixNorm = 0;

	for (int i = 0; i < 256; i++) {
		int temp = map[i];
		CountPixels += temp;
		if (matrixNorm > temp) {
			matrixNorm = temp;
		}
	}


	//【2.3】计算sumGrayval、grayvalCount、meanGrayval、accumulativetotalPercent
	int CountPixels01 = 0;
	for (int i = 0; i < 256; i++) {
		sumGrayval += map[i] * i;                  //sumGrayval计算结束
		grayvalCount[i] = map[i];                  //grayvalCount计算结束
		//
		CountPixels01 += map[i];
		accumulativetotalPercent[i] = (double(CountPixels01) / double(CountPixels));     //accumulativetotalPercent计算结束
	}
	meanGrayval = sumGrayval / CountPixels;        //meanGrayval计算结束

	//【2.4】计算medianGrayval、minGrayval、maxGrayval
	for (int i = 0; i < 256; i++) {
		if (map[i] != 0) {
			minGrayval = i;                        //minGrayval计算结束
			break;
		}
	}
	for (int i = 255; i >= 0; i--) {
		if (map[i] != 0) {
			maxGrayval = i;                        //maxGrayval计算结束
			break;
		}
	}
	int medianindex = CountPixels / 2;
	CountPixels01 = 0;
	for (int i = 0; i < 256; i++) {
		CountPixels01 += map[i];
		if (CountPixels01 >= medianindex) {
			medianGrayval = i;                    //medianGrayval计算结束
			break;
		}
	}

	//【2.5】squareDeviation,standardDeviation
	double sumDeviation = 0;
	for (int i = 0; i < 256; i++) {
		sumDeviation += (i - meanGrayval)*(i - meanGrayval)*map[i];
	}
	squareDeviation = 1.0*sumDeviation / CountPixels;                      //方差
	standardDeviation = sqrt(squareDeviation);                         //标准差

	return true;
}


