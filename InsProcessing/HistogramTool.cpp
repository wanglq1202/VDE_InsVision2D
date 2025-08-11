#include"pch.h"
#include "HistogramTool.h"

#include <mutex>








bool HistogramTool::CalcHistogram_Pixelnums(cv::Mat& ImageInput,  int& pixelnums) {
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




bool HistogramTool::CalcHistogram_Pixelnums_nomask(cv::Mat& ImageInput, int& pixelnums) {
	pixelnums = ImageInput.cols*ImageInput.rows;
	return true;
}










///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】8grey



//flag!=0时，统计区域内；flag==0,统计区域外；
bool HistogramTool::RunHistogram_8grey(cv::Mat& ImageInput, int* &mapresult) {

	mapresult =(int *)calloc(256, sizeof(int));
	//
	//【1】统计方式1
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	for (int r = 0; r < height; r++) {
		uchar *LinePS = ImageInput.ptr<uchar>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
		uchar *LinePS_mask = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS_mask[c] != 0) {
				mapresult[LinePS[c]]++;
			}
		}
	}
	//
	return true;
}



bool HistogramTool::RunHistogram_8grey_nomask(cv::Mat& ImageInput, int*  &mapresult) {
	mapresult = (int *)calloc(256, sizeof(int));
	//【1】统计方式1
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		uchar *LinePS = ImageInput.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			mapresult[LinePS[c]] ++;
		}
	}
	//
	return true;
}



bool HistogramTool::CalcHistogramInformations_8grey(int*  map, double& maxGrayval, double& minGrayval, double& sumGrayval, double& meanGrayval, double& medianGrayval,
	double& matrixNorm, double& squareDeviation, double& standardDeviation, vector<int>& grayvalCount, vector<double>& accumulativetotalPercent) {
	//if (map.size() != 256) {
	//	return false;
	//}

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
		if (matrixNorm> temp) {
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




/////////////////////////////////////////////【只计算均值】
bool HistogramTool::CalcHistogram_Mean_8grey(cv::Mat& ImageInput,  double& meanGrayval) {
	//
	double Gravalall = 0;
	int pixelnums = 0;
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;

	//
	for (int r = 0; r < height; r++) {
		uchar *LinePS = ImageInput.ptr<uchar>(int(r + this->offsetMaskCut_y)) + this->offsetMaskCut_x;
		uchar *LinePS_mask = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS_mask[c] != 0) {
				Gravalall += LinePS[int(c)];
				pixelnums++;
			}
		}
	}
	//
	if (pixelnums==0) {
		meanGrayval = 0;
		return false;
	}
	else {
		meanGrayval = Gravalall / pixelnums;
		return true;
	}
	return true;
}





bool HistogramTool::CalcHistogram_Mean_8grey_nomask(cv::Mat& ImageInput, double& meanGrayval) {
	double Gravalall = 0;
	int pixelnums = 0;
	//
	int height = ImageInput.rows;
	int width =ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		uchar *LinePS = ImageInput.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			Gravalall += LinePS[c];
			pixelnums++;
		}
	}
	//
	if (pixelnums == 0) {
		meanGrayval = 0;
		return false;
	}
	else {
		meanGrayval = Gravalall / pixelnums;
		return true;
	}
	return true;
}



/////////////////////////////////////////////【只计算最大最小值】


bool HistogramTool::CalcHistogram_Minmax_8grey(cv::Mat& ImageInput, double& minGrayval, double& maxGrayval) {
	//
	minGrayval = 255;
	maxGrayval = 0;
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	//
	int pixelnums = 0;
	for (int r = 0; r < height; r++) {
		uchar *LinePS = ImageInput.ptr<uchar>(int(r + this->offsetMaskCut_y)) + this->offsetMaskCut_x;
		uchar *LinePS_mask = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS_mask[c] != 0) {
				if (LinePS[c]> maxGrayval) {
					maxGrayval = LinePS[c];
				}
				if (LinePS[c] < minGrayval) {
					minGrayval = LinePS[c];
				}
				pixelnums++;
			}
		}
	}
	//
	if (pixelnums == 0) {
		minGrayval = -1;
		maxGrayval = -1;
		return false;
	}
	else {
		return true;
	}
	return true;
}




bool HistogramTool::CalcHistogram_Minmax_8grey_nomask(cv::Mat& ImageInput, double& minGrayval, double& maxGrayval) {
	minGrayval = 255;
	maxGrayval = 0;
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	int pixelnums = 0;
	for (int r = 0; r < height; r++) {
		uchar *LinePS = ImageInput.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS[c]>maxGrayval) {
				maxGrayval = LinePS[c];
			}
			if (LinePS[c]<minGrayval) {
				minGrayval = LinePS[c];
			}
			pixelnums++;
		}
	}
	//
	if (pixelnums == 0) {
		minGrayval = -1;
		maxGrayval = -1;
		return false;
	}
	else {
		return true;
	}
	return true;
}













///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】8grey



//flag!=0时，统计区域内；flag==0,统计区域外；
bool HistogramTool::RunHistogram_16grey(cv::Mat& ImageInput, int*&mapresult) {

	//
	//mapresult.clear();
	mapresult =  (int *)calloc(65536, sizeof(int));
	//【1】统计方式1
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	//
	for (int r = 0; r < height; r++) {
		ushort *LinePS = ImageInput.ptr<ushort>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
		uchar *LinePS_mask = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS_mask[c] != 0) {
				mapresult[LinePS[c]] ++;
			}
		}
	}
	//
	return true;
}







bool HistogramTool::RunHistogram_16grey_nomask(cv::Mat& ImageInput, int*&mapresult) {
	mapresult = (int *)calloc(65536, sizeof(int));
	int height = ImageInput.rows;
	int width = ImageInput.cols;


	////【1】统计方式1
	for (int r = 0; r < height; r++) {
		ushort *LinePS = ImageInput.ptr<ushort>(r);
		for (int c = 0; c < width; c++) {
			mapresult[LinePS[c]] ++;
		}
	}

	return true;
}



bool HistogramTool::CalcHistogramInformations_16grey(int* map, double& maxGrayval, double& minGrayval, double& sumGrayval, double& meanGrayval, double& medianGrayval,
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
	for (int i =65535; i >= 0; i--) {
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




/////////////////////////////////////////////【只计算均值】
bool HistogramTool::CalcHistogram_Mean_16grey(cv::Mat& ImageInput,  double& meanGrayval) {
	//
	double Gravalall = 0;
	int pixelnums = 0;
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	//
	for (int r = 0; r < height; r++) {
		ushort *LinePS = ImageInput.ptr<ushort>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
		uchar *LinePS_mask = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS_mask[c] != 0) {
				Gravalall += LinePS[c];
				pixelnums++;
			}
		}
	}
	//
	if (pixelnums == 0) {
		meanGrayval = 0;
		return false;
	}
	else {
		meanGrayval = Gravalall / pixelnums;
		return true;
	}
	return true;
}





bool HistogramTool::CalcHistogram_Mean_16grey_nomask(cv::Mat& ImageInput, double& meanGrayval) {
	double Gravalall = 0;
	int pixelnums = 0;
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	for (int r = 0; r < height; r++) {
		ushort *LinePS = ImageInput.ptr<ushort>(r);
		for (int c = 0; c < width; c++) {
			Gravalall += LinePS[c];
			pixelnums++;
		}
	}
	//
	if (pixelnums == 0) {
		meanGrayval = 0;
		return false;
	}
	else {
		meanGrayval = Gravalall / pixelnums;
		return true;
	}
	return true;
}



/////////////////////////////////////////////【只计算最大最小值】


bool HistogramTool::CalcHistogram_Minmax_16grey(cv::Mat& ImageInput,  double& minGrayval, double& maxGrayval) {
	//
	minGrayval = 65536;
	maxGrayval = 0;
	//
	int height = this->ImageMaskCut.rows;
	int width = this->ImageMaskCut.cols;
	//
	int pixelnums = 0;
	for (int r = 0; r < height; r++) {
		ushort *LinePS = ImageInput.ptr<ushort>(r + this->offsetMaskCut_y) + this->offsetMaskCut_x;
		uchar *LinePS_mask = this->ImageMaskCut.ptr<uchar>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS_mask[c] != 0) {
				if (LinePS[c] > maxGrayval) {
					maxGrayval = LinePS[c];
				}
				if (LinePS[c] < minGrayval) {
					minGrayval = LinePS[c];
				}
				pixelnums++;
			}
		}
	}
	//
	if (pixelnums == 0) {
		minGrayval = -1;
		maxGrayval = -1;
		return false;
	}
	else {
		return true;
	}
	return true;
}





bool HistogramTool::CalcHistogram_Minmax_16grey_nomask(cv::Mat& ImageInput, double& minGrayval, double& maxGrayval) {
	minGrayval = 65536;
	maxGrayval = 0;
	//
	int height = ImageInput.rows;
	int width = ImageInput.cols;
	//
	int pixelnums = 0;
	for (int r = 0; r < height; r++) {
		ushort *LinePS = ImageInput.ptr<ushort>(r);
		for (int c = 0; c < width; c++) {
			if (LinePS[c] > maxGrayval) {
				maxGrayval = LinePS[c];
			}
			if (LinePS[c] < minGrayval) {
				minGrayval = LinePS[c];
			}
			pixelnums++;
		}
	}
	//
	if (pixelnums == 0) {
		minGrayval = -1;
		maxGrayval = -1;
		return false;
	}
	else {
		return true;
	}
	return true;
}





